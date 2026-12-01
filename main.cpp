
//IAN ANTONIO SUAZO PALAO
//2611345
//SEMANA #6-10
//PROYECTO BATTLESHIP POR IAN Y DAVID SUAZO

#include <QApplication>
#include "ventanalogin.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    VentanaLogin login;
    login.showFullScreen();

    return app.exec();
}