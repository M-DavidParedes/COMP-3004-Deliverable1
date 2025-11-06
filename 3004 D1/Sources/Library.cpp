#include "Library.h"
#include <QBrush>

Library::Library(QObject* parent) : QObject(parent) {
    catModel_.setColumnCount(6);
    catModel_.setHorizontalHeaderLabels({"ID", "Title", "Creator", "Format", "Status", "Details"});
    loadDefaults();
}

void Library::loadDefaults() {
    items_.clear();
    users_.clear();

    int id = 1;
    // 5 Fiction
    items_.push_back(std::make_shared<FictionBook>(id++, "The Silent Sea", "A. Carter"));
    items_.push_back(std::make_shared<FictionBook>(id++, "Glass Gardens", "E. Monroe"));
    items_.push_back(std::make_shared<FictionBook>(id++, "Stormward", "K. Liu"));
    items_.push_back(std::make_shared<FictionBook>(id++, "Ash & Ink", "R. Hale"));
    items_.push_back(std::make_shared<FictionBook>(id++, "Winter’s Mark", "T. Nguyen"));

    // 5 Non-Fiction (with Dewey)
    items_.push_back(std::make_shared<NonFictionBook>(id++, "Intro to Algorithms", "Cormen", "005.1"));
    items_.push_back(std::make_shared<NonFictionBook>(id++, "Microeconomics", "Krugman", "338.5"));
    items_.push_back(std::make_shared<NonFictionBook>(id++, "Astrophysics Basics", "Tyson", "520"));
    items_.push_back(std::make_shared<NonFictionBook>(id++, "Human Anatomy", "Marieb", "611"));
    items_.push_back(std::make_shared<NonFictionBook>(id++, "History of Canada", "Morton", "971"));

    // 3 Magazines (issue + pub date)
    items_.push_back(std::make_shared<Magazine>(id++, "Tech Monthly", 142, QDate(2025, 10, 1)));
    items_.push_back(std::make_shared<Magazine>(id++, "World Science", 88, QDate(2025, 9, 15)));
    items_.push_back(std::make_shared<Magazine>(id++, "Cinema Now", 27, QDate(2025, 8, 20)));

    // 3 Movies (genre + rating)
    items_.push_back(std::make_shared<Movie>(id++, "Aurora", "J. Nolan", "Sci-Fi", "PG-13"));
    items_.push_back(std::make_shared<Movie>(id++, "Hidden Streets", "M. Jenkins", "Drama", "R"));
    items_.push_back(std::make_shared<Movie>(id++, "Skybound", "S. Reeves", "Action", "PG-13"));

    // 4 Video Games (genre + rating)
    items_.push_back(std::make_shared<VideoGame>(id++, "Crystal Run", "BlueFox", "Platformer", "E"));
    items_.push_back(std::make_shared<VideoGame>(id++, "Night’s Edge", "IronOak", "RPG", "T"));
    items_.push_back(std::make_shared<VideoGame>(id++, "Sector Nine", "NovaPlay", "Shooter", "M"));
    items_.push_back(std::make_shared<VideoGame>(id++, "Farm Folks", "Sunseed", "Simulation", "E"));

    // Users: 5 patrons + 1 librarian + 1 admin
    users_.push_back(std::make_shared<Patron>("Patron One"));
    users_.push_back(std::make_shared<Patron>("Patron Two"));
    users_.push_back(std::make_shared<Patron>("Patron Three"));
    users_.push_back(std::make_shared<Patron>("Patron Four"));
    users_.push_back(std::make_shared<Patron>("Patron Five"));
    users_.push_back(std::make_shared<Librarian>("Libby"));
    users_.push_back(std::make_shared<SysAdmin>("Root"));

    rebuildCatalogueModel();
    emit dataChanged();
}

std::shared_ptr<User> Library::findUserByName(const QString& name) const {
    for (auto& u : users_) {
        if (u->name.compare(name, Qt::CaseInsensitive) == 0) return u;
    }
    return nullptr;
}

QStandardItemModel* Library::catalogueModel() {
    return &catModel_;
}

void Library::rebuildCatalogueModel() {
    catModel_.removeRows(0, catModel_.rowCount());
    for (const auto& it : items_) {
        QList<QStandardItem*> row;
        auto idItem = new QStandardItem(QString::number(it->id));
        auto tItem = new QStandardItem(it->title);
        auto cItem = new QStandardItem(it->creator);
        auto fItem = new QStandardItem(it->format);
        auto sItem = new QStandardItem(it->status == ItemStatus::Available ? "Available" : "Checked Out");
        auto dItem = new QStandardItem(it->details());

        if (it->status == ItemStatus::CheckedOut) {
            sItem->setForeground(QBrush(Qt::red));
        } else {
            sItem->setForeground(QBrush(Qt::darkGreen));
        }

        row << idItem << tItem << cItem << fItem << sItem << dItem;
        catModel_.appendRow(row);
    }
}

void Library::rebuildLoansModel(const QString& patronName, QStandardItemModel* into) {
    into->clear();
    into->setColumnCount(4);
    into->setHorizontalHeaderLabels({"Item ID", "Title", "Due Date", "Days Remaining"});

    auto p = getPatron(patronName);
    if (!p) return;

    const auto today = QDate::currentDate();
    for (const auto& kv : p->activeLoans) {
        auto it = getItem(kv.first);
        if (!it) continue;
        const auto due = kv.second;
        int days = today.daysTo(due.date());

        QList<QStandardItem*> row;
        row << new QStandardItem(QString::number(it->id))
            << new QStandardItem(it->title)
            << new QStandardItem(due.toString("yyyy-MM-dd"))
            << new QStandardItem(QString::number(days));
        into->appendRow(row);
    }
}

