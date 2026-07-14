#include "mysql.h"
void warning(QString* error, const std::string& message)
{
	if (error != nullptr)
	{
		*error = message.c_str();
	}
}

MySQL::~MySQL()
{
	if (pstmt)delete pstmt;
	if (res)delete res;
	if (con)delete con;
	// get_mysql_driver_instance() returns a Connector-owned singleton.
	driver = nullptr;
}

bool MySQL::init(QString* error)
{
	try
	{
		driver = sql::mysql::get_mysql_driver_instance();
		con = driver->connect(PORT, USER, PASSWORD);
		con->setSchema(DATABASE);
	}
	catch (sql::SQLException& e)
	{
		std::cout << "数据库连接异常" << std::endl;
		warning(error, e.what());
		return false;
	}
	sql_search_all_product = "select id,name,category,price,stock,status from product;";
	sql_search_all_order = "select id,time,total,paid,changes,status,itemCount from orders;";
	sql_search_product_sale_infor ="select name,id,soldCount,stock from saledetail s join product p on s.productId = p.id;";
	sql_search_all_users = "select id,name,password,role,displayname,enabled from user;";
	sql_search_all_order_product_infor ="select orderId,productId,name,unitPrice,quantity,subtotal from orderproduct o join product p where o.productId = p.id;";

	sql_insert_product = "insert into product values(?,?,?,?,?,?)";
	sql_update_product ="update product set name=?,category=?,price=?,stock=?,status=? where id=?";
	sql_delete_product = "delete from product where id=?";
	sql_insert_order = "insert into orders values(?,?,?,?,?,?,?)";
	sql_insert_order_product = "insert into orderproduct values(?,?,?,?,?)";
	sql_update_product_sale = "update saledetail set soldCount=? where productId=?";
	sql_insert_product_sale = "insert into saledetail values(?,?);";
	return true;
}

void MySQL::mFree()
{
	if (res)
	{
		delete res;
		res = nullptr;
	}
	if (pstmt)
	{
		delete pstmt;
		pstmt = nullptr;
	}
}

bool MySQL::deleteProduct(const std::string& id, QString* error)
{
	mFree();
	try{
		pstmt = con->prepareStatement(sql_delete_product);
		pstmt->setString(1, id);
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

bool MySQL::updateProduct(const ProductInfo& product, QString* error)
{
	mFree();
	try{
		pstmt = con->prepareStatement(sql_update_product);
		pstmt->setString(1, product.name.toStdString());
		pstmt->setString(2, product.category.toStdString());
		pstmt->setString(3, std::to_string(product.price));
		pstmt->setInt(4, product.stock);
		pstmt->setString(5, product.condition.toStdString());
		pstmt->setString(6, product.id.toStdString());
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

bool MySQL::insertProduct(const ProductInfo& product, QString* error)
{
	mFree();
	try{
		pstmt = con->prepareStatement(sql_insert_product);
		pstmt->setString(1, product.id.toStdString());
		pstmt->setString(2, product.name.toStdString());
		pstmt->setString(3, product.category.toStdString());
		pstmt->setString(4, std::to_string(product.price));
		pstmt->setInt(5, product.stock);
		pstmt->setString(6, product.condition.toStdString());
		pstmt->executeUpdate();
	}
	catch (sql::SQLException &e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

sql::ResultSet* MySQL::exeuctQuery(const std::string & sql_sentence, QString* error)
{
	mFree();
	try{
		pstmt = con->prepareStatement(sql_sentence);
		res = pstmt->executeQuery();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return nullptr;
	}
	return res;
}

sql::ResultSet* MySQL::getAllProductInfor(QString* error)
{
	return exeuctQuery(sql_search_all_product, error);
}

sql::ResultSet* MySQL::getOrderInfor(QString* error)
{
	return exeuctQuery(sql_search_all_order, error);
}

sql::ResultSet* MySQL::getProductSaleInfor(QString* error)
{
	return exeuctQuery(sql_search_product_sale_infor,error);
}

sql::ResultSet* MySQL::getAllUserInfor(QString* error)
{
	return exeuctQuery(sql_search_all_users,error);
}

sql::ResultSet* MySQL::getAllOrderProductInfor(QString* error)
{
	return exeuctQuery(sql_search_all_order_product_infor,error);
}

bool MySQL::insertOrder(const OrderInfo& order, QString* error)
{
	mFree();
	try{
		pstmt = con->prepareStatement(sql_insert_order);
		pstmt->setString(1, order.orderId.toStdString());
		pstmt->setString(2, order.dateTime.toStdString());
		pstmt->setString(3, std::to_string(order.totalAmount));
		pstmt->setString(4, std::to_string(order.paidAmount));
		pstmt->setString(5, std::to_string(order.changeAmount));
		pstmt->setString(6, order.status.toStdString());
		pstmt->setInt(7, order.itemCount);
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

bool MySQL::insertOrderProduct(const CartItem& p, QString* error)
{
	mFree();
	try
	{
		pstmt = con->prepareStatement(sql_insert_order_product);
		pstmt->setString(1, p.orderId.toStdString());
		pstmt->setString(2, p.productId.toStdString());
		pstmt->setString(3, std::to_string(p.unitPrice));
		pstmt->setInt(4, p.quantity);
		pstmt->setString(5, std::to_string(p.subtotal));
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

bool MySQL::updateProductSale(const SalesItem& s, QString* error)
{
	mFree();
	try
	{
		pstmt = con->prepareStatement(sql_update_product_sale);
		pstmt->setInt(1, s.soldCount);
		pstmt->setString(2, s.productId.toStdString());
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}

bool MySQL::insertProductSale(const SalesItem& s, QString* error)
{
	mFree();
	try
	{
		pstmt = con->prepareStatement(sql_insert_product_sale);
		pstmt->setString(1,s.productId.toStdString());
		pstmt->setInt(2, s.soldCount);
		pstmt->executeUpdate();
	}
	catch (sql::SQLException& e)
	{
		warning(error, e.what());
		return false;
	}
	return true;
}
