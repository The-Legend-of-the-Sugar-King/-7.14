#include<QString>
#include<QList>
#include "data_struct.h"
#include "mysql.h"
#include <QMap>

#ifndef DATA_PERSIST_H
#define DATA_PERSIST_H
//这个类专门进行数据的持久化
class data_persist
{
public:
    //构造方法
    data_persist(QString m_file_path);
    data_persist();

    //商品的保存
    bool loadAll(QList<ProductInfo> *products,QList<OrderInfo> *orders, QMap<QString, SalesItem> *sales,QString *error = nullptr);//从硬盘加载到内存
    bool saveAll(QList<ProductInfo> &products,QList<OrderInfo> &orders,QMap<QString, SalesItem> &sales,QString *error = nullptr);//从内存加载到硬盘
    bool loadProducts(QList<ProductInfo> *products, QString *error = nullptr);//加载商品表
    bool saveProducts(QList<ProductInfo> &products, QString *error = nullptr);//保存商品表
    bool loadOrders(QList<OrderInfo> *orders, QString *error = nullptr);//加载订单表
    bool saveOrders( QList<OrderInfo> &orders, QString *error = nullptr);//保存订单表
    bool loadSales(QMap<QString, SalesItem> *sales, QString *error = nullptr);//加载销售但
    bool saveSales(QMap<QString, SalesItem> &sales, QString *error = nullptr);//保存销售单
    bool loadOrderItems(QMap<QString, QList<CartItem>> *orderItems, QString *error = nullptr);//加载订单商品明细
    bool saveOrderItems(QMap<QString, QList<CartItem>> &orderItems, QString *error = nullptr);//保存订单商品明细
    bool loadLogs(QList<LogInfo> *logs, QString *error = nullptr);//加载操作日志
    bool saveLogs(QList<LogInfo> &logs, QString *error = nullptr);//保存操作日志

    QString get_file_path();
    QString get_m_products_path();
    QString get_m_order_path();
    QString get_m_sale_path();
    QString get_m_order_items_path();
    QString get_m_log_path();


    // 抽离出几个单独的修改
    bool addProduct(const ProductInfo& product, QString* error);   //增加商品
    bool updateProduct(const ProductInfo& product, QString* error);//修改商品                                                   
    bool deleteProduct(const QString& id,QString* error);          //删除商品
    bool addOrderProduct(const CartItem& item, QString* error);    //新增订单商品
    bool addOrder(const OrderInfo& order, QString* error);         //新增订单
    bool updateSaleDetail(const SalesItem& sale, QString* error);  //更新商品销量
    bool addProductSale(const SalesItem& sale, QString* error);    //新增商品销量
private:
    QString m_file_path;
    QString m_products_path;
    QString m_order_path;
    QString m_sale_path;
    QString m_order_items_path;
    QString m_log_path;
    MySQL mysql;
    //辅助函数
    bool checkRes(sql::ResultSet* res, QString* error);
//报错函数
    void warning(QString *error,const QString &message);
    bool ensureDataDir(QString *error = nullptr) ;

};

#endif // DATA_PERSIST_H
