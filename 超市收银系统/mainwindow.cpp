#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QColor>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QIcon>
#include <QMenu>
#include <QMessageBox>
#include <QModelIndex>
#include <QStandardItem>
#include <QTableWidgetItem>

namespace
{
template<typename Item>
void alignNumberItem(Item *item)
{
    item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
}

template<typename Item>
void styleStatusItem(Item *item)
{
    QString status=item->text();
    item->setTextAlignment(Qt::AlignCenter);

    if(status=="上架" || status=="启用" || status=="已完成" || status=="成功")
    {
        item->setForeground(QColor("#389E0D"));
        item->setBackground(QColor("#F6FFED"));
    }
    else if(status=="下架" || status=="禁用" || status=="已取消" || status=="失败")
    {
        item->setForeground(QColor("#CF1322"));
        item->setBackground(QColor("#FFF1F0"));
    }
    else if(status=="挂起" || status=="待处理")
    {
        item->setForeground(QColor("#D46B08"));
        item->setBackground(QColor("#FFF7E6"));
    }
}
}

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_ordersModel(new QStandardItemModel(this)),
    m_addEmployeeButton(nullptr)
{
    ui->setupUi(this);

    m_addEmployeeButton=new QPushButton("新增账号",ui->m_confirmButton->parentWidget());
    m_addEmployeeButton->setObjectName("m_addEmployeeButton");
    m_addEmployeeButton->setMinimumSize(ui->m_confirmButton->minimumSize());
    m_addEmployeeButton->setFont(ui->m_confirmButton->font());
    ui->horizontalLayout_3->insertWidget(1,m_addEmployeeButton);

    applyUiStyle();
    initTables();
    connectUiSignals();

    m_ordersModel->setHorizontalHeaderLabels({"订单号","时间","件数","金额","状态"});
    ui->m_reportOrdersTable->setModel(m_ordersModel);
    ui->m_reportOrdersTable->horizontalHeader()->setStretchLastSection(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::connectUiSignals()
{
    connect(ui->m_exitPushButton,&QPushButton::clicked,this,&MainWindow::close);

    connect(ui->pushButton,&QPushButton::clicked,this,[this](){
        emit searchByCodeRequested(ui->m_productCodeEdit->text().trimmed());
    });

    connect(ui->m_cashiersearchpushButton,&QPushButton::clicked,this,[this](){
        emit cashierSearchRequested(ui->m_cashierSearchEdit->text().trimmed());
    });

    connect(ui->pushButton_2,&QPushButton::clicked,this,[this](){
        emit addToCartRequested(ui->m_productCodeEdit->text().trimmed(),ui->m_quantitySpin->value());
    });

    connect(ui->pushButton_6,&QPushButton::clicked,this,[this](){
        emit checkoutRequested(ui->m_paidSpin->value());
    });

    connect(ui->pushButton_3,&QPushButton::clicked,this,[this](){
        emit searchProductByIdRequested(ui->m_idEdit->text().trimmed());
    });

    connect(ui->m_nameButton,&QPushButton::clicked,this,[this](){
        emit searchProductByNameRequested(ui->m_nameEdit->text().trimmed());
    });

    connect(ui->m_categoryButton,&QPushButton::clicked,this,[this](){
        emit searchProductByCategoryRequested(ui->m_categoryEdit->text().trimmed());
    });

    connect(ui->m_confirmAddProductButton,&QPushButton::clicked,this,[this](){
        emit addProductRequested(ui->m_newProductIdEdit->text().trimmed(),
                                 ui->m_newProductNameEdit->text().trimmed(),
                                 ui->m_newProductCategoryEdit->text().trimmed(),
                                 ui->m_newProductPriceSpin->value(),
                                 ui->m_newProductStockSpin->value(),
                                 ui->m_newProductConditionCombo->currentText());
    });

    connect(ui->m_priceButton,&QPushButton::clicked,this,[this](){
        emit changeProductPriceRequested(ui->m_idEdit->text().trimmed(),ui->m_priceSpin->value());
    });

    connect(ui->pushButton_5,&QPushButton::clicked,this,[this](){
        emit addProductStockRequested(ui->m_idEdit->text().trimmed(),ui->m_stockSpin->value());
    });

    connect(ui->m_activePushButton,&QPushButton::clicked,this,[this](){
        emit changeProductConditionRequested(ui->m_idEdit->text().trimmed(),ui->m_activeCombo->currentText());
    });

    connect(ui->m_deleteProductButton,&QPushButton::clicked,this,[this](){
        QString id=ui->m_idEdit->text().trimmed();
        if(id.isEmpty())
        {
            QMessageBox::warning(this,"删除失败","商品编号不能为空");
            return;
        }

        QMessageBox::StandardButton button=QMessageBox::question(this,"确认删除","删除商品后无法恢复，是否继续？",
                                                                   QMessageBox::Yes | QMessageBox::No,QMessageBox::No);
        if(button==QMessageBox::Yes)
        {
            emit deleteProductRequested(id);
        }
    });

    connect(ui->m_yearsSearchButton,&QPushButton::clicked,this,[this](){
        emit searchOrdersByYearRequested(ui->m_yearsEdit->text().trimmed());
    });

    connect(ui->m_monthsSearchButton,&QPushButton::clicked,this,[this](){
        emit searchOrdersByMonthRequested(ui->m_yearsEdit2->text().trimmed(),ui->m_monthsEdit->text().trimmed());
    });

    connect(ui->m_daysSearchButton,&QPushButton::clicked,this,[this](){
        emit searchOrdersByDayRequested(ui->m_yearsEdit3->text().trimmed(),
                                        ui->m_monthsEdit2->text().trimmed(),
                                        ui->m_daysEdit->text().trimmed());
    });

    connect(ui->m_tabs3,&QTabWidget::currentChanged,this,[this](int index){
        if(ui->m_tabs3->widget(index)==ui->tab_5)
        {
            emit showAccountsRequested();
        }
        if(ui->m_tabs3->widget(index)==ui->tab_6)
        {
            emit showLogsRequested();
        }
    });

    connect(ui->m_empleeTable,&QTableWidget::itemSelectionChanged,this,[this](){
        int row=ui->m_empleeTable->currentRow();
        if(row<0)
        {
            return;
        }

        QTableWidgetItem *conditionItem=ui->m_empleeTable->item(row,5);
        if(conditionItem!=nullptr && conditionItem->text()=="禁用")
        {
            ui->m_employeeStatusCombo->setCurrentText("禁用账号");
        }
        else
        {
            ui->m_employeeStatusCombo->setCurrentText("启用账号");
        }
    });

    connect(ui->m_compileButton,&QPushButton::clicked,this,[this](){
        int row=ui->m_empleeTable->currentRow();
        QString accountId;
        if(row>=0 && ui->m_empleeTable->item(row,0)!=nullptr)
        {
            accountId=ui->m_empleeTable->item(row,0)->text();
        }
        emit editAccountRequested(accountId);
    });

    connect(ui->m_confirmButton,&QPushButton::clicked,this,[this](){
        int row=ui->m_empleeTable->currentRow();
        QString accountId;
        QString displayName;
        QString password;

        if(row>=0)
        {
            if(ui->m_empleeTable->item(row,0)!=nullptr)
            {
                accountId=ui->m_empleeTable->item(row,0)->text();
            }
            if(ui->m_empleeTable->item(row,1)!=nullptr)
            {
                displayName=ui->m_empleeTable->item(row,1)->text();
            }
            if(ui->m_empleeTable->item(row,2)!=nullptr)
            {
                password=ui->m_empleeTable->item(row,2)->text();
            }
        }

        emit confirmAccountRequested(accountId,displayName,password,ui->m_employeeStatusCombo->currentText());
    });

    connect(m_addEmployeeButton,&QPushButton::clicked,this,&MainWindow::showAddEmployeeDialog);

    connect(ui->m_cashierProductTable,&QTableWidget::customContextMenuRequested,
            this,&MainWindow::showCashierProductMenu);
    connect(ui->m_cartTable,&QTableWidget::customContextMenuRequested,
            this,&MainWindow::showCartMenu);
    connect(ui->m_reportOrdersTable,&QTableView::customContextMenuRequested,
            this,&MainWindow::showOrderMenu);
}

//显示新增员工账号窗口
void MainWindow::showAddEmployeeDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("新增员工账号");

    QFormLayout layout(&dialog);
    QLineEdit accountIdEdit;
    QLineEdit displayNameEdit;
    QLineEdit passwordEdit;
    QComboBox roleCombo;
    QComboBox statusCombo;
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    passwordEdit.setEchoMode(QLineEdit::Password);
    roleCombo.addItem("管理员");
    roleCombo.addItem("收银员");
    statusCombo.addItem("启用账号");
    statusCombo.addItem("禁用账号");

    layout.addRow("账号：",&accountIdEdit);
    layout.addRow("姓名：",&displayNameEdit);
    layout.addRow("密码：",&passwordEdit);
    layout.addRow("角色：",&roleCombo);
    layout.addRow("状态：",&statusCombo);
    layout.addRow(&buttons);

    connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);

    if(dialog.exec()!=QDialog::Accepted)
    {
        return;
    }

    emit addAccountRequested(accountIdEdit.text().trimmed(),
                             displayNameEdit.text().trimmed(),
                             passwordEdit.text().trimmed(),
                             roleCombo.currentText(),
                             statusCombo.currentText());
}

