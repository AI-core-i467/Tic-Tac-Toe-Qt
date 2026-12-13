#include <QApplication>
#include "MainWindow.h"
#include <cstdlib>
#include <ctime>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    srand(time(0));

    MainWindow window;
    window.show();

    return app.exec();
}
