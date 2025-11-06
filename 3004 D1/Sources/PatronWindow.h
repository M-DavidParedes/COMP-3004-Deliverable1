#ifndef PATRONWINDOW_H
#define PATRONWINDOW_H

#include <QMainWindow>
#include <QString>

class QTableView;
class QPushButton;
class QLineEdit;
class QStandardItemModel;
class Library;

class PatronWindow : public QMainWindow {
    Q_OBJECT
public:
    PatronWindow(Library* lib, const QString& patronName, QWidget* parent = nullptr);

private slots:
    void onBorrow();
    void onReturn();
    void onPlaceHold();
    void onCancelHold();

private:
    Library* lib_;
    QString patronName_;

    // Catalogue tab
    QTableView* catView_;
    QPushButton* borrowBtn_;
    QPushButton* holdBtn_;

    // Account tab
    QTableView* loansView_;
    QTableView* holdsView_;
    QPushButton* returnBtn_;
    QPushButton* cancelHoldBtn_;

    // Models
    QStandardItemModel* loansModel_;
    QStandardItemModel* holdsModel_;

    int selectedItemIdFromTable(QTableView* tv, int idColumn = 0) const;
    void toast(const QString& msg, bool ok=true);
};

#endif // PATRONWINDOW_H