void MainWindow::showCashierProductMenu(const QPoint &pos)
{
    QTableWidgetItem *item=ui->m_cashierProductTable->itemAt(pos);
    if(item==nullptr)
    {
        return;
    }

    int row=item->row();
    QTableWidgetItem *codeItem=ui->m_cashierProductTable->item(row,0);
    if(codeItem==nullptr)
    {
        return;
    }

    QString code=codeItem->text();
    int count=ui->m_quantitySpin->value();

    QMenu menu;
    QAction *addAction=menu.addAction(QString("加入购物车（%1 件）").arg(count));
    QAction *chosen=menu.exec(ui->m_cashierProductTable->viewport()->mapToGlobal(pos));

    if(chosen==addAction)
    {
        emit addToCartRequested(code,count);
    }
}

void MainWindow::showCartMenu(const QPoint &pos)
{
    QTableWidgetItem *item=ui->m_cartTable->itemAt(pos);
    if(item==nullptr)
    {
        return;
    }

    int row=item->row();
    int count=ui->m_quantitySpin->value();

    QMenu menu;
    QAction *removeAction=menu.addAction(QString("移出购物车（%1 件）").arg(count));
    QAction *chosen=menu.exec(ui->m_cartTable->viewport()->mapToGlobal(pos));

    if(chosen==removeAction)
    {
        emit removeCartItemRequested(row,count);
    }
}

