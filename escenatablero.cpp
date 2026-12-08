#include "escenatablero.h"
#include "popupsonido.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <QPainter>
#include <QPen>
#include <QBrush>

EscenaTablero::EscenaTablero(Tablero* tablero, bool esRadarEnemigo, QObject* parent)
    : QGraphicsScene(parent),
    tablero(tablero),
    esRadarEnemigo(esRadarEnemigo),
    hoverFila(-1),
    hoverCol(-1),
    previewActivo(false),
    previewTam(0),
    previewHorizontal(true){

    setSceneRect(0,0,400,400);
    for(int i=0; i<7; i++){
        previewRects[i]=nullptr;
    }

    imgPortaaviones=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("portaaviones"));
    imgAcorazado=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("acorazado"));
    imgCrucero=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("crucero"));
    imgSubmarino=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("submarino"));
    imgDestructor=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("destructor"));
    imgMina=generarSpritePowerUp(3,40);

    framesAgua[0]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("agua1"));
    framesAgua[1]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("agua2"));
    framesAgua[2]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("agua3"));

    framesExplosion[0]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("explosion1"));
    framesExplosion[1]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("explosion2"));
    framesExplosion[2]=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen("explosion3"));

    actualizarVista();
}

QPixmap EscenaTablero::generarSpritePowerUp(int tipo, int tamPx){
    const char* nombres[]={"canon","ataque_cruz","sonar","mina"};
    if(tipo>=0 && tipo<=3){
        QPixmap ext=PopupSonido::cargarImagen(nombres[tipo]);
        if(!ext.isNull()){
            return PopupSonido::limpiarFondoSprite(ext).scaled(tamPx,tamPx,Qt::KeepAspectRatio,Qt::FastTransformation);
        }
    }

    QPixmap pix(tamPx,tamPx);
    pix.fill(Qt::transparent);
    QPainter p(&pix);

    if(tipo==0){
        p.setPen(QPen(QColor(255,215,100),2));
        p.setBrush(QColor(55,60,70));
        p.drawEllipse(4,4,tamPx-8,tamPx-8);
    }else if(tipo==1){
        p.setPen(QPen(QColor(255,220,70),2));
        p.setBrush(QColor(220,45,35));
        p.drawRect(tamPx/3,4,tamPx/3,tamPx-8);
        p.drawRect(4,tamPx/3,tamPx-8,tamPx/3);
    }else if(tipo==2){
        p.setPen(QPen(QColor(60,235,255),2));
        p.setBrush(QColor(10,80,110,180));
        p.drawEllipse(3,3,tamPx-6,tamPx-6);
    }else{
        p.setPen(QPen(QColor(255,215,80),2));
        p.setBrush(QColor(140,45,190));
        p.drawEllipse(6,6,tamPx-12,tamPx-12);
    }
    return pix;
}

QPixmap EscenaTablero::obtenerSpriteNave(const Naves* nave) const{
    if(nave==nullptr){
        return QPixmap();
    }
    QString nom=QString(nave->getNombre()).toLower();
    if(nom.contains("portaaviones") && !imgPortaaviones.isNull()) return imgPortaaviones;
    if(nom.contains("acorazado") && !imgAcorazado.isNull()) return imgAcorazado;
    if(nom.contains("submarino") && !imgSubmarino.isNull()) return imgSubmarino;
    if(nom.contains("crucero") && !imgCrucero.isNull()) return imgCrucero;
    if(nom.contains("destructor") && !imgDestructor.isNull()) return imgDestructor;

    int tam=nave->getTamano();
    if(tam>=5 && !imgPortaaviones.isNull()) return imgPortaaviones;
    if(tam==4 && !imgAcorazado.isNull()) return imgAcorazado;
    if(tam==3 && !imgCrucero.isNull()) return imgCrucero;
    return imgDestructor;
}

void EscenaTablero::setPreviewDespliegue(bool activo, int tam, bool horizontal){
    previewActivo=activo;
    previewTam=tam;
    previewHorizontal=horizontal;
    actualizarVista();
}

