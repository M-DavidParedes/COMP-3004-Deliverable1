#include "StartupDialog.h"
#include "Library.h"
#include "PatronWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>

StartupDialog::StartupDialog(Library* lib, QWidget* parent)
    : QDialog(parent), lib_(lib)
{
    setWindowTitle("HinLIBS – Startup");
    resize(420, 160);

    auto* v = new QVBoxLayout(this);
    auto* label = new QLabel("Enter your name or username:", this);
    nameEdit_ = new QLineEdit(this);
    nameEdit_->setPlaceholderText("e.g., Patron One, Libby, Root");

    infoLabel_ = new QLabel("Patron features are enabled for D1 (Librarian/Admin placeholders).", this);
    auto* h = new QHBoxLayout();
    h->addStretch();
    enterBtn_ = new QPushButton("Enter", this);
    h->addWidget(enterBtn_);

    v->addWidget(label);
    v->addWidget(nameEdit_);
    v->addWidget(infoLabel_);
    v->addLayout(h);

    connect(enterBtn_, &QPushButton::clicked, this, &StartupDialog::onEnter);
    connect(nameEdit_, &QLineEdit::returnPressed, this, &StartupDialog::onEnter);
}

void StartupDialog::onEnter() {
    const auto name = nameEdit_->text().trimmed();
    if (name.isEmpty()) return;

    auto u = lib_->findUserByName(name);
    if (!u) {
        QMessageBox::warning(this, "Not Found", "User not found. Try: Patron One, Libby, or Root.");
        return;
    }

    if (u->type == UserType::Patron) {
        patronWin_ = std::make_unique<PatronWindow>(lib_, u->name);
        patronWin_->setAttribute(Qt::WA_DeleteOnClose, false);
        // When Patron window closes, reset library and show startup again
        connect(patronWin_.get(), &QWidget::destroyed, this, [this](){
            lib_->loadDefaults(); // reset between users per spec
            this->show();
            nameEdit_->clear();
        });
        this->hide();
        patronWin_->show();
    } else if (u->type == UserType::Librarian) {
        QMessageBox::information(this, "Librarian",
                                 "Librarian UI not implemented for D1. (Patron features only.)\nReturning to startup.");
        lib_->loadDefaults();
        nameEdit_->clear();
    } else {
        QMessageBox::information(this, "Administrator",
                                 "Admin UI not implemented for D1. (Patron features only.)\nReturning to startup.");
        lib_->loadDefaults();
        nameEdit_->clear();
    }
}
