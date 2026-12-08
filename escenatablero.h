#ifndef ESCENATABLERO_H
#define ESCENATABLERO_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsRectItem>
#include <QPixmap>
#include "tablero.h"

class EscenaTablero : public QGraphicsScene{
    Q_OBJECT

private:
    Tablero* tablero;
    bool esRadarEnemigo;

    int hoverFila;
    int hoverCol;
    bool previewActivo;
    int previewTam;
    bool previewHorizontal;

    QGraphicsRectItem* previewRects[7];

    QPixmap imgPortaaviones;
    QPixmap imgAcorazado;
    QPixmap imgCrucero;
    QPixmap imgSubmarino;
    QPixmap imgDestructor;
    QPixmap imgMina;
    QPixmap framesAgua[3];
    QPixmap framesExplosion[3];

    QPixmap obtenerSpriteNave(const Naves* nave) const;
    void dibujarNave(const Naves* nave, double wCelda, double hCelda, bool hundida);
    void actualizarPreviewHover();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;

public:
    explicit EscenaTablero(Tablero* tablero, bool esRadarEnemigo, QObject* parent=nullptr);
    void setPreviewDespliegue(bool activo, int tam=0, bool horizontal=true);
    void actualizarVista();

    static QPixmap generarSpritePowerUp(int tipo, int tamPx=32);

signals:
    void celdaClickeada(int fila, int col);
    void clicDerechoRotar();
};

#endif //ESCENATABLERO_H