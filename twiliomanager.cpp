#include "twiliomanager.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QDebug>

TwilioManager::TwilioManager()
{
    manager = new QNetworkAccessManager();
}

void TwilioManager::sendSMS(QString body)
{
    QNetworkRequest request;
    qDebug()<<"sms 3";
    setupRequest(&request);

    QUrlQuery params;
    params.addQueryItem("To", "+21690396455");
    params.addQueryItem("From", "+19789534102");
    params.addQueryItem("Body", body);
    QByteArray postData = params.query().toUtf8();
    qDebug()<<"sms 4";

    qDebug() << "Request URL:" << request.url().toString();
    qDebug() << "Request Headers:" << request.rawHeaderList();
    qDebug() << "Request Body:" << postData;


    QNetworkReply *reply = manager->post(request, postData);

    // Connect to the finished signal
    QObject::connect(reply, &QNetworkReply::finished, [=]() {
            handleReply(reply);
        });
}

void TwilioManager::setupRequest(QNetworkRequest *request)
{
   
}

void TwilioManager::handleReply(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QString response = QString::fromUtf8(reply->readAll());

        qDebug() << "Response Headers:" << reply->rawHeaderList();
        qDebug() << "Response Body:" << reply->readAll();

        qDebug() << "Success!";
    } else {
        qDebug() << "Error:" << reply->errorString();


        qDebug() << "Response Headers:" << reply->rawHeaderList();
        qDebug() << "Response Body:" << reply->readAll();
    }
    reply->deleteLater();
}