void Library::rebuildHoldsModel(const QString& patronName, QStandardItemModel* into) {
    into->clear();
    into->setColumnCount(3);
    into->setHorizontalHeaderLabels({"Item ID", "Title", "Queue Position"});

    int pos;
    for (const auto& it : items_) {
        pos = 1;
        for (const auto& qn : it->holdQueue) {
            if (qn.compare(patronName, Qt::CaseInsensitive) == 0) {
                QList<QStandardItem*> row;
                row << new QStandardItem(QString::number(it->id))
                    << new QStandardItem(it->title)
                    << new QStandardItem(QString::number(pos));
                into->appendRow(row);
                break;
            }
            ++pos;
        }
    }
}

QStandardItemModel* Library::loansModel(const QString& patronName) {
    auto* model = new QStandardItemModel(this);
    rebuildLoansModel(patronName, model);
    connect(this, &Library::dataChanged, model, [=](){ rebuildLoansModel(patronName, model); });
    return model;
}

QStandardItemModel* Library::holdsModel(const QString& patronName) {
    auto* model = new QStandardItemModel(this);
    rebuildHoldsModel(patronName, model);
    connect(this, &Library::dataChanged, model, [=](){ rebuildHoldsModel(patronName, model); });
    return model;
}

std::shared_ptr<Item> Library::getItem(int itemId) {
    for (auto& it : items_) if (it->id == itemId) return it;
    return nullptr;
}

std::shared_ptr<Patron> Library::getPatron(const QString& patronName) {
    for (auto& u : users_) {
        if (u->type == UserType::Patron &&
            u->name.compare(patronName, Qt::CaseInsensitive) == 0) {
            return std::static_pointer_cast<Patron>(u);
        }
    }
    return nullptr;
}

bool Library::borrowItem(const QString& patronName, int itemId, QString& error) {
    auto p = getPatron(patronName);
    if (!p) { error = "Patron not found."; return false; }

    auto it = getItem(itemId);
    if (!it) { error = "Item not found."; return false; }

    // already checked out?
    if (it->status == ItemStatus::CheckedOut) {
        error = "Item is already checked out.";
        return false;
    }

    // Holds FIFO: if there is a queue, only front can borrow
    if (!it->holdQueue.empty() &&
        it->holdQueue.front().compare(patronName, Qt::CaseInsensitive) != 0) {
        error = "Item on hold for another patron; you are not first in queue.";
        return false;
    }

    // Loan limit
    if (static_cast<int>(p->activeLoans.size()) >= MAX_ACTIVE_LOANS) {
        error = "Loan limit reached (3 items).";
        return false;
    }

    it->status = ItemStatus::CheckedOut;

    // If patron was first in queue, pop them
    if (!it->holdQueue.empty() &&
        it->holdQueue.front().compare(patronName, Qt::CaseInsensitive) == 0) {
        it->holdQueue.pop_front();
    }

    const auto due = QDateTime::currentDateTime().addDays(LOAN_DAYS);
    p->activeLoans[it->id] = due;

    rebuildCatalogueModel();
    emit dataChanged();
    return true;
}

bool Library::returnItem(const QString& patronName, int itemId, QString& error) {
    auto p = getPatron(patronName);
    if (!p) { error = "Patron not found."; return false; }
    auto it = getItem(itemId);
    if (!it) { error = "Item not found."; return false; }

    auto found = p->activeLoans.find(itemId);
    if (found == p->activeLoans.end()) {
        error = "This item is not in your active loans.";
        return false;
    }

    p->activeLoans.erase(found);
    it->status = ItemStatus::Available;

    // Note: we do not auto-checkout to next hold; they must come borrow when available.
    rebuildCatalogueModel();
    emit dataChanged();
    return true;
}

bool Library::placeHold(const QString& patronName, int itemId, QString& error) {
    auto p = getPatron(patronName);
    if (!p) { error = "Patron not found."; return false; }
    auto it = getItem(itemId);
    if (!it) { error = "Item not found."; return false; }

    if (it->status == ItemStatus::Available) {
        error = "Item is available; no hold needed (you can borrow it).";
        return false;
    }

    // prevent duplicates in queue
    for (const auto& qn : it->holdQueue) {
        if (qn.compare(patronName, Qt::CaseInsensitive) == 0) {
            error = "You already have a hold on this item.";
            return false;
        }
    }

    it->holdQueue.push_back(patronName);
    // Also track in patron view list (not strictly needed if we derive from queues)
    p->holds.push_back(itemId);

    emit dataChanged();
    return true;
}

bool Library::cancelHold(const QString& patronName, int itemId, QString& error) {
    auto p = getPatron(patronName);
    if (!p) { error = "Patron not found."; return false; }
    auto it = getItem(itemId);
    if (!it) { error = "Item not found."; return false; }

    bool removed = false;
    for (auto itq = it->holdQueue.begin(); itq != it->holdQueue.end(); ++itq) {
        if (itq->compare(patronName, Qt::CaseInsensitive) == 0) {
            it->holdQueue.erase(itq);
            removed = true;
            break;
        }
    }
    if (!removed) {
        error = "You do not have a hold on this item.";
        return false;
    }

    // remove from patron's holds listing
    auto& hv = p->holds;
    hv.erase(std::remove(hv.begin(), hv.end(), itemId), hv.end());

    emit dataChanged();
    return true;
}
