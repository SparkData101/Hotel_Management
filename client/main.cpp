#include "mainwindow.h"
#include <QApplication>
#include "database/DatabaseManager.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    if (!DatabaseManager::instance().open("hotel.db")){
        qCritical() << "Не удалось открыть базу данных!";
        return -1;
    }

    MainWindow w;
    w.show();

    return a.exec();
}