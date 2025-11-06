#ifndef STARTUPDIALOG_H
#define STARTUPDIALOG_H

#include <QDialog>
#include <memory>

class QLineEdit;
class QPushButton;
class QLabel;
class Library;
class PatronWindow;

class StartupDialog : public QDialog {
    Q_OBJECT
public:
    explicit StartupDialog(Library* lib, QWidget* parent = nullptr);

private slots:
    void onEnter();

private:
    Library* lib_;
    QLineEdit* nameEdit_;
    QLabel* infoLabel_;
    QPushButton* enterBtn_;
    std::unique_ptr<PatronWindow> patronWin_; // held to keep window alive
};

#endif // STARTUPDIALOG_H
