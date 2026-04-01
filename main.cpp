#include "mainwindow.h"
#include "trade_logger.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    TradeLogger::instance().logSystem("Application startup.");
    QObject::connect(&a, &QApplication::aboutToQuit, []() {
        TradeLogger::instance().logSystem("Application shutdown.");
    });
    MainWindow w;
    w.show();

    return a.exec();
}
