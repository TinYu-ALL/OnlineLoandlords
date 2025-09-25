#include "login.h"
#include "communication.h"
#include "datamanager.h"
#include "ui_login.h"
#include "modechoose.h"

#include <QCryptographicHash>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QThreadPool>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>

Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->homeBtn,&QPushButton::clicked,this,[=](){
        ui->stackedWidget->setCurrentIndex(0);
    });
    connect(ui->regbtn,&QPushButton::clicked,this,[=](){
        ui->stackedWidget->setCurrentIndex(1);
    });
    connect(ui->netSetBtn,&QPushButton::clicked,this,[=](){
        ui->stackedWidget->setCurrentIndex(2);
    });

    //数据校验
    //用户名
    QRegularExpression exp("^[a-zA-Z0-9_]{3,16}$");
    QRegularExpressionValidator *val1 = new QRegularExpressionValidator(exp,this);
    ui->userName->setValidator(val1);
    ui->regUserName->setValidator(val1);

    //密码    至少一个小写大写数字特殊字符  （4-12）
    exp.setPattern("^(?=.*[A-Z])(?=.*[a-z])(?=.*\\d)(?=.*[^a-zA-Z0-9]).{4,20}$");
    QRegularExpressionValidator *val2 = new QRegularExpressionValidator(exp,this);
    ui->password->setValidator(val2);
    ui->regPassword->setValidator(val2);

    //手机号   1开头11位
    exp.setPattern("^1[3456789]\\d.{9}$");
    QRegularExpressionValidator *val3 = new QRegularExpressionValidator(exp,this);
    ui->phone->setValidator(val3);

    //ip(0.0.0.0-255.255.255.255)    1位：[0-9] 2位：[1-9][0-9]
    //      3位：1[0-9][0-9]    2[0-4][0-9] 25[0-5]
    exp.setPattern("^((\\d|[1-9]\\d|1\\d\\d|2[0-4]\\d|25[0-5])\\.){3}(\\d|[1-9]\\d|1\\d\\d|2[0-4]\\d|25[0-5])$");
    QRegularExpressionValidator *val4 = new QRegularExpressionValidator(exp,this);
    ui->ipAddress->setValidator(val4);

    //port(0-65535) 0-9999 | 10000-59999 | 60000-64999 | 65000-65499 |65500-65529 |65530-65535
    exp.setPattern("^((0|[1-9]\\d{0,3})|([1-5]\\d{4})|(6[0-4]\\d{3})|(65[0-4]\\d{2})|(655[0-2]\\d)|(6553[0-5]))$");
    QRegularExpressionValidator *val5 = new QRegularExpressionValidator(exp,this);
    ui->port->setValidator(val5);

    connect(ui->logBtn,&QPushButton::clicked,this,&Login::onLogin);
    connect(ui->regBtn,&QPushButton::clicked,this,&Login::onRegister);
    connect(ui->netOkBtn,&QPushButton::clicked,this,&Login::onNetOk);

    //设置线程池里面的最大线程数量
    QThreadPool::globalInstance()->setMaxThreadCount(8);

    // test
    // ui->userName->setText("xiao");
    // ui->password->setText("1Aa?");

    loadUserInfo();
}

Login::~Login()
{
    delete ui;
}

bool Login::verifyData(QLineEdit *edit)
{
    if(edit->hasAcceptableInput() == false)
    {
        edit->setStyleSheet("border:2px solid red;");
        return false;
    }
    else
    {
        edit->setStyleSheet("none");
        return true;
    }
}

void Login::connectServer(Message* msg)
{
    if(!m_isConnected)
    {
        //建立连接
        Communication* task = new Communication(*msg);
        connect(task,&Communication::connectFailed,this,[=](){
            QMessageBox::critical(this,"连接服务器","连接服务器失败");
            m_isConnected = false;
        });
        connect(task,&Communication::loginOk,this,[=](){
            //将用户名保存到单例对象
            DataManager::getData()->setUserName(ui->userName->text().toUtf8());
            //是否将用户名密码保存到磁盘
            saveUserInfo();
            //选择模式 单机，联机
            ModeChoose* mode = new ModeChoose;
            mode->show();
            accept();
        });
        connect(task,&Communication::registOk,this,[=](){
            ui->stackedWidget->setCurrentIndex(0);
        });
        connect(task,&Communication::failMsg,this,[=](QByteArray msg){
            QMessageBox::critical(this,"ERROR",msg);
        });
        m_isConnected = true;
        QThreadPool::globalInstance()->start(task);
        DataManager::getData()->setCommunication(task);
    }
    else
    {
        //和服务器通信    需要单例来管理全局的通信任务
        DataManager::getData()->getCommunication()->sendMessage(msg);
    }
}

void Login::saveUserInfo()
{
    if(ui->savePassword->isChecked())
    {
        //记住密码
        QJsonObject obj;
        obj.insert("user",ui->userName->text());
        obj.insert("passwd",ui->password->text());
        QJsonDocument doc(obj);
        QByteArray json = doc.toJson();
        //aes加密
        AesCrypto aes(AesCrypto::AES_CTR_128,KEY.left(16));
        json = aes.encrypt(json);
        QFile file("saveUserInfo.yes");
        file.open(QFile::WriteOnly);
        file.write(json);
        file.close();
    }
    else
    {
        QFile file("saveUserInfo.yes");
        file.remove();
    }
}

void Login::loadUserInfo()
{
    QFile file("saveUserInfo.yes");
    if(file.open(QFile::ReadOnly))
    {
        QByteArray data = file.readAll();
        //解密
        AesCrypto aes(AesCrypto::AES_CTR_128,KEY.left(16));
        data = aes.encrypt(data);
        QJsonDocument doc = QJsonDocument::fromJson(data);
        QJsonObject obj = doc.object();
        QString name = obj.value("user").toString();
        QString passwd = obj.value("passwd").toString();
        ui->userName->setText(name);
        ui->password->setText(passwd);
        ui->savePassword->setChecked(true);
    }
    else
    {
        ui->savePassword->setChecked(false);
    }
}

void Login::onLogin()
{
    bool flag1 = verifyData(ui->userName);
    bool flag2 = verifyData(ui->password);
    if(flag1 && flag2)
    {
        Message msg;
        msg.userName = ui->userName->text().toUtf8();
        msg.reqcode = RequestCode::UserLogin;
        //哈希
        QByteArray pwd = ui->password->text().toUtf8();
        pwd = QCryptographicHash::hash(pwd,QCryptographicHash::Sha256).toHex();
        msg.data1 = pwd;
        //连接服务器
        connectServer(&msg);
    }

}

void Login::onRegister()
{
    bool flag1 = verifyData(ui->regUserName);
    bool flag2 = verifyData(ui->regPassword);
    bool flag3 = verifyData(ui->phone);
    if(flag1 && flag2 && flag3)
    {
        Message msg;
        msg.userName = ui->regUserName->text().toUtf8();
        msg.reqcode = RequestCode::Register;
        //哈希
        QByteArray pwd = ui->regPassword->text().toUtf8();
        pwd = QCryptographicHash::hash(pwd,QCryptographicHash::Sha256).toHex();
        msg.data1 = pwd;
        msg.data2 = ui->phone->text().toUtf8();
        //连接服务器
        connectServer(&msg);
    }
}

void Login::onNetOk()
{
    bool flag1 = verifyData(ui->ipAddress);
    bool flag2 = verifyData(ui->port);
    if(flag1 && flag2)
    {
        DataManager* instance = DataManager::getData();
        instance->setIp(ui->ipAddress->text().toUtf8());
        instance->setPort(ui->port->text().toUtf8());
    }
}
