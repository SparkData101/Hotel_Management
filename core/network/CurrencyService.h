#pragma once
#include <QObject>
#include <QNetworkAccessManager>

class CurrencyService : public QObject {
    Q_OBJECT
public:
    explicit CurrencyService(QObject *parent = nullptr);
    void fetchRates();

signals:
    void ratesReceived(double usd, double eur);

private:
    QNetworkAccessManager *m_manager = nullptr;
};