#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DatabaseManager& DatabaseManager::instance(){
    static DatabaseManager manager;
    return manager;
}

DatabaseManager::~DatabaseManager(){close();}

bool DatabaseManager::open(const QString& path){
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        qCritical() << "Ошибка БД:" << m_db.lastError().text();
        return false;
    }
    // Создаёт «исполнителя» SQL-команд
    QSqlQuery query(m_db);

    query.exec("CREATE TABLE IF NOT EXISTS bookings ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "roomId INTEGER, "
               "roomNumber INTEGER, "
               "guestName TEXT, "
               "passportSeries TEXT, "
               "passportNumber TEXT, "
               "phone TEXT, "
               "checkIn TEXT, "
               "checkOut TEXT, "
               "services TEXT, "
               "totalPrice REAL, "
               "status TEXT)");

    query.exec("CREATE TABLE IF NOT EXISTS guests ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "fullName TEXT, "
               "passportSeries TEXT, "
               "passportNumber TEXT, "
               "phone TEXT)");

    qDebug() << "База данных открыта";
    return true;
}

void DatabaseManager::close(){
    if (m_db.isOpen()) m_db.close();
    // Удаляет зарегистрированное соединение из внутреннего списка библиотеки
    QSqlDatabase::removeDatabase(m_db.connectionName());
    qDebug() << "База данных закрыта";
}

bool DatabaseManager::updateBookingStatus(int bookingId, const QString& status){
    QSqlQuery query(m_db);
    query.prepare("UPDATE bookings SET status = :status WHERE id = :id");
    query.bindValue(":status", status);
    query.bindValue(":id", bookingId);
    if (!query.exec()) {
        qWarning() << "Ошибка обновления статуса брони:" << query.lastError().text();
        return false;
    }
    if (query.numRowsAffected() == 0){
        qWarning() << "Бронь с id" << bookingId << "не найдена в БД";
        return false;
    }
    return true;
}


bool DatabaseManager::saveBooking(const Booking& booking){

    QString services;
    for (const Service& s : booking.services){
        if (!services.isEmpty()) {
            services += "; ";
        }
        services += s.name;
    }

    QSqlQuery query(m_db);
    query.prepare("INSERT OR REPLACE INTO bookings ""(id, roomId, roomNumber, guestName, passportSeries, passportNumber, phone, checkIn, checkOut, services, totalPrice, status) ""VALUES (:id, :roomId, :roomNumber, :guestName, :series, :number, :phone, :in, :out, :services, :price, :status)");

    query.bindValue(":id", booking.id);
    query.bindValue(":roomId", booking.roomId);
    query.bindValue(":roomNumber", booking.roomNumber);
    query.bindValue(":guestName", booking.guestName);
    query.bindValue(":series", booking.passportSeries);
    query.bindValue(":number", booking.passportNumber);
    query.bindValue(":phone", booking.phone);
    query.bindValue(":in", booking.checkIn.toString(Qt::ISODate));
    query.bindValue(":out", booking.checkOut.toString(Qt::ISODate));
    query.bindValue(":services", services);
    query.bindValue(":price", booking.totalPrice);
    query.bindValue(":status", booking.status);

    if (!query.exec()){
        qWarning() << "Ошибка сохранения брони:" << query.lastError().text();
        return false;
    }
    return true;
}

// Загрузка броней
QVector<Booking> DatabaseManager::loadBookings(){

    QVector<Booking> list;
    QSqlQuery query("SELECT * FROM bookings", m_db);

    while (query.next()) {
        Booking b;
        b.id = query.value("id").toInt();
        b.roomId = query.value("roomId").toInt();
        b.roomNumber = query.value("roomNumber").toInt();
        b.guestName = query.value("guestName").toString();
        b.passportSeries = query.value("passportSeries").toString();
        b.passportNumber = query.value("passportNumber").toString();
        b.phone = query.value("phone").toString();
        b.checkIn = QDate::fromString(query.value("checkIn").toString(), Qt::ISODate);
        b.checkOut = QDate::fromString(query.value("checkOut").toString(), Qt::ISODate);
        b.totalPrice = query.value("totalPrice").toDouble();
        b.status = query.value("status").toString();

        QString srv = query.value("services").toString();
        if (!srv.isEmpty()) {
            Service s;
            s.name = srv;
            b.services.append(s);
        }
        list.append(b);
    }

    qDebug() << "Загрузка броней";
    return list;
}

// Сохранение гостя
bool DatabaseManager::saveGuest(const Guest& guest){
    QSqlQuery query(m_db);
    // Проверяем, нет ли уже такого гостя
    query.prepare("SELECT id FROM guests WHERE passportSeries = :series AND passportNumber = :number");
    query.bindValue(":series", guest.passportSeries);
    query.bindValue(":number", guest.passportNumber);
    query.exec();

    qDebug() << "Сохрание гостя";
    if (query.next()){
        return true;
    }

    query.prepare("INSERT INTO guests (fullName, passportSeries, passportNumber, phone) ""VALUES (:name, :series, :number, :phone)");
    query.bindValue(":name", guest.fullName);
    query.bindValue(":series", guest.passportSeries);
    query.bindValue(":number", guest.passportNumber);
    query.bindValue(":phone", guest.phone);
    return query.exec();
}

bool DatabaseManager::clearBookings(){
    if (!m_db.isOpen()){
        return false;
    }
    QSqlQuery query(m_db);
    return query.exec("DELETE FROM bookings");
}

// Загрузка гостей
QVector<Guest> DatabaseManager::loadGuests(){
    QVector<Guest> list;
    QSqlQuery query("SELECT * FROM guests", m_db);

    while (query.next()){
        Guest g;
        g.id = query.value("id").toInt();
        g.fullName = query.value("fullName").toString();
        g.passportSeries = query.value("passportSeries").toString();
        g.passportNumber = query.value("passportNumber").toString();
        g.phone = query.value("phone").toString();
        list.append(g);
    }

    qDebug() << "Загрузка гостей";
    return list;
}