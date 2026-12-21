#include "storage.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonParseError>

QString dataPath() {
    const QString dir = QDir::homePath() + "/.habit-tracker";
    QDir().mkpath(dir);
    return dir + "/data.json";
}

QJsonObject readStore() {
    QFile f(dataPath());
    if (!f.open(QIODevice::ReadOnly)) return {};
    QJsonParseError e{};
    auto doc = QJsonDocument::fromJson(f.readAll(), &e);
    return e.error == QJsonParseError::NoError && doc.isObject()
               ? doc.object()
               : QJsonObject{};
}

bool writeStore(const QJsonObject &obj) {
    QFile f(dataPath());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    return f.write(QJsonDocument(obj).toJson(QJsonDocument::Indented)) >= 0;
}

QStringList categories() {
    return {"Общее", "Информационная безопасность", "Обучение", "Здоровье", "Работа"};
}
