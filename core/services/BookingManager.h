#pragma once
#include <QObject>
#include <QVector>
#include "data/Room.h"
#include "data/Booking.h"
#include "data/Service.h"

class BookingManager : public QObject {
    Q_OBJECT
public:
    BookingManager(QObject *parent = nullptr);

    QVector<Room> getRooms() const;

    QVector<Booking> getBookings() const;
    void addRoom(const Room& room);
    void setBookings(const QVector<Booking>& bookings);

    // Свободен ли номер на эти даты
    bool isRoomAvailable(int roomId, const QDate& from, const QDate& to);

    int createBooking(int roomId, const QString& name, const QString& series, const QString& number, const QString& phone, const QDate& from, const QDate& to, const QVector<Service>& services = {});

    bool cancelBooking(int bookingId);

private:
    QVector<Room> m_rooms;
    QVector<Booking> m_bookings;
    int m_nextId = 1;
};