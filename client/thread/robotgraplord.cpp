#include "robotgraplord.h"

#include <QThreadPool>
#include <QTimer>

RobotGraplord::RobotGraplord(Robot *robot, QObject *parent)
    : QObject{parent}, QRunnable()
{
    m_player = robot;
    QRunnable::setAutoDelete(true);
}

// void RobotGraplord::work()
// {
//     QTimer::singleShot(2000,this,[=](){
//         m_player->thinkCallLord();
//         emit finish();
//     });
// }

void RobotGraplord::run()
{
    QThread::msleep(2000);
    m_player->thinkCallLord();
}

