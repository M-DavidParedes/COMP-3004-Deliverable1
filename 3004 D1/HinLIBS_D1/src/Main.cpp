#include <QtWidgets>
#include "InMemoryStorage.h"
#include "StartDialog.h"
#include "PatronWindow.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);

    InMemoryStorage storage; // concrete Implementor for D1

    StartDialog start(storage);
    QObject::connect(&start, &StartDialog::openPatron, [&](const User& u) {
        auto* w = new PatronWindow(u, storage);
        w->show();
    });

    start.show();
    return app.exec();
}
