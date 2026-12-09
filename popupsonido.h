#ifndef POPUPSONIDO_H
#define POPUPSONIDO_H

#include <QWidget>
#include <QLabel>
#include <QSlider>
#include <QPushButton>
#include <QPixmap>
#include "gestoraudio.h"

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

private slots:
    void onSliderMusica(int valor);
    void onSliderEfectos(int valor);
    void onMuteMusica();
    void onMuteEfectos();
    void onCerrar();

public:
    explicit PopupSonido(GestorAudio* audio, QWidget* parent=nullptr);
    void abrir();
    static QPixmap cargarImagen(const QString& nombreBase);

signals:
    void volumenCambiado();
};

#endif