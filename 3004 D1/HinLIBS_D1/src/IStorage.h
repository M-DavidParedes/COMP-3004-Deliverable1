#ifndef ISTORAGE_H
#define ISTORAGE_H
#include <QtCore>
#include "Types.h"

class IStorage {
public:
    virtual ~IStorage() = default;

    // Users
    virtual const User* findUserByName(const QString& name) = 0;
    virtual const QVector<User>& users() const = 0;

    // Items
    virtual QVector<LibraryItem>& items() = 0;
    virtual const QVector<LibraryItem>& items() const = 0;

    // Loans
    virtual QVector<Loan>& loans() = 0;
    virtual const QVector<Loan>& loans() const = 0;

    // Holds
    virtual QVector<Hold>& holds() = 0;
    virtual const QVector<Hold>& holds() const = 0;

    // IDs
    virtual int nextLoanId() = 0;
    virtual int nextHoldId() = 0;
};

#endif // ISTORAGE_H
