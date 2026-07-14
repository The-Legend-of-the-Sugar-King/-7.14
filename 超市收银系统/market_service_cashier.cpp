#include "market_service.h"
#include "mainwindow.h"
#include <QDateTime>
#include <QMessageBox>
//从购物车指定行移除指定数量商品 标记 m_dataPersist
bool market_service::removeCartProduct(QList<CartItem> *cartItems,int row,int removeCount,QString *error)
{
    if(cartItems==nullptr)
    {
        if(error!=nullptr) *error="移除商品失败";
        return false;
    }

    if(row<0 || row>=(*cartItems).size())
    {
        if(error!=nullptr) *error="移除商品失败";
        return false;
    }

    if((*cartItems)[row].quantity<=removeCount)
    {
        (*cartItems)[row].quantity=0;
    }
    else
    {
        (*cartItems)[row].quantity-=removeCount;
    }

    (*cartItems)[row].subtotal=(*cartItems)[row].unitPrice*(*cartItems)[row].quantity;
    return true;
}


//检查购物车商品库存是否足够
bool market_service::checkCartStock(QList<ProductInfo> *products,QList<CartItem> *cartItems,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr || cartItems==nullptr)
    {
        return false;
    }
    for(int i=0;i<cartItems->size();i++)
    {
        bool judge=false;
        for(int j=0;j<products->size();j++)//逐一检索商品与购买物品
        {
            if((*products)[j].id==(*cartItems)[i].productId)
            {
                judge=true;
                if((*products)[j].condition=="下架")//判断购物商品是否下架
                {
                    return false;
                }
                break;
            }
        }
        if(judge==false)//判断库存中是否有该商品
        {
            return false;
        }
    }

    for(int k=0;k<cartItems->size();k++)
    {
        for(int q=0;q<products->size();q++)
        {
            if((*products)[q].id==(*cartItems)[k].productId && (*products)[q].stock<(*cartItems)[k].quantity)//判断库存是否大于等于购买量
            {
                return false;
            }
        }
    }
    return true;
}

//挂起当前购物车订单
bool market_service::suspendOrder(QList<CartItem> *cartItems,QList<OrderInfo> *orders,QString *newOrderId,QString *error)
{
    if(cartItems==nullptr || orders==nullptr)
    {
        if(error!=nullptr)
        {
            *error="挂起订单缺少关键参数，无法挂起";
        }
        return false;
    }

    if(cartItems->isEmpty())
    {
        if(error!=nullptr)
        {
            *error="购物车为空，无法挂起订单";
        }
        return false;
    }

    double total=0;
    int total_count=0;

    for(int i=0;i<cartItems->size();i++)
    {
        total=total+(*cartItems)[i].subtotal;
        total_count=total_count+(*cartItems)[i].quantity;
    }

    OrderInfo order;
    order.orderId="SUS"+QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    order.dateTime=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    order.itemCount=total_count;
    order.totalAmount=total;
    order.paidAmount=0;
    order.changeAmount=0;
    order.status="已挂起";

    orders->push_front(order);
    cartItems->clear();

    if(newOrderId!=nullptr)
    {
        *newOrderId=order.orderId;
    }

    return true;
}

//取消未结算订单
bool market_service::cancelUnpaidOrder(QList<OrderInfo> *orders,const QString &orderId,QString *error)
{
    if(orders==nullptr)
    {
        if(error!=nullptr)
        {
            *error="订单参数为空，无法取消订单";
        }
        return false;
    }

    QString id=orderId.trimmed();
    if(id.isEmpty())
    {
        if(error!=nullptr)
        {
            *error="订单号为空，无法取消订单";
        }
        return false;
    }

    for(int i=0;i<orders->size();i++)
    {
        if((*orders)[i].orderId==id)
        {
            if((*orders)[i].status=="已完成")
            {
                if(error!=nullptr)
                {
                    *error="已完成订单不能取消";
                }
                return false;
            }

            if((*orders)[i].status=="已取消")
            {
                if(error!=nullptr)
                {
                    *error="订单已经取消，不能重复取消";
                }
                return false;
            }

            if((*orders)[i].status!="已挂起" && (*orders)[i].status!="未结算")
            {
                if(error!=nullptr)
                {
                    *error="只有已挂起或未结算订单可以取消";
                }
                return false;
            }

            (*orders)[i].status="已取消";
            return true;
        }
    }

    if(error!=nullptr)
    {
        *error="未找到需要取消的订单";
    }
    return false;
}


