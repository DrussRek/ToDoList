#include "controllers/mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.setWindowTitle("To-Do List");
    window.resize(800, 600);
    window.show();
    return app.exec();
}