#include "HotelClient.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

HotelClient::HotelClient(QObject *parent) : QObject(parent){
    m_socket = new QTcpSocket(this);

    connect(m_socket, &QTcpSocket::connected, this, [this](){
        qDebug() << "Клиент подключился к серверу 127.0.0.1:12345";
        if (!m_pendingMessage.isEmpty()){
            m_socket->write(m_pendingMessage);
            m_socket->flush();
            m_pendingMessage.clear();
        }
        emit connected();
    });

    connect(m_socket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError){
        qWarning() << "Ошибка подключения к серверу:" << m_socket->errorString();
        emit serverResponse("OFFLINE");
        emit offlineError();
    });

    connect(m_socket, &QTcpSocket::readyRead, this, [this](){
        QByteArray data = m_socket->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject() && doc.object()["status"].toString() == "ok") {
            qDebug() << "Подтверждение от сервера:" << doc.object()["message"].toString();
            emit serverResponse("OK");
        }
        else {
            emit serverResponse("ERROR");
        }
    });

}

void HotelClient::sendBookingCreated(int roomId, const QString& guestName, double totalPrice, const QString& passportSeries, const QString& passportNumber, const QString& phone, const QDate& checkIn, const QDate& checkOut, const QVector<Service> &services) {
    QJsonObject req;
    req["action"] = "createBooking";
    req["roomId"] = roomId;
    req["guestName"] = guestName;
    req["passportSeries"] = passportSeries;
    req["passportNumber"] = passportNumber;
    req["phone"] = phone;
    req["checkIn"] = checkIn.toString(Qt::ISODate);
    req["checkOut"] = checkOut.toString(Qt::ISODate);
    req["totalPrice"] = totalPrice;

    QString srv;

    for (const Service &s : services) {
        if (!srv.isEmpty()){
            srv += "; ";
        }
        srv += s.name;
    }
    req["services"] = srv;

    QByteArray json = QJsonDocument(req).toJson();

    if (m_socket->state() == QAbstractSocket::ConnectedState){
        m_socket->write(json);
        m_socket->flush();
    }
    else{
        m_pendingMessage = json;
        m_socket->connectToHost("127.0.0.1", 12345);
    }
}

void HotelClient::sendAllBookings(const QVector<Booking> &bookings){
    QJsonArray arr;
    for (const Booking &b : bookings){
        QJsonObject obj;
        obj["id"] = b.id;
        obj["roomId"] = b.roomId;
        obj["roomNumber"] = b.roomNumber;
        obj["guestName"] = b.guestName;
        obj["passportSeries"] = b.passportSeries;
        obj["passportNumber"] = b.passportNumber;
        obj["phone"] = b.phone;
        obj["checkIn"] = b.checkIn.toString(Qt::ISODate);
        obj["checkOut"] = b.checkOut.toString(Qt::ISODate);
        obj["totalPrice"] = b.totalPrice;
        obj["status"] = b.status;

        QString srv;
        for (const Service &s : b.services) {
            if (!srv.isEmpty()){
                srv += "; ";
            }
            srv += s.name;
        }
        obj["services"] = srv;

        arr.append(obj);
    }

    QJsonObject req;
    req["action"] = "syncBookings";
    req["bookings"] = arr;

    QByteArray json = QJsonDocument(req).toJson();

    if (m_socket->state() == QAbstractSocket::ConnectedState){
        m_socket->write(json);
        m_socket->flush();
    }
    else{
        m_pendingMessage = json;
        m_socket->connectToHost("127.0.0.1", 12345);
    }
}