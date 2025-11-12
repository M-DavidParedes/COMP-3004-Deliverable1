#ifndef STARTDIALOG_H
#define STARTDIALOG_H
#include <QtWidgets>
#include "IStorage.h"

class StartDialog : public QDialog {
    Q_OBJECT
public:
    explicit StartDialog(IStorage& storage, QWidget* parent = nullptr);

signals:
    void openPatron(const User& u);

private slots:
    void onLogin();

private:
    IStorage& m_storage;
    QLineEdit* m_edit{nullptr};
};
#endif // STARTDIALOG_H