void MainWindow::showOrderMenu(const QPoint &pos)
{
    QModelIndex index=ui->m_reportOrdersTable->indexAt(pos);
    if(!index.isValid())
    {
        return;
    }

    QStandardItem *orderIdItem=m_ordersModel->item(index.row(),0);
    if(orderIdItem==nullptr)
    {
        return;
    }

    QMenu menu;
    QAction *showItemsAction=menu.addAction("展开订单商品");
    QAction *chosen=menu.exec(ui->m_reportOrdersTable->viewport()->mapToGlobal(pos));

    if(chosen==showItemsAction)
    {
        emit showOrderItemsRequested(orderIdItem->text());
    }
}

QPushButton *MainWindow::exitPushButton() const { return ui->m_exitPushButton; }
QComboBox *MainWindow::roleCombo() const { return nullptr; }

QLineEdit *MainWindow::productCodeEdit() const { return ui->m_productCodeEdit; }
QPushButton *MainWindow::searchByCodeButton() const { return ui->pushButton; }
QLineEdit *MainWindow::cashierSearchEdit() const { return ui->m_cashierSearchEdit; }
QPushButton *MainWindow::cashierSearchButton() const { return ui->m_cashiersearchpushButton; }
QSpinBox *MainWindow::quantitySpin() const { return ui->m_quantitySpin; }

QTableWidget *MainWindow::cashierProductTable() const { return ui->m_cashierProductTable; }
QTableWidget *MainWindow::cartTable() const { return ui->m_cartTable; }

QLabel *MainWindow::cartCountLabel() const { return ui->m_cartCountLabel; }
QLabel *MainWindow::cartTotalLabel() const { return ui->m_cartTotalLabel; }
QDoubleSpinBox *MainWindow::paidSpin() const { return ui->m_paidSpin; }
QComboBox *MainWindow::suspendedCombo() const { return ui->m_suspendedCombo; }

QPushButton *MainWindow::addCartButton() const { return ui->pushButton_2; }
QPushButton *MainWindow::checkoutButton() const { return ui->pushButton_6; }
QPushButton *MainWindow::confirmSuspendedButton() const { return ui->m_confirmSuspendedButton; }

QTableWidget *MainWindow::productTable() const { return ui->m_productTable; }
QLineEdit *MainWindow::idEdit() const { return ui->m_idEdit; }
QPushButton *MainWindow::searchByIdButton() const { return ui->pushButton_3; }
QLineEdit *MainWindow::nameEdit() const { return ui->m_nameEdit; }
QPushButton *MainWindow::searchByNameButton() const { return ui->m_nameButton; }
QLineEdit *MainWindow::categoryEdit() const { return ui->m_categoryEdit; }
QPushButton *MainWindow::searchByCategoryButton() const { return ui->m_categoryButton; }
QDoubleSpinBox *MainWindow::priceSpin() const { return ui->m_priceSpin; }
QSpinBox *MainWindow::stockSpin() const { return ui->m_stockSpin; }
QComboBox *MainWindow::activeCombo() const { return ui->m_activeCombo; }
QPushButton *MainWindow::activePushButton() const { return ui->m_activePushButton; }
QPushButton *MainWindow::deleteProductButton() const { return ui->m_deleteProductButton; }

QTableView *MainWindow::reportOrdersTable() const { return ui->m_reportOrdersTable; }
QTableView *MainWindow::reportOrdersTableByYears() const { return ui->m_reportOrdersTableByYears; }
QLineEdit *MainWindow::yearsEdit() const { return ui->m_yearsEdit; }
QPushButton *MainWindow::yearsSearchButton() const { return ui->m_yearsSearchButton; }
QTableView *MainWindow::reportOrdersTableByMonths() const { return ui->m_reportOrdersTableByMonths; }
QLineEdit *MainWindow::monthsEdit() const { return ui->m_monthsEdit; }
QPushButton *MainWindow::monthsSearchButton() const { return ui->m_monthsSearchButton; }
QLineEdit *MainWindow::yearsEdit2() const { return ui->m_yearsEdit2; }
QTableView *MainWindow::reportOrdersTableByDays() const { return ui->m_reportOrdersTableByDays; }
QLineEdit *MainWindow::daysEdit() const { return ui->m_daysEdit; }
QPushButton *MainWindow::daysSearchButton() const { return ui->m_daysSearchButton; }
QLineEdit *MainWindow::yearsEdit3() const { return ui->m_yearsEdit3; }
QLineEdit *MainWindow::monthsEdit2() const { return ui->m_monthsEdit2; }
QTableWidget *MainWindow::ordersDetailsTable() const { return ui->m_orderDetailsTable; }
QTableWidget *MainWindow::reportItemsTable() const { return ui->m_reportltermsTable; }

QComboBox *MainWindow::employeeStatusCombo() const { return ui->m_employeeStatusCombo; }
QPushButton *MainWindow::compileButton() const { return ui->m_compileButton; }
QPushButton *MainWindow::confirmButton() const { return ui->m_confirmButton; }
QTableWidget *MainWindow::employeeTable() const { return ui->m_empleeTable; }
QTableWidget *MainWindow::logTable() const { return ui->m_logTable; }

