#ifndef ESCENATABLERO_H
#define ESCENATABLERO_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QPixmap>
#include "tablero.h"

class EscenaTablero : public QGraphicsScene {
    Q_OBJECT

private:
    Tablero* tablero;
    bool esRadarEnemigo;

    double offsetX;
    double offsetY;
    double anchoGrid;
    double altoGrid;

    int hoverFila;
    int hoverCol;
    bool previewActivo;
    int previewTam;
    bool previewHorizontal;

    QPixmap imgPortaaviones;
    QPixmap imgAcorazado;
    QPixmap imgCrucero;
    QPixmap imgSubmarino;
    QPixmap imgDestructor;
    QPixmap imgMina;

    void actualizarGeometriaInterna();
    void obtenerDimensionesCelda(double& wCelda, double& hCelda) const;
    QPixmap obtenerSpriteNave(const Naves* nave) const;
    void dibujarNave(const Naves* nave, double wCelda, double hCelda, bool hundida);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;

public:
    explicit EscenaTablero(Tablero* tablero, bool esRadarEnemigo, QObject* parent = nullptr);
    void setPreviewDespliegue(bool activo, int tam = 0, bool horizontal = true);
    void actualizarVista();

    static QPixmap generarSpritePowerUp(int tipo, int tamPx = 32);

signals:
    void celdaClickeada(int fila, int col);
    void clicDerechoRotar();
};

#endif