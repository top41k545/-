#ifndef STORAGE_H
#define STORAGE_H

#include <QString>
#include <QStringList>
#include <QJsonObject>

QString dataPath();
QJsonObject readStore();
bool writeStore(const QJsonObject &obj);
QStringList categories();

#endif // STORAGE_H
