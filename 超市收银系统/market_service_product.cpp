#include "market_service.h"
#include "mainwindow.h"
#include <QMessageBox>
//增加指定商品库存 m_dataPersist
bool market_service::addProductStock(QList<ProductInfo> *products,const QString &productId,int addCount,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr)
    {
        return false;
    }
    if(addCount<0)
    {
        return false;
    }
    //判断增加值是否非零
    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==productId)//逐一检索id
        {
            (*products)[i].stock+=addCount;
            return true;
        }
    }
    return false;
}

//修改指定商品价格
bool market_service::changeProductPrice(QList<ProductInfo> *products,const QString &productId,double newPrice,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr)
    {
        return false;
    }
    if(newPrice<0)
    {
        return false;
    }
    //判断修改后价格是否为零
    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==productId)//逐一检索id
        {
            (*products)[i].price=newPrice;
            return true;
        }
    }
    return false;
}

//上架指定商品
bool market_service::upProduct(QList<ProductInfo> *products,const QString &productId,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr)
    {
        return false;
    }
    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==productId)//逐一检索id
        {
            (*products)[i].condition="上架";
            return true;
        }
    }
    return false;
}

//下架指定商品
bool market_service::downProduct(QList<ProductInfo> *products,const QString &productId,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr)
    {
        return false;
    }
    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==productId)//逐一检索id
        {
            (*products)[i].condition="下架";
            return true;
        }
    }
    return false;
}

//新增商品
bool market_service::addProduct(QList<ProductInfo> *products,ProductInfo product,QString *error)
{
    if(products==nullptr)
    {
        return false;
    }
    Q_UNUSED(error)
    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==product.id || (*products)[i].name==product.name)
        {
            return false;
        }
    }
    //判断id与商品名是否出现重复
    products->push_back(product);
    return true;
}

//删除指定商品
bool market_service::deleteProduct(QList<ProductInfo> *products,const QString &productId,QString *error)
{
    Q_UNUSED(error)
    if(products==nullptr)
    {
        return false;
    }

    for(int i=0;i<products->size();i++)
    {
        if((*products)[i].id==productId)
        {
            products->removeAt(i);
            return true;
        }
    }
    return false;
}


//商品管理按编号查询商品
void market_service::onSearchProductById(const QString &idText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString id=idText.trimmed();
    QList<ProductInfo> result;
    if(id.isEmpty())
    {
        result=m_products;
    }
    else
    {
        for(int i=0;i<m_products.size();i++)
        {
            if(m_products[i].id==id)
            {
                result.append(m_products[i]);
                break;
            }
        }
    }
    refreshProducts(result);
}

//商品管理按名称查询商品
void market_service::onSearchProductByName(const QString &nameText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString name=nameText.trimmed();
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
    refreshProducts(result);
}

//商品管理按类别查询商品
void market_service::onSearchProductByCategory(const QString &categoryText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString category=categoryText.trimmed();
    QList<ProductInfo> result;
    if(category.isEmpty())
    {
        result=m_products;
    }
    else
    {
        for(int i=0;i<m_products.size();i++)
        {
            if(m_products[i].category.contains(category,Qt::CaseInsensitive))
            {
                result.push_back(m_products[i]);
            }
        }
    }
    refreshProducts(result);
}

