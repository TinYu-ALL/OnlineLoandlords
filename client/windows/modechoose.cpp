#include "modechoose.h"
#include "codec.h"
#include "datamanager.h"
#include "gamepannel.h"
#include "joinroom.h"
#include "ui_modechoose.h"

ModeChoose::ModeChoose(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ModeChoose)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    ui->information->setVisible(false);

    Communication* comm = DataManager::getData()->getCommunication();
    connect(comm,&Communication::playerCount,this,[=](int count){
        qDebug()<<"加入房间了";
        showInfo(count);
        ui->information->setVisible(true);
    });
    //开始游戏 触发一次后断开（继续游戏）
    connect(comm,&Communication::startGame,this,[=](QByteArray data){
        //处理游戏界面
        this->hide();
        GamePanel* pannel = new GamePanel;
        //关闭游戏界面就切回选择界面
        connect(pannel,&GamePanel::closePannel,this,&ModeChoose::show);
        pannel->show();
        //游戏初始化
        pannel->initGamePannel(data);
        //断开这个信号槽
        disconnect(comm,&Communication::startGame,this,nullptr);
    });
    //有人退出游戏
    connect(comm,&Communication::someBodyLeaveRoom,this,&ModeChoose::showInfo);

    connect(ui->stackedWidget,&QStackedWidget::currentChanged,this,[=](int index){
        if(index == 0)
        {
            ui->information->setVisible(false);
        }
    });

    connect(ui->signalBtn,&QPushButton::clicked,this,[=](){
        GamePanel* game = new GamePanel;
        connect(game,&GamePanel::closePannel,this,&ModeChoose::show);
        game->show();
        hide();
        DataManager::getData()->setGameMode(DataManager::Signal);
    });

    connect(ui->netBtn,&QPushButton::clicked,this,[=](){
        ui->stackedWidget->setCurrentIndex(1);
        DataManager::getData()->setGameMode(DataManager::Network);
    });

    //点击房间
    connect(ui->autoBtn,&QPushButton::clicked,this,[=](){
        Message msg;
        msg.userName = DataManager::getData()->getUserName();
        msg.reqcode = RequestCode::AutoRoom;
        DataManager::getData()->getCommunication()->sendMessage(&msg);
        DataManager::getData()->setRoomMode(DataManager::Auto);
    });
    //弹窗
    connect(ui->manualBtn,&QPushButton::clicked,this,[=](){
        JoinRoom jr(DialogType::Manual);
        jr.setWindowTitle("创建房间");
        jr.exec();
    });
    connect(ui->searchBtn,&QPushButton::clicked,this,[=](){
        JoinRoom jr(DialogType::Search);
        jr.setWindowTitle("搜索房间");
        jr.exec();
    });
}

ModeChoose::~ModeChoose()
{
    delete ui;
}

void ModeChoose::showInfo(int count)
{
    QString text = QString("当前【%1】房间有 %2 人，正在等待其他玩家加入...")
                       .arg(DataManager::getData()->getRoomName().data())
                       .arg(count);
    ui->information->setText(text);
}

void ModeChoose::closeEvent(QCloseEvent *ev)
{
    if(ui->stackedWidget->currentIndex() == 1)
    {
        ui->stackedWidget->setCurrentIndex(0);
        ev->ignore();
    }
    else
    {
        ev->accept();
        Message msg;
        msg.reqcode = RequestCode::GoodBye;
        msg.userName = DataManager::getData()->getUserName();
        DataManager::getData()->getCommunication()->sendMessage(&msg);
        DataManager::getData()->getCommunication()->stopLoop();
    }
}
