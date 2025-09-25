#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <QObject>
#include <QRunnable>
#include "aescrypto.h"
#include "codec.h"
#include "tcpsocket.h"

class Communication : public QObject, public QRunnable
{
    Q_OBJECT
public:
    enum KeyLen{L16 = 16, L24 = 24, L32 = 32};
    explicit Communication(Message& msg, QObject *parent = nullptr);
    ~Communication();

    void sendMessage(Message* msg, bool isCrypto = true);
    void parseRecvMessage();

    void handleRsaKeySend(Message* msg);
    //生成对称加密的密钥
    QByteArray generateAesKey(KeyLen len);

    //解析扑克牌并存储
    void parseCards(QByteArray data1,QByteArray data2);

    inline void stopLoop()
    {
        m_stop = true;
    }

protected:
    void run()override;
signals:
    void connectFailed();
    void loginOk();
    void registOk();
    void failMsg(QByteArray msg);
    void playerCount(int count);
    void startGame(QByteArray msg);
    void roomExit(bool flag);
    void someBodyLeaveRoom(int count);
private:
    bool m_stop = false;
    Message m_msg;
    TcpSocket* m_socket = nullptr;
    QByteArray m_aesKey;
    AesCrypto* m_aes = nullptr;
};

#endif // COMMUNICATION_H