void MainWindow::applyUiStyle()
{
    const QList<QWidget *> widgets=findChildren<QWidget *>();
    for(QWidget *widget:widgets)
    {
        widget->setStyleSheet("");
    }

    const QList<QPushButton *> buttons=findChildren<QPushButton *>();
    for(QPushButton *button:buttons)
    {
        button->setMinimumHeight(34);
        button->setMaximumHeight(36);
    }

    const QList<QLineEdit *> lineEdits=findChildren<QLineEdit *>();
    for(QLineEdit *lineEdit:lineEdits)
    {
        lineEdit->setMinimumHeight(34);
        lineEdit->setMaximumHeight(36);
    }

    const QList<QComboBox *> comboBoxes=findChildren<QComboBox *>();
    for(QComboBox *comboBox:comboBoxes)
    {
        comboBox->setMinimumHeight(34);
        comboBox->setMaximumHeight(36);
    }

    const QList<QAbstractSpinBox *> spinBoxes=findChildren<QAbstractSpinBox *>();
    for(QAbstractSpinBox *spinBox:spinBoxes)
    {
        spinBox->setMinimumHeight(34);
        spinBox->setMaximumHeight(36);
    }

    ui->gridLayout->setContentsMargins(16,16,16,16);
    ui->gridLayout->setVerticalSpacing(12);
    ui->horizontalLayout->setContentsMargins(16,8,16,8);
    ui->horizontalLayout->setSpacing(10);
    ui->horizontalLayout_3->setSpacing(8);

    auto setButtonRole=[](QPushButton *button,const QString &role)
    {
        button->setProperty("buttonRole",role);
    };

    setButtonRole(ui->pushButton_6,"primary");
    setButtonRole(ui->pushButton_2,"primary");
    setButtonRole(ui->m_confirmAddProductButton,"primary");
    setButtonRole(ui->m_confirmButton,"primary");
    setButtonRole(m_addEmployeeButton,"primary");
    setButtonRole(ui->m_activePushButton,"warning");
    setButtonRole(ui->m_deleteProductButton,"danger");

    auto setButtonIcon=[](QPushButton *button,const QString &path)
    {
        button->setIcon(QIcon(path));
        button->setIconSize(QSize(16,16));
    };

    ui->m_tabs->setTabIcon(ui->m_tabs->indexOf(ui->m_cashier),QIcon(":/icons/scan-line.svg"));
    ui->m_tabs->setTabIcon(ui->m_tabs->indexOf(ui->ProductManagement),QIcon(":/icons/package.svg"));
    ui->m_tabs->setTabIcon(ui->m_tabs->indexOf(ui->SalesStatistics),QIcon(":/icons/chart-column.svg"));
    ui->m_tabs->setTabIcon(ui->m_tabs->indexOf(ui->Setting),QIcon(":/icons/settings.svg"));
    ui->m_tabs3->setTabIcon(ui->m_tabs3->indexOf(ui->tab_5),QIcon(":/icons/user-round.svg"));
    ui->m_tabs3->setTabIcon(ui->m_tabs3->indexOf(ui->tab_6),QIcon(":/icons/clipboard-list.svg"));

    setButtonIcon(ui->pushButton,":/icons/search.svg");
    setButtonIcon(ui->m_cashiersearchpushButton,":/icons/search.svg");
    setButtonIcon(ui->pushButton_2,":/icons/shopping-cart.svg");
    setButtonIcon(ui->pushButton_6,":/icons/circle-check.svg");
    setButtonIcon(ui->m_exitPushButton,":/icons/log-out.svg");
    setButtonIcon(ui->pushButton_3,":/icons/search.svg");
    setButtonIcon(ui->m_nameButton,":/icons/search.svg");
    setButtonIcon(ui->m_categoryButton,":/icons/search.svg");
    setButtonIcon(ui->m_priceButton,":/icons/square-pen.svg");
    setButtonIcon(ui->pushButton_5,":/icons/plus.svg");
    setButtonIcon(ui->m_activePushButton,":/icons/refresh-cw.svg");
    setButtonIcon(ui->m_deleteProductButton,":/icons/trash-2.svg");
    setButtonIcon(ui->m_confirmAddProductButton,":/icons/plus.svg");
    setButtonIcon(ui->m_yearsSearchButton,":/icons/calendar-days.svg");
    setButtonIcon(ui->m_monthsSearchButton,":/icons/calendar-days.svg");
    setButtonIcon(ui->m_daysSearchButton,":/icons/calendar-days.svg");
    setButtonIcon(ui->m_compileButton,":/icons/pencil.svg");
    setButtonIcon(ui->m_confirmButton,":/icons/circle-check.svg");
    setButtonIcon(m_addEmployeeButton,":/icons/plus.svg");

    setStyleSheet(R"(
        QMainWindow,
        QWidget#centralWidget {
            background: #F5F7FA;
        }

        QWidget {
            color: #1F2937;
            font-family: "Microsoft YaHei";
            font-size: 14px;
        }

        QWidget#TopBar {
            background: #FFFFFF;
            border: 1px solid #D9E1EA;
            border-radius: 8px;
        }

        QLabel {
            background: transparent;
            border: none;
            color: #1F2937;
        }

        QLabel#m_marketLabel {
            color: #1F2937;
            font-size: 22px;
            font-weight: 600;
            padding: 2px 0;
        }

        QLabel#label {
            color: #64748B;
            font-size: 14px;
        }

        QLabel#label_4,
        QLabel#label_11,
        QLabel#label_12,
        QLabel#label_19 {
            color: #1677FF;
            font-size: 22px;
            font-weight: 600;
            padding: 8px 0;
        }

        QLabel#m_cartCountLabel,
        QLabel#m_cartTotalLabel {
            color: #1677FF;
            font-weight: 600;
        }

        QGroupBox {
            background: #FFFFFF;
            border: 1px solid #D9E1EA;
            border-radius: 8px;
            margin-top: 14px;
            padding: 12px;
            font-weight: 600;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 4px;
            color: #1F4D78;
        }

        QTabWidget::pane {
            background: #FFFFFF;
            border: 1px solid #D9E1EA;
            border-radius: 8px;
            top: -1px;
        }

        QTabBar::tab {
            background: transparent;
            color: #64748B;
            border: none;
            border-bottom: 2px solid transparent;
            padding: 9px 14px;
            margin-right: 4px;
        }

        QTabWidget#m_tabs QTabBar::tab {
            color: #475569;
            font-size: 15px;
            padding: 10px 16px;
        }

        QTabBar::tab:hover {
            background: #EAF3FF;
            color: #1677FF;
            border-radius: 6px 6px 0 0;
        }

        QTabBar::tab:selected {
            color: #1677FF;
            font-weight: 600;
            border-bottom: 2px solid #1677FF;
        }

        QLineEdit,
        QComboBox,
        QSpinBox,
        QDoubleSpinBox {
            background: #FFFFFF;
            border: 1px solid #D9E1EA;
            border-radius: 6px;
            padding: 0 10px;
            selection-background-color: #1677FF;
            selection-color: #FFFFFF;
        }

        QLineEdit:hover,
        QComboBox:hover,
        QSpinBox:hover,
        QDoubleSpinBox:hover {
            border-color: #91CAFF;
        }

        QLineEdit:focus,
        QComboBox:focus,
        QSpinBox:focus,
        QDoubleSpinBox:focus {
            border: 1px solid #1677FF;
        }

        QLineEdit:disabled,
        QComboBox:disabled,
        QSpinBox:disabled,
        QDoubleSpinBox:disabled {
            background: #F1F5F9;
            color: #94A3B8;
        }

        QComboBox::drop-down {
            border: none;
            width: 26px;
        }

        QPushButton {
            background: #FFFFFF;
            color: #1F2937;
            border: 1px solid #D9E1EA;
            border-radius: 6px;
            padding: 0 14px;
            font-weight: 500;
        }

        QPushButton:hover {
            background: #F0F7FF;
            border-color: #91CAFF;
            color: #1677FF;
        }

        QPushButton:pressed {
            background: #E6F4FF;
            border-color: #1677FF;
        }

        QPushButton[buttonRole="primary"] {
            background: #1677FF;
            border-color: #1677FF;
            color: #FFFFFF;
        }

        QPushButton[buttonRole="primary"]:hover {
            background: #4096FF;
            border-color: #4096FF;
            color: #FFFFFF;
        }

        QPushButton[buttonRole="primary"]:pressed {
            background: #0958D9;
            border-color: #0958D9;
        }

        QPushButton[buttonRole="warning"] {
            background: #FFF7E6;
            border-color: #FFD591;
            color: #D46B08;
        }

        QPushButton[buttonRole="warning"]:hover {
            background: #FFE7BA;
            border-color: #FFA940;
            color: #AD4E00;
        }

        QPushButton[buttonRole="danger"] {
            background: #D9363E;
            border-color: #D9363E;
            color: #FFFFFF;
        }

        QPushButton[buttonRole="danger"]:hover {
            background: #F76560;
            border-color: #F76560;
            color: #FFFFFF;
        }

        QTableView,
        QTableWidget {
            background: #FFFFFF;
            alternate-background-color: #FAFCFF;
            border: 1px solid #D9E1EA;
            border-radius: 6px;
            gridline-color: #E5EAF0;
            selection-background-color: #EAF3FF;
            selection-color: #1F2937;
        }

        QTableView::item,
        QTableWidget::item {
            padding: 6px 8px;
            border-bottom: 1px solid #E5EAF0;
        }

        QTableView::item:selected,
        QTableWidget::item:selected {
            background: #EAF3FF;
            color: #1F2937;
        }

        QHeaderView::section {
            background: #F0F5FF;
            color: #334155;
            border: none;
            border-right: 1px solid #D9E1EA;
            border-bottom: 1px solid #D9E1EA;
            padding: 8px;
            font-weight: 600;
        }

        QTableCornerButton::section {
            background: #F0F5FF;
            border: none;
            border-right: 1px solid #D9E1EA;
            border-bottom: 1px solid #D9E1EA;
        }

        QMenu {
            background: #FFFFFF;
            border: 1px solid #D9E1EA;
            padding: 4px;
        }

        QMenu::item {
            padding: 8px 24px 8px 12px;
            border-radius: 4px;
        }

        QMenu::item:selected {
            background: #EAF3FF;
            color: #1677FF;
        }

        QToolTip {
            background: #1F2937;
            color: #FFFFFF;
            border: none;
            padding: 6px 8px;
            border-radius: 4px;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 10px;
            margin: 4px;
        }

        QScrollBar::handle:vertical {
            background: #CBD5E1;
            border-radius: 4px;
            min-height: 24px;
        }

        QScrollBar::handle:vertical:hover {
            background: #94A3B8;
        }
    )");
}

