#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QMainWindow>
#include <QPixmap>
#include <QRectF>
#include <QWidget>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include "gestoraudio.h"
#include "ranking.h"
#include "ventanajuego.h"

class VentanaMenu : public QMainWindow{
    Q_OBJECT

private:
    GestorAudio* audio;
    Ranking* ranking;
    VentanaJuego* ventanaJuego;

    bool mostrandoRanking;
    int botonHover;

    QPixmap imgMenu;
    QPixmap imgRanking;
    QPixmap imgMute;
    QPixmap imgPopupSonido;

    QRectF rectJugar;
    QRectF rectRanking;
    QRectF rectSalir;
    QRectF rectBocina;
    QRectF rectVolver;

    QWidget* overlaySonido;
    QLabel* panelSonido;
    QLabel* lblMusica;
    QLabel* lblEfectos;
    QSlider* sliderMusica;
    QSlider* sliderEfectos;
    QPushButton* btnMuteMusica;
    QPushButton* btnMuteEfectos;
    QPushButton* btnCerrarSonido;

    QPixmap quitarFondoVerde(const QPixmap& origen, bool recortar);
    QRect obtenerRectAbsoluto(const QRectF& rel) const;
    void crearPopupSonido();
    void actualizarControlesSonido();
    void abrirNiveles();

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

public:
    explicit VentanaMenu(QWidget* parent=nullptr);
    ~VentanaMenu() override;
};

#endif