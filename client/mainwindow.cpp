#include "mainwindow.h"
#include "database/DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QDate>
#include <QHeaderView>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent){
    setWindowTitle("Управление гостиницей");
    setMinimumSize(700, 500);

    m_bookingManager = new BookingManager(this);
    m_currencyService = new CurrencyService(this);
    m_hotelClient = new HotelClient(this);

    m_tabs = new QTabWidget(this);
    setCentralWidget(m_tabs);

    // Номера
    QWidget *roomsTab = new QWidget();
    QVBoxLayout *roomsLayout = new QVBoxLayout(roomsTab);

    m_tabs->addTab(roomsTab, "Номера и Бронирование");

    m_roomsTable = new QTableWidget(this);
    m_roomsTable->setColumnCount(6);
    m_roomsTable->setHorizontalHeaderLabels({"ID", "Тип номера", "Вместимость", "Всего", "Свободно", "Цена (руб)"});
    m_roomsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_roomsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_roomsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    roomsLayout->addWidget(m_roomsTable, 1);

    // Ввод
    QWidget *inputPanel = new QWidget(this);
    QGridLayout *grid = new QGridLayout(inputPanel);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("Иванов Иван Иванович");

    m_phoneEdit = new QLineEdit(this);
    m_phoneEdit->setPlaceholderText("+7 (900) 555-45-67");

    grid->addWidget(new QLabel("ФИО Гостя:"), 0, 0);
    grid->addWidget(m_nameEdit, 0, 1, 1, 3);
    grid->addWidget(new QLabel("Телефон:"), 1, 0);
    grid->addWidget(m_phoneEdit, 1, 1, 1, 3);

    QHBoxLayout *passportLayout = new QHBoxLayout();

    grid->addWidget(new QLabel("Паспорт:"), 2, 0);

    m_passportSeriesEdit = new QLineEdit(this);
    m_passportSeriesEdit->setPlaceholderText("Серия");
    m_passportNumberEdit = new QLineEdit(this);
    m_passportNumberEdit->setPlaceholderText("Номер");

    passportLayout->addWidget(m_passportSeriesEdit);
    passportLayout->addWidget(m_passportNumberEdit);
    grid->addLayout(passportLayout, 2, 1, 1, 3);

    m_inDateEdit = new QDateEdit(QDate::currentDate(), this);
    m_inDateEdit->setMinimumDate(QDate::currentDate());
    m_outDateEdit = new QDateEdit(QDate::currentDate().addDays(2), this);
    m_outDateEdit->setMinimumDate(QDate::currentDate().addDays(1));

    grid->addWidget(new QLabel("Даты:"), 3, 0);
    QHBoxLayout *dateLayout = new QHBoxLayout();
    dateLayout->addWidget(new QLabel("с"));
    dateLayout->addWidget(m_inDateEdit);
    dateLayout->addWidget(new QLabel("по"));
    dateLayout->addWidget(m_outDateEdit);
    grid->addLayout(dateLayout, 3, 1, 1, 3);

    // Доп.услуги
    grid->addWidget(new QLabel("Доп. услуги:"), 4, 0);
    QGridLayout *servicesLayout = new QGridLayout();
    m_service1 = new QCheckBox("Завтрак (500р)", this);
    m_service2 = new QCheckBox("Трансфер (1500р)", this);
    m_service3 = new QCheckBox("Спа (2000р)", this);
    m_service4 = new QCheckBox("Парковка (300р)", this);
    m_service5 = new QCheckBox("Экскурсия (1000р)", this);
    m_service6 = new QCheckBox("Химчистка (800р)", this);
    m_service7 = new QCheckBox("Мини-бар (1200р)", this);

    servicesLayout->addWidget(m_service1, 0, 0);
    servicesLayout->addWidget(m_service2, 0, 1);
    servicesLayout->addWidget(m_service3, 0, 2);
    servicesLayout->addWidget(m_service4, 1, 0);
    servicesLayout->addWidget(m_service5, 1, 1);
    servicesLayout->addWidget(m_service6, 1, 2);
    servicesLayout->addWidget(m_service7, 1, 3);

    grid->addLayout(servicesLayout, 4, 1, 1, 3);
    roomsLayout->addWidget(inputPanel);

    m_btnBook = new QPushButton("Оформить бронь", this);
    roomsLayout->addWidget(m_btnBook);

    // Брони
    QWidget *bookingsTab = new QWidget();
    QVBoxLayout *bookingsLayout = new QVBoxLayout(bookingsTab);

    m_tabs->addTab(bookingsTab, "Журнал броней");

    m_bookingsTable = new QTableWidget(this);
    m_bookingsTable->setColumnCount(9);
    m_bookingsTable->setHorizontalHeaderLabels({"Номер", "Гость", "Паспорт", "Телефон", "Тип номера", "Даты", "Услуги", "Сумма", "Статус"});
    m_bookingsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_bookingsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_bookingsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bookingsLayout->addWidget(m_bookingsTable);

    m_btnCancel = new QPushButton("Отменить выбранную бронь", this);
    bookingsLayout->addWidget(m_btnCancel);

    // Гости
    QWidget *guestsTab = new QWidget();
    QVBoxLayout *guestsLayout = new QVBoxLayout(guestsTab);

    m_tabs->addTab(guestsTab, "База гостей");

    m_guestsTable = new QTableWidget(this);
    m_guestsTable->setColumnCount(6);
    m_guestsTable->setHorizontalHeaderLabels({"ФИО Гостя", "Серия", "Номер", "Телефон", "Даты визитов", "Визитов"});
    m_guestsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_guestsTable->setEditTriggers(QAbstractItemView::AllEditTriggers);
    guestsLayout->addWidget(m_guestsTable);

    // Курсы валют
    QWidget *currencyTab = new QWidget();
    QVBoxLayout *currencyLayout = new QVBoxLayout(currencyTab);

    m_tabs->addTab(currencyTab, "Курсы валют");

    m_currencyTable = new QTableWidget(this);
    m_currencyTable->setColumnCount(3);
    m_currencyTable->setHorizontalHeaderLabels({"Валюта", "Номинал", "Курс (руб)"});
    m_currencyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_currencyTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_currencyTable->setRowCount(2);
    m_currencyTable->setItem(0, 0, new QTableWidgetItem("USD"));
    m_currencyTable->setItem(0, 1, new QTableWidgetItem("1"));
    m_currencyTable->setItem(0, 2, new QTableWidgetItem("92.50"));
    m_currencyTable->setItem(1, 0, new QTableWidgetItem("EUR"));
    m_currencyTable->setItem(1, 1, new QTableWidgetItem("1"));
    m_currencyTable->setItem(1, 2, new QTableWidgetItem("100.15"));
    currencyLayout->addWidget(m_currencyTable);

    m_btnRefreshRates = new QPushButton("Обновить курсы", this);
    currencyLayout->addWidget(m_btnRefreshRates);

    connect(m_btnBook, &QPushButton::clicked, this, &MainWindow::onBookClicked);
    connect(m_btnCancel, &QPushButton::clicked, this, &MainWindow::onCancelClicked);
    connect(m_currencyService, &CurrencyService::ratesReceived, this, &MainWindow::onRatesReceived);
    connect(m_btnRefreshRates, &QPushButton::clicked, m_currencyService, &CurrencyService::fetchRates);
    connect(m_inDateEdit, &QDateEdit::dateChanged, this, &MainWindow::refreshRoomsTable);
    connect(m_outDateEdit, &QDateEdit::dateChanged, this, &MainWindow::refreshRoomsTable);

    initDefaultRooms();
    loadDataFromDatabase();

    connect(m_inDateEdit, &QDateEdit::dateChanged, this, [this](const QDate &date) {
        m_outDateEdit->setMinimumDate(date.addDays(1));
        m_outDateEdit->setDate(date.addDays(1));
    });

    connect(m_hotelClient, &HotelClient::offlineError, this, [this]() {
        m_sending = true;
    });

    connect(m_hotelClient, &HotelClient::connected, this, [this]() {
        if (m_sending) {
            m_hotelClient->sendAllBookings(m_bookingManager->getBookings());
            m_sending = false;
        }
    });

    connect(m_hotelClient, &HotelClient::serverResponse, this, [this](const QString &status){
        if (status == "OK") {
            qDebug() << "Сервер: данные успешно сохранены/синхронизированы";
        } else if (status == "OFFLINE") {
            qWarning() << "Сервер недоступен (работа в автономном режиме)";
        }
    });

    refreshRoomsTable();
    refreshBookingsTable();
    refreshGuestsTable();

    m_currencyService->fetchRates();
}

