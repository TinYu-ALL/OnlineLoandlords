#include "taskqueue.h"
#include <qdebug.h>

TaskQueue TaskQueue::m_taskQ;
TaskQueue::TaskQueue(QObject *parent)
    : QObject{parent}
{}

TaskQueue *TaskQueue::getInstance()
{
    return &m_taskQ;
}

void TaskQueue::addTask(Task &task)
{
    m_mutex.lock();
    m_queue.enqueue(task);
    qDebug() << "任务入队, 当前队列大小:" << m_queue.size();
    m_mutex.unlock();
    m_condition.wakeAll();
}

Task TaskQueue::takeTask()
{
    Task t;
    m_mutex.lock();
    qDebug() << "进入 takeTask, 队列大小:" << m_queue.size();
    while(1)
    {
        if(m_queue.size() > 0)
        {
            t = m_queue.dequeue();
            break;
        }
        else
        {
            m_condition.wait(&m_mutex);
        }
    }
    m_mutex.unlock();
    return t;
}

int TaskQueue::taskSize()
{
    m_mutex.lock();
    int size = m_queue.size();
    m_mutex.unlock();
    return size;
}

void TaskQueue::taskClear()
{
    m_mutex.lock();
    m_queue.clear();
    m_mutex.unlock();
}
