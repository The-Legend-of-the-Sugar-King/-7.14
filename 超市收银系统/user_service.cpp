#include "user_service.h"

user_service::user_service() {}

void user_service::warning(QString *error,QString message)
{
    if(error!=nullptr)
    {
        *error=message;
    }
}

QList<UserInfo> user_service::getDefaultUsers()//得到内置账号
{
    QList<UserInfo> users;

    UserInfo u1;
    u1.username="root";
    u1.password="123456";
    u1.role="超级管理员";
    u1.displayName="超级管理员";
    u1.enabled=true;
    users.push_back(u1);

    UserInfo u2;
    u2.username="admin";
    u2.password="123456";
    u2.role="管理员";
    u2.displayName="管理员";
    u2.enabled=true;
    users.push_back(u2);

    UserInfo u3;
    u3.username="cashier";
    u3.password="123456";
    u3.role="收银员";
    u3.displayName="收银员";
    u3.enabled=true;
    users.push_back(u3);

    return users;
}

bool user_service::login(const QString &username,const QString &password,UserInfo *loginUser,QString *error)//登录校验
{
    if(loginUser==nullptr)
    {
        warning(error,"登录缺少关键参数，无法登录");
        return false;
    }

    QString name=username.trimmed();
    QString pwd=password.trimmed();

    if(name.isEmpty())
    {
        warning(error,"用户名不能为空");
        return false;
    }

    if(pwd.isEmpty())
    {
        warning(error,"密码不能为空");
        return false;
    }

    QList<UserInfo> users=getDefaultUsers();
    for(int i=0;i<users.size();i++)
    {
        if(users[i].username==name)
        {
            if(!users[i].enabled)
            {
                warning(error,"账号已被禁用，无法登录");
                return false;
            }

            if(users[i].password!=pwd)
            {
                warning(error,"密码错误");
                return false;
            }

            *loginUser=users[i];
            return true;
        }
    }

    warning(error,"账号不存在");
    return false;
}

bool user_service::hasPermission(const UserInfo &user,const QString &permission)//权限判断
{
    QString role=user.role.trimmed();
    QString p=permission.trimmed();

    if(role=="超级管理员")
    {
        return true;
    }

    if(role=="管理员")
    {
        if(p=="收银台" || p=="商品管理" || p=="销售统计" || p=="操作日志")
        {
            return true;
        }
        return false;
    }

    if(role=="收银员")
    {
        if(p=="收银台" || p=="销售统计")
        {
            return true;
        }
        return false;
    }

    return false;
}
