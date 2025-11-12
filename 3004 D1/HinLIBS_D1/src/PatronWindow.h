#ifndef PATRONWINDOW_H
#define PATRONWINDOW_H
#include <QtWidgets>
#include "PatronService.h"

class PatronWindow : public QMainWindow {
    Q_OBJECT
public:
    PatronWindow(User user, IStorage& storage, QWidget* parent = nullptr);

private slots:
    void populate();
    void showAccount();
    void borrow();
    void returnItem();
    void placeHold();
    void cancelHold();

private:
    static QString typeToString(ItemType t);
    static QString statusToString(LibraryItem::Status s);

    // returns selected item id; sets *ok=false if none/invalid; returns -1 in that case
    int currentItemId(bool* ok = nullptr) const;

    User m_user;
    PatronService m_service;
    QTableWidget* m_list{nullptr};
};
#endif // PATRONWINDOW_H