//新增商品 标记
void market_service::onAddProduct(const QString &idText,const QString &nameText,const QString &categoryText,double price,int stock,const QString &conditionText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    ProductInfo product;
    product.id=idText.trimmed();
    product.name=nameText.trimmed();
    product.category=categoryText.trimmed();
    product.price=price;
    product.stock=stock;
    product.condition=conditionText.trimmed();

    if(product.id.isEmpty() || product.name.isEmpty() || product.category.isEmpty())
    {
        QMessageBox::warning(m_view,"新增失败","商品编号、名称和类别不能为空");
        return;
    }

    if(product.price<0 || product.stock<0)
    {
        QMessageBox::warning(m_view,"新增失败","商品价格和初始库存不能小于0");
        return;
    }

    if(product.condition!="上架" && product.condition!="下架")
    {
        QMessageBox::warning(m_view,"新增失败","商品状态错误");
        return;
    }

    QString error;
    if(!addProduct(&m_products,product,&error))
    {
        if(error.isEmpty())
        {
            error="商品编号或商品名称重复";
        }
        addLog("商品管理","新增商品",product.id,product.name,error,"失败");
        QMessageBox::warning(m_view,"新增失败",error);
        return;
    }
    //文本操作版本
    //if(!m_dataPersist.saveProducts(m_products,&error))
    //{
    //    m_products.removeLast();
    //    addLog("商品管理","新增商品",product.id,product.name,error,"失败");
    //    QMessageBox::warning(m_view,"商品保存失败",error);
    //    return;
    //}
 
    //数据库版本
    if (!m_dataPersist.addProduct(product, &error))
    {
        m_products.removeLast();
        addLog("商品管理", "新增商品", product.id, product.name, error, "失败");
        QMessageBox::warning(m_view, "商品保存失败", error);
        return;
    }


    QString detail="价格"+QString::number(product.price,'f',2)+"，初始库存"+QString::number(product.stock)+"，状态"+product.condition;
    addLog("商品管理","新增商品",product.id,product.name,detail,"成功");
    refreshProducts(m_products);
    refreshCashierProducts(m_products);
    refreshSalesDisplay();
    m_view->clearNewProductInput();
}

//修改商品价格 标记
void market_service::onChangeProductPrice(const QString &idText,double price)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString id=idText.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"修改失败","商品编号不能为空");
        return;
    }

    if(price<0)
    {
        QMessageBox::warning(m_view,"修改失败","商品价格不能小于0");
        return;
    }

    QList<ProductInfo> oldProducts=m_products;
    QString error;
    if(!changeProductPrice(&m_products,id,price,&error))
    {
        if(error.isEmpty())
        {
            error="未找到需要修改的商品";
        }
        addLog("商品管理","修改价格",id,"商品",error,"失败");
        QMessageBox::warning(m_view,"修改失败",error);
        return;
    }

    //文件操作版本
    //if(!m_dataPersist.saveProducts(m_products,&error))
    //{
    //    m_products=oldProducts;
    //    addLog("商品管理","修改价格",id,"商品",error,"失败");
    //    QMessageBox::warning(m_view,"商品保存失败",error);
    //    return;
    //}

    //数据库版本
    if (!m_dataPersist.updateProduct(getProductById(id), &error))
    {
        m_products = oldProducts;
        addLog("商品管理", "修改价格", id, "商品", error, "失败");
        QMessageBox::warning(m_view, "商品保存失败", error);
        return;
    }

    addLog("商品管理","修改价格",id,"商品","新价格"+QString::number(price,'f',2),"成功");
    refreshProducts(m_products);
    refreshCashierProducts(m_products);
}

//增加商品库存 标记
void market_service::onAddProductStock(const QString &idText,int addCount)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString id=idText.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"增加库存失败","商品编号不能为空");
        return;
    }

    if(addCount<=0)
    {
        QMessageBox::warning(m_view,"增加库存失败","增加库存必须大于0");
        return;
    }

    QList<ProductInfo> oldProducts=m_products;
    QString error;
    if(!addProductStock(&m_products,id,addCount,&error))
    {
        if(error.isEmpty())
        {
            error="未找到需要增加库存的商品";
        }
        addLog("商品管理","增加库存",id,"商品",error,"失败");
        QMessageBox::warning(m_view,"增加库存失败",error);
        return;
    }

    //文件操作版本
    //if(!m_dataPersist.saveProducts(m_products,&error))
    //{
    //    m_products=oldProducts;
    //    addLog("商品管理","增加库存",id,"商品",error,"失败");
    //    QMessageBox::warning(m_view,"商品保存失败",error);
    //    return;
    //}

    //数据库版本
    if (!m_dataPersist.updateProduct(getProductById(id), &error))
    {
        m_products = oldProducts;
        addLog("商品管理", "增加库存", id, "商品", error, "失败");
        QMessageBox::warning(m_view, "商品保存失败", error);
        return;
    }

    addLog("商品管理","增加库存",id,"商品","增加数量"+QString::number(addCount),"成功");
    refreshProducts(m_products);
    refreshCashierProducts(m_products);
    refreshSalesDisplay();
}

