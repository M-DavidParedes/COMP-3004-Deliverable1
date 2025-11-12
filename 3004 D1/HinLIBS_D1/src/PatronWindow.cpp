#include "PatronWindow.h"

PatronWindow::PatronWindow(User user, IStorage& storage, QWidget* parent)
    : QMainWindow(parent), m_user(std::move(user)), m_service(storage) {
    setWindowTitle(QString("HinLIBS — Patron: %1").arg(m_user.name));
    resize(900, 600);

    auto* central = new QWidget; setCentralWidget(central);
    auto* layout = new QVBoxLayout(central);

    auto* refreshBtn = new QPushButton("Refresh Catalogue");
    auto* accountBtn = new QPushButton("View Account");
    auto* row1 = new QHBoxLayout; row1->addWidget(refreshBtn); row1->addStretch(); row1->addWidget(accountBtn);
    layout->addLayout(row1);

    m_list = new QTableWidget; m_list->setColumnCount(5);
    m_list->setHorizontalHeaderLabels({"ID","Title","Type","Author/Creator","Status"});
    m_list->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_list->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_list->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(m_list);

    auto* borrowBtn = new QPushButton("Borrow");
    auto* returnBtn = new QPushButton("Return");
    auto* holdBtn = new QPushButton("Place Hold");
    auto* cancelHoldBtn = new QPushButton("Cancel Hold");
    auto* row2 = new QHBoxLayout;
    row2->addWidget(borrowBtn);
    row2->addWidget(returnBtn);
    row2->addWidget(holdBtn);
    row2->addWidget(cancelHoldBtn);
    row2->addStretch();
    layout->addLayout(row2);

    connect(refreshBtn, &QPushButton::clicked, this, &PatronWindow::populate);
    connect(accountBtn, &QPushButton::clicked, this, &PatronWindow::showAccount);
    connect(borrowBtn,  &QPushButton::clicked, this, &PatronWindow::borrow);
    connect(returnBtn,  &QPushButton::clicked, this, &PatronWindow::returnItem);
    connect(holdBtn,    &QPushButton::clicked, this, &PatronWindow::placeHold);
    connect(cancelHoldBtn, &QPushButton::clicked, this, &PatronWindow::cancelHold);

    populate();
}

void PatronWindow::populate() {
    const auto& items = m_service.browse();
    m_list->setRowCount(items.size());
    int r=0; for (const auto& it : items) {
        m_list->setItem(r,0, new QTableWidgetItem(QString::number(it.id)));
        m_list->setItem(r,1, new QTableWidgetItem(it.title));
        m_list->setItem(r,2, new QTableWidgetItem(typeToString(it.type)));
        m_list->setItem(r,3, new QTableWidgetItem(it.authorOrCreator));
        m_list->setItem(r,4, new QTableWidgetItem(statusToString(it.status)));
        ++r;
    }
}

void PatronWindow::showAccount() {
    QMessageBox::information(this, "Account Status", m_service.accountStatus(m_user.id));
}

void PatronWindow::borrow() {
    bool ok=false; int id = currentItemId(&ok); if (!ok) return;
    auto msg = m_service.borrow(m_user.id, id);
    QMessageBox::information(this, "Borrow", msg);
    populate();
}

void PatronWindow::returnItem() {
    bool ok=false; int id = currentItemId(&ok); if (!ok) return;
    auto msg = m_service.returnItem(m_user.id, id);
    QMessageBox::information(this, "Return", msg);
    populate();
}

void PatronWindow::placeHold() {
    bool ok=false; int id = currentItemId(&ok); if (!ok) return;
    auto msg = m_service.placeHold(m_user.id, id);
    QMessageBox::information(this, "Place Hold", msg);
    populate();
}

void PatronWindow::cancelHold() {
    bool ok=false; int id = currentItemId(&ok); if (!ok) return;
    auto msg = m_service.cancelHold(m_user.id, id);
    QMessageBox::information(this, "Cancel Hold", msg);
    populate();
}

int PatronWindow::currentItemId(bool* ok) const {
    int row = m_list->currentRow();
    if (row < 0) {
        QMessageBox::warning(nullptr, "Select", "Select an item row first.");
        if (ok) *ok = false;
        return -1;
    }
    bool conv=false;
    int id = m_list->item(row,0)->text().toInt(&conv);
    if (ok) *ok = conv;
    if (!conv) return -1;
    return id;
}

QString PatronWindow::typeToString(ItemType t) {
    switch (t) {
        case ItemType::Fiction:    return "Fiction";
        case ItemType::NonFiction: return "Non-Fiction";
        case ItemType::Magazine:   return "Magazine";
        case ItemType::Movie:      return "Movie";
        case ItemType::VideoGame:  return "Video Game";
    }
    return "?";
}

QString PatronWindow::statusToString(LibraryItem::Status s) {
    switch (s) {
        case LibraryItem::Status::Available:  return "Available";
        case LibraryItem::Status::CheckedOut: return "Checked Out";
        case LibraryItem::Status::Held:       return "Held";
        case LibraryItem::Status::Lost:       return "Lost";
        case LibraryItem::Status::Repair:     return "Repair";
    }
    return "?";
}