void MainWindow::initTables()
{
    auto setTableStyle=[](QTableView *table)
    {
        table->setAlternatingRowColors(true);
        table->setShowGrid(false);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        table->setWordWrap(false);
        table->verticalHeader()->setDefaultSectionSize(38);
        table->verticalHeader()->setMinimumSectionSize(34);
        table->horizontalHeader()->setFixedHeight(40);
        table->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        table->horizontalHeader()->setHighlightSections(false);
    };

    setTableStyle(ui->m_cashierProductTable);
    setTableStyle(ui->m_cartTable);
    setTableStyle(ui->m_productTable);
    setTableStyle(ui->m_reportOrdersTable);
    setTableStyle(ui->m_reportOrdersTableByYears);
    setTableStyle(ui->m_reportOrdersTableByMonths);
    setTableStyle(ui->m_reportOrdersTableByDays);
    setTableStyle(ui->m_orderDetailsTable);
    setTableStyle(ui->m_reportltermsTable);
    setTableStyle(ui->m_empleeTable);
    setTableStyle(ui->m_logTable);

    ui->m_cashierProductTable->setColumnCount(6);
    ui->m_cashierProductTable->setHorizontalHeaderLabels({"编号","名称","类别","价格","库存","状态"});
    ui->m_cashierProductTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_cashierProductTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_cashierProductTable->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->m_cashierProductTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_cartTable->setColumnCount(5);
    ui->m_cartTable->setHorizontalHeaderLabels({"编号","名称","单价","数量","小计"});
    ui->m_cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_cartTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_cartTable->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->m_cartTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_productTable->setColumnCount(6);
    ui->m_productTable->setHorizontalHeaderLabels({"编号","名称","类别","价格","库存","状态"});
    ui->m_productTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_productTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_reportOrdersTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_reportOrdersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_reportOrdersTable->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->m_reportOrdersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_reportOrdersTableByYears->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_reportOrdersTableByYears->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_reportOrdersTableByYears->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_reportOrdersTableByMonths->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_reportOrdersTableByMonths->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_reportOrdersTableByMonths->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_reportOrdersTableByDays->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_reportOrdersTableByDays->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_reportOrdersTableByDays->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_orderDetailsTable->setColumnCount(5);
    ui->m_orderDetailsTable->setHorizontalHeaderLabels({"商品","编号","单价","数量","小计"});
    ui->m_orderDetailsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_orderDetailsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_orderDetailsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_reportltermsTable->setColumnCount(5);
    ui->m_reportltermsTable->setHorizontalHeaderLabels({"排名","商品","编号","已售","库存"});
    ui->m_reportltermsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_reportltermsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_reportltermsTable->verticalHeader()->setVisible(false);
    ui->m_reportltermsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_empleeTable->setColumnCount(6);
    ui->m_empleeTable->setHorizontalHeaderLabels({"编号","姓名","密码","工号","角色","状态"});
    ui->m_empleeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_empleeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_empleeTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_logTable->setColumnCount(10);
    ui->m_logTable->setHorizontalHeaderLabels({"日志号","时间","操作人","角色","模块","动作","对象编号","对象名称","详情","结果"});
    ui->m_logTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->m_logTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->m_logTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->m_paidSpin->setMaximum(999999.99);
    ui->m_paidSpin->setDecimals(2);
}

