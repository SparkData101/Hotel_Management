#include "Pricecalculator.h"

double Pricecalculator::calculate(const QDate& from, const QDate& to, double pricePerNight){
    if (!from.isValid() || !to.isValid() || from >= to){
        return 0.0;
    }
    double total = 0.0;
        for(QDate a = from; a < to; a = a.addDays(1)){
            if(a.month() >= 6 && a.month() <= 8){
                total += pricePerNight * 1.3;
            }
            else{
                total += pricePerNight;
            }
        }
    return total;

}
