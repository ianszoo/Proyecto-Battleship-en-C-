#include "escenatablero.h"
#include "popupsonido.h"
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QString>
#include <cmath>

EscenaTablero::EscenaTablero(Tablero* tablero, bool esRadarEnemigo, QObject* parent)
    : QGraphicsScene(parent),
    tablero(tablero),
    esRadarEnemigo(esRadarEnemigo),
    offsetX(24.0),
    offsetY(24.0),
    tamAreaGrid(358.0),
    hoverFila(-1),
    hoverCol(-1),
    previewActivo(false),
    previewTam(0),
    previewHorizontal(true) {

    setSceneRect(0, 0, 392, 392);

    imgPortaaviones = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("portaaviones"));
    imgAcorazado = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("acorazado"));
    imgCrucero = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("crucero"));
    imgSubmarino = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("submarino"));
    imgDestructor = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("destructor"));

    if (imgDestructor.isNull()) {
        imgDestructor = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("bote2"));
    }
    if (imgCrucero.isNull()) {
        imgCrucero = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("bote3"));
    }
    if (imgPortaaviones.isNull()) {
        imgPortaaviones = PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("bote5"));
    }

    actualizarVista();
}

void EscenaTablero::obtenerDimensionesCelda(double& wCelda, double& hCelda) const {
    int n = (tablero != nullptr) ? tablero->getN() : 10;
    wCelda = tamAreaGrid / n;
    hCelda = tamAreaGrid / n;
}

QPixmap EscenaTablero::obtenerSpriteNave(const Naves* nave) const {
    if (nave == nullptr) return QPixmap();

    QString nom = QString(nave->getNombre()).toLower();
    if (nom.contains("portaaviones") && !imgPortaaviones.isNull()) return imgPortaaviones;
    if (nom.contains("acorazado") && !imgAcorazado.isNull()) return imgAcorazado;
    if (nom.contains("submarino") && !imgSubmarino.isNull()) return imgSubmarino;
    if (nom.contains("crucero") && !imgCrucero.isNull()) return imgCrucero;
    if (nom.contains("destructor") && !imgDestructor.isNull()) return imgDestructor;

    int tam = nave->getTamano();
    if (tam >= 5 && !imgPortaaviones.isNull()) return imgPortaaviones;
    if (tam == 4 && !imgAcorazado.isNull()) return imgAcorazado;
    if (tam == 3 && !imgCrucero.isNull()) return imgCrucero;
    return imgDestructor;
}

void EscenaTablero::setPreviewDespliegue(bool activo, int tam, bool horizontal) {
    previewActivo = activo;
    previewTam = tam;
    previewHorizontal = horizontal;
    actualizarVista();
}

void EscenaTablero::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (tablero == nullptr) return;

    QPointF pos = event->scenePos();
    double wCelda = 0.0, hCelda = 0.0;
    obtenerDimensionesCelda(wCelda, hCelda);

    int col = static_cast<int>(std::floor((pos.x() - offsetX) / wCelda));
    int fila = static_cast<int>(std::floor((pos.y() - offsetY) / hCelda));

    if (!tablero->coordenadaValida(fila, col)) {
        fila = -1;
        col = -1;
    }

    if (fila != hoverFila || col != hoverCol) {
        hoverFila = fila;
        hoverCol = col;
        actualizarVista();
    }

    QGraphicsScene::mouseMoveEvent(event);
}

void EscenaTablero::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (tablero == nullptr) return;

    if (event->button() == Qt::RightButton && !esRadarEnemigo) {
        emit clicDerechoRotar();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        QPointF pos = event->scenePos();
        double wCelda = 0.0, hCelda = 0.0;
        obtenerDimensionesCelda(wCelda, hCelda);

        int col = static_cast<int>(std::floor((pos.x() - offsetX) / wCelda));
        int fila = static_cast<int>(std::floor((pos.y() - offsetY) / hCelda));

        if (tablero->coordenadaValida(fila, col)) {
            emit celdaClickeada(fila, col);
        }
    }

    QGraphicsScene::mousePressEvent(event);
}

void EscenaTablero::dibujarNave(const Naves* nave, double wCelda, double hCelda, bool hundida) {
    if (nave == nullptr || !nave->estaColocada()) return;

    QPixmap spriteBase = obtenerSpriteNave(nave);
    int tam = nave->getTamano();
    double x = offsetX + nave->getCol() * wCelda;
    double y = offsetY + nave->getFila() * hCelda;

    if (!spriteBase.isNull()) {
        if (nave->esHorizontal()) {
            QPixmap spriteEscalado = spriteBase.scaled(
                static_cast<int>(tam * wCelda - 2),
                static_cast<int>(hCelda - 2),
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation
                );
            QGraphicsPixmapItem* item = addPixmap(spriteEscalado);
            item->setPos(x + 1, y + 1);
            if (hundida) item->setOpacity(0.75);
        } else {
            QPixmap spriteEscalado = spriteBase.scaled(
                static_cast<int>(tam * hCelda - 2),
                static_cast<int>(wCelda - 2),
                Qt::IgnoreAspectRatio,
                Qt::SmoothTransformation
                );
            QGraphicsPixmapItem* item = addPixmap(spriteEscalado);
            item->setPos(x + wCelda - 1, y + 1);
            item->setRotation(90);
            if (hundida) item->setOpacity(0.75);
        }
    } else {
        double wRect = nave->esHorizontal() ? tam * wCelda - 4 : wCelda - 4;
        double hRect = nave->esHorizontal() ? hCelda - 4 : tam * hCelda - 4;
        addRect(x + 2, y + 2, wRect, hRect, QPen(QColor(220, 220, 220), 2), QBrush(QColor(110, 125, 145, 200)));
    }
}