void MainWindow::updateCashierProductTable(const QList<ProductInfo> &list)
{
    QTableWidget *t=ui->m_cashierProductTable;
    t->setRowCount(0);
    for(int i=0;i<list.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(list[i].id));
        t->setItem(r,1,new QTableWidgetItem(list[i].name));
        t->setItem(r,2,new QTableWidgetItem(list[i].category));
        t->setItem(r,3,new QTableWidgetItem(QString::number(list[i].price,'f',2)));
        t->setItem(r,4,new QTableWidgetItem(QString::number(list[i].stock)));
        t->setItem(r,5,new QTableWidgetItem(list[i].condition));
        alignNumberItem(t->item(r,3));
        alignNumberItem(t->item(r,4));
        styleStatusItem(t->item(r,5));
    }
}

void MainWindow::updateProductTable(const QList<ProductInfo> &list)
{
    QTableWidget *t=ui->m_productTable;
    t->setRowCount(0);
    for(int i=0;i<list.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(list[i].id));
        t->setItem(r,1,new QTableWidgetItem(list[i].name));
        t->setItem(r,2,new QTableWidgetItem(list[i].category));
        t->setItem(r,3,new QTableWidgetItem(QString::number(list[i].price,'f',2)));
        t->setItem(r,4,new QTableWidgetItem(QString::number(list[i].stock)));
        t->setItem(r,5,new QTableWidgetItem(list[i].condition));
        alignNumberItem(t->item(r,3));
        alignNumberItem(t->item(r,4));
        styleStatusItem(t->item(r,5));
    }
}

