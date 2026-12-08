#ifndef POPUPSONIDO_H
#define POPUPSONIDO_H

#include <QWidget>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QPixmap>
#include "gestoraudio.h"

struct PuntoFondo{
    int x;
    int y;
};

class PopupSonido : public QWidget{
    Q_OBJECT

private:
    GestorAudio* audio;
    QPixmap imgPopupSonido;
    QLabel* panelSonido;
    QLabel* lblMusica;
    QLabel* lblEfectos;
    QSlider* sliderMusica;
    QSlider* sliderEfectos;
    QPushButton* btnMuteMusica;
    QPushButton* btnMuteEfectos;
    QPushButton* btnCerrarSonido;

    void actualizarControles();
    static bool esPixelFondo(QRgb px);

private slots:
    void onSliderMusica(int valor);
    void onSliderEfectos(int valor);
    void onMuteMusica();
    void onMuteEfectos();
    void onCerrar();

public:
    explicit PopupSonido(GestorAudio* audio, QWidget* parent=nullptr);
    void abrir();
    static QPixmap quitarFondoVerde(const QPixmap& origen, bool recortar);
    static QPixmap limpiarFondoSprite(const QPixmap& origen);
    static QPixmap cargarImagen(const QString& nombreBase);

signals:
    void volumenCambiado();
};

#endif //POPUPSONIDO_H