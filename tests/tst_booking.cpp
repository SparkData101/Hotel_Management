#include "tst_booking.h"
#include "services/BookingManager.h"
#include "services/Pricecalculator.h"
#include "database/DatabaseManager.h"

void TestBooking::initTestCase(){
    QVERIFY(DatabaseManager::instance().open(":memory:"));
}

void TestBooking::cleanupTestCase(){
    DatabaseManager::instance().close();
}

void TestBooking::testPriceCalculator(){

    QCOMPARE(Pricecalculator::calculate(QDate(2026, 12, 10), QDate(2026, 12, 10), 2000.0), 0.0);
    QCOMPARE(Pricecalculator::calculate(QDate(2026, 12, 12), QDate(2026, 12, 10), 2000.0), 0.0);
    QCOMPARE(Pricecalculator::calculate(QDate(2026, 12, 10), QDate(2026, 12, 13), 2000.0), 6000.0);
    QCOMPARE(Pricecalculator::calculate(QDate(2026, 7, 10), QDate(2026, 7, 12), 5000.0), 13000.0);
    QCOMPARE(Pricecalculator::calculate(QDate(2026, 8, 29), QDate(2026, 9, 4), 1000.0), 6900.0);
    QCOMPARE(Pricecalculator::calculate(QDate(2026, 5, 28), QDate(2026, 6, 4), 1000.0), 7900.0);
}

void TestBooking::testCreateBookingAndRoomNumbering(){
    BookingManager manager;
    manager.addRoom({1, "Эконом", 1, 5, 5, 2000.0});

    QDate d1(2026, 11, 24);
    QDate d2(2026, 11, 26);

    int id1 = manager.createBooking(1, "Иван Иванов", "4510", "123456", "+79001112233", d1, d2, {{1, "Завтрак", 500.0}});
    QVERIFY(id1 > 0);

    int id2 = manager.createBooking(1, "Пётр Петров", "4511", "654321", "+79004445566", d1, d2, {});
    QVERIFY(id2 > id1);

    const QVector<Booking> bookings = manager.getBookings();
    QCOMPARE(bookings.size(), 2);
    QCOMPARE(bookings[0].roomNumber, 101);
    QCOMPARE(bookings[1].roomNumber, 102);
    QCOMPARE(bookings[0].totalPrice, 4500.0);
    QCOMPARE(bookings[0].status, QString("Активна"));
}

void TestBooking::testDateOverlapAndAvailability(){
    BookingManager manager;
    manager.addRoom({2, "Стандарт", 2, 1, 1, 3000.0});

    QDate a1(2026, 12, 10);
    QDate a2(2026, 12, 12);

    int firstId = manager.createBooking(2, "Гость 1", "1111", "111111", "123", a1, a2, {});
    QVERIFY(firstId > 0);

    QVERIFY(!manager.isRoomAvailable(2, QDate(2026, 12, 11), QDate(2026, 12, 13)));
    int overlapId = manager.createBooking(2, "Гость 2", "2222", "222222", "456", QDate(2026, 12, 11), QDate(2026, 12, 13), {});
    QCOMPARE(overlapId, -1);

    QVERIFY(manager.isRoomAvailable(2, QDate(2026, 12, 12), QDate(2026, 12, 14)));
    int nextId = manager.createBooking(2, "Гость 3", "3333", "333333", "789", QDate(2026, 12, 12), QDate(2026, 12, 14), {});
    QVERIFY(nextId > 0);
}

void TestBooking::testCancelBooking(){
    BookingManager manager;
    manager.addRoom({3, "Люкс", 2, 2, 2, 5000.0});

    int id = manager.createBooking(3, "Анна Смирнова", "5000", "900100", "555", QDate(2026, 12, 1), QDate(2026, 12, 3), {});
    QVERIFY(id > 0);

    QVERIFY(manager.cancelBooking(id));
    QVERIFY(!manager.cancelBooking(id));
    QVERIFY(!manager.cancelBooking(9999));

    const QVector<Booking> bookings = manager.getBookings();
    QCOMPARE(bookings.size(), 1);
    QCOMPARE(bookings[0].status, QString("Отменена"));
}

void TestBooking::testDatabaseSaveLoadAndStatus(){
    Booking b;
    b.roomId = 1;
    b.roomNumber = 101;
    b.guestName = "Тестовый Гость";
    b.passportSeries = "4001";
    b.passportNumber = "123123";
    b.phone = "+79990001122";
    b.checkIn = QDate(2026, 11, 25);
    b.checkOut = QDate(2026, 11, 27);
    b.services = {{1, "Завтрак", 500.0}, {2, "Трансфер", 1500.0}};
    b.totalPrice = 4000.0;
    b.status = "Активна";

    QVERIFY(DatabaseManager::instance().saveBooking(b));

    QVector<Booking> loaded = DatabaseManager::instance().loadBookings();
    QVERIFY(!loaded.isEmpty());

    const Booking &saved = loaded.last();
    QCOMPARE(saved.guestName, QString("Тестовый Гость"));
    QCOMPARE(saved.roomNumber, 101);
    QCOMPARE(saved.status, QString("Активна"));
    QCOMPARE(saved.services[0].name, QString("Завтрак; Трансфер"));

    QVERIFY(DatabaseManager::instance().updateBookingStatus(saved.id, "Отменена"));
    QVector<Booking> reloaded = DatabaseManager::instance().loadBookings();
    QCOMPARE(reloaded.last().status, QString("Отменена"));
}

QTEST_MAIN(TestBooking)