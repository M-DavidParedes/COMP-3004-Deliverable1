#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QDateTime>
#include <deque>
#include <memory>
#include <vector>
#include <map>

// ---------- Users ----------
enum class UserType { Patron, Librarian, Admin };

struct User {
    QString name;
    UserType type;
    explicit User(QString n, UserType t) : name(std::move(n)), type(t) {}
    virtual ~User() = default;
};

struct Patron : public User {
    // itemId -> due
    std::map<int, QDateTime> activeLoans;
    // holds: vector of item ids
    std::vector<int> holds;
    explicit Patron(QString n) : User(std::move(n), UserType::Patron) {}
};

struct Librarian : public User {
    explicit Librarian(QString n) : User(std::move(n), UserType::Librarian) {}
};

struct SysAdmin : public User {
    explicit SysAdmin(QString n) : User(std::move(n), UserType::Admin) {}
};

// ---------- Items ----------
enum class ItemStatus { Available, CheckedOut };

// Ratings simple enum/string passthrough for demo
using Rating = QString;

class Item {
public:
    int id;
    QString title;
    QString creator; // author/director/studio/etc.
    QString format;  // Book, Magazine, Movie, Video Game
    ItemStatus status = ItemStatus::Available;

    // Holds FIFO by patron name (unique-enough key in this assignment)
    std::deque<QString> holdQueue;

    virtual ~Item() = default;

    // Borrowing guard: if queue exists, first must be borrower
    bool canBorrowBy(const QString& patronName) const {
        if (status == ItemStatus::CheckedOut) return false;
        if (holdQueue.empty()) return true;
        return holdQueue.front().compare(patronName, Qt::CaseInsensitive) == 0;
    }

    // For table display
    virtual QString details() const = 0;

protected:
    Item(int id_, QString t, QString c, QString f)
        : id(id_), title(std::move(t)), creator(std::move(c)), format(std::move(f)) {}
};

class FictionBook : public Item {
public:
    FictionBook(int id_, const QString& t, const QString& a)
        : Item(id_, t, a, "Fiction Book") {}
    QString details() const override {
        return QString("Author: %1").arg(creator);
    }
};

class NonFictionBook : public Item {
public:
    QString dewey; // e.g., "005.133"
    NonFictionBook(int id_, const QString& t, const QString& a, const QString& dd)
        : Item(id_, t, a, "Non-Fiction Book"), dewey(dd) {}
    QString details() const override {
        return QString("Author: %1 | Dewey: %2").arg(creator, dewey);
    }
};

class Magazine : public Item {
public:
    int issue;
    QDate pubDate;
    Magazine(int id_, const QString& t, int issue_, const QDate& date_)
        : Item(id_, t, "Various", "Magazine"), issue(issue_), pubDate(date_) {}
    QString details() const override {
        return QString("Issue #%1 | Published: %2").arg(issue).arg(pubDate.toString("yyyy-MM-dd"));
    }
};

class Movie : public Item {
public:
    QString genre;
    Rating rating; // e.g., "PG-13"
    Movie(int id_, const QString& t, const QString& director, const QString& g, const Rating& r)
        : Item(id_, t, director, "Movie"), genre(g), rating(r) {}
    QString details() const override {
        return QString("Director: %1 | Genre: %2 | Rating: %3").arg(creator, genre, rating);
    }
};

class VideoGame : public Item {
public:
    QString genre;
    Rating rating; // e.g., "E", "T", "M"
    VideoGame(int id_, const QString& t, const QString& studio, const QString& g, const Rating& r)
        : Item(id_, t, studio, "Video Game"), genre(g), rating(r) {}
    QString details() const override {
        return QString("Studio: %1 | Genre: %2 | Rating: %3").arg(creator, genre, rating);
    }
};

#endif // MODELS_H
