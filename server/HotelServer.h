#pragma once
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include "services/BookingManager.h"

class HotelServer : public QObject {
    Q_OBJECT
public:
    HotelServer(QObject *parent = nullptr);
    bool start(quint16 port = 12345);

private slots:
    void onNewConnection();
    void onReadyRead();
    void onClientDisconnected();

private:
    QTcpServer *m_server = nullptr;
    BookingManager *m_manager;
};