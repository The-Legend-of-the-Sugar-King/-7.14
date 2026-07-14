#include<QString>
#include<QList>
#include "data_struct.h"

#ifndef USER_SERVICE_H
#define USER_SERVICE_H

//这个类专门进行账号和权限判断
class user_service
{
public:
    user_service();

    bool login(const QString &username,const QString &password,UserInfo *loginUser,QString *error = nullptr);//登录校验
    bool hasPermission(const UserInfo &user,const QString &permission);//权限判断
    QList<UserInfo> getDefaultUsers();//得到内置账号

private:
    void warning(QString *error,QString message);
};

#endif // USER_SERVICE_H
