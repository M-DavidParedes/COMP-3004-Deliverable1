#include <QApplication>
#include "StartupDialog.h"
#include "Library.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Library lib;
    StartupDialog start(&lib);
    start.show();

    return app.exec();
}
