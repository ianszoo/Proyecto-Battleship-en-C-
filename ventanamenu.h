#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QMainWindow>
#include <QPixmap>
#include <QRectF>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QKeyEvent>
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

    int estadoPantalla; // 0 = menu principal, 1 = ranking, 2 = seleccion de niveles
    int botonHover;     // 1 jugar, 2 ranking, 3 salir, 4 bocina, 5 volver ranking, 6 n1, 7 n2, 8 n3, 9 back niveles

    QPixmap imgMenu;
    QPixmap imgRanking;
    QPixmap imgNiveles;
    QPixmap imgMute;

    QRectF rectJugar;
    QRectF rectRanking;
    QRectF rectSalir;
    QRectF rectBocina;
    QRectF rectVolver;

    QRectF rectNivel1;
    QRectF rectNivel2;
    QRectF rectNivel3;
    QRectF rectNivelesBack;

    QLabel* lblUsuarioActivo;
    QPushButton* btnCerrarSesion;

    QRect obtenerRectAbsoluto(const QRectF& rel) const;
    void crearBarraUsuario();
    void actualizarBarraUsuario();
    void abrirNiveles();
    void iniciarPartida(int nivel, bool cargarGuardada);

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

public:
    explicit VentanaMenu(GestorCuentas* cuentas = nullptr, GestorAudio* audioExterno = nullptr, QWidget* parent = nullptr);
    ~VentanaMenu() override;

signals:
    void cerrarSesionSolicitado();
};

#endif