MainWindow::~MainWindow() = default;

void MainWindow::initDefaultRooms(){
    m_bookingManager->addRoom({1, "Эконом",   1, 20,  5, 2000.0});
    m_bookingManager->addRoom({2, "Стандарт", 2, 10, 20, 3000.0});
    m_bookingManager->addRoom({3, "Люкс",     2, 5, 10, 5000.0});
}

void MainWindow::loadDataFromDatabase(){
    QVector<Booking> savedBookings = DatabaseManager::instance().loadBookings();
    m_bookingManager->setBookings(savedBookings);
}

QVector<Service> MainWindow::collectSelectedServices() const{
    QVector<Service> list;
    if (m_service1->isChecked()){
        list.append({1, "Завтрак", 500.0});
    }
    if (m_service2->isChecked()){
        list.append({2, "Трансфер", 1500.0});
    }
    if (m_service3->isChecked()){
        list.append({3, "Спа", 2000.0});
    }
    if (m_service4->isChecked()){
        list.append({4, "Парковка", 300.0});
    }
    if (m_service5->isChecked()){
        list.append({5, "Экскурсия", 1000.0});
    }
    if (m_service6->isChecked()){
        list.append({6, "Химчистка", 800.0});
    }
    if (m_service7->isChecked()){
        list.append({7, "Мини-бар", 1200.0});
    }
    return list;
}

