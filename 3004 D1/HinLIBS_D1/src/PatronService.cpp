#include "PatronService.h"
#include <algorithm>

PatronService::PatronService(IStorage& impl)
    : m_impl(impl), m_catalog(impl) {}

const QVector<LibraryItem>& PatronService::browse() const {
    return m_catalog.all();
}

QString PatronService::borrow(int patronId, int itemId) {
    auto* item = m_catalog.byId(itemId);
    if (!item) return "Item not found.";
    if (item->status != LibraryItem::Status::Available)
        return "Item is not available.";

    // Enforce max active loans
    int activeCount = 0;
    for (const auto& ln : m_impl.loans())
        if (ln.patronId == patronId && !ln.checkinAt.isValid())
            ++activeCount;
    if (activeCount >= MaxLoans)
        return "You already have the maximum number of active loans (3).";

    // If there is a hold queue, only first-in-queue patron can borrow
    auto queue = holdQueue(itemId);
    if (!queue.isEmpty() && queue.front().patronId != patronId)
        return "This item is on hold for another patron.";

    // Create loan
    Loan loan;
    loan.id       = m_impl.nextLoanId();
    loan.patronId = patronId;
    loan.itemId   = itemId;
    loan.checkoutAt = QDate::currentDate();
    loan.dueAt      = loan.checkoutAt.addDays(LoanDays);
    loan.checkinAt  = QDate(); // invalid => active
    m_impl.loans().push_back(loan);

    item->status = LibraryItem::Status::CheckedOut;

    // If borrower was first in queue, consume their hold
    if (!queue.isEmpty() && queue.front().patronId == patronId) {
        const int firstId = queue.front().id;
        for (auto& h : m_impl.holds()) {
            if (h.id == firstId) { h.canceled = true; break; }
        }
    }
    return "Checked out successfully.";
}

QString PatronService::returnItem(int patronId, int itemId) {
    for (auto& ln : m_impl.loans()) {
        if (ln.patronId == patronId && ln.itemId == itemId && !ln.checkinAt.isValid()) {
            ln.checkinAt = QDate::currentDate();

            if (auto* it = m_catalog.byId(itemId)) {
                auto queue = holdQueue(itemId);
                it->status = queue.isEmpty() ? LibraryItem::Status::Available
                                             : LibraryItem::Status::Held;
            }
            return "Returned successfully.";
        }
    }
    return "No active loan found for this item.";
}

QString PatronService::placeHold(int patronId, int itemId) {
    auto* item = m_catalog.byId(itemId);
    if (!item) return "Item not found.";
    if (item->status == LibraryItem::Status::Available)
        return "Cannot place a hold on an available item.";

    // Prevent duplicate active hold
    for (const auto& h : m_impl.holds())
        if (!h.canceled && h.itemId == itemId && h.patronId == patronId)
            return "You already have an active hold for this item.";

    Hold hold;
    hold.id       = m_impl.nextHoldId();
    hold.itemId   = itemId;
    hold.patronId = patronId;
    hold.createdAt = QDateTime::currentDateTime();
    hold.canceled  = false;
    m_impl.holds().push_back(hold);

    return QString("Hold placed. Your position: %1").arg(queuePosition(patronId, itemId));
}

QString PatronService::cancelHold(int patronId, int itemId) {
    bool found = false;
    for (auto& h : m_impl.holds()) {
        if (!h.canceled && h.itemId == itemId && h.patronId == patronId) {
            h.canceled = true;
            found = true;
        }
    }
    if (!found) return "You don't have an active hold for this item.";
    return "Hold canceled.";
}

QString PatronService::accountStatus(int patronId) const {
    QString s;

    s += "Active Loans:\n";
    for (const auto& ln : m_impl.loans()) {
        if (ln.patronId == patronId && !ln.checkinAt.isValid()) {
            const LibraryItem* it = nullptr;
            for (const auto& i : m_impl.items())
                if (i.id == ln.itemId) { it = &i; break; }
            const int daysRemaining = QDate::currentDate().daysTo(ln.dueAt);
            s += QString("- %1 | Due: %2 | %3 days remaining\n")
                    .arg(it ? it->title : QString("(unknown)"))
                    .arg(ln.dueAt.toString("yyyy-MM-dd"))
                    .arg(daysRemaining);
        }
    }

    s += "\nActive Holds:\n";
    for (const auto& h : orderedActiveHolds()) {
        if (h.patronId == patronId) {
            const LibraryItem* it = nullptr;
            for (const auto& i : m_impl.items())
                if (i.id == h.itemId) { it = &i; break; }
            s += QString("- %1 | Queue position: %2\n")
                    .arg(it ? it->title : QString("(unknown)"))
                    .arg(queuePosition(patronId, h.itemId));
        }
    }

    return s;
}

QVector<Hold> PatronService::orderedActiveHolds() const {
    QVector<Hold> hs;
    for (const auto& h : m_impl.holds())
        if (!h.canceled) hs.push_back(h);
    std::sort(hs.begin(), hs.end(), [](const Hold& a, const Hold& b) {
        if (a.itemId != b.itemId) return a.itemId < b.itemId;
        return a.createdAt < b.createdAt;
    });
    return hs;
}

QVector<Hold> PatronService::holdQueue(int itemId) const {
    QVector<Hold> q;
    for (const auto& h : m_impl.holds())
        if (!h.canceled && h.itemId == itemId) q.push_back(h);
    std::sort(q.begin(), q.end(),
              [](const Hold& a, const Hold& b) { return a.createdAt < b.createdAt; });
    return q;
}

int PatronService::queuePosition(int patronId, int itemId) const {
    auto q = holdQueue(itemId);
    for (int i = 0; i < q.size(); ++i)
        if (q[i].patronId == patronId) return i + 1;
    return -1;
}
