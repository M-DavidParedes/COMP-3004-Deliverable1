#ifndef ACCOUNT_H
#define ACCOUNT_H
#include "IStorage.h"

class Account {
public:
    Account(IStorage& impl, int patronId) : m_impl(impl), m_patronId(patronId) {}
    QVector<Loan> activeLoans() const;
    QVector<Hold> activeHolds() const;

private:
    IStorage& m_impl;
    int m_patronId;
};

#endif // ACCOUNT_H
