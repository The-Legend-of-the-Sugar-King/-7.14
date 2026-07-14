#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "data_struct.h"
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPoint>
#include <QPushButton>
#include <QSpinBox>
#include <QStandardItemModel>
#include <QTableView>
#include <QTableWidget>

namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QPushButton *exitPushButton() const;
    QComboBox *roleCombo() const;

    QLineEdit *productCodeEdit() const;
    QPushButton *searchByCodeButton() const;
    QLineEdit *cashierSearchEdit() const;
    QPushButton *cashierSearchButton() const;
    QSpinBox *quantitySpin() const;

    QTableWidget *cashierProductTable() const;
    QTableWidget *cartTable() const;

    QLabel *cartCountLabel() const;
    QLabel *cartTotalLabel() const;
    QDoubleSpinBox *paidSpin() const;
    QComboBox *suspendedCombo() const;

    QPushButton *addCartButton() const;
    QPushButton *checkoutButton() const;
    QPushButton *confirmSuspendedButton() const;

    QTableWidget *productTable() const;
    QLineEdit *idEdit() const;
    QPushButton *searchByIdButton() const;
    QLineEdit *nameEdit() const;
    QPushButton *searchByNameButton() const;
    QLineEdit *categoryEdit() const;
    QPushButton *searchByCategoryButton() const;
    QDoubleSpinBox *priceSpin() const;
    QSpinBox *stockSpin() const;
    QComboBox *activeCombo() const;
    QPushButton *activePushButton() const;
    QPushButton *deleteProductButton() const;

    QTableView *reportOrdersTable() const;
    QTableView *reportOrdersTableByYears() const;
    QLineEdit *yearsEdit() const;
    QPushButton *yearsSearchButton() const;
    QTableView *reportOrdersTableByMonths() const;
    QLineEdit *monthsEdit() const;
    QPushButton *monthsSearchButton() const;
    QLineEdit *yearsEdit2() const;
    QTableView *reportOrdersTableByDays() const;
    QLineEdit *daysEdit() const;
    QPushButton *daysSearchButton() const;
    QLineEdit *yearsEdit3() const;
    QLineEdit *monthsEdit2() const;
    QTableWidget *ordersDetailsTable() const;
    QTableWidget *reportItemsTable() const;

    QComboBox *employeeStatusCombo() const;
    QPushButton *compileButton() const;
    QPushButton *confirmButton() const;
    QTableWidget *employeeTable() const;
    QTableWidget *logTable() const;

    void updateCashierProductTable(const QList<ProductInfo> &list);
    void updateProductTable(const QList<ProductInfo> &list);
    void updateCartTable(const QList<CartItem> &items);
    void updateCartSummary(int count,double total);

    void updateOrdersTable(const QList<OrderInfo> &orders);
    void updateOrdersTableByYears(const QList<OrderInfo> &orders);
    void updateOrdersTableByMonths(const QList<OrderInfo> &orders);
    void updateOrdersTableByDays(const QList<OrderInfo> &orders);
    void updateSalesTable(const QList<SalesItem> &sales);
    void updateOrderItemsTable(const QList<CartItem> &items);
    void updateEmployeeTable(const QList<UserInfo> &users);
    void updateLogTable(const QList<LogInfo> &logs);
    void clearNewProductInput();
    void setEmployeeEditMode(const QString &accountId);

    void setAdminMode(bool adminMode);
    void setLoginUser(const UserInfo &user);
    void setRoleMode(const QString &role);

signals:
    void searchByCodeRequested(const QString &code);
    void cashierSearchRequested(const QString &keyword);
    void addToCartRequested(const QString &code,int quantity);
    void removeCartItemRequested(int row,int removeCount);
    void checkoutRequested(double paid);
    void showOrderItemsRequested(const QString &orderId);
    void searchOrdersByYearRequested(const QString &yearText);
    void searchOrdersByMonthRequested(const QString &yearText,const QString &monthText);
    void searchOrdersByDayRequested(const QString &yearText,const QString &monthText,const QString &dayText);

    void searchProductByIdRequested(const QString &id);
    void searchProductByNameRequested(const QString &name);
    void searchProductByCategoryRequested(const QString &category);
    void addProductRequested(const QString &id,const QString &name,const QString &category,double price,int stock,const QString &condition);
    void changeProductPriceRequested(const QString &id,double price);
    void addProductStockRequested(const QString &id,int addCount);
    void changeProductConditionRequested(const QString &id,const QString &condition);
    void deleteProductRequested(const QString &id);

    void showAccountsRequested();
    void showLogsRequested();
    void addAccountRequested(const QString &accountId,const QString &displayName,const QString &password,const QString &role,const QString &operation);
    void editAccountRequested(const QString &accountId);
    void confirmAccountRequested(const QString &accountId,const QString &displayName,const QString &password,const QString &operation);

    void roleChangedRequested(bool adminMode);

private:
    Ui::MainWindow *ui;
    QStandardItemModel *m_ordersModel;
    QPushButton *m_addEmployeeButton;

    void initTables();
    void connectUiSignals();
    void applyUiStyle();
    void showAddEmployeeDialog();
    void showCashierProductMenu(const QPoint &pos);
    void showCartMenu(const QPoint &pos);
    void showOrderMenu(const QPoint &pos);
};

#endif // MAINWINDOW_H