void EscenaTablero::actualizarVista() {
    clear();

    // Fondo oceanico nautico
    addRect(0, 0, 392, 392, QPen(QColor(229, 169, 60), 2), QBrush(QColor(10, 42, 82, 235)));

    if (tablero == nullptr) return;

    int n = tablero->getN();
    double wCelda = 0.0, hCelda = 0.0;
    obtenerDimensionesCelda(wCelda, hCelda);

    // Fondo interior de la cuadricula
    addRect(offsetX, offsetY, tamAreaGrid, tamAreaGrid,
            QPen(QColor(120, 200, 255, 160), 2),
            QBrush(QColor(16, 70, 130, 230)));

    // Coordenadas (A..N arriba, 1..n izquierda)
    QFont fontCoord("Arial", (n >= 14) ? 7 : 9, QFont::Bold);
    for (int i = 0; i < n; i++) {
        QGraphicsTextItem* lblCol = addText(QString(QChar('A' + i)), fontCoord);
        lblCol->setDefaultTextColor(QColor(255, 226, 138));
        lblCol->setPos(offsetX + i * wCelda + wCelda * 0.25, 2);

        QGraphicsTextItem* lblFila = addText(QString::number(i + 1), fontCoord);
        lblFila->setDefaultTextColor(QColor(255, 226, 138));
        lblFila->setPos(2, offsetY + i * hCelda + hCelda * 0.15);
    }

    // Dibujar naves propias, o naves enemigas unicamente cuando ya estan hundidas
    int cantNaves = tablero->getCantidadNaves();
    for (int i = 0; i < cantNaves; i++) {
        Naves* nave = tablero->getNave(i);
        if (nave == nullptr || !nave->estaColocada()) continue;

        if (!esRadarEnemigo) {
            dibujarNave(nave, wCelda, hCelda, nave->estaHundida());
        } else if (nave->estaHundida()) {
            dibujarNave(nave, wCelda, hCelda, true);
        }
    }

    // Cuadricula y marcadores de disparo/minas/revelacion
    for (int f = 0; f < n; f++) {
        for (int c = 0; c < n; c++) {
            double x = offsetX + c * wCelda;
            double y = offsetY + f * hCelda;
            char est = tablero->getEstado(f, c);

            addRect(x, y, wCelda, hCelda, QPen(QColor(100, 185, 255, 95)), QBrush(Qt::NoBrush));

            if (esRadarEnemigo && tablero->estaRevelada(f, c)) {
                if (est == 'B') {
                    addRect(x + 2, y + 2, wCelda - 4, hCelda - 4,
                            QPen(QColor(255, 215, 0), 2, Qt::DashLine),
                            QBrush(QColor(255, 175, 0, 135)));
                } else if (est == '~') {
                    addRect(x + 1, y + 1, wCelda - 2, hCelda - 2,
                            QPen(QColor(0, 220, 255, 110)),
                            QBrush(QColor(0, 200, 255, 50)));
                }
            }

            if (tablero->estaMinaDetonada(f, c)) {
                addEllipse(x + 4, y + 4, wCelda - 8, hCelda - 8,
                           QPen(QColor(255, 215, 0), 2),
                           QBrush(QColor(170, 60, 220, 170)));
            } else if (est == 'O') {
                addEllipse(x + wCelda * 0.28, y + hCelda * 0.28, wCelda * 0.44, hCelda * 0.44,
                           QPen(QColor(220, 245, 255), 1.5),
                           QBrush(QColor(170, 225, 255, 150)));
            } else if (est == 'X') {
                if (tablero->casillaHundida(f, c)) {
                    addRect(x + 1, y + 1, wCelda - 2, hCelda - 2,
                            QPen(QColor(255, 90, 0), 1.5),
                            QBrush(QColor(140, 15, 15, 145)));
                    addLine(x + 4, y + 4, x + wCelda - 4, y + hCelda - 4, QPen(QColor(255, 215, 0), 2.5));
                    addLine(x + wCelda - 4, y + 4, x + 4, y + hCelda - 4, QPen(QColor(255, 215, 0), 2.5));
                } else {
                    addEllipse(x + 4, y + 4, wCelda - 8, hCelda - 8,
                               QPen(QColor(255, 220, 40), 2),
                               QBrush(QColor(225, 35, 35, 205)));
                }
            }
        }
    }

    // Previsualizacion al pasar el mouse
    if (!esRadarEnemigo && previewActivo && previewTam > 0 && hoverFila != -1 && hoverCol != -1) {
        bool valida = tablero->validarNave(hoverFila, hoverCol, previewTam, previewHorizontal);
        QColor colorBorde = valida ? QColor(80, 255, 120) : QColor(255, 70, 70);
        QColor colorRelleno = valida ? QColor(50, 220, 100, 110) : QColor(230, 50, 50, 120);

        for (int k = 0; k < previewTam; k++) {
            int f = previewHorizontal ? hoverFila : hoverFila + k;
            int c = previewHorizontal ? hoverCol + k : hoverCol;
            if (tablero->coordenadaValida(f, c)) {
                addRect(offsetX + c * wCelda + 1, offsetY + f * hCelda + 1,
                        wCelda - 2, hCelda - 2,
                        QPen(colorBorde, 2), QBrush(colorRelleno));
            }
        }
    } else if (esRadarEnemigo && hoverFila != -1 && hoverCol != -1) {
        addRect(offsetX + hoverCol * wCelda + 1, offsetY + hoverFila * hCelda + 1,
                wCelda - 2, hCelda - 2,
                QPen(QColor(255, 230, 90), 2), QBrush(QColor(255, 230, 90, 40)));
    }
}