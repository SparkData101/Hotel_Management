#pragma once
#include <QDate>
#include <QString>
#include <QVector>
#include "Service.h"


struct Booking {
    int id = 0;                      // ID брони
    int roomId = 0;                  // ID номера
    int roomNumber = 0;              // Физический номер
    QString guestName;               // ФИО гостя
    QString passportSeries;          // Серия паспорта
    QString passportNumber;          // Номер паспорта
    QString phone;                   // Телефон
    QDate checkIn;                   // Дата заезда
    QDate checkOut;                  // Дата выезда
    QVector<Service> services;       // Услугм
    double totalPrice = 0.0;         // Итоговая сумма
    QString status = "Активна";      // Статус
};