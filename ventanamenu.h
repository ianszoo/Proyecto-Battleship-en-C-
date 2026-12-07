#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QLabel>
#include <QPushButton>
#include "ventanabase.h"
#include "gestorcuentas.h"
#include "ranking.h"
#include "ventanajuego.h"

class VentanaMenu : public VentanaBase{
    Q_OBJECT

private:
    GestorCuentas* cuentas;
    Ranking* ranking;
    VentanaJuego* ventanaJuego;

    int estadoPantalla;
    int botonHover;

    QPixmap imgMenu;
    QPixmap imgRanking;
    QPixmap imgNiveles;

    QRectF rectJugar;
    QRectF rectRanking;
    QRectF rectSalir;
    QRectF rectVolver;

    QRectF rectNivel1;
    QRectF rectNivel2;
    QRectF rectNivel3;
    QRectF rectNivelesBack;

    QLabel* lblUsuarioActivo;
    QPushButton* btnCerrarSesion;

    void crearBarraUsuario();
    void cambiarEstado(int nuevoEstado);
    void abrirNiveles();
    void iniciarPartida(int nivel, bool cargarGuardada);

protected:
    void dibujarContenido(QPainter& painter) override;
    void alRedimensionar() override;
    void alMoverMouse(const QPoint& pos) override;
    void alHacerClic(const QPoint& pos) override;
    void alPresionarEscape() override;

private slots:
    void onCerrarSesion();
    void onVolverDeJuego();

public:
    explicit VentanaMenu(GestorCuentas* cuentas=nullptr, GestorAudio* audioExterno=nullptr, QWidget* parent=nullptr);
    ~VentanaMenu() override;

signals:
    void cerrarSesionSolicitado();
};

#endif