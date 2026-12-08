#ifndef VENTANABASE_H
#define VENTANABASE_H

#include <QMainWindow>
#include <QPixmap>
#include <QRectF>
#include <QPainter>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QKeyEvent>
#include "gestoraudio.h"
#include "popupsonido.h"

class VentanaBase : public QMainWindow{
    Q_OBJECT

protected:
    GestorAudio* audio;
    PopupSonido* popupSonido;
    QPixmap imgFondo;
    QPixmap imgFondoEscalado;
    QPixmap imgMute;
    QRectF rectBocina;
    bool bocinaActiva;
    bool hoverBocina;

    void inicializarAudioYPopup(GestorAudio* audioExterno, bool activarBocina);
    void actualizarFondoEscalado();
    QRect obtenerRectAbsoluto(const QRectF& rel) const;
    void dibujarResaltado(QPainter& painter, const QRect& r, int radio=8) const;

    virtual void dibujarContenido(QPainter& painter);
    virtual void alRedimensionar();
    virtual void alMoverMouse(const QPoint& pos);
    virtual void alHacerClic(const QPoint& pos);
    virtual void alPresionarEscape();

    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void onVolumenCambiado();

public:
    explicit VentanaBase(QWidget* parent=nullptr);
    ~VentanaBase() override;
};

#endif //VENTANABASE_H