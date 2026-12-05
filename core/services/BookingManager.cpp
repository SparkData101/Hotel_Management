#include "BookingManager.h"
#include "Pricecalculator.h"

BookingManager::BookingManager(QObject *parent) : QObject(parent){}

void BookingManager::addRoom(const Room& room){
    m_rooms.append(room);
}

QVector<Room> BookingManager::getRooms() const{
    return m_rooms;
}

QVector<Booking> BookingManager::getBookings() const{
    return m_bookings;
}
// Создание нового ID
void BookingManager::setBookings(const QVector<Booking>& bookings){
    m_bookings = bookings;
    for (const Booking& b : bookings){
        if (b.id >= m_nextId){
            m_nextId = b.id + 1;
        }
    }
}
// Проверка номеров на пересечение дат
bool BookingManager::isRoomAvailable(int roomId, const QDate& from, const QDate& to){
    int totalRooms = 0;
    for (const Room& r : m_rooms){
        if (r.id == roomId){
            totalRooms = r.totalRooms;
            break;
        }
    }
    if (totalRooms <= 0){
        return false;
    }

    int overlappingCount = 0;
    for (const Booking& b : m_bookings){
        if (b.roomId == roomId && b.status == "Активна"){
            if (from < b.checkOut && b.checkIn < to){
                ++overlappingCount;
            }
        }
    }
    // Сравнивавает число доступных 5<5
    return overlappingCount < totalRooms;
}
// Создание новой карточки
int BookingManager::createBooking(int roomId, const QString& name, const QString& series, const QString& number, const QString& phone,const QDate& from, const QDate& to,const QVector<Service>& services) {
    if (!from.isValid() || !to.isValid() || from >= to){
        return -1;
    }
    if (!isRoomAvailable(roomId, from, to)){
        return -1; // Номер занят
    }

    double pricePerNight = 0;
    for (const Room& r : m_rooms){
        if (r.id == roomId){
            pricePerNight = r.pricePerNight;
            break;
        }
    }
    // Производим проверку доступного номера физического
    int roomNumber = roomId * 100 + 1;
    while (true){
        bool numberBusy = false;
        for (const Booking& existing : m_bookings){
            if (existing.roomId == roomId && existing.roomNumber == roomNumber && existing.status == "Активна" && from < existing.checkOut && existing.checkIn < to) {
                numberBusy = true;
                break;
            }
        }
        if (!numberBusy){
            break;
        }
        ++roomNumber;
    }

    Booking b;
    b.id = m_nextId;
    m_nextId+=1;
    b.roomId = roomId;
    b.roomNumber = roomNumber;

    int nights = from.daysTo(to);
    bool isSummer = (from.month() >= 6 && from.month() <= 8);

    b.guestName = name;
    b.passportSeries = series;
    b.passportNumber = number;
    b.phone = phone;
    b.checkIn = from;
    b.checkOut = to;
    b.services = services;
    b.status = "Активна";

    // СБазовая уена
    double roomPrice = Pricecalculator::calculate(nights, pricePerNight, isSummer);

    // Стоимость услуг
    double servicesPrice = 0;
    for (const Service& s : services){
        servicesPrice += s.price;
    }
    // Итоговая цена
    b.totalPrice = roomPrice + servicesPrice;

    m_bookings.append(b);
    return b.id;
}

bool BookingManager::cancelBooking(int bookingId){
    for (Booking& b : m_bookings){
        if (b.id == bookingId && b.status == "Активна"){
            b.status = "Отменена";
            return true;
        }
    }
    return false;
}