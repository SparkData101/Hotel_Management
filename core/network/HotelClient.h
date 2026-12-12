#pragma once
#include <QObject>
#include <QTcpSocket>
#include <QString>
#include <QDate>
#include "../data/Booking.h"
#include <QByteArray>

class HotelClient : public QObject {
    Q_OBJECT
public:
    explicit HotelClient(QObject *parent = nullptr);
    void sendBookingCreated(int roomId, const QString& guestName, double totalPrice, const QString& passportSeries, const QString& passportNumber, const QString& phone, const QDate& checkIn, const QDate& checkOut, const QVector<Service> &services = {});
    void sendAllBookings(const QVector<Booking> &bookings);
signals:
    void serverResponse(const QString &reply);
    void connected();
    void offlineError();

private:
    QTcpSocket *m_socket = nullptr;
    QByteArray  m_pendingMessage;
};