#include "HotelServer.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "database/DatabaseManager.h"

HotelServer::HotelServer(QObject *parent) : QObject(parent){
    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection, this, &HotelServer::onNewConnection);

    m_manager = new BookingManager(this);
    m_manager->addRoom({1, "Эконом",   1, 20, 5, 2000.0});
    m_manager->addRoom({2, "Стандарт", 2, 10, 20, 3000.0});
    m_manager->addRoom({3, "Люкс",     2, 5, 10, 5000.0});

    QVector<Booking> savedBookings = DatabaseManager::instance().loadBookings();
    m_manager->setBookings(savedBookings);
    qDebug() << "Сервер загрузил" << savedBookings.size() << "броней из БД.";
}

bool HotelServer::start(quint16 port){
    return m_server->listen(QHostAddress::Any, port);
}

void HotelServer::onNewConnection(){
    QTcpSocket *clientSocket = m_server->nextPendingConnection();
    qDebug() << "Подключился новый клиент:" << clientSocket->peerAddress().toString();
    connect(clientSocket, &QTcpSocket::readyRead, this, &HotelServer::onReadyRead);
    connect(clientSocket, &QTcpSocket::disconnected, this, &HotelServer::onClientDisconnected);
}

void HotelServer::onReadyRead(){
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) return;

    QByteArray data = clientSocket->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject req = doc.object();
    QString action = req["action"].toString();

    if (action == "createBooking"){
        int roomId = req["roomId"].toInt();
        QString guest = req["guestName"].toString();
        QString series = req["passportSeries"].toString();
        QString number = req["passportNumber"].toString();
        QString phone = req["phone"].toString();
        QDate in = QDate::fromString(req["checkIn"].toString(), Qt::ISODate);
        QDate out = QDate::fromString(req["checkOut"].toString(), Qt::ISODate);

        QVector<Service> services;
        QString srv = req["services"].toString();
        if (!srv.isEmpty()) {
            Service s;
            s.name = srv;
            services.append(s);
        }

        int id = m_manager->createBooking(roomId, guest, series, number, phone, in, out, services);

        QJsonObject resp;
        if (id != -1){
            resp["status"] = "ok";
            resp["bookingId"] = id;
            resp["message"] = "Бронь #" + QString::number(id) + " сохранена на сервере";

            // Сохранение новой брони и гостя в БД сервера
            for (const Booking &b : m_manager->getBookings()){
                if (b.id == id){
                    DatabaseManager::instance().saveBooking(b);
                    DatabaseManager::instance().saveGuest({0, guest, series, number, phone, {}, 1});
                    break;
                }
            }

            qDebug() << "Создана и сохранена в БД сервера бронь #" << id << "для" << guest;
        }
        else{
            resp["status"] = "error";
            resp["message"] = "Номер занят на эти даты";
        }
        clientSocket->write(QJsonDocument(resp).toJson());
    }
    // Синхронизация всех броней от клиента при подключении
    else if (action == "syncBookings"){
        QJsonArray arr = req["bookings"].toArray();
        QVector<Booking> newBookings;

        for (const QJsonValue &val : arr){
            QJsonObject obj = val.toObject();
            Booking b;
            b.id = obj["id"].toInt();
            b.roomId = obj["roomId"].toInt();
            b.roomNumber = obj["roomNumber"].toInt();
            b.guestName = obj["guestName"].toString();
            b.passportSeries = obj["passportSeries"].toString();
            b.passportNumber = obj["passportNumber"].toString();
            b.phone = obj["phone"].toString();
            b.checkIn = QDate::fromString(obj["checkIn"].toString(), Qt::ISODate);
            b.checkOut = QDate::fromString(obj["checkOut"].toString(), Qt::ISODate);
            b.totalPrice = obj["totalPrice"].toDouble();
            b.status = obj["status"].toString();

            QString srv = obj["services"].toString();
            if (!srv.isEmpty()) {
                Service s;
                s.name = srv;
                b.services.append(s);
            }
            newBookings.append(b);
        }

        m_manager->setBookings(newBookings);
        for (const Booking &b : newBookings){
            DatabaseManager::instance().saveBooking(b);
        }

        qDebug() << "Сервер синхронизирован. Получено броней:" << newBookings.size();

        QJsonObject resp;
        resp["status"] = "ok";
        resp["message"] = "Синхронизация завершена";
        clientSocket->write(QJsonDocument(resp).toJson());
    }
}

void HotelServer::onClientDisconnected(){
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (clientSocket){
        qDebug() << "Клиент отключился.";
        clientSocket->deleteLater();
    }
}