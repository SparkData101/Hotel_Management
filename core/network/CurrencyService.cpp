#include "CurrencyService.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QDebug>

CurrencyService::CurrencyService(QObject *parent) : QObject(parent){
    m_manager = new QNetworkAccessManager(this);
}

void CurrencyService::fetchRates(){
    qDebug() << "Выполняется запрос: https://www.cbr-xml-daily.ru/daily_json.js";
    QNetworkRequest req(QUrl("https://www.cbr-xml-daily.ru/daily_json.js"));
    QNetworkReply *reply = m_manager->get(req);

    connect(reply, &QNetworkReply::finished, this, [this, reply](){
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError){
            qWarning() << "Ошибка HTTP-запроса курсов:" << reply->errorString();
            return;
        }

        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
            qWarning() << "Ошибка парсинга JSON:" << parseError.errorString();
            return;
        }

        const QJsonObject rootObj = doc.object();
        const QJsonObject valute = rootObj["Valute"].toObject();
        double usd = valute["USD"].toObject()["Value"].toDouble(0.0);
        double eur = valute["EUR"].toObject()["Value"].toDouble(0.0);

        if (usd > 0.0 && eur > 0.0){
            qDebug() << "Данные получены: " << "USD" << usd << " EUR" << eur;
            emit ratesReceived(usd, eur);
        }
    });
}