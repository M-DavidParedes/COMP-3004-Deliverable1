#ifndef PATRONSERVICE_H
#define PATRONSERVICE_H
#include "Catalog.h"

class PatronService {
public:
    explicit PatronService(IStorage& impl);

    static constexpr int MaxLoans = 3;
    static constexpr int LoanDays = 14;

    const QVector<LibraryItem>& browse() const;
    QString borrow(int patronId, int itemId);
    QString returnItem(int patronId, int itemId);
    QString placeHold(int patronId, int itemId);
    QString cancelHold(int patronId, int itemId);
    QString accountStatus(int patronId) const;

private:
    IStorage& m_impl;
    Catalog m_catalog;

    QVector<Hold> orderedActiveHolds() const;
    QVector<Hold> holdQueue(int itemId) const;
    int queuePosition(int patronId, int itemId) const;
};
#endif // PATRONSERVICE_H