void MainWindow::refreshRoomsTable(){
    QVector<Room> rooms = m_bookingManager->getRooms();
    QVector<Booking> bookings = m_bookingManager->getBookings();
    QDate from = m_inDateEdit->date();
    QDate to = m_outDateEdit->date();


    m_roomsTable->setRowCount(rooms.size());
    for (int row = 0; row < rooms.size(); ++row){
        const Room &r = rooms[row];
        int activeCount = 0;
        if(from.isValid() && to.isValid() && from < to){
            for (const Booking &b : bookings){
                if (b.roomId == r.id && b.status == "Активна" && from < b.checkOut && b.checkIn < to){
                    ++activeCount;
                }
            }
        }
        int freeCount=std::max(0, r.totalRooms-activeCount);

        m_roomsTable->setItem(row, 0, new QTableWidgetItem(QString::number(r.id)));
        m_roomsTable->setItem(row, 1, new QTableWidgetItem(r.type));
        m_roomsTable->setItem(row, 2, new QTableWidgetItem(QString::number(r.capacity)));
        m_roomsTable->setItem(row, 3, new QTableWidgetItem(QString::number(r.totalRooms)));
        m_roomsTable->setItem(row, 4, new QTableWidgetItem(QString::number(freeCount)));
        m_roomsTable->setItem(row, 5, new QTableWidgetItem(QString::number(r.pricePerNight)));
    }
}

void MainWindow::refreshBookingsTable(){
    QVector<Room> rooms = m_bookingManager->getRooms();
    QVector<Booking> bookings = m_bookingManager->getBookings();

    m_bookingsTable->setRowCount(bookings.size());
    for (int row = 0; row < bookings.size(); ++row){
        const Booking &b = bookings[row];

        QString roomType = "Неизвестно";
        for (const Room &r : rooms) {
            if (r.id == b.roomId) {
                roomType = r.type;
                break;
            }
        }

        QString servicesText;
        for (const Service &s : b.services) {
            servicesText += s.name + "; ";
        }
        if (servicesText.isEmpty()) {
            servicesText = "Нет";
        }

        QString dateStr = b.checkIn.toString("dd.MM.yy") + " - " + b.checkOut.toString("dd.MM.yy");

        QTableWidgetItem *roomNumItem = new QTableWidgetItem(QString::number(b.roomNumber));
        roomNumItem->setData(Qt::UserRole, b.id);

        m_bookingsTable->setItem(row, 0, roomNumItem);
        m_bookingsTable->setItem(row, 1, new QTableWidgetItem(b.guestName));
        m_bookingsTable->setItem(row, 2, new QTableWidgetItem(b.passportSeries + " " + b.passportNumber));
        m_bookingsTable->setItem(row, 3, new QTableWidgetItem(b.phone));
        m_bookingsTable->setItem(row, 4, new QTableWidgetItem(roomType));
        m_bookingsTable->setItem(row, 5, new QTableWidgetItem(dateStr));
        m_bookingsTable->setItem(row, 6, new QTableWidgetItem(servicesText));
        m_bookingsTable->setItem(row, 7, new QTableWidgetItem(QString::number(b.totalPrice) + " руб."));
        m_bookingsTable->setItem(row, 8, new QTableWidgetItem(b.status));
    }
}

