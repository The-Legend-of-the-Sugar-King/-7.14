#pragma once
#include <iostream>
#include <windows.h>
#include <mysql_driver.h>       //mysql 的驱动程序头文件 初始化驱动对象
#include <mysql_connection.h>   // 用于管理MySQL数据库的连接
//#include <cppconn/statement.h>  //用于sql语句的执行
#include <cppconn/resultset.h>  //保存查询的结果
#include <cppconn/exception.h>  //异常处理 跟python一个意思
#include <cppconn/prepared_statement.h>
#include "data_struct.h"
#define USER "cashier_app"
#define PASSWORD "105128Chen#"
#define DATABASE "m_project"
// 修改此处的地址即可切换数据库服务器，例如 "192.168.153.242"。
// 不要在地址中包含 tcp:// 或端口号。
#define DB_HOST "192.168.153.242"
#define DB_PORT "3306"
#define PORT "tcp://" DB_HOST ":" DB_PORT
class MySQL
{
public:
    ~MySQL();
    sql::ResultSet* getAllProductInfor(QString* error);
    sql::ResultSet* getOrderInfor(QString* error);
    sql::ResultSet* getProductSaleInfor(QString* error);
    sql::ResultSet* getAllUserInfor(QString* error);
    sql::ResultSet* getAllOrderProductInfor(QString* error);

    bool insertProduct(const ProductInfo& product, QString* error);
    bool updateProduct(const ProductInfo& product, QString* error);
    bool deleteProduct(const std::string& id, QString* error);
    bool insertOrder(const OrderInfo& order, QString* error);
    bool insertOrderProduct(const CartItem& p, QString* error);
    bool updateProductSale(const SalesItem& s, QString* error);
    bool insertProductSale(const SalesItem& s, QString* error);

    bool init(QString* error);
private:
    sql::mysql::MySQL_Driver* driver = nullptr;
    sql::Connection* con = nullptr;
    sql::PreparedStatement* pstmt = nullptr;
    sql::ResultSet* res = nullptr;


    std::string sql_search_all_product;
    std::string sql_search_all_order;
    std::string sql_search_product_sale_infor;
    std::string sql_search_all_users;
    std::string sql_search_all_order_product_infor;

    std::string sql_insert_product;
    std::string sql_insert_order;
    std::string sql_update_product;
    std::string sql_delete_product;
    std::string sql_insert_order_product;
    std::string sql_update_product_sale;
    std::string sql_insert_product_sale;


    sql::ResultSet* exeuctQuery(const std::string& sql_sentence, QString* error);
    void mFree();
};

