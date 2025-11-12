#ifndef INMEMORYSTORAGE_H
#define INMEMORYSTORAGE_H
#include "IStorage.h"

class InMemoryStorage : public IStorage {
public:
    InMemoryStorage();

    const User* findUserByName(const QString& name) override;
    const QVector<User>& users() const override;

    QVector<LibraryItem>& items() override;
    const QVector<LibraryItem>& items() const override;

    QVector<Loan>& loans() override;
    const QVector<Loan>& loans() const override;

    QVector<Hold>& holds() override;
    const QVector<Hold>& holds() const override;

    int nextLoanId() override;
    int nextHoldId() override;

private:
    QVector<User> m_users;
    QVector<LibraryItem> m_items;
    QVector<Loan> m_loans;
    QVector<Hold> m_holds;
    int m_loanSeq{0};
    int m_holdSeq{0};

    static LibraryItem makeItem(int id, ItemType t, const QString& title, const QString& author,
        int year, const QString& isbn = {}, const QString& dewey = {},
        const QString& issueNo = {}, const QDate& issueDate = {},
        const QString& genre = {}, const QString& rating = {});
    void seed();
};

#endif // INMEMORYSTORAGE_H
