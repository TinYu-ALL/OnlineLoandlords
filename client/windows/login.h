#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>
#include <QLineEdit>
#include "codec.h"

namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

    //数据校验
    bool verifyData(QLineEdit* edit);
    //连接服务器
    void connectServer(Message* msg);

    //保存用户数据到文件
    void saveUserInfo();
    //加载用户数据
    void loadUserInfo();

    void onLogin();
    void onRegister();
    void onNetOk();

private:
    Ui::Login *ui;
    bool m_isConnected = false;
    //保存到文件的密钥
    const QByteArray KEY = "白鸽在梦里安睡，红的绣花，眼泪载满花仓";
};

#endif // LOGIN_H
