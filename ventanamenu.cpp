#include "ventanamenu.h"
#include <QPainter>
#include <QMouseEvent>
#include <QImage>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>

VentanaMenu::VentanaMenu(QWidget* parent)
    : QMainWindow(parent),
    audio(new GestorAudio(this)),
    ranking(new Ranking(10,"ranking.txt")),
    ventanaJuego(nullptr),
    mostrandoRanking(false),
    botonHover(0){

    setWindowTitle("Battleship - Menu Principal");
    setFixedSize(1024,576);
    setMouseTracking(true);

    imgMenu=QPixmap(":/new/prefix1/imagenes/menu_principal.png");
    imgRanking=QPixmap(":/new/prefix1/imagenes/fondo_ranking.png");
    imgMute=quitarFondoVerde(QPixmap(":/new/prefix1/imagenes/sonido_mute.png"),true);
    imgPopupSonido=quitarFondoVerde(QPixmap(":/new/prefix1/imagenes/popup_sonido.png"),true);

    rectJugar=QRectF(0.362,0.481,0.281,0.108);
    rectRanking=QRectF(0.362,0.618,0.281,0.108);
    rectSalir=QRectF(0.362,0.755,0.281,0.108);
    rectBocina=QRectF(0.913,0.023,0.074,0.132);
    rectVolver=QRectF(0.385,0.856,0.230,0.124);

    crearPopupSonido();
    audio->iniciarMusica(":/new/prefix1/sonidos/musica.mp3");
}

VentanaMenu::~VentanaMenu(){
    delete ventanaJuego;
    delete ranking;
}

QPixmap VentanaMenu::quitarFondoVerde(const QPixmap& origen, bool recortar){
    if(origen.isNull()){
        return origen;
    }

    QImage img=origen.toImage().convertToFormat(QImage::Format_ARGB32);
    int minX=img.width();
    int minY=img.height();
    int maxX=-1;
    int maxY=-1;

    for(int y=0; y<img.height(); y++){
        for(int x=0; x<img.width(); x++){
            QRgb px=img.pixel(x,y);
            int r=qRed(px);
            int g=qGreen(px);
            int b=qBlue(px);
            if(g>r+18 && g>b+18){
                img.setPixel(x,y,qRgba(0,0,0,0));
            }else{
                if(x<minX) minX=x;
                if(y<minY) minY=y;
                if(x>maxX) maxX=x;
                if(y>maxY) maxY=y;
            }
        }
    }

    if(recortar && minX<=maxX && minY<=maxY){
        img=img.copy(minX,minY,maxX-minX+1,maxY-minY+1);
    }
    return QPixmap::fromImage(img);
}

QRect VentanaMenu::obtenerRectAbsoluto(const QRectF& rel) const{
    return QRect(static_cast<int>(rel.x()*width()),
                 static_cast<int>(rel.y()*height()),
                 static_cast<int>(rel.width()*width()),
                 static_cast<int>(rel.height()*height()));
}

