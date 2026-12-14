#include "MainWindow.h"
#include "Theme.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("FCAI Board Games Arcade");
    app.setStyleSheet(Theme::globalStylesheet());

    MainWindow window;
    window.show();

    return app.exec();
}