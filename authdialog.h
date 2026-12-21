#ifndef AUTH_DIALOG_H
#define AUTH_DIALOG_H

#include <QDialog>
#include <QLineEdit>

class AuthDialog : public QDialog {
    Q_OBJECT
public:
    explicit AuthDialog(QWidget *parent = nullptr);
    QString username() const { return currentUser; }

private slots:
    void doRegister();
    void doLogin();

private:
    QLineEdit *user{};
    QLineEdit *pass{};
    QString currentUser;
};

#endif // AUTH_DIALOG_H
