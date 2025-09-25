#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "cards.h"
#include "codec.h"
#include "communication.h"
#include <QByteArray>


//饿汉模式
class DataManager
{
public:
    enum GameMode{Signal,Network};
    enum RoomMode{Auto,Manual};
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;
    static DataManager* getData();

    void setUserName(QByteArray name);
    void setIp(QByteArray ip);
    void setPort(QByteArray port);
    void setCommunication(Communication* comm);
    void setRoomName(QByteArray roomName);
    void setCards(Cards cards,Cards lastCards);
    void setGameMode(GameMode mode);
    void setRoomMode(RoomMode mode);

    QByteArray getUserName();
    QByteArray getIp();
    QByteArray getPort();
    Communication* getCommunication();
    QByteArray getRoomName();
    Cards getCards();
    Cards getLastThreeCards();
    GameMode getGameMode();
    bool isManualMode();
private:
    DataManager() = default;
    static DataManager* m_data;

    QByteArray m_userName;
    QByteArray m_ip = "192.168.88.128";
    QByteArray m_port = "10000";
    Communication* m_commun;
    QByteArray m_roomName;
    Cards m_cards;
    Cards m_lastCards;
    GameMode m_mode;
    RoomMode m_roomMode;
};

#endif // DATAMANAGER_H
