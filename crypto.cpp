#include "crypto.h"
#include <QCryptographicHash>

QByteArray hmacSha256(const QByteArray &key, const QByteArray &message) {
    QByteArray k = key;
    if (k.size() > 64) k = QCryptographicHash::hash(k, QCryptographicHash::Sha256);
    k = k.leftJustified(64, char(0), true);
    QByteArray o(64, char(0x5c)), i(64, char(0x36));
    for (int n = 0; n < 64; ++n) {
        o[n] = char(o[n] ^ k[n]);
        i[n] = char(i[n] ^ k[n]);
    }
    return QCryptographicHash::hash(
        o + QCryptographicHash::hash(i + message, QCryptographicHash::Sha256),
        QCryptographicHash::Sha256);
}

QByteArray pbkdf2(const QByteArray &password, const QByteArray &salt, int rounds) {
    QByteArray block = salt + QByteArray::fromHex("00000001");
    QByteArray u = hmacSha256(password, block), result = u;
    for (int n = 1; n < rounds; ++n) {
        u = hmacSha256(password, u);
        for (int j = 0; j < result.size(); ++j)
            result[j] = char(result[j] ^ u[j]);
    }
    return result.toHex();
}
