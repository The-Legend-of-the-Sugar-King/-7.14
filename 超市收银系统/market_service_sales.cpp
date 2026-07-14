#include "market_service.h"
#include "mainwindow.h"
#include <QMessageBox>
#include <algorithm>
//订单号精确查询 m_dataPersist
QList<OrderInfo> market_service::queryOrdersByOrderId(const QList<OrderInfo> &orders,const QString &orderId)
{
    OrderInfo order;
    QList<OrderInfo> result;
    for(int i=0;i<orders.size();i++)
    {
        order.orderId=orders[i].orderId;
        if(order.orderId==orderId)
        {
            result.append(orders[i]);
            return result;
        }
    }
    return orders;
}

//时间模糊查询
QList<OrderInfo> market_service::queryOrdersByTime(const QList<OrderInfo> &orders,const QString &timeText)
{
    OrderInfo order;
    QList<OrderInfo> result;
    for(int i=0;i<orders.size();i++)
    {
        order.dateTime=orders[i].dateTime;
        if(order.dateTime==timeText)
        {
            result.append(orders[i]);
        }
    }
    return (result.size()==0 ? orders : result);
}

//订单号精确查询，时间模糊查询
QList<OrderInfo> market_service::queryOrders(const QList<OrderInfo> &orders,const QString &orderId,const QString &timeText)
{
    OrderInfo order;
    QList<OrderInfo> result;
    for(int i=0;i<orders.size();i++)
    {
        order.orderId=orders[i].orderId;
        if(order.orderId==orderId)
        {
            if(orders[i].dateTime==timeText)
            {
                result.append(orders[i]);
            }
        }
    }
    return (result.size()==0 ? orders : result);
}

//生成订单商品明细
bool market_service::addOrderItems(QMap<QString, QList<CartItem>> *orderItems,const QString &orderId,const QList<CartItem> &cartItems,QString *error)
{
    if(orderItems==nullptr)
    {
        if(error!=nullptr) *error="订单商品明细参数为空，无法生成";
        return false;
    }

    QString id=orderId.trimmed();
    if(id.isEmpty())
    {
        if(error!=nullptr) *error="订单号为空，无法生成订单商品明细";
        return false;
    }

    if(cartItems.isEmpty())
    {
        if(error!=nullptr) *error="购物车为空，无法生成订单商品明细";
        return false;
    }

    (*orderItems)[id]=cartItems;
    return true;
}


//统计单日营业额
double market_service::countDayTurnover(const QList<OrderInfo> &orders,const QString &dayText)
{
    double turnover=0.00;
    QString day=dayText.trimmed();
    //历遍订单列表
    for(const OrderInfo &order:orders)
    {
        if(order.status=="已完成" && order.dateTime.startsWith(day))
        {
            turnover=turnover+order.totalAmount;
        }
    }

    return turnover;
}

//统计月营收
double market_service::countMonthTurnover(const QList<OrderInfo> &orders,const QString &monthText)
{
    double turnover=0.00;
    QString month=monthText.trimmed();
    //历遍订单列表
    for(const OrderInfo &order:orders)
    {
        if(order.status=="已完成" && order.dateTime.startsWith(month))
        {
            //如果时间前缀一样则累加金额
            turnover=turnover+order.totalAmount;
        }
    }

    return turnover;
}

//统计年营业额
double market_service::countYearTurnover(const QList<OrderInfo> &orders,const QString &yearText)
{
    double turnover=0.00;
    QString year=yearText.trimmed();
    //历遍订单列表
    for(const OrderInfo &order:orders)
    {
        //如果时间前缀一样则累加金额
        if(order.status=="已完成" && order.dateTime.startsWith(year))
        {
            turnover=turnover+order.totalAmount;
        }
    }

    return turnover;
}


//显示订单商品明细
void market_service::onShowOrderItems(const QString &orderId)
{
    if(!hasCurrentPermission("销售统计"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能查看销售统计");
        return;
    }

    QString id=orderId.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"展开失败","订单号为空，无法展开商品明细");
        return;
    }

    if(!m_orderItems.contains(id) || m_orderItems[id].isEmpty())
    {
        QMessageBox::warning(m_view,"展开失败","没有找到该订单的商品明细");
        return;
    }

    m_view->updateOrderItemsTable(m_orderItems[id]);
}