void VentanaMenu::crearPopupSonido(){
    overlaySonido=new QWidget(this);
    overlaySonido->setObjectName("overlaySonido");
    overlaySonido->setGeometry(0,0,width(),height());
    overlaySonido->setStyleSheet("#overlaySonido{ background-color: rgba(0, 0, 0, 165); }");

    QVBoxLayout* layoutFondo=new QVBoxLayout(overlaySonido);
    layoutFondo->setAlignment(Qt::AlignCenter);

    panelSonido=new QLabel(overlaySonido);
    panelSonido->setFixedSize(560,360);
    panelSonido->setScaledContents(true);

    if(!imgPopupSonido.isNull()){
        panelSonido->setPixmap(imgPopupSonido);
        panelSonido->setStyleSheet("background: transparent;");
    }else{
        panelSonido->setStyleSheet("background-color: #5c3317; border: 4px solid #e5a93c; border-radius: 10px;");
    }

    QVBoxLayout* layoutControles=new QVBoxLayout(panelSonido);
    layoutControles->setContentsMargins(75,92,75,38);
    layoutControles->setSpacing(10);

    QString estiloTexto="color: #fff2cc; font-weight: bold; font-size: 16px; background: transparent;";
    QString estiloBoton="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 6px 12px; }"
                          "QPushButton:hover{ background-color: #d68535; }";
    QString estiloSlider="QSlider::groove:horizontal{ height: 10px; background: #2b1709; border: 1px solid #f4c552; border-radius: 5px; }"
                           "QSlider::sub-page:horizontal{ background: #e5a93c; border-radius: 5px; }"
                           "QSlider::handle:horizontal{ background: #ffd86b; border: 2px solid #5c3317; width: 20px; margin: -6px 0; border-radius: 10px; }";

    QHBoxLayout* filaMusica=new QHBoxLayout();
    lblMusica=new QLabel(panelSonido);
    lblMusica->setStyleSheet(estiloTexto);
    btnMuteMusica=new QPushButton(panelSonido);
    btnMuteMusica->setStyleSheet(estiloBoton);
    filaMusica->addWidget(lblMusica);
    filaMusica->addStretch();
    filaMusica->addWidget(btnMuteMusica);

    sliderMusica=new QSlider(Qt::Horizontal,panelSonido);
    sliderMusica->setRange(0,100);
    sliderMusica->setStyleSheet(estiloSlider);

    QHBoxLayout* filaEfectos=new QHBoxLayout();
    lblEfectos=new QLabel(panelSonido);
    lblEfectos->setStyleSheet(estiloTexto);
    btnMuteEfectos=new QPushButton(panelSonido);
    btnMuteEfectos->setStyleSheet(estiloBoton);
    filaEfectos->addWidget(lblEfectos);
    filaEfectos->addStretch();
    filaEfectos->addWidget(btnMuteEfectos);

    sliderEfectos=new QSlider(Qt::Horizontal,panelSonido);
    sliderEfectos->setRange(0,100);
    sliderEfectos->setStyleSheet(estiloSlider);

    btnCerrarSonido=new QPushButton("LISTO",panelSonido);
    btnCerrarSonido->setStyleSheet(estiloBoton);
    btnCerrarSonido->setFixedWidth(140);

    layoutControles->addLayout(filaMusica);
    layoutControles->addWidget(sliderMusica);
    layoutControles->addSpacing(8);
    layoutControles->addLayout(filaEfectos);
    layoutControles->addWidget(sliderEfectos);
    layoutControles->addStretch();
    layoutControles->addWidget(btnCerrarSonido,0,Qt::AlignCenter);

    layoutFondo->addWidget(panelSonido);

    connect(sliderMusica,&QSlider::valueChanged,this,[this](int val){
        audio->setVolumenMusica(val);
        actualizarControlesSonido();
        update();
    });

    connect(sliderEfectos,&QSlider::valueChanged,this,[this](int val){
        audio->setVolumenEfectos(val);
        actualizarControlesSonido();
        update();
    });

    connect(btnMuteMusica,&QPushButton::clicked,this,[this](){
        audio->reproducirClic();
        audio->alternarMuteMusica();
        actualizarControlesSonido();
        update();
    });

    connect(btnMuteEfectos,&QPushButton::clicked,this,[this](){
        audio->alternarMuteEfectos();
        audio->reproducirClic();
        actualizarControlesSonido();
        update();
    });

    connect(btnCerrarSonido,&QPushButton::clicked,this,[this](){
        audio->reproducirClic();
        overlaySonido->hide();
    });

    actualizarControlesSonido();
    overlaySonido->hide();
}

void VentanaMenu::actualizarControlesSonido(){
    sliderMusica->blockSignals(true);
    sliderEfectos->blockSignals(true);

    int volM=audio->estaMusicaSilenciada() ? 0:audio->getVolumenMusica();
    int volE=audio->estanEfectosSilenciados() ? 0:audio->getVolumenEfectos();

    sliderMusica->setValue(volM);
    sliderEfectos->setValue(volE);

    lblMusica->setText(QString("Musica: %1%").arg(volM));
    lblEfectos->setText(QString("Efectos: %1%").arg(volE));

    btnMuteMusica->setText(audio->estaMusicaSilenciada() ? "Activar":"Silenciar");
    btnMuteEfectos->setText(audio->estanEfectosSilenciados() ? "Activar":"Silenciar");

    sliderMusica->blockSignals(false);
    sliderEfectos->blockSignals(false);
}

void VentanaMenu::abrirNiveles(){
    if(ventanaJuego!=nullptr){
        delete ventanaJuego;
        ventanaJuego=nullptr;
    }

    ventanaJuego=new VentanaJuego(audio,ranking,2);
    connect(ventanaJuego,&VentanaJuego::volverAlMenu,this,[this](){
        ranking->cargar();
        this->show();
    });
    this->hide();
    ventanaJuego->show();
}