void MainWindow::refreshGuestsTable(){
    QVector<Booking> bookings = m_bookingManager->getBookings();
    QVector<Guest> guests;

    for (const Booking &b : bookings){
        QString dateStr = b.checkIn.toString("dd.MM.yy") + " - " + b.checkOut.toString("dd.MM.yy");
        int foundIdx = -1;
        for (int i = 0; i < guests.size(); ++i){
            if (guests[i].passportSeries == b.passportSeries && guests[i].passportNumber == b.passportNumber){
                foundIdx = i;
                break;
            }
        }

        if (foundIdx >= 0){
            guests[foundIdx].visitDates.append(dateStr);
            guests[foundIdx].visitCount += 1;
        }
        else{
            Guest g;
            g.fullName = b.guestName;
            g.passportSeries = b.passportSeries;
            g.passportNumber = b.passportNumber;
            g.phone = b.phone;
            g.visitDates.append(dateStr);
            g.visitCount = 1;
            guests.append(g);
        }
    }

    m_guestsTable->setRowCount(guests.size());
    for (int row = 0; row < guests.size(); ++row){
        const Guest &g = guests[row];
        m_guestsTable->setItem(row, 0, new QTableWidgetItem(g.fullName));
        m_guestsTable->setItem(row, 1, new QTableWidgetItem(g.passportSeries));
        m_guestsTable->setItem(row, 2, new QTableWidgetItem(g.passportNumber));
        m_guestsTable->setItem(row, 3, new QTableWidgetItem(g.phone));
        m_guestsTable->setItem(row, 4, new QTableWidgetItem(g.visitDates.join("; ")));
        m_guestsTable->setItem(row, 5, new QTableWidgetItem(QString::number(g.visitCount)));
    }
}