void EscenaTablero::actualizarPreviewHover(){
    for(int i=0; i<7; i++){
        if(previewRects[i]!=nullptr){
            previewRects[i]->hide();
        }
    }

    if(tablero==nullptr || hoverFila==-1 || hoverCol==-1){
        return;
    }

    int n=tablero->getN();
    double wCelda=400.0/n;
    double hCelda=400.0/n;

    if(!esRadarEnemigo && previewActivo && previewTam>0){
        bool valida=tablero->validarNave(hoverFila,hoverCol,previewTam,previewHorizontal);
        QColor borde=valida ? QColor(80,255,120):QColor(255,70,70);
        QColor relleno=valida ? QColor(50,220,100,120):QColor(230,50,50,125);

        for(int k=0; k<previewTam && k<7; k++){
            int f=previewHorizontal ? hoverFila:hoverFila+k;
            int c=previewHorizontal ? hoverCol+k:hoverCol;
            if(tablero->coordenadaValida(f,c) && previewRects[k]!=nullptr){
                previewRects[k]->setRect(c*wCelda+1,f*hCelda+1,wCelda-2,hCelda-2);
                previewRects[k]->setPen(QPen(borde,2));
                previewRects[k]->setBrush(relleno);
                previewRects[k]->show();
            }
        }
    }else if(esRadarEnemigo && previewRects[0]!=nullptr){
        previewRects[0]->setRect(hoverCol*wCelda+1,hoverFila*hCelda+1,wCelda-2,hCelda-2);
        previewRects[0]->setPen(QPen(QColor(255,230,90),2));
        previewRects[0]->setBrush(QColor(255,230,90,45));
        previewRects[0]->show();
    }
}

void EscenaTablero::mouseMoveEvent(QGraphicsSceneMouseEvent* event){
    if(tablero==nullptr){
        return;
    }

    QPointF pos=event->scenePos();
    int n=tablero->getN();
    double wCelda=400.0/n;
    double hCelda=400.0/n;

    int col=(pos.x()<0) ? -1:static_cast<int>(pos.x()/wCelda);
    int fila=(pos.y()<0) ? -1:static_cast<int>(pos.y()/hCelda);

    if(!tablero->coordenadaValida(fila,col)){
        fila=-1;
        col=-1;
    }

    if(fila!=hoverFila || col!=hoverCol){
        hoverFila=fila;
        hoverCol=col;
        actualizarPreviewHover();
    }

    QGraphicsScene::mouseMoveEvent(event);
}

void EscenaTablero::mousePressEvent(QGraphicsSceneMouseEvent* event){
    if(tablero==nullptr){
        return;
    }
    if(event->button()==Qt::RightButton && !esRadarEnemigo){
        emit clicDerechoRotar();
        return;
    }
    if(event->button()==Qt::LeftButton){
        QPointF pos=event->scenePos();
        int n=tablero->getN();
        double wCelda=400.0/n;
        double hCelda=400.0/n;

        int col=(pos.x()<0) ? -1:static_cast<int>(pos.x()/wCelda);
        int fila=(pos.y()<0) ? -1:static_cast<int>(pos.y()/hCelda);

        if(tablero->coordenadaValida(fila,col)){
            emit celdaClickeada(fila,col);
        }
    }
    QGraphicsScene::mousePressEvent(event);
}

void EscenaTablero::dibujarNave(const Naves* nave, double wCelda, double hCelda, bool hundida){
    if(nave==nullptr || !nave->estaColocada()){
        return;
    }
    QPixmap spriteBase=obtenerSpriteNave(nave);
    int tam=nave->getTamano();
    double x=nave->getCol()*wCelda;
    double y=nave->getFila()*hCelda;

    if(!spriteBase.isNull()){
        if(nave->esHorizontal()){
            QPixmap sp=spriteBase.scaled(static_cast<int>(tam*wCelda-2),static_cast<int>(hCelda-2),
                                           Qt::IgnoreAspectRatio,Qt::FastTransformation);
            QGraphicsPixmapItem* item=addPixmap(sp);
            item->setPos(x+1,y+1);
            if(hundida){
                item->setOpacity(0.75);
            }
        }else{
            QPixmap sp=spriteBase.scaled(static_cast<int>(tam*hCelda-2),static_cast<int>(wCelda-2),
                                           Qt::IgnoreAspectRatio,Qt::FastTransformation);
            QGraphicsPixmapItem* item=addPixmap(sp);
            item->setPos(x+wCelda-1,y+1);
            item->setRotation(90);
            if(hundida){
                item->setOpacity(0.75);
            }
        }
    }else{
        double wRect=nave->esHorizontal() ? tam*wCelda-4:wCelda-4;
        double hRect=nave->esHorizontal() ? hCelda-4:tam*hCelda-4;
        addRect(x+2,y+2,wRect,hRect,QPen(QColor(220,220,220),2),QBrush(QColor(110,125,145,200)));
    }
}

