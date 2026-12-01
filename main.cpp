
//IAN ANTONIO SUAZO PALAO
//2611345
//SEMANA #6-10
//PROYECTO BATTLESHIP POR IAN Y DAVID SUAZO

#include <QApplication>
#include "ventanamenu.h"

int main(int argc, char* argv[]){
    QApplication app(argc, argv);

    VentanaMenu menu;
    menu.show();

    return app.exec();
}