void MainWindow::onBookClicked(){
    int row = m_roomsTable->currentRow();
    if (row < 0){
        QMessageBox::warning(this, "Ошибка", "Выберите номер в таблице!");
        return;
    }

    int roomId = m_roomsTable->item(row, 0)->text().toInt();

    QString guestName = m_nameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();
    QString series = m_passportSeriesEdit->text().trimmed();
    QString number = m_passportNumberEdit->text().trimmed();
    QDate checkIn = m_inDateEdit->date();
    QDate checkOut = m_outDateEdit->date();

    if (guestName.isEmpty() || phone.isEmpty() || series.isEmpty() || number.isEmpty()){
        QMessageBox::warning(this, "Ошибка", "Заполните ФИО, Телефон и Паспорт!");
        return;
    }

    // Проверка ФИО
    bool hasLetter = false;
    for (QChar ch : guestName){
        if (ch.isLetter()) {
            hasLetter = true;
        }
        else if (ch != ' ' && ch != '-'){
            QMessageBox::warning(this, "Ошибка", "ФИО должно содержать только буквы!");
            return;
        }
    }
    if (!hasLetter){
        QMessageBox::warning(this, "Ошибка", "Введите корректное ФИО!");
        return;
    }

    // Проверка серии паспорта
    if (series.length() != 4){
        QMessageBox::warning(this, "Ошибка", "Серия паспорта должна состоять из 4 цифр!");
        return;
    }
    for (QChar ch : series){
        if (!ch.isDigit()){
            QMessageBox::warning(this, "Ошибка", "Серия паспорта должна содержать только цифры!");
            return;
        }
    }

    // Проверка номера паспорта
    if (number.length() != 6){
        QMessageBox::warning(this, "Ошибка", "Номер паспорта должен состоять из 6 цифр!");
        return;
    }
    for (QChar ch : number){
        if (!ch.isDigit()){
            QMessageBox::warning(this, "Ошибка", "Номер паспорта должен содержать только цифры!");
            return;
        }
    }

    int digitCount = 0;
    for (QChar ch : phone){
        if (ch.isDigit()){
            ++digitCount;
        }
        else if (ch != '+' && ch != '(' && ch != ')' && ch != '-' && ch != ' ') {
            QMessageBox::warning(this, "Ошибка", "Телефон содержит недопустимые символы!");
            return;
        }
    }
    if (digitCount < 10 || digitCount > 15){
        QMessageBox::warning(this, "Ошибка", "Введите корректный номер телефона (от 10 до 15 цифр)!");
        return;
    }

    QVector<Service> services = collectSelectedServices();

    int newId = m_bookingManager->createBooking(roomId, guestName, series, number, phone, checkIn, checkOut, services);
    if (newId < 0){
        QMessageBox::warning(this, "Ошибка", "Номер недоступен на выбранные даты или указаны неверные даты!");
        return;
    }

    Booking createdBooking;
    for (const Booking &b : m_bookingManager->getBookings()){
        if (b.id == newId){
            createdBooking = b;
            break;
        }
    }

    DatabaseManager::instance().saveBooking(createdBooking);
    DatabaseManager::instance().saveGuest({0, guestName, series, number, phone, {}, 1});
    if (m_sending) {
        m_hotelClient->sendAllBookings(m_bookingManager->getBookings());
        m_sending = false;
    } else {
        m_hotelClient->sendBookingCreated(roomId, guestName, createdBooking.totalPrice, series, number, phone, checkIn, checkOut, services);
    }

    refreshRoomsTable();
    refreshBookingsTable();
    refreshGuestsTable();

    QMessageBox::information(this, "Чек", "Бронь:" + QString::number(createdBooking.id) + " создана!\n" "Итого к оплате: " + QString::number(createdBooking.totalPrice) + " руб.");

    m_nameEdit->clear();
    m_phoneEdit->clear();
    m_passportSeriesEdit->clear();
    m_passportNumberEdit->clear();

    m_service1->setChecked(false); m_service2->setChecked(false); m_service3->setChecked(false);
    m_service4->setChecked(false); m_service5->setChecked(false); m_service6->setChecked(false);
    m_service7->setChecked(false);

    m_tabs->setCurrentIndex(1);
}


void MainWindow::onCancelClicked(){
    int row = m_bookingsTable->currentRow();
    if (row < 0){
        QMessageBox::warning(this, "Ошибка", "Выберите бронь для отмены!");
        return;
    }

    QTableWidgetItem *item = m_bookingsTable->item(row, 0);
    if (!item){
        QMessageBox::warning(this, "Ошибка", "Бронь не найдена.");
        return;
    }

    int bookingId = item->data(Qt::UserRole).toInt();

    QString status;
    bool found = false;
    for (const Booking &b : m_bookingManager->getBookings()) {
        if (b.id == bookingId) {
            found = true;
            status = b.status;
            break;
        }
    }

    if (!found) {
        QMessageBox::warning(this, "Ошибка", "Бронь с id " + QString::number(bookingId) + " не найдена в программе.");
        return;
    }
    if (status != "Активна") {
        QMessageBox::warning(this, "Ошибка", "Эта бронь уже отменена.");
        return;
    }

    if (!m_bookingManager->cancelBooking(bookingId)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось отменить бронь.");
        return;
    }
    DatabaseManager::instance().updateBookingStatus(bookingId, "Отменена");
    m_hotelClient->sendAllBookings(m_bookingManager->getBookings());

    refreshRoomsTable();
    refreshBookingsTable();
    QMessageBox::information(this, "Успех", "Бронь отменена.");
}

void MainWindow::onRatesReceived(double usd, double eur) {

    m_currencyTable->item(0, 2)->setText(QString::number(usd, 'f', 2));
    m_currencyTable->item(1, 2)->setText(QString::number(eur, 'f', 2));

}