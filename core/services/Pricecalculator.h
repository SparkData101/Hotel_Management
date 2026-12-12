#pragma once
#include <data/Room.h>
#include <QDate>

class Pricecalculator {
public:
    static double calculate(const QDate& from, const QDate& to, double pricePerNight);
};