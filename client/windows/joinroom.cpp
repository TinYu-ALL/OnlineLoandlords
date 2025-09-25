#include "joinroom.h"
#include "codec.h"
#include "datamanager.h"
#include "ui_joinroom.h"

JoinRoom::JoinRoom(DialogType type, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::JoinRoom)
{
    ui->setupUi(this);

    ui->joinRoomBtn->setFixedSize(100,45);
    ui->joinRoomBtn->setImage(":/images/addRoom-normal.png",":/images/addRoom-hover.png",
                              ":/images/addRoom-pressed.png",":/images/addRoom-disable.png");
    ui->joinRoomBtn->setBtnDisable(true);

    int index = type == DialogType::Manual ? 0 : 1;
    const QString edit[] = {
        ":/images/info1.png",
        ":/images/info2.png"
    };
    ui->labelInformation->setPixmap(QPixmap(edit[index]));
    ui->stackedWidget->setCurrentIndex(index);
    setFixedSize(300,180);

    Communication* comm = DataManager::getData()->getCommunication();
    connect(comm,&Communication::roomExit,this,[=](bool flag){
        if(flag)
        {
            ui->joinRoomBtn->setBtnDisable(false);
        }
        else
        {
            ui->joinRoomBtn->setBtnDisable(true);
        }
    });

    connect(ui->createRoomBtn,&QPushButton::clicked,this,&JoinRoom::joinRoom);
    connect(ui->searchRoomBtn,&QPushButton::clicked,this,&JoinRoom::searchRoom);
    connect(ui->joinRoomBtn,&QPushButton::clicked,this,&JoinRoom::joinRoom);
}

JoinRoom::~JoinRoom()
{
    delete ui;
}

void JoinRoom::searchRoom()
{
    handleMsg(RequestCode::SearchRoom);
}

void JoinRoom::joinRoom()
{
    handleMsg(RequestCode::ManualRoom);
    DataManager::getData()->setRoomMode(DataManager::Manual);
    accept();
}

void JoinRoom::handleMsg(RequestCode code)
{
    Message msg;
    msg.userName = DataManager::getData()->getUserName();
    msg.roomName = ui->roomName->text().toUtf8();
    msg.reqcode = code;
    DataManager::getData()->getCommunication()->sendMessage(&msg);
}