//按年查询订单
void market_service::onSearchOrdersByYear(const QString &yearText)
{
    if(!hasCurrentPermission("销售统计"))
    {
        return;
    }

    QString year=yearText.trimmed();
    if(year.isEmpty())
    {
        QMessageBox::warning(m_view,"查询失败","请输入年份");
        return;
    }

    QList<OrderInfo> result;
    for(int i=0;i<m_orders.size();i++)
    {
        if(m_orders[i].dateTime.startsWith(year))
        {
            result.push_back(m_orders[i]);
        }
    }

    m_view->updateOrdersTableByYears(result);
}

//按月查询订单
void market_service::onSearchOrdersByMonth(const QString &yearText,const QString &monthText)
{
    if(!hasCurrentPermission("销售统计"))
    {
        return;
    }

    QString year=yearText.trimmed();
    QString month=monthText.trimmed();
    if(year.isEmpty() || month.isEmpty())
    {
        QMessageBox::warning(m_view,"查询失败","请输入年份和月份");
        return;
    }

    bool monthOk=false;
    int monthNumber=month.toInt(&monthOk);
    if(!monthOk || monthNumber<1 || monthNumber>12)
    {
        QMessageBox::warning(m_view,"查询失败","月份应为1到12之间的数字");
        return;
    }

    QString timeText=year+"-"+QString::number(monthNumber).rightJustified(2,'0');
    QList<OrderInfo> result;
    for(int i=0;i<m_orders.size();i++)
    {
        if(m_orders[i].dateTime.startsWith(timeText))
        {
            result.push_back(m_orders[i]);
        }
    }

    m_view->updateOrdersTableByMonths(result);
}

//按日查询订单
void market_service::onSearchOrdersByDay(const QString &yearText,const QString &monthText,const QString &dayText)
{
    if(!hasCurrentPermission("销售统计"))
    {
        return;
    }

    QString year=yearText.trimmed();
    QString month=monthText.trimmed();
    QString day=dayText.trimmed();
    if(year.isEmpty() || month.isEmpty() || day.isEmpty())
    {
        QMessageBox::warning(m_view,"查询失败","请输入年份、月份和日期");
        return;
    }

    bool monthOk=false;
    bool dayOk=false;
    int monthNumber=month.toInt(&monthOk);
    int dayNumber=day.toInt(&dayOk);
    if(!monthOk || monthNumber<1 || monthNumber>12 || !dayOk || dayNumber<1 || dayNumber>31)
    {
        QMessageBox::warning(m_view,"查询失败","月份或日期格式错误");
        return;
    }

    QString timeText=year+"-"+QString::number(monthNumber).rightJustified(2,'0')+"-"+QString::number(dayNumber).rightJustified(2,'0');
    QList<OrderInfo> result;
    for(int i=0;i<m_orders.size();i++)
    {
        if(m_orders[i].dateTime.startsWith(timeText))
        {
            result.push_back(m_orders[i]);
        }
    }

    m_view->updateOrdersTableByDays(result);
}


//刷新销售统计
void market_service::refreshSalesDisplay()
{
    m_view->updateOrdersTable(m_orders);

    QList<SalesItem> salesList;
    for(int i=0;i<m_products.size();i++)
    {
        SalesItem si;
        si.productId=m_products[i].id;
        si.productName=m_products[i].name;
        si.remainingStock=m_products[i].stock;

        if(m_sales.contains(m_products[i].id))
        {
            si.soldCount=m_sales[m_products[i].id].soldCount;
        }
        else
        {
            si.soldCount=0;
        }
        salesList.push_back(si);
    }

    //按照销量从高到低排序，销量相同时按照商品编号排序
    std::sort(salesList.begin(),salesList.end(),[](const SalesItem &s1,const SalesItem &s2)
    {
        if(s1.soldCount!=s2.soldCount)
        {
            return s1.soldCount>s2.soldCount;
        }
        return s1.productId<s2.productId;
    });

    m_view->updateSalesTable(salesList);
}
