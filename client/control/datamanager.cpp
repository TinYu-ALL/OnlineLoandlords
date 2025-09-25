#include "datamanager.h"

DataManager* DataManager::m_data = new DataManager;

DataManager *DataManager::getData()
{
    return m_data;
}

void DataManager::setUserName(QByteArray name)
{
    m_userName = name;
}

void DataManager::setIp(QByteArray ip)
{
    m_ip = ip;
}

void DataManager::setPort(QByteArray port)
{
    m_port = port;
}

void DataManager::setCommunication(Communication* comm)
{
    m_commun = comm;
}

void DataManager::setRoomName(QByteArray roomName)
{
    m_roomName = roomName;
}

void DataManager::setCards(Cards cards, Cards lastCards)
{
    m_cards = cards;
    m_lastCards = lastCards;
}

void DataManager::setGameMode(GameMode mode)
{
    m_mode = mode;
}

void DataManager::setRoomMode(RoomMode mode)
{
    m_roomMode = mode;
}

QByteArray DataManager::getUserName()
{
    return m_userName;
}

QByteArray DataManager::getIp()
{
    return m_ip;
}

QByteArray DataManager::getPort()
{
    return m_port;
}

Communication* DataManager::getCommunication()
{
    return m_commun;
}

QByteArray DataManager::getRoomName()
{
    return m_roomName;
}

Cards DataManager::getCards()
{
    return m_cards;
}

Cards DataManager::getLastThreeCards()
{
    return m_lastCards;
}

bool DataManager::isManualMode()
{
    return m_roomMode == RoomMode::Manual ? true : false;
}

DataManager::GameMode DataManager::getGameMode()
{
    return m_mode;
}