//收银台按编号查询商品
void market_service::onSearchByCode(const QString &codeText)
{
    QString code=codeText.trimmed();
    QList<ProductInfo> result;
    if(code.isEmpty())
    {
        result=m_products;
    }
    else
    {
        for(int i=0;i<m_products.size();i++)
        {
            if(m_products[i].id==code)
            {
                result.append(m_products[i]);
                break;
            }
        }
    }
    refreshCashierProducts(result);
}

//收银台按名称查询商品
void market_service::onSearchProduct(const QString &productName)
{
    QString name=productName.trimmed();
    QList<ProductInfo> result;
    if(name.isEmpty())
    {
        result=m_products;
    }
    else
    {
        for(int i=0;i<m_products.size();i++)
        {
            if(m_products[i].name.contains(name,Qt::CaseInsensitive))
            {
                result.push_back(m_products[i]);
            }
        }
    }
    refreshCashierProducts(result);
}

//收银台加入购物车
void market_service::onAddToCart(const QString &codeText,int qty)
{
    QString code=codeText.trimmed();
    addProductToCart(code,qty);
}

//处理加入购物车逻辑
void market_service::addProductToCart(const QString &code,int qty)
{
    if(code.isEmpty())
    {
        QMessageBox::warning(m_view,"提示","请先选择商品");
        return;
    }
    if(qty<=0)
    {
        QMessageBox::warning(m_view,"提示","数量必须大于0");
        return;
    }

    ProductInfo *target=nullptr;
    for(int i=0;i<m_products.size();i++)
    {
        if(m_products[i].id==code)
        {
            target=&m_products[i];
            break;
        }
    }
    if(target==nullptr)
    {
        QMessageBox::warning(m_view,"提示","未找到该商品");
        return;
    }

    int cartCount=0;
    for(int i=0;i<m_cartItems.size();i++)
    {
        if(m_cartItems[i].productId==target->id)
        {
            cartCount=cartCount+m_cartItems[i].quantity;
        }
    }

    if(target->stock<cartCount+qty)
    {
        QString s1=QString::number(target->stock);
        QString s2=QString::number(cartCount);
        QString message="商品"+target->name+"库存仅剩"+s1+"件，购物车已有"+s2+"件";
        QMessageBox::warning(m_view,"库存不足",message);
        return;
    }

    bool found=false;
    for(int i=0;i<m_cartItems.size();i++)
    {
        if(m_cartItems[i].productId==target->id)
        {
            m_cartItems[i].quantity=m_cartItems[i].quantity+qty;
            m_cartItems[i].subtotal=m_cartItems[i].unitPrice*m_cartItems[i].quantity;
            found=true;
            break;
        }
    }
    if(found==false)
    {
        CartItem item;
        item.productId=target->id;
        item.productName=target->name;
        item.unitPrice=target->price;
        item.quantity=qty;
        item.subtotal=target->price*qty;
        m_cartItems.append(item);
    }

    refreshCartDisplay();
}

//从购物车移除商品
void market_service::onRemoveFromCart(int row,int removeCount)
{
    QString error;
    if(!removeCartProduct(&m_cartItems,row,removeCount,&error))
    {
        QMessageBox::warning(m_view,"移除失败",error);
        return;
    }

    refreshCartDisplay();
}

