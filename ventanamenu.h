#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QLabel>
#include <QPushButton>
#include "ventanabase.h"
#include "gestorcuentas.h"
#include "ranking.h"
#include "ventanajuego.h"
#include "popupextras.h"

class VentanaMenu : public VentanaBase{
    Q_OBJECT

private:
    GestorCuentas* cuentas;
    Ranking* ranking;
    VentanaJuego* ventanaJuego;
    PopupInstrucciones* popupInstrucciones;
    PopupTrofeos* popupTrofeos;

    int estadoPantalla;
    int botonHover;
    QString avisoNivelBloqueado;

    QPixmap imgMenu;
    QPixmap imgRanking;
    QPixmap imgNiveles;
    QPixmap imgBtnInstrucciones;

    QRectF rectJugar;
    QRectF rectRanking;
    QRectF rectSalir;
    QRectF rectInstrucciones;
    QRectF rectVolver;

    QRectF rectNivel1;
    QRectF rectNivel2;
    QRectF rectNivel3;
    QRectF rectNivelesBack;

    QLabel* lblUsuarioActivo;
    QWidget* cajaDineroMenu;
    QLabel* lblDineroImg;
    QLabel* lblDineroValor;
    QPushButton* btnCerrarSesion;
    QPushButton* btnTrofeos;

    void crearBarraUsuario();
    void cambiarEstado(int nuevoEstado);
    void abrirNiveles();
    void iniciarPartida(int nivel, bool cargarGuardada);
    void dibujarInfoIsla(QPainter& painter, int nivel, const QRect& rectIsla, bool desbloqueado, int estrellas);
    QPixmap limpiarFondoBtn(const QPixmap& orig) const;

protected:
    void dibujarContenido(QPainter& painter) override;
    void alRedimensionar() override;
    void alMoverMouse(const QPoint& pos) override;
    void alHacerClic(const QPoint& pos) override;
    void alPresionarEscape() override;

private slots:
    void onCerrarSesion();
    void onVolverDeJuego();
    void onAbrirTrofeos();
    void onActualizarHud();

public:
    explicit VentanaMenu(GestorCuentas* cuentas=nullptr, GestorAudio* audioExterno=nullptr, QWidget* parent=nullptr);
    ~VentanaMenu() override;

signals:
    void cerrarSesionSolicitado();
};

#endif //VENTANAMENU_H