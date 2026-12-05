#pragma once
#include <data/Room.h>

class Pricecalculator {
public:
    static double calculate(int nights, double pricePerNight, bool isHighSeason);
};