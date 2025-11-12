#include "Account.h"
#include <algorithm>

QVector<Loan> Account::activeLoans() const {
    QVector<Loan> out;
    for (const auto& ln : m_impl.loans())
        if (ln.patronId == m_patronId && !ln.checkinAt.isValid())
            out.push_back(ln);
    return out;
}

QVector<Hold> Account::activeHolds() const {
    QVector<Hold> out;
    for (const auto& h : m_impl.holds())
        if (!h.canceled && h.patronId == m_patronId)
            out.push_back(h);
    std::sort(out.begin(), out.end(),
              [](const Hold& a, const Hold& b) { return a.createdAt < b.createdAt; });
    return out;
}
