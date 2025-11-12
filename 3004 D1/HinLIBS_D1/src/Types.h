#ifndef TYPES_H
#define TYPES_H
#include <QtCore>

// ---------- Item categories ----------
enum class ItemType { Fiction, NonFiction, Magazine, Movie, VideoGame };

// ---------- Users ----------
struct User {
    int id{};
    QString name;
    enum class Role { Patron, Librarian, Admin } role{Role::Patron};
};

// ---------- Catalogue item ----------
struct LibraryItem {
    int id{};
    ItemType type{ItemType::Fiction};
    QString title;
    QString authorOrCreator;
    int pubYear{};
    QString isbn;
    QString dewey;
    QString issueNumber;
    QDate   issueDate;
    QString genre;
    QString rating;
    enum class Status { Available, CheckedOut, Held, Lost, Repair } status{Status::Available};
};

// ---------- Loan ----------
struct Loan {
    int   id{};
    int   patronId{};
    int   itemId{};
    QDate checkoutAt;
    QDate dueAt;
    QDate checkinAt;   // invalid => active
};

// ---------- Hold ----------
struct Hold {
    int id{};
    int itemId{};
    int patronId{};
    QDateTime createdAt;
    bool canceled{false};
};
#endif
