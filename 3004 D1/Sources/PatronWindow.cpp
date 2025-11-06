#include "PatronWindow.h"
#include "Library.h"

#include <QTabWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QStandardItemModel>

PatronWindow::PatronWindow(Library* lib, const QString& patronName, QWidget* parent)
    : QMainWindow(parent), lib_(lib), patronName_(patronName)
{
    setWindowTitle(QString("HinLIBS – Patron: %1").arg(patronName_));
    resize(900, 560);

    auto* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // --- Browse Catalogue ---
    auto* catPage = new QWidget(this);
    auto* catV = new QVBoxLayout(catPage);

    catView_ = new QTableView(catPage);
    catView_->setModel(lib_->catalogueModel());
    catView_->setSelectionBehavior(QAbstractItemView::SelectRows);
    catView_->setSelectionMode(QAbstractItemView::SingleSelection);
    catView_->horizontalHeader()->setStretchLastSection(true);
    catView_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    catView_->setSortingEnabled(true);
    catV->addWidget(catView_);

    auto* catBtns = new QHBoxLayout();
    borrowBtn_ = new QPushButton("Borrow Selected", catPage);
    holdBtn_   = new QPushButton("Place Hold", catPage);
    catBtns->addStretch();
    catBtns->addWidget(borrowBtn_);
    catBtns->addWidget(holdBtn_);
    catV->addLayout(catBtns);

    tabs->addTab(catPage, "Browse Catalogue");

    // --- My Account ---
    auto* acctPage = new QWidget(this);
    auto* acctV = new QVBoxLayout(acctPage);

    // Loans
    loansModel_ = lib_->loansModel(patronName_);
    loansView_ = new QTableView(acctPage);
    loansView_->setModel(loansModel_);
    loansView_->setSelectionBehavior(QAbstractItemView::SelectRows);
    loansView_->setSelectionMode(QAbstractItemView::SingleSelection);
    loansView_->horizontalHeader()->setStretchLastSection(true);
    loansView_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    loansView_->setSortingEnabled(true);

    // Holds
    holdsModel_ = lib_->holdsModel(patronName_);
    holdsView_ = new QTableView(acctPage);
    holdsView_->setModel(holdsModel_);
    holdsView_->setSelectionBehavior(QAbstractItemView::SelectRows);
    holdsView_->setSelectionMode(QAbstractItemView::SingleSelection);
    holdsView_->horizontalHeader()->setStretchLastSection(true);
    holdsView_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    holdsView_->setSortingEnabled(true);

    acctV->addWidget(new QLabel("Active Loans", acctPage));
    acctV->addWidget(loansView_);
    acctV->addWidget(new QLabel("Active Holds", acctPage));
    acctV->addWidget(holdsView_);

    auto* acctBtns = new QHBoxLayout();
    returnBtn_ = new QPushButton("Return Selected Loan", acctPage);
    cancelHoldBtn_ = new QPushButton("Cancel Selected Hold", acctPage);
    acctBtns->addStretch();
    acctBtns->addWidget(returnBtn_);
    acctBtns->addWidget(cancelHoldBtn_);
    acctV->addLayout(acctBtns);

    tabs->addTab(acctPage, "My Account");

    // --- Signals ---
    connect(borrowBtn_, &QPushButton::clicked, this, &PatronWindow::onBorrow);
    connect(holdBtn_,   &QPushButton::clicked, this, &PatronWindow::onPlaceHold);
    connect(returnBtn_, &QPushButton::clicked, this, &PatronWindow::onReturn);
    connect(cancelHoldBtn_, &QPushButton::clicked, this, &PatronWindow::onCancelHold);
}

int PatronWindow::selectedItemIdFromTable(QTableView* tv, int idColumn) const {
    auto sm = tv->selectionModel();
    if (!sm || !sm->hasSelection()) return -1;
    auto idx = sm->selectedRows(idColumn).value(0);
    bool ok = false;
    int id = tv->model()->data(idx).toString().toInt(&ok);
    return ok ? id : -1;
}

void PatronWindow::toast(const QString& msg, bool ok) {
    if (ok) QMessageBox::information(this, "HinLIBS", msg);
    else    QMessageBox::warning(this, "HinLIBS", msg);
}

void PatronWindow::onBorrow() {
    int id = selectedItemIdFromTable(catView_, 0);
    if (id < 0) { toast("Select an item in the catalogue first.", false); return; }
    QString err;
    if (lib_->borrowItem(patronName_, id, err)) {
        toast("Borrowed successfully.");
    } else {
        toast(err, false);
    }
}

void PatronWindow::onReturn() {
    int id = selectedItemIdFromTable(loansView_, 0);
    if (id < 0) { toast("Select a loan to return.", false); return; }
    QString err;
    if (lib_->returnItem(patronName_, id, err)) {
        toast("Returned successfully.");
    } else {
        toast(err, false);
    }
}

void PatronWindow::onPlaceHold() {
    int id = selectedItemIdFromTable(catView_, 0);
    if (id < 0) { toast("Select an item in the catalogue first.", false); return; }
    QString err;
    if (lib_->placeHold(patronName_, id, err)) {
        toast("Hold placed.");
    } else {
        toast(err, false);
    }
}

void PatronWindow::onCancelHold() {
    int id = selectedItemIdFromTable(holdsView_, 0);
    if (id < 0) { toast("Select a hold to cancel.", false); return; }
    QString err;
    if (lib_->cancelHold(patronName_, id, err)) {
        toast("Hold canceled.");
    } else {
        toast(err, false);
    }
}
