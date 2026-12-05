#include <QCoreApplication>
#include <QDebug>
#include "HotelServer.h"
#include "database/DatabaseManager.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    if (!DatabaseManager::instance().open("server_hotel.db")){
        qCritical() << "Не удалось открыть БД на сервере!";
        return -1;
    }

    HotelServer server;
    if (server.start(12345)){
        qInfo() << "Сервер гостиницы успешно запущен. Порт: 12345...";
    }
    else{
        qCritical() << "Ошибка запуска сервера!";
        return -1;
    }

    return app.exec();
}