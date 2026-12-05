#pragma once
#include <QString>

struct Service {
    int id = 0;          // ID услуги
    QString name;        // Название
    double price = 0.0;  // Цена

    Service(int id = 0, const QString& name = "", double price = 0.0): id(id), name(name), price(price) {}
};