//修改商品状态 标记
void market_service::onChangeProductCondition(const QString &idText,const QString &conditionText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString id=idText.trimmed();
    QString condition=conditionText.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"修改状态失败","商品编号不能为空");
        return;
    }

    if(condition!="上架" && condition!="下架")
    {
        QMessageBox::warning(m_view,"修改状态失败","商品状态错误");
        return;
    }

    QList<ProductInfo> oldProducts=m_products;
    QString error;
    bool result=false;
    QString action;

    if(condition=="上架")
    {
        result=upProduct(&m_products,id,&error);
        action="商品上架";
    }
    else
    {
        result=downProduct(&m_products,id,&error);
        action="商品下架";
    }

    if(!result)
    {
        if(error.isEmpty())
        {
            error="未找到需要修改状态的商品";
        }
        addLog("商品管理",action,id,"商品",error,"失败");
        QMessageBox::warning(m_view,"修改状态失败",error);
        return;
    }
    //文件操作版本
    //if(!m_dataPersist.saveProducts(m_products,&error))
    //{
    //    m_products=oldProducts;
    //    addLog("商品管理",action,id,"商品",error,"失败");
    //    QMessageBox::warning(m_view,"商品保存失败",error);
    //    return;
    //}

    //数据库版本
    if (!m_dataPersist.updateProduct(getProductById(id), &error))
    {
        m_products = oldProducts;
        addLog("商品管理", action, id, "商品", error, "失败");
        QMessageBox::warning(m_view, "商品保存失败", error);
        return;
    }

    addLog("商品管理",action,id,"商品","商品状态改为"+condition,"成功");
    refreshProducts(m_products);
    refreshCashierProducts(m_products);
}

//删除商品 标记
void market_service::onDeleteProduct(const QString &idText)
{
    if(!hasCurrentPermission("商品管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能使用商品管理");
        return;
    }

    QString id=idText.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"删除失败","商品编号不能为空");
        return;
    }

    for(int i=0;i<m_cartItems.size();i++)
    {
        if(m_cartItems[i].productId==id)
        {
            QString error="商品已在当前购物车中，不能删除";
            addLog("商品管理","删除商品",id,"商品",error,"失败");
            QMessageBox::warning(m_view,"删除失败",error);
            return;
        }
    }

    for(auto it=m_orderItems.begin();it!=m_orderItems.end();it++)
    {
        QList<CartItem> items=it.value();
        for(int i=0;i<items.size();i++)
        {
            if(items[i].productId==id)
            {
                QString error="商品已有订单明细，不能删除，请使用下架功能";
                addLog("商品管理","删除商品",id,"商品",error,"失败");
                QMessageBox::warning(m_view,"删除失败",error);
                return;
            }
        }
    }

    if(m_sales.contains(id) && m_sales[id].soldCount>0)
    {
        QString error="商品已有销量记录，不能删除，请使用下架功能";
        addLog("商品管理","删除商品",id,"商品",error,"失败");
        QMessageBox::warning(m_view,"删除失败",error);
        return;
    }

    QList<ProductInfo> oldProducts=m_products;
    QString error;
    if(!deleteProduct(&m_products,id,&error))
    {
        if(error.isEmpty())
        {
            error="未找到需要删除的商品";
        }
        addLog("商品管理","删除商品",id,"商品",error,"失败");
        QMessageBox::warning(m_view,"删除失败",error);
        return;
    }

    //文件操作版本
    //if(!m_dataPersist.saveProducts(m_products,&error))
    //{
    //    m_products=oldProducts;
    //    addLog("商品管理","删除商品",id,"商品",error,"失败");
    //    QMessageBox::warning(m_view,"商品保存失败",error);
    //    return;
    //}

    //数据库版本
    if (!m_dataPersist.deleteProduct(id, &error))
    {
        m_products = oldProducts;
        addLog("商品管理", "删除商品", id, "商品", error, "失败");
        QMessageBox::warning(m_view, "商品保存失败", error);
        return;
    }

    addLog("商品管理","删除商品",id,"商品","商品已删除","成功");
    refreshProducts(m_products);
    refreshCashierProducts(m_products);
    refreshSalesDisplay();
    m_view->idEdit()->clear();
}

ProductInfo market_service::getProductById(const QString& id)
{
    for (auto& p : m_products)
    {
        if (p.id == id)
        {
            return p;
        }
    }
}
