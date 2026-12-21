#include "authdialog.h"
#include "crypto.h"
#include "storage.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QJsonObject>
#include <QRandomGenerator>

AuthDialog::AuthDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Трекер привычек — вход");
    setMinimumWidth(390);

    auto *layout = new QVBoxLayout(this);

    auto *title = new QLabel("Трекер привычек");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:22px;font-weight:700;color:#2457a7;padding:12px");
    layout->addWidget(title);

    auto *form = new QFormLayout;
    user = new QLineEdit; user->setPlaceholderText("Имя пользователя");
    pass = new QLineEdit; pass->setEchoMode(QLineEdit::Password);
    pass->setPlaceholderText("Пароль");
    form->addRow("Пользователь:", user);
    form->addRow("Пароль:", pass);
    layout->addLayout(form);

    auto *login = new QPushButton("Войти");
    auto *reg = new QPushButton("Создать аккаунт");
    login->setDefault(true);
    layout->addWidget(login);
    layout->addWidget(reg);

    connect(login, &QPushButton::clicked, this, &AuthDialog::doLogin);
    connect(reg, &QPushButton::clicked, this, &AuthDialog::doRegister);
}

void AuthDialog::doRegister() {
    const QString u = user->text().trimmed(), p = pass->text();
    if (u.size() < 3 || p.size() < 8) {
        QMessageBox::warning(this, "Проверка данных",
            "Имя пользователя — не менее 3 символов, пароль — не менее 8.");
        return;
    }

    auto root = readStore();
    if (root.contains("users") && root["users"].toObject().contains(u)) {
        QMessageBox::warning(this, "Регистрация", "Такой пользователь уже существует.");
        return;
    }

    QByteArray salt(16, Qt::Uninitialized);
    for (int i = 0; i < salt.size(); ++i)
        salt[i] = char(QRandomGenerator::global()->generate() & 0xff);

    QJsonObject users = root["users"].toObject();
    users.insert(u, QJsonObject{
        {"salt", QString::fromLatin1(salt.toHex())},
        {"hash", QString::fromLatin1(pbkdf2(p.toUtf8(), salt))}
    });
    root["users"] = users;

    if (!writeStore(root)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить данные.");
        return;
    }
    currentUser = u;
    accept();
}

void AuthDialog::doLogin() {
    const QString u = user->text().trimmed(), p = pass->text();
    auto root = readStore();
    const auto users = root["users"].toObject();

    if (!users.contains(u)) {
        QMessageBox::warning(this, "Вход", "Пользователь не найден.");
        return;
    }

    const auto account = users[u].toObject();
    const QByteArray salt = QByteArray::fromHex(account["salt"].toString().to
