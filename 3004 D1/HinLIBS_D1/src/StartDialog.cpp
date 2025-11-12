#include "StartDialog.h"

StartDialog::StartDialog(IStorage& storage, QWidget* parent)
    : QDialog(parent), m_storage(storage) {
    setWindowTitle("HinLIBS — Startup");

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Enter your name (Patron/Librarian/Admin):"));

    m_edit = new QLineEdit;
    m_edit->setPlaceholderText("e.g., Alice, Bruno, Chloe, Diego, Elsa, Libby, RootAdmin");
    auto* btn = new QPushButton("Continue");

    layout->addWidget(m_edit);
    layout->addWidget(btn);

    connect(btn, &QPushButton::clicked, this, &StartDialog::onLogin);
}

void StartDialog::onLogin() {
    const auto name = m_edit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Required", "Please enter a name.");
        return;
    }

    const User* user = m_storage.findUserByName(name);
    if (!user) {
        QMessageBox::critical(this, "Not Found", "No such user in memory.");
        return;
    }

    // D1 vertical slice: only open Patron UI
    if (user->role == User::Role::Patron) {
        emit openPatron(*user);
        accept();
    } else {
        QMessageBox::information(
            this, "Info",
            "For D1, only the Patron vertical slice is implemented.\nUse a Patron name (e.g., Alice).");
    }
}
