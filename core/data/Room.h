#pragma once
#include <QString>

struct Room {
    int id = 0;                 // ID номера
    QString type;               // Тип номера
    int capacity = 1;           // Сколько человек вмещает
    int totalRooms = 0;         // Всего номеров
    int availableRooms = 0;     // Свободно номеров
    double pricePerNight = 0.0; // Цена за ночь
};