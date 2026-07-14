#include "maincontroller.h"
#include "mainwindow.h"
#include "market_service.h"
#include <QObject>

MainController::MainController(MainWindow *view,market_service *service): m_view(view), m_service(service)
{
    connectSignals();
}

//连接前端信号和业务槽函数
void MainController::connectSignals()
{
    //收银台功能
    QObject::connect(m_view, &MainWindow::searchByCodeRequested, m_service, &market_service::onSearchByCode);
    QObject::connect(m_view, &MainWindow::cashierSearchRequested, m_service, &market_service::onSearchProduct);
    QObject::connect(m_view, &MainWindow::addToCartRequested, m_service, &market_service::onAddToCart);
    QObject::connect(m_view, &MainWindow::removeCartItemRequested, m_service, &market_service::onRemoveFromCart);
    QObject::connect(m_view, &MainWindow::checkoutRequested, m_service, &market_service::onCheckout);

    //销售统计功能
    QObject::connect(m_view, &MainWindow::showOrderItemsRequested, m_service, &market_service::onShowOrderItems);
    QObject::connect(m_view, &MainWindow::searchOrdersByYearRequested, m_service, &market_service::onSearchOrdersByYear);
    QObject::connect(m_view, &MainWindow::searchOrdersByMonthRequested, m_service, &market_service::onSearchOrdersByMonth);
    QObject::connect(m_view, &MainWindow::searchOrdersByDayRequested, m_service, &market_service::onSearchOrdersByDay);

    //商品管理功能
    QObject::connect(m_view, &MainWindow::searchProductByIdRequested, m_service, &market_service::onSearchProductById);
    QObject::connect(m_view, &MainWindow::searchProductByNameRequested, m_service, &market_service::onSearchProductByName);
    QObject::connect(m_view, &MainWindow::searchProductByCategoryRequested, m_service, &market_service::onSearchProductByCategory);
    QObject::connect(m_view, &MainWindow::addProductRequested, m_service, &market_service::onAddProduct);
    QObject::connect(m_view, &MainWindow::changeProductPriceRequested, m_service, &market_service::onChangeProductPrice);
    QObject::connect(m_view, &MainWindow::addProductStockRequested, m_service, &market_service::onAddProductStock);
    QObject::connect(m_view, &MainWindow::changeProductConditionRequested, m_service, &market_service::onChangeProductCondition);
    QObject::connect(m_view, &MainWindow::deleteProductRequested, m_service, &market_service::onDeleteProduct);

    //设置功能
    QObject::connect(m_view, &MainWindow::showAccountsRequested, m_service, &market_service::onShowAccounts);
    QObject::connect(m_view, &MainWindow::showLogsRequested, m_service, &market_service::onShowLogs);
    QObject::connect(m_view, &MainWindow::addAccountRequested, m_service, &market_service::onAddAccount);
    QObject::connect(m_view, &MainWindow::editAccountRequested, m_service, &market_service::onEditAccount);
    QObject::connect(m_view, &MainWindow::confirmAccountRequested, m_service, &market_service::onConfirmAccount);

    //权限功能
    QObject::connect(m_view, &MainWindow::roleChangedRequested, m_service, &market_service::onRoleChanged);
}
