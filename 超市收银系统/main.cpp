#include "mainwindow.h"
#include "maincontroller.h"
#include "market_service.h"
#include "logindialog.h"
#include "user_service.h"
#include "mysql.h"
#include <QApplication>
#include <QByteArray>
#include <QDialog>
#include <cstring>
#include <iostream>

//程序入口
int main(int argc, char *argv[])
{
    for (int i = 1; i < argc; ++i)
    {
        if (std::strcmp(argv[i], "--connection-test") == 0)
        {
            MySQL mysql;
            QString error;
            if (!mysql.init(&error))
            {
                const QByteArray message = error.toLocal8Bit();
                std::cerr << "connection-test failed: " << message.constData() << std::endl;
                return 1;
            }
            return 0;
        }
    }

    QApplication a(argc, argv);

    LoginDialog loginDialog;
    user_service userService;
    UserInfo loginUser;

    QObject::connect(&loginDialog, &LoginDialog::SIG_LoginCommit,&loginDialog,

                     [&loginDialog,&userService,&loginUser](QString username, QString password)
                     {
                         QString error;
                         if(userService.login(username,password,&loginUser,&error))
                         {
                             loginDialog.accept();
                             return;
                         }

                         loginDialog.showErrorTips(error);
                     });


    QObject::connect(&loginDialog, &LoginDialog::SIG_RegisterCommit,&loginDialog,

                     [&loginDialog](QString username, QString tel, QString password)
                     {
                         Q_UNUSED(username)
                         Q_UNUSED(tel)
                         Q_UNUSED(password)
                         loginDialog.showErrorTips("当前版本未启用账号保存，请使用内置账号登录");
                     });

    QObject::connect(&loginDialog, &LoginDialog::SIG_CloseLoginDialog, &loginDialog,
                     [&loginDialog]()
                     {
                         loginDialog.reject();
                     });

    if (loginDialog.exec() != QDialog::Accepted)
    {
        return 0;
    }

    MainWindow w;
    market_service service(&w,loginUser);
    MainController controller(&w,&service);
    service.init();

    w.show();

    return a.exec();
}