void EscenaTablero::actualizarVista(){
    clear();
    for(int i=0; i<7; i++){
        previewRects[i]=nullptr;
    }

    if(tablero==nullptr){
        return;
    }

    int n=tablero->getN();
    double wCelda=400.0/n;
    double hCelda=400.0/n;

    addRect(0,0,400,400,QPen(Qt::NoPen),QBrush(QColor(10,45,95,25)));

    int cantNaves=tablero->getCantidadNaves();
    for(int i=0; i<cantNaves; i++){
        Naves* nave=tablero->getNave(i);
        if(nave==nullptr || !nave->estaColocada()){
            continue;
        }
        if(!esRadarEnemigo || nave->estaHundida()){
            dibujarNave(nave,wCelda,hCelda,nave->estaHundida());
        }
    }

    for(int f=0; f<n; f++){
        for(int c=0; c<n; c++){
            double x=c*wCelda;
            double y=f*hCelda;
            char est=tablero->getEstado(f,c);
            int fr=tablero->getFrameAnimacion(f,c);

            addRect(x,y,wCelda,hCelda,QPen(QColor(150,215,255,45)),QBrush(Qt::NoBrush));

            if(esRadarEnemigo && tablero->estaRevelada(f,c)){
                if(est=='B'){
                    addRect(x+2,y+2,wCelda-4,hCelda-4,
                            QPen(QColor(255,215,0),2,Qt::DashLine),
                            QBrush(QColor(255,175,0,145)));
                }else if(est=='~'){
                    addRect(x+1,y+1,wCelda-2,hCelda-2,
                            QPen(QColor(0,220,255,110)),
                            QBrush(QColor(0,200,255,55)));
                }
            }

            if(tablero->estaMinaDetonada(f,c)){
                QPixmap mEsc=imgMina.scaled(static_cast<int>(wCelda-4),static_cast<int>(hCelda-4),
                                              Qt::KeepAspectRatio,Qt::FastTransformation);
                QGraphicsPixmapItem* item=addPixmap(mEsc);
                item->setPos(x+2,y+2);
            }else if(est=='O'){
                if(!framesAgua[fr].isNull()){
                    QPixmap sp=framesAgua[fr].scaled(static_cast<int>(wCelda-2),static_cast<int>(hCelda-2),
                                                       Qt::KeepAspectRatio,Qt::FastTransformation);
                    QGraphicsPixmapItem* item=addPixmap(sp);
                    item->setPos(x+1,y+1);
                }else{
                    double factor=(fr==0) ? 0.25:((fr==1) ? 0.65:0.44);
                    double pad=(1.0-factor)/2.0;
                    addEllipse(x+wCelda*pad,y+hCelda*pad,wCelda*factor,hCelda*factor,
                               QPen(QColor(220,245,255),2),QBrush(QColor(170,225,255,(fr==1) ? 210:155)));
                }
            }else if(est=='X'){
                if(tablero->casillaHundida(f,c)){
                    addRect(x+1,y+1,wCelda-2,hCelda-2,
                            QPen(QColor(255,90,0),1.5),QBrush(QColor(140,15,15,145)));
                }

                if(!framesExplosion[fr].isNull()){
                    QPixmap sp=framesExplosion[fr].scaled(static_cast<int>(wCelda-2),static_cast<int>(hCelda-2),
                                                            Qt::KeepAspectRatio,Qt::FastTransformation);
                    QGraphicsPixmapItem* item=addPixmap(sp);
                    item->setPos(x+1,y+1);
                }else{
                    if(fr==0){
                        addEllipse(x+wCelda*0.25,y+hCelda*0.25,wCelda*0.50,hCelda*0.50,
                                   QPen(QColor(255,255,150),2),QBrush(QColor(255,180,0,230)));
                    }else if(fr==1){
                        addEllipse(x+2,y+2,wCelda-4,hCelda-4,
                                   QPen(QColor(255,230,80),2),QBrush(QColor(255,80,20,235)));
                    }else if(tablero->casillaHundida(f,c)){
                        addLine(x+4,y+4,x+wCelda-4,y+hCelda-4,QPen(QColor(255,215,0),2.5));
                        addLine(x+wCelda-4,y+4,x+4,y+hCelda-4,QPen(QColor(255,215,0),2.5));
                    }else{
                        addEllipse(x+4,y+4,wCelda-8,hCelda-8,
                                   QPen(QColor(255,220,40),2),QBrush(QColor(225,35,35,210)));
                    }
                }
            }
        }
    }

    for(int i=0; i<7; i++){
        previewRects[i]=addRect(0,0,1,1);
        previewRects[i]->setZValue(10);
        previewRects[i]->hide();
    }
    actualizarPreviewHover();
}