//收银台结账 标记
void market_service::onCheckout(double paid)
{
    QString stockError;
    if(!checkCartStock(&m_products,&m_cartItems,&stockError))
    {
        addLog("收银台","结账","","",stockError,"失败");
        QMessageBox::warning(m_view,"库存不足",stockError);
        return;
    }

    double total=0;
    int totalQty=0;
    for(const CartItem &item:m_cartItems)
    {
        total=total+item.subtotal;
        totalQty=totalQty+item.quantity;
    }

    if(paid<total)
    {
        QString s1=QString::number(total);
        QString s2=QString::number(paid);
        QString s3=QString::number(total-paid);
        QString message="应收"+s1+"元，实收 "+s2+"元，还差 "+s3+" 元";
        addLog("收银台","结账","","",message,"失败");
        QMessageBox::warning(m_view,"金额不足",message);
        return;
    }

    OrderInfo order;
    order.orderId="ORD"+QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    order.dateTime=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    order.itemCount=totalQty;
    order.totalAmount=total;
    order.paidAmount=paid;
    order.changeAmount=paid-total;
    order.status="已完成";

    QString orderItemError;
    if(!addOrderItems(&m_orderItems,order.orderId,m_cartItems,&orderItemError))
    {
        addLog("收银台","生成订单明细",order.orderId,"订单",orderItemError,"失败");
        QMessageBox::warning(m_view,"订单商品明细生成失败",orderItemError);
        return;
    }

    m_orders.push_front(order);
    QString saveError;
    bool saveOk = true;
    if (!m_dataPersist.addOrder(order, &saveError))
    {
        saveOk = false;
        QMessageBox::warning(m_view, "数据保存失败", saveError);
    }

    for(int i=0;i<m_cartItems.size();i++)
    {
        if (!saveOk)break;
        m_cartItems[i].orderId = order.orderId;
        if (!m_dataPersist.addOrderProduct(m_cartItems[i], &saveError))
        {
            saveOk = false;
            QMessageBox::warning(m_view, "数据保存失败", saveError);
        }
        if (!saveOk)break;
        for(int j=0;j<m_products.size();j++)
        {
            if(m_products[j].id==m_cartItems[i].productId)
            {
                m_products[j].stock=m_products[j].stock-m_cartItems[i].quantity;
                if (!m_dataPersist.updateProduct(m_products[j], &saveError))
                {
                    saveOk = false;
                    QMessageBox::warning(m_view, "数据保存失败", saveError);
                }
                break;
            }
        }
        if (!saveOk)break;

        if(m_sales.contains(m_cartItems[i].productId))
        {
            m_sales[m_cartItems[i].productId].soldCount=m_sales[m_cartItems[i].productId].soldCount+m_cartItems[i].quantity;
            if (!m_dataPersist.updateSaleDetail(m_sales[m_cartItems[i].productId], &saveError))
            {
                saveOk = false;
                QMessageBox::warning(m_view, "数据保存失败", saveError);
            }
        }
        else
        {
            SalesItem si;
            si.productId=m_cartItems[i].productId;
            si.productName=m_cartItems[i].productName;
            si.soldCount=m_cartItems[i].quantity;
            si.remainingStock=0;
            m_sales[m_cartItems[i].productId]=si;
            if (!m_dataPersist.addProductSale(m_sales[m_cartItems[i].productId], &saveError))
            {
                saveOk = false;
                QMessageBox::warning(m_view, "数据保存失败", saveError);
            }
        }
    }

    for(auto it=m_sales.begin();it!=m_sales.end();it++)
    {
        for(int i=0;i<m_products.size();i++)
        {
            if(m_products[i].id==it.key())
            {
                it->remainingStock=m_products[i].stock;
                break;
            }
        }
    }

    //QString saveError;
    //bool saveOk=true;
    //if(!m_dataPersist.saveAll(m_products,m_orders,m_sales,&saveError))
    //{
    //    saveOk=false;
    //    QMessageBox::warning(m_view,"数据保存失败",saveError);
    //}
    //if(!m_dataPersist.saveOrderItems(m_orderItems,&saveError))
    //{
    //    saveOk=false;
    //    QMessageBox::warning(m_view,"订单商品明细保存失败",saveError);
    //}

    QString logDetail;
    logDetail+="件数"+QString::number(order.itemCount);
    logDetail+="，应收"+QString::number(order.totalAmount,'f',2);
    logDetail+="，实收"+QString::number(order.paidAmount,'f',2);
    logDetail+="，找零"+QString::number(order.changeAmount,'f',2);
    if(saveOk)
    {
        addLog("收银台","结账",order.orderId,"订单",logDetail,"成功");
    }
    else
    {
        addLog("收银台","结账",order.orderId,"订单",logDetail,"失败");
    }

    refreshSalesDisplay();
    refreshCashierProducts(m_products);
    refreshProducts(m_products);

    m_cartItems.clear();
    refreshCartDisplay();
    m_view->paidSpin()->setValue(0);

    QString message;
    message+="订单号: "+order.orderId+"\n";
    message+="件数: "+QString::number(order.itemCount)+"\n";
    message+="应收: "+QString::number(order.totalAmount,'f',2)+" 元\n";
    message+="实收: "+QString::number(order.paidAmount,'f',2)+" 元\n";
    message+="找零: "+QString::number(order.changeAmount,'f',2)+" 元";
    QMessageBox::information(m_view,"收款成功",message);
}
