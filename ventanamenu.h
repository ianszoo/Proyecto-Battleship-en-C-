#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QMainWindow>
#include <QPixmap>
#include <QRectF>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "gestoraudio.h"
#include "gestorcuentas.h"
#include "popupsonido.h"
#include "ranking.h"
#include "ventanajuego.h"

class VentanaMenu : public QMainWindow {
    Q_OBJECT

private:
    GestorCuentas* cuentas;
    GestorAudio* audio;
    Ranking* ranking;
    VentanaJuego* ventanaJuego;
    PopupSonido* popupSonido;

    bool mostrandoRanking;
    int botonHover;

    QPixmap imgMenu;
    QPixmap imgRanking;
    QPixmap imgNiveles;
    QPixmap imgMute;

    QRectF rectJugar;
    QRectF rectRanking;
    QRectF rectSalir;
    QRectF rectBocina;
    QRectF rectVolver;

    QLabel* lblUsuarioActivo;
    QPushButton* btnCerrarSesion;

    QWidget* overlayNiveles;
    QLabel* fondoNiveles;
    QPushButton* btnNivel1;
    QPushButton* btnNivel2;
    QPushButton* btnNivel3;
    QPushButton* btnCerrarNiveles;

    QRect obtenerRectAbsoluto(const QRectF& rel) const;
    void crearBarraUsuario();
    void actualizarBarraUsuario();
    void crearPopupNiveles();
    void abrirNiveles();
    void iniciarPartida(int nivel, bool cargarGuardada);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

public:
    explicit VentanaMenu(GestorCuentas* cuentas = nullptr, GestorAudio* audioExterno = nullptr, QWidget* parent = nullptr);
    ~VentanaMenu() override;

signals:
    void cerrarSesionSolicitado();
};

#endif