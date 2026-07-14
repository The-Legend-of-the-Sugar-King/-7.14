#include <QObject>
#include <QString>
#include <QList>
#include <QMap>
#include "data_struct.h"
#include "data_persist.h"

#ifndef MARKET_SERVICE_H
#define MARKET_SERVICE_H
class MainWindow;

//这个类专门进行业务功能处理
class market_service : public QObject
{
    Q_OBJECT

public:
    market_service(MainWindow *view,const UserInfo &currentUser,QObject *parent = nullptr);

    void init();//加载初始数据

    //订单明细查询
    static QList<OrderInfo> queryOrdersByOrderId(const QList<OrderInfo> &orders,const QString &orderId);//按照订单号精确查询
    static QList<OrderInfo> queryOrdersByTime(const QList<OrderInfo> &orders,const QString &timeText);//按照时间模糊查询
    static QList<OrderInfo> queryOrders(const QList<OrderInfo> &orders,const QString &orderId,const QString &timeText);//按照订单号和时间综合查询

    //订单商品明细处理
    static bool addOrderItems(QMap<QString, QList<CartItem>> *orderItems,const QString &orderId,const QList<CartItem> &cartItems,QString *error = nullptr);//生成订单商品明细

    //操作日志处理
    static LogInfo createLog(QString operatorName,QString role,QString module,QString action,QString targetId,QString targetName,QString detail,QString result);//生成操作日志

    //购物车处理
    static bool removeCartProduct(QList<CartItem> *cartItems,int row,int removeCount,QString *error = nullptr);//从购物车指定行移除指定数量商品

    //库存处理
    static bool addProductStock(QList<ProductInfo> *products,const QString &productId,int addCount,QString *error = nullptr);//增加指定商品库存
    static bool changeProductPrice(QList<ProductInfo> *products,const QString &productId,double newPrice,QString *error = nullptr);//修改指定商品价格
    static bool upProduct(QList<ProductInfo> *products,const QString &productId,QString *error = nullptr);//上架指定商品
    static bool downProduct(QList<ProductInfo> *products,const QString &productId,QString *error = nullptr);//下架指定商品
    static bool addProduct(QList<ProductInfo> *products,ProductInfo product,QString *error = nullptr);//新增商品
    static bool deleteProduct(QList<ProductInfo> *products,const QString &productId,QString *error = nullptr);//删除指定商品
    static bool checkCartStock(QList<ProductInfo> *products,QList<CartItem> *cartItems,QString *error = nullptr);//检查购物车商品库存是否足够

    //未结算订单处理
    static bool suspendOrder(QList<CartItem> *cartItems,QList<OrderInfo> *orders,QString *newOrderId = nullptr,QString *error = nullptr);//挂起当前购物车订单
    static bool cancelUnpaidOrder(QList<OrderInfo> *orders,const QString &orderId,QString *error = nullptr);//取消未结算订单

    //营业额统计
    static double countDayTurnover(const QList<OrderInfo> &orders,const QString &dayText);//统计单日营业额
    static double countMonthTurnover(const QList<OrderInfo> &orders,const QString &monthText);//统计月营收
    static double countYearTurnover(const QList<OrderInfo> &orders,const QString &yearText);//统计年营业额

public slots:
    //收银台功能
    void onSearchByCode(const QString &code);
    void onSearchProduct(const QString &keyword);
    void onAddToCart(const QString &code,int qty);
    void onRemoveFromCart(int row,int removeCount);
    void onCheckout(double paid);

    //商品管理功能
    void onSearchProductById(const QString &id);
    void onSearchProductByName(const QString &name);
    void onSearchProductByCategory(const QString &category);
    void onAddProduct(const QString &id,const QString &name,const QString &category,double price,int stock,const QString &condition);
    void onChangeProductPrice(const QString &id,double price);
    void onAddProductStock(const QString &id,int addCount);
    void onChangeProductCondition(const QString &id,const QString &condition);
    void onDeleteProduct(const QString &id);

    //销售统计功能
    void onShowOrderItems(const QString &orderId);
    void onSearchOrdersByYear(const QString &yearText);
    void onSearchOrdersByMonth(const QString &yearText,const QString &monthText);
    void onSearchOrdersByDay(const QString &yearText,const QString &monthText,const QString &dayText);

    //设置功能
    void onShowAccounts();
    void onShowLogs();
    void onAddAccount(const QString &accountId,const QString &displayName,const QString &password,const QString &role,const QString &operation);
    void onEditAccount(const QString &accountId);
    void onConfirmAccount(const QString &accountId,const QString &displayName,const QString &password,const QString &operation);

    //权限功能
    void onRoleChanged(bool adminMode);

private:
    void loadDemoProducts();//加载默认商品
    void addProductToCart(const QString &code,int qty);//加入购物车

    ProductInfo getProductById(const QString& id);     //根据id查找指定的商品

    void refreshCashierProducts(const QList<ProductInfo> &list);
    void refreshProducts(const QList<ProductInfo> &list);
    void refreshCartDisplay();
    void refreshSalesDisplay();

    void addLog(QString module,QString action,QString targetId,QString targetName,QString detail,QString result);
    bool hasCurrentPermission(QString permission);

    MainWindow *m_view;//主界面
    UserInfo m_currentUser;//当前登录用户

    QList<ProductInfo> m_products;//商品列表
    QList<CartItem> m_cartItems;//购物车
    QList<OrderInfo> m_orders;//订单历史
    QMap<QString, SalesItem> m_sales;//key为商品编号，保存商品销量
    QMap<QString, QList<CartItem>> m_orderItems;//key为订单号，保存订单商品明细
    QList<LogInfo> m_logs;//操作日志
    QList<UserInfo> m_users;//当前运行期间的账号列表

    QString m_operatorName;//当前操作人
    QString m_currentRole;//当前角色
    data_persist m_dataPersist;//文本文件持久化
};

#endif // MARKET_SERVICE_H