void MainWindow::updateCartTable(const QList<CartItem> &items)
{
    QTableWidget *t=ui->m_cartTable;
    t->setRowCount(0);
    for(int i=0;i<items.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(items[i].productId));
        t->setItem(r,1,new QTableWidgetItem(items[i].productName));
        t->setItem(r,2,new QTableWidgetItem(QString::number(items[i].unitPrice,'f',2)));
        t->setItem(r,3,new QTableWidgetItem(QString::number(items[i].quantity)));
        t->setItem(r,4,new QTableWidgetItem(QString::number(items[i].subtotal,'f',2)));
        alignNumberItem(t->item(r,2));
        alignNumberItem(t->item(r,3));
        alignNumberItem(t->item(r,4));
    }
}

void MainWindow::updateCartSummary(int count,double total)
{
    ui->m_cartCountLabel->setText(QString::number(count));
    ui->m_cartTotalLabel->setText(QString::number(total,'f',2));
}

void MainWindow::updateOrdersTable(const QList<OrderInfo> &orders)
{
    m_ordersModel->setRowCount(0);
    for(int i=0;i<orders.size();i++)
    {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(orders[i].orderId));
        row.append(new QStandardItem(orders[i].dateTime));
        row.append(new QStandardItem(QString::number(orders[i].itemCount)));
        row.append(new QStandardItem(QString::number(orders[i].totalAmount,'f',2)));
        row.append(new QStandardItem(orders[i].status));
        alignNumberItem(row[2]);
        alignNumberItem(row[3]);
        styleStatusItem(row[4]);
        m_ordersModel->appendRow(row);
    }
}

void MainWindow::updateOrdersTableByYears(const QList<OrderInfo> &orders)
{
    QStandardItemModel *model=new QStandardItemModel(ui->m_reportOrdersTableByYears);
    model->setHorizontalHeaderLabels({"订单号","时间","件数","金额"});
    for(int i=0;i<orders.size();i++)
    {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(orders[i].orderId));
        row.append(new QStandardItem(orders[i].dateTime));
        row.append(new QStandardItem(QString::number(orders[i].itemCount)));
        row.append(new QStandardItem(QString::number(orders[i].totalAmount,'f',2)));
        alignNumberItem(row[2]);
        alignNumberItem(row[3]);
        model->appendRow(row);
    }
    ui->m_reportOrdersTableByYears->setModel(model);
}

void MainWindow::updateOrdersTableByMonths(const QList<OrderInfo> &orders)
{
    QStandardItemModel *model=new QStandardItemModel(ui->m_reportOrdersTableByMonths);
    model->setHorizontalHeaderLabels({"订单号","时间","件数","金额"});
    for(int i=0;i<orders.size();i++)
    {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(orders[i].orderId));
        row.append(new QStandardItem(orders[i].dateTime));
        row.append(new QStandardItem(QString::number(orders[i].itemCount)));
        row.append(new QStandardItem(QString::number(orders[i].totalAmount,'f',2)));
        alignNumberItem(row[2]);
        alignNumberItem(row[3]);
        model->appendRow(row);
    }
    ui->m_reportOrdersTableByMonths->setModel(model);
}

void MainWindow::updateOrdersTableByDays(const QList<OrderInfo> &orders)
{
    QStandardItemModel *model=new QStandardItemModel(ui->m_reportOrdersTableByDays);
    model->setHorizontalHeaderLabels({"订单号","时间","件数","金额"});
    for(int i=0;i<orders.size();i++)
    {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(orders[i].orderId));
        row.append(new QStandardItem(orders[i].dateTime));
        row.append(new QStandardItem(QString::number(orders[i].itemCount)));
        row.append(new QStandardItem(QString::number(orders[i].totalAmount,'f',2)));
        alignNumberItem(row[2]);
        alignNumberItem(row[3]);
        model->appendRow(row);
    }
    ui->m_reportOrdersTableByDays->setModel(model);
}

void MainWindow::updateSalesTable(const QList<SalesItem> &sales)
{
    QTableWidget *t=ui->m_reportltermsTable;
    t->setColumnCount(5);
    t->setHorizontalHeaderLabels({"排名","商品","编号","已售","库存"});
    t->setRowCount(0);
    for(int i=0;i<sales.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(QString::number(i+1)));
        t->setItem(r,1,new QTableWidgetItem(sales[i].productName));
        t->setItem(r,2,new QTableWidgetItem(sales[i].productId));
        t->setItem(r,3,new QTableWidgetItem(QString::number(sales[i].soldCount)));
        t->setItem(r,4,new QTableWidgetItem(QString::number(sales[i].remainingStock)));
        for(int column=0;column<t->columnCount();column++)
        {
            t->item(r,column)->setTextAlignment(Qt::AlignCenter);
        }
    }
}

void MainWindow::updateOrderItemsTable(const QList<CartItem> &items)
{
    QTableWidget *t=ui->m_orderDetailsTable;
    t->setColumnCount(5);
    t->setHorizontalHeaderLabels({"商品","编号","单价","数量","小计"});
    t->setRowCount(0);
    for(int i=0;i<items.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(items[i].productName));
        t->setItem(r,1,new QTableWidgetItem(items[i].productId));
        t->setItem(r,2,new QTableWidgetItem(QString::number(items[i].unitPrice,'f',2)));
        t->setItem(r,3,new QTableWidgetItem(QString::number(items[i].quantity)));
        t->setItem(r,4,new QTableWidgetItem(QString::number(items[i].subtotal,'f',2)));
        alignNumberItem(t->item(r,2));
        alignNumberItem(t->item(r,3));
        alignNumberItem(t->item(r,4));
    }
}

