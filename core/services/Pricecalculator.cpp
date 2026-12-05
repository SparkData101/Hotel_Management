#include "Pricecalculator.h"

double Pricecalculator::calculate(int nights, double pricePerNight, bool isHighSeason){
    if (nights <= 0) return 0.0;
    double base = nights * pricePerNight;
    if (isHighSeason){
        base *= 1.3; // Наценка 30%
    }
    return base;
}