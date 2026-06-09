#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("Storage I/O Scheduler");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Systems Engineering");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
