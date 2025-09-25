#ifndef TASKQUEUE_H
#define TASKQUEUE_H

#include "cards.h"
#include <QObject>
#include <QQueue>
#include <QMutex>
#include <QWaitCondition>

struct Task
{
    int bet;
    Cards cards;
};

//饿汉模式
class TaskQueue : public QObject
{
    Q_OBJECT
public:
    TaskQueue(const TaskQueue& t) = delete;
    TaskQueue& operator=(const TaskQueue& t) = delete;
    static TaskQueue* getInstance();

    //添加任务
    void addTask(Task& task);
    //取出任务
    Task takeTask();
    //得到任务数量
    int taskSize();
    //清空任务队列
    void taskClear();

private:
    explicit TaskQueue(QObject *parent = nullptr);

private:
    static TaskQueue m_taskQ;
    QQueue<Task> m_queue;
    QMutex m_mutex;
    QWaitCondition m_condition;
signals:
};

#endif // TASKQUEUE_H