void MainWindow::updateEmployeeTable(const QList<UserInfo> &users)
{
    QTableWidget *t=ui->m_empleeTable;
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setRowCount(0);
    for(int i=0;i<users.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(users[i].username));
        t->setItem(r,1,new QTableWidgetItem(users[i].displayName));
        t->setItem(r,2,new QTableWidgetItem("******"));
        t->setItem(r,3,new QTableWidgetItem(QString::number(i+1)));
        t->setItem(r,4,new QTableWidgetItem(users[i].role));
        t->setItem(r,5,new QTableWidgetItem(users[i].enabled ? "启用" : "禁用"));
        styleStatusItem(t->item(r,5));
    }
}

void MainWindow::setEmployeeEditMode(const QString &accountId)
{
    QTableWidget *t=ui->m_empleeTable;
    int row=-1;

    for(int i=0;i<t->rowCount();i++)
    {
        QTableWidgetItem *idItem=t->item(i,0);
        if(idItem!=nullptr && idItem->text()==accountId)
        {
            row=i;
            break;
        }
    }

    if(row<0)
    {
        return;
    }

    for(int i=0;i<t->rowCount();i++)
    {
        for(int j=0;j<t->columnCount();j++)
        {
            QTableWidgetItem *item=t->item(i,j);
            if(item!=nullptr)
            {
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }
        }
    }

    t->item(row,1)->setFlags(t->item(row,1)->flags() | Qt::ItemIsEditable);
    t->item(row,2)->setFlags(t->item(row,2)->flags() | Qt::ItemIsEditable);
    t->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked | QAbstractItemView::EditKeyPressed);
    t->setCurrentCell(row,1);
    t->editItem(t->item(row,1));
}

void MainWindow::updateLogTable(const QList<LogInfo> &logs)
{
    QTableWidget *t=ui->m_logTable;
    t->setRowCount(0);
    for(int i=0;i<logs.size();i++)
    {
        int r=t->rowCount();
        t->insertRow(r);
        t->setItem(r,0,new QTableWidgetItem(logs[i].logId));
        t->setItem(r,1,new QTableWidgetItem(logs[i].time));
        t->setItem(r,2,new QTableWidgetItem(logs[i].operatorName));
        t->setItem(r,3,new QTableWidgetItem(logs[i].role));
        t->setItem(r,4,new QTableWidgetItem(logs[i].module));
        t->setItem(r,5,new QTableWidgetItem(logs[i].action));
        t->setItem(r,6,new QTableWidgetItem(logs[i].targetId));
        t->setItem(r,7,new QTableWidgetItem(logs[i].targetName));
        t->setItem(r,8,new QTableWidgetItem(logs[i].detail));
        t->setItem(r,9,new QTableWidgetItem(logs[i].result));
        styleStatusItem(t->item(r,9));
    }
}

void MainWindow::clearNewProductInput()
{
    ui->m_newProductIdEdit->clear();
    ui->m_newProductNameEdit->clear();
    ui->m_newProductCategoryEdit->clear();
    ui->m_newProductPriceSpin->setValue(0);
    ui->m_newProductStockSpin->setValue(0);
    ui->m_newProductConditionCombo->setCurrentIndex(0);
}

void MainWindow::setAdminMode(bool adminMode)
{
    if(adminMode)
    {
        setRoleMode("管理员");
    }
    else
    {
        setRoleMode("收银员");
    }
}

void MainWindow::setLoginUser(const UserInfo &user)
{
    QString showName=user.displayName;
    if(showName.isEmpty())
    {
        showName=user.username;
    }

    ui->m_marketLabel->setText("超市收银系统  "+showName+"("+user.role+")");
    ui->label->setText(user.role);

    setRoleMode(user.role);
}

void MainWindow::setRoleMode(const QString &role)
{
    bool isCashier=(role=="收银员");
    bool isAdmin=(role=="管理员" || role=="超级管理员");
    bool canOpenSales=(role=="收银员" || isAdmin);

    int cashierIndex=ui->m_tabs->indexOf(ui->m_cashier);
    int productIndex=ui->m_tabs->indexOf(ui->ProductManagement);
    int salesIndex=ui->m_tabs->indexOf(ui->SalesStatistics);
    int settingIndex=ui->m_tabs->indexOf(ui->Setting);

#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    if(cashierIndex>=0) ui->m_tabs->setTabVisible(cashierIndex,true);
    if(productIndex>=0) ui->m_tabs->setTabVisible(productIndex,isAdmin);
    if(salesIndex>=0) ui->m_tabs->setTabVisible(salesIndex,canOpenSales);
    if(settingIndex>=0) ui->m_tabs->setTabVisible(settingIndex,isAdmin);
#else
    if(cashierIndex>=0) ui->m_tabs->setTabEnabled(cashierIndex,true);
    if(productIndex>=0) ui->m_tabs->setTabEnabled(productIndex,isAdmin);
    if(salesIndex>=0) ui->m_tabs->setTabEnabled(salesIndex,canOpenSales);
    if(settingIndex>=0) ui->m_tabs->setTabEnabled(settingIndex,isAdmin);
#endif

    if(isCashier && cashierIndex>=0)
    {
        ui->m_tabs->setCurrentIndex(cashierIndex);
    }
}
