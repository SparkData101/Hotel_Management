#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QDateEdit>
#include <QCheckBox>
#include <QVector>
#include "services/BookingManager.h"
#include "network/CurrencyService.h"
#include "network/HotelClient.h"
#include "data/Service.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onBookClicked();
    void onCancelClicked();
    void onRatesReceived(double usd, double eur);

private:
    void initDefaultRooms();
    void loadDataFromDatabase();
    void refreshRoomsTable();
    void refreshBookingsTable();
    void refreshGuestsTable();
    QVector<Service> collectSelectedServices() const;

    BookingManager *m_bookingManager;
    CurrencyService *m_currencyService;
    HotelClient *m_hotelClient;

    QTabWidget *m_tabs;

    QTableWidget *m_roomsTable;
    QLineEdit *m_nameEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_passportSeriesEdit;
    QLineEdit *m_passportNumberEdit;
    QDateEdit *m_inDateEdit;
    QDateEdit *m_outDateEdit;
    QPushButton *m_btnBook;

    QCheckBox *m_service1;
    QCheckBox *m_service2;
    QCheckBox *m_service3;
    QCheckBox *m_service4;
    QCheckBox *m_service5;
    QCheckBox *m_service6;
    QCheckBox *m_service7;

    QTableWidget *m_bookingsTable;
    QPushButton *m_btnCancel;

    QTableWidget *m_guestsTable;

    QTableWidget *m_currencyTable;
    QPushButton *m_btnRefreshRates;

    bool m_sending = false;
};