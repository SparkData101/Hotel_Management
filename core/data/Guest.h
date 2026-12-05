#pragma once
#include <QString>
#include <QStringList>

struct Guest {
    int id = 0;
    QString fullName;
    QString passportSeries;
    QString passportNumber;
    QString phone;
    QStringList visitDates;

    int visitCount = 0;
};