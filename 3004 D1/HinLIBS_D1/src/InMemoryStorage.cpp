#include "InMemoryStorage.h"

InMemoryStorage::InMemoryStorage() { seed(); }

const User* InMemoryStorage::findUserByName(const QString& name) {
    for (const auto& u : m_users)
        if (u.name.compare(name, Qt::CaseInsensitive) == 0)
            return &u;
    return nullptr;
}

const QVector<User>& InMemoryStorage::users() const { return m_users; }
QVector<LibraryItem>& InMemoryStorage::items() { return m_items; }
const QVector<LibraryItem>& InMemoryStorage::items() const { return m_items; }
QVector<Loan>& InMemoryStorage::loans() { return m_loans; }
const QVector<Loan>& InMemoryStorage::loans() const { return m_loans; }
QVector<Hold>& InMemoryStorage::holds() { return m_holds; }
const QVector<Hold>& InMemoryStorage::holds() const { return m_holds; }

int InMemoryStorage::nextLoanId() { return ++m_loanSeq; }
int InMemoryStorage::nextHoldId() { return ++m_holdSeq; }

LibraryItem InMemoryStorage::makeItem(int id, ItemType t, const QString& title, const QString& author,
                                      int year, const QString& isbn, const QString& dewey,
                                      const QString& issueNo, const QDate& issueDate,
                                      const QString& genre, const QString& rating) {
    LibraryItem it;
    it.id = id;
    it.type = t;
    it.title = title;
    it.authorOrCreator = author;
    it.pubYear = year;
    it.isbn = isbn;
    it.dewey = dewey;
    it.issueNumber = issueNo;
    it.issueDate = issueDate;
    it.genre = genre;
    it.rating = rating;
    return it;
}

// sources/InMemoryStorage.cpp
void InMemoryStorage::seed() {
    m_users.clear();
    m_users.reserve(7);

    User u;

    u.id = 1; u.name = QStringLiteral("Alice");     u.role = User::Role::Patron;   m_users.push_back(u);
    u.id = 2; u.name = QStringLiteral("Bruno");     u.role = User::Role::Patron;   m_users.push_back(u);
    u.id = 3; u.name = QStringLiteral("Chloe");     u.role = User::Role::Patron;   m_users.push_back(u);
    u.id = 4; u.name = QStringLiteral("Diego");     u.role = User::Role::Patron;   m_users.push_back(u);
    u.id = 5; u.name = QStringLiteral("Elsa");      u.role = User::Role::Patron;   m_users.push_back(u);
    u.id = 6; u.name = QStringLiteral("Libby");     u.role = User::Role::Librarian;m_users.push_back(u);
    u.id = 7; u.name = QStringLiteral("RootAdmin"); u.role = User::Role::Admin;    m_users.push_back(u);

    // --- Items ---
    m_items.clear();
    int id = 1;

    // 5 Fiction
    m_items.push_back(makeItem(id++, ItemType::Fiction,    "The Silent Lake", "J. Hart", 2012, "9780000000001"));
    m_items.push_back(makeItem(id++, ItemType::Fiction,    "Ash & Ember",     "L. Zhou", 2020, "9780000000002"));
    m_items.push_back(makeItem(id++, ItemType::Fiction,    "Paper Moons",     "S. Ahmed",2015, "9780000000003"));
    m_items.push_back(makeItem(id++, ItemType::Fiction,    "Grey Sparrow",    "M. Chan", 2018, "9780000000004"));
    m_items.push_back(makeItem(id++, ItemType::Fiction,    "Northwind",       "K. Patel", 2021, "9780000000005"));

    // 5 Non-fiction (with Dewey)
    m_items.push_back(makeItem(id++, ItemType::NonFiction, "Quantum Basics",  "R. Ng",   2019, "9780000000010", "530.12"));
    m_items.push_back(makeItem(id++, ItemType::NonFiction, "Birds of Ontario","H. Singh",2017, "9780000000011", "598.20"));
    m_items.push_back(makeItem(id++, ItemType::NonFiction, "Data Sketches",   "E. Cruz", 2022, "9780000000012", "006.74"));
    m_items.push_back(makeItem(id++, ItemType::NonFiction, "History of AI",   "T. Roy",  2023, "9780000000013", "006.30"));
    m_items.push_back(makeItem(id++, ItemType::NonFiction, "Healthy Baking",  "A. Wang", 2016, "9780000000014", "641.86"));

    // 3 Magazines
    m_items.push_back(makeItem(id++, ItemType::Magazine,   "Tech Today",    "Editorial", 2025, {}, {}, "Vol.58#4", QDate(2025,9,1)));
    m_items.push_back(makeItem(id++, ItemType::Magazine,   "Nature Weekly", "Editorial", 2025, {}, {}, "Vol.311#12", QDate(2025,10,7)));
    m_items.push_back(makeItem(id++, ItemType::Magazine,   "Film Digest",   "Editorial", 2025, {}, {}, "No.102", QDate(2025,8,15)));

    // 3 Movies
    m_items.push_back(makeItem(id++, ItemType::Movie,      "Starlight",     "Director A", 2011, {}, {}, {}, {}, "Sci-Fi",    "PG-13"));
    m_items.push_back(makeItem(id++, ItemType::Movie,      "Copper Roads",  "Director B", 2018, {}, {}, {}, {}, "Drama",     "R"));
    m_items.push_back(makeItem(id++, ItemType::Movie,      "Tiny Kingdom",  "Director C", 2020, {}, {}, {}, {}, "Animation", "G"));

    // 4 Video Games
    m_items.push_back(makeItem(id++, ItemType::VideoGame,  "Skyward Forge", "Studio X", 2019, {}, {}, {}, {}, "RPG",      "T"));
    m_items.push_back(makeItem(id++, ItemType::VideoGame,  "Neon Drift",    "Studio Y", 2023, {}, {}, {}, {}, "Racing",   "E10+"));
    m_items.push_back(makeItem(id++, ItemType::VideoGame,  "Meadow",        "Studio Z", 2017, {}, {}, {}, {}, "Adventure","E"));
    m_items.push_back(makeItem(id++, ItemType::VideoGame,  "Iron Frontier", "Studio W", 2024, {}, {}, {}, {}, "Strategy", "T"));
}
