#include "market_service.h"
#include "mainwindow.h"
#include "user_service.h"
#include <QMessageBox>
//显示账号信息 m_dataPersist
void market_service::onShowAccounts()
{
    if(!hasCurrentPermission("账号管理"))
    {
        return;
    }

    if(m_users.isEmpty())
    {
        user_service service;
        m_users=service.getDefaultUsers();
    }

    m_view->updateEmployeeTable(m_users);
}

//显示操作日志
void market_service::onShowLogs()
{
    if(!hasCurrentPermission("操作日志"))
    {
        return;
    }

    m_view->updateLogTable(m_logs);
}

//新增员工账号
void market_service::onAddAccount(const QString &accountId,const QString &displayName,const QString &password,const QString &role,const QString &operation)
{
    if(!hasCurrentPermission("账号管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能新增员工账号");
        return;
    }

    QString id=accountId.trimmed();
    QString name=displayName.trimmed();
    QString pwd=password.trimmed();
    QString userRole=role.trimmed();
    QString action=operation.trimmed();

    if(id.isEmpty() || name.isEmpty() || pwd.isEmpty())
    {
        QMessageBox::warning(m_view,"新增失败","账号、姓名和密码不能为空");
        return;
    }

    if(userRole!="管理员" && userRole!="收银员")
    {
        QMessageBox::warning(m_view,"新增失败","新员工角色只能是管理员或收银员");
        return;
    }

    bool enabled=true;
    if(action=="启用账号")
    {
        enabled=true;
    }
    else if(action=="禁用账号")
    {
        enabled=false;
    }
    else
    {
        QMessageBox::warning(m_view,"新增失败","账号状态错误");
        return;
    }

    if(m_users.isEmpty())
    {
        user_service service;
        m_users=service.getDefaultUsers();
    }

    for(int i=0;i<m_users.size();i++)
    {
        if(m_users[i].username==id)
        {
            QMessageBox::warning(m_view,"新增失败","账号已经存在");
            return;
        }
    }

    UserInfo user;
    user.username=id;
    user.password=pwd;
    user.displayName=name;
    user.role=userRole;
    user.enabled=enabled;
    m_users.push_back(user);

    QString detail="角色"+userRole+"，状态"+(enabled ? "启用" : "禁用");
    addLog("账号管理","新增账号",id,name,detail,"成功");
    onShowAccounts();
}

//编辑账号
void market_service::onEditAccount(const QString &accountId)
{
    if(!hasCurrentPermission("账号管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能编辑账号信息");
        return;
    }

    QString id=accountId.trimmed();
    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"编辑失败","请先选择账号");
        return;
    }

    for(int i=0;i<m_users.size();i++)
    {
        if(m_users[i].username==id)
        {
            m_view->setEmployeeEditMode(id);
            return;
        }
    }

    QMessageBox::warning(m_view,"编辑失败","未找到需要编辑的账号");
}

//确认账号修改
void market_service::onConfirmAccount(const QString &accountId,const QString &displayName,const QString &password,const QString &operation)
{
    if(!hasCurrentPermission("账号管理"))
    {
        QMessageBox::warning(m_view,"权限不足","当前账号不能修改账号信息");
        return;
    }

    QString id=accountId.trimmed();
    QString name=displayName.trimmed();
    QString pwd=password.trimmed();
    QString action=operation.trimmed();

    if(id.isEmpty())
    {
        QMessageBox::warning(m_view,"确认失败","请先选择账号");
        return;
    }

    if(name.isEmpty())
    {
        QMessageBox::warning(m_view,"确认失败","账号姓名不能为空");
        return;
    }

    bool enabled=true;
    if(action=="启用账号")
    {
        enabled=true;
    }
    else if(action=="禁用账号")
    {
        enabled=false;
    }
    else
    {
        QMessageBox::warning(m_view,"确认失败","账号状态错误");
        return;
    }

    if(id==m_currentUser.username && enabled==false)
    {
        QMessageBox::warning(m_view,"确认失败","不能禁用当前登录账号");
        return;
    }

    for(int i=0;i<m_users.size();i++)
    {
        if(m_users[i].username==id)
        {
            m_users[i].displayName=name;
            if(!pwd.isEmpty() && pwd!="******")
            {
                m_users[i].password=pwd;
            }
            m_users[i].enabled=enabled;

            if(id==m_currentUser.username)
            {
                m_currentUser=m_users[i];
                m_view->setLoginUser(m_currentUser);
            }

            QString detail="姓名"+name+"，状态"+(enabled ? "启用" : "禁用");
            if(!pwd.isEmpty() && pwd!="******")
            {
                detail=detail+"，已修改密码";
            }
            addLog("账号管理","确认修改",id,name,detail,"成功");
            onShowAccounts();
            return;
        }
    }

    QMessageBox::warning(m_view,"确认失败","未找到需要修改的账号");
}

//处理角色切换请求
void market_service::onRoleChanged(bool adminMode)
{
    Q_UNUSED(adminMode)
    QMessageBox::warning(m_view,"权限提示","当前角色由登录账号决定，不能在主界面切换");
    m_view->setLoginUser(m_currentUser);
}
