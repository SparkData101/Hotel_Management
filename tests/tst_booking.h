#pragma once
#include <QtTest>

class TestBooking : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testPriceCalculator();
    void testCreateBookingAndRoomNumbering();
    void testDateOverlapAndAvailability();
    void testCancelBooking();
    void testDatabaseSaveLoadAndStatus();
};