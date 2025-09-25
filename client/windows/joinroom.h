#ifndef JOINROOM_H
#define JOINROOM_H

#include "information.pb.h"
#include <QDialog>

namespace Ui {
class JoinRoom;
}

//决定弹什么窗口
enum class DialogType:char{Manual,Search};
class JoinRoom : public QDialog
{
    Q_OBJECT

public:
    explicit JoinRoom(DialogType type, QWidget *parent = nullptr);
    ~JoinRoom();

    void searchRoom();
    void joinRoom();

private:
    void handleMsg(RequestCode code);
private:
    Ui::JoinRoom *ui;
};

#endif // JOINROOM_H
