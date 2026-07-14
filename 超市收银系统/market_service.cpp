#include "market_service.h"
#include "data_struct.h"
#include "mainwindow.h"
#include "user_service.h"
#include <QString>
#include <QList>
#include <QDateTime>
#include <QMap>
#include <QMessageBox>
#include <algorithm>
// m_dataPersist
market_service::market_service(MainWindow *view,const UserInfo &currentUser,QObject *parent): QObject(parent), m_view(view), m_currentUser(currentUser)
{
    m_operatorName=currentUser.username;
    m_currentRole=currentUser.role;
    m_view->setLoginUser(currentUser);
}


//生成操作日志
LogInfo market_service::createLog(QString operatorName,QString role,QString module,QString action,QString targetId,QString targetName,QString detail,QString result)
{
    QDateTime now=QDateTime::currentDateTime();

    LogInfo l1;
    l1.logId="LOG"+now.toString("yyyyMMddhhmmsszzz");
    l1.time=now.toString("yyyy-MM-dd hh:mm:ss");
    l1.operatorName=operatorName.trimmed();
    l1.role=role.trimmed();
    l1.module=module.trimmed();
    l1.action=action.trimmed();
    l1.targetId=targetId.trimmed();
    l1.targetName=targetName.trimmed();
    l1.detail=detail.trimmed();
    l1.result=result.trimmed();

    if(l1.operatorName.isEmpty())
    {
        l1.operatorName="未知用户";
    }

    if(l1.role.isEmpty())
    {
        l1.role="未知角色";
    }

    if(l1.module.isEmpty())
    {
        l1.module="未知模块";
    }

    if(l1.action.isEmpty())
    {
        l1.action="未知操作";
    }

    if(l1.result.isEmpty())
    {
        l1.result="未知结果";
    }

    return l1;
}


//加载默认商品
void market_service::loadDemoProducts()
{
    m_products.clear();

    ProductInfo p;
    p.id = "P001"; p.name = "可口可乐";     p.category = "饮料";  p.price = 3.50;  p.stock = 100; p.condition = "上架"; m_products.append(p);
    p.id = "P002"; p.name = "农夫山泉";     p.category = "饮料";  p.price = 2.00;  p.stock = 200; p.condition = "上架"; m_products.append(p);
    p.id = "P003"; p.name = "康师傅方便面";  p.category = "食品";  p.price = 4.50;  p.stock = 80;  p.condition = "上架"; m_products.append(p);
    p.id = "P004"; p.name = "奥利奥饼干";   p.category = "食品";  p.price = 9.90;  p.stock = 50;  p.condition = "上架"; m_products.append(p);
    p.id = "P005"; p.name = "高露洁牙膏";   p.category = "日用品"; p.price = 12.90; p.stock = 60;  p.condition = "上架"; m_products.append(p);
    p.id = "P006"; p.name = "心相印纸巾";   p.category = "日用品"; p.price = 5.90;  p.stock = 120; p.condition = "上架"; m_products.append(p);
    p.id = "P007"; p.name = "青岛啤酒";     p.category = "酒类";  p.price = 6.00;  p.stock = 40;  p.condition = "上架"; m_products.append(p);
    p.id = "P008"; p.name = "金龙鱼调和油";  p.category = "食品";  p.price = 59.90; p.stock = 30;  p.condition = "上架"; m_products.append(p);
}

//加载初始数据
void market_service::init()
{
    user_service userService;
    m_users=userService.getDefaultUsers();

    QString error;
    if(!m_dataPersist.loadAll(&m_products,&m_orders,&m_sales,&error))
    {
        QMessageBox::warning(m_view,"数据加载失败",error);
        loadDemoProducts();
    }

    if(!m_dataPersist.loadOrderItems(&m_orderItems,&error))
    {
        QMessageBox::warning(m_view,"订单商品明细加载失败",error);
    }

    if(!m_dataPersist.loadLogs(&m_logs,&error))
    {
        QMessageBox::warning(m_view,"操作日志加载失败",error);
    }

    addLog("登录","登录","",m_operatorName,m_operatorName+"登录系统","成功");

    if(m_products.isEmpty())
    {
        loadDemoProducts();
        QString saveError;
        //if(!m_dataPersist.saveAll(m_products,m_orders,m_sales,&saveError))
        //{
        //    QMessageBox::warning(m_view,"初始数据保存失败",saveError);
        //}
    }

    refreshCashierProducts(m_products);
    refreshProducts(m_products);
    refreshSalesDisplay();
    onShowAccounts();
    onShowLogs();
}


//刷新收银台商品表
void market_service::refreshCashierProducts(const QList<ProductInfo> &list)
{
    m_view->updateCashierProductTable(list);
}

//刷新商品管理表
void market_service::refreshProducts(const QList<ProductInfo> &list)
{
    m_view->updateProductTable(list);
}

//刷新购物车显示
void market_service::refreshCartDisplay()
{
    m_view->updateCartTable(m_cartItems);

    int count=0;
    double total=0;
    for(int i=0;i<m_cartItems.size();i++)
    {
        count=count+m_cartItems[i].quantity;
        total=total+m_cartItems[i].subtotal;
    }
    m_view->updateCartSummary(count,total);
}

//记录操作日志
void market_service::addLog(QString module,QString action,QString targetId,QString targetName,QString detail,QString result)
{
    LogInfo l1=createLog(m_operatorName,m_currentRole,module,action,targetId,targetName,detail,result);
    m_logs.push_front(l1);

    QString error;
    if(!m_dataPersist.saveLogs(m_logs,&error))
    {
        QMessageBox::warning(m_view,"操作日志保存失败",error);
    }

    m_view->updateLogTable(m_logs);
}

//判断当前用户是否拥有权限
bool market_service::hasCurrentPermission(QString permission)
{
    user_service service;
    return service.hasPermission(m_currentUser,permission);
}