void VentanaMenu::paintEvent(QPaintEvent* event){
    Q_UNUSED(event);
    QPainter painter(this);

    QPixmap fondoActual=mostrandoRanking ? imgRanking:imgMenu;
    if(!fondoActual.isNull()){
        painter.drawPixmap(rect(),fondoActual.scaled(size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation));
    }

    if(audio->estaAudioGeneralSilenciado() && !imgMute.isNull()){
        painter.drawPixmap(obtenerRectAbsoluto(rectBocina),imgMute);
    }

    if(mostrandoRanking){
        QRect areaPergamino(static_cast<int>(width()*0.375),
                            static_cast<int>(height()*0.245),
                            static_cast<int>(width()*0.250),
                            static_cast<int>(height()*0.535));

        painter.setPen(QColor(65,35,15));
        QFont fuenteTitulo("Courier New",10,QFont::Bold);
        painter.setFont(fuenteTitulo);

        int y=areaPergamino.top()+18;
        int altoFila=26;

        if(ranking->getCantidad()==0){
            painter.drawText(areaPergamino,Qt::AlignCenter,"Sin puntajes\nregistrados aun");
        }else{
            painter.drawText(areaPergamino.left()+4,y,"#  JUGADOR       PTS");
            y+=10;
            painter.drawLine(areaPergamino.left(),y,areaPergamino.right(),y);
            y+=22;

            QFont fuenteDatos("Courier New",10,QFont::Bold);
            painter.setFont(fuenteDatos);

            int maxFilas=(ranking->getCantidad()<10) ? ranking->getCantidad():10;
            for(int i=0; i<maxFilas; i++){
                RegistroRanking r=ranking->getRegistro(i);
                QString nom=QString::fromStdString(r.nombre).left(11);
                QString filaTexto=QString("%1 %2 %3")
                                        .arg(i+1,2)
                                        .arg(nom,-11)
                                        .arg(r.puntaje,5);
                painter.drawText(areaPergamino.left()+4,y,filaTexto);
                y+=altoFila;
            }
        }
    }

    if(botonHover!=0 && !overlaySonido->isVisible()){
        QRect r;
        if(botonHover==1) r=obtenerRectAbsoluto(rectJugar);
        else if(botonHover==2) r=obtenerRectAbsoluto(rectRanking);
        else if(botonHover==3) r=obtenerRectAbsoluto(rectSalir);
        else if(botonHover==4) r=obtenerRectAbsoluto(rectBocina);
        else if(botonHover==5) r=obtenerRectAbsoluto(rectVolver);

        painter.setPen(QPen(QColor(255,220,90,180),2));
        painter.setBrush(QColor(255,220,90,45));
        painter.drawRoundedRect(r,6,6);
    }
}

void VentanaMenu::mouseMoveEvent(QMouseEvent* event){
    if(overlaySonido->isVisible()){
        unsetCursor();
        return;
    }

    QPoint pos=event->pos();
    int nuevoHover=0;

    if(obtenerRectAbsoluto(rectBocina).contains(pos)){
        nuevoHover=4;
    }else if(!mostrandoRanking){
        if(obtenerRectAbsoluto(rectJugar).contains(pos)) nuevoHover=1;
        else if(obtenerRectAbsoluto(rectRanking).contains(pos)) nuevoHover=2;
        else if(obtenerRectAbsoluto(rectSalir).contains(pos)) nuevoHover=3;
    }else{
        if(obtenerRectAbsoluto(rectVolver).contains(pos)) nuevoHover=5;
    }

    if(nuevoHover!=0){
        setCursor(Qt::PointingHandCursor);
    }else{
        unsetCursor();
    }

    if(nuevoHover!=botonHover){
        botonHover=nuevoHover;
        update();
    }
}

void VentanaMenu::mousePressEvent(QMouseEvent* event){
    if(event->button()!=Qt::LeftButton || overlaySonido->isVisible()){
        return;
    }

    QPoint pos=event->pos();

    if(obtenerRectAbsoluto(rectBocina).contains(pos)){
        audio->reproducirClic();
        actualizarControlesSonido();
        overlaySonido->show();
        return;
    }

    if(!mostrandoRanking){
        if(obtenerRectAbsoluto(rectJugar).contains(pos)){
            audio->reproducirClic();
            abrirNiveles();
        }else if(obtenerRectAbsoluto(rectRanking).contains(pos)){
            audio->reproducirClic();
            ranking->cargar();
            mostrandoRanking=true;
            botonHover=0;
            update();
        }else if(obtenerRectAbsoluto(rectSalir).contains(pos)){
            audio->reproducirClic();
            close();
        }
    }else{
        if(obtenerRectAbsoluto(rectVolver).contains(pos)){
            audio->reproducirClic();
            mostrandoRanking=false;
            botonHover=0;
            update();
        }
    }
}