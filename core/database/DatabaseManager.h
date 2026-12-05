#pragma once
#include <QSqlDatabase>
#include <QString>
#include <QVector>
#include "data/Booking.h"
#include "data/Guest.h"

class DatabaseManager {
public:
    static DatabaseManager& instance();
    bool open(const QString& path = "hotel.db");
    void close();

    bool saveBooking(const Booking& booking);
    QVector<Booking> loadBookings();
    bool updateBookingStatus(int bookingId, const QString& status);

    bool saveGuest(const Guest& guest);
    QVector<Guest> loadGuests();

    bool clearBookings();

    QSqlDatabase& db() {return m_db;}

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    QSqlDatabase m_db;
};