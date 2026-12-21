#ifndef CRYPTO_H
#define CRYPTO_H

#include <QByteArray>

QByteArray hmacSha256(const QByteArray &key, const QByteArray &message);
QByteArray pbkdf2(const QByteArray &password, const QByteArray &salt, int rounds = 120000);

#endif // CRYPTO_H
