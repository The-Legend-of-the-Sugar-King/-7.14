#ifndef MAINCONTROLLER_H
#define MAINCONTROLLER_H

class MainWindow;
class market_service;

//主控制器
//只负责连接前端信号和业务槽函数
class MainController
{
public:
    MainController(MainWindow *view,market_service *service);

private:
    void connectSignals();

    MainWindow *m_view;//主界面
    market_service *m_service;//业务服务
};

#endif // MAINCONTROLLER_H
