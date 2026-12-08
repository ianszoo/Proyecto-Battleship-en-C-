#ifndef POPUPEXTRAS_H
#define POPUPEXTRAS_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include <QPixmap>
#include "gestoraudio.h"
#include "gestorcuentas.h"

class PopupInstrucciones : public QWidget{
    Q_OBJECT

private:
    GestorAudio* audio;
    int paginaActual;
    QWidget* panel;
    QLabel* lblImagen;
    QLabel* lblPagina;
    QPushButton* btnAnterior;
    QPushButton* btnSiguiente;
    QPushButton* btnCerrar;

    void actualizarVista();

private slots:
    void irAnterior();
    void irSiguiente();
    void cerrarPopup();

protected:
    void keyPressEvent(QKeyEvent* event) override;

public:
    explicit PopupInstrucciones(GestorAudio* audio, QWidget* parent=nullptr);
    void abrir();

signals:
    void cerrado();
};

class PopupTrofeos : public QWidget{
    Q_OBJECT

private:
    GestorAudio* audio;
    GestorCuentas* cuentas;

    QWidget* panel;
    QLabel* lblMonedaImg;
    QLabel* lblMonedaCantidad;
    QLabel* lblResumen;
    QLabel* lblEstadoCompra;
    QLabel* lblIconos[4];
    QLabel* lblNombres[4];
    QPushButton* btnComprar[4];
    QPushButton* btnCerrar;

    void actualizarVista();
    void intentarComprar(int idTrofeo, int costo);

private slots:
    void cerrarPopup();
    void onBotonComprarClick();

public:
    explicit PopupTrofeos(GestorAudio* audio, GestorCuentas* cuentas, QWidget* parent=nullptr);
    void abrir();
    static QPixmap obtenerSpriteDoblones(int tamPx=56);

signals:
    void trofeoComprado();
};

#endif //POPUPEXTRAS_H