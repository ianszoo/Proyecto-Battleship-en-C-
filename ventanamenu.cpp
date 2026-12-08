#include "ventanamenu.h"
#include "nivel.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QFont>

VentanaMenu::VentanaMenu(GestorCuentas* cuentas, GestorAudio* audioExterno, QWidget* parent)
    : VentanaBase(parent),
    cuentas(cuentas),
    ranking(new Ranking(10,"ranking.txt")),
    ventanaJuego(nullptr),
    popupInstrucciones(nullptr),
    popupTrofeos(nullptr),
    estadoPantalla(0),
    botonHover(0),
    avisoNivelBloqueado(""){

    setWindowTitle("Battleship - Menu Principal");

    imgMenu=PopupSonido::cargarImagen("menu_principal");
    imgRanking=PopupSonido::cargarImagen("fondo_ranking");
    imgNiveles=PopupSonido::cargarImagen("NivelesImg");
    imgBtnInstrucciones=limpiarFondoBtn(PopupSonido::cargarImagen("instruccionesbtn"));
    imgFondo=imgMenu;

    rectJugar=QRectF(0.362,0.481,0.281,0.108);
    rectRanking=QRectF(0.362,0.618,0.281,0.108);
    rectSalir=QRectF(0.362,0.755,0.281,0.108);
    rectInstrucciones=QRectF(0.045,0.635,0.255,0.112);
    rectVolver=QRectF(0.385,0.856,0.230,0.124);

    rectNivelesBack=QRectF(0.017,0.044,0.148,0.094);
    rectNivel1=QRectF(0.060,0.360,0.270,0.320);
    rectNivel2=QRectF(0.365,0.370,0.265,0.440);
    rectNivel3=QRectF(0.665,0.270,0.275,0.425);

    crearBarraUsuario();
    inicializarAudioYPopup(audioExterno,true);

    popupInstrucciones=new PopupInstrucciones(audio,this);
    popupTrofeos=new PopupTrofeos(audio,cuentas,this);
    connect(popupTrofeos,&PopupTrofeos::trofeoComprado,this,&VentanaMenu::onActualizarHud);

    alRedimensionar();
}

VentanaMenu::~VentanaMenu(){
    delete ventanaJuego;
    delete ranking;
}

QPixmap VentanaMenu::limpiarFondoBtn(const QPixmap& orig) const{
    if(orig.isNull()){
        return orig;
    }

    QImage img=orig.toImage().convertToFormat(QImage::Format_ARGB32);
    if(img.width()>320 || img.height()>320){
        img=img.scaled(320,320,Qt::KeepAspectRatio,Qt::FastTransformation);
    }

    int w=img.width();
    int h=img.height();
    if(w<=0 || h<=0 || qAlpha(img.pixel(0,0))<=10){
        return QPixmap::fromImage(img);
    }

    QRgb c0=img.pixel(0,0);
    if(qRed(c0)<18 && qGreen(c0)<18 && qBlue(c0)<18){
        int total=w*h;
        bool* vis=new bool[total];
        int* qx=new int[total];
        int* qy=new int[total];
        for(int i=0; i<total; i++){
            vis[i]=false;
        }
        int f=0;
        int fin=0;

        for(int x=0; x<w; x++){
            QRgb p1=img.pixel(x,0);
            if(qAlpha(p1)<=10 || (qRed(p1)<18 && qGreen(p1)<18 && qBlue(p1)<18)){
                vis[x]=true;
                qx[fin]=x;
                qy[fin++]=0;
            }
            int ab=(h-1)*w+x;
            QRgb p2=img.pixel(x,h-1);
            if(!vis[ab] && (qAlpha(p2)<=10 || (qRed(p2)<18 && qGreen(p2)<18 && qBlue(p2)<18))){
                vis[ab]=true;
                qx[fin]=x;
                qy[fin++]=h-1;
            }
        }
        for(int y=0; y<h; y++){
            int iz=y*w;
            QRgb p1=img.pixel(0,y);
            if(!vis[iz] && (qAlpha(p1)<=10 || (qRed(p1)<18 && qGreen(p1)<18 && qBlue(p1)<18))){
                vis[iz]=true;
                qx[fin]=0;
                qy[fin++]=y;
            }
            int de=y*w+(w-1);
            QRgb p2=img.pixel(w-1,y);
            if(!vis[de] && (qAlpha(p2)<=10 || (qRed(p2)<18 && qGreen(p2)<18 && qBlue(p2)<18))){
                vis[de]=true;
                qx[fin]=w-1;
                qy[fin++]=y;
            }
        }

        int dx[4]={1,-1,0,0};
        int dy[4]={0,0,1,-1};
        while(f<fin){
            int x=qx[f];
            int y=qy[f++];
            img.setPixel(x,y,qRgba(0,0,0,0));
            for(int k=0; k<4; k++){
                int nx=x+dx[k];
                int ny=y+dy[k];
                if(nx>=0 && nx<w && ny>=0 && ny<h){
                    int idx=ny*w+nx;
                    QRgb pn=img.pixel(nx,ny);
                    if(!vis[idx] && (qAlpha(pn)<=10 || (qRed(pn)<18 && qGreen(pn)<18 && qBlue(pn)<18))){
                        vis[idx]=true;
                        qx[fin]=nx;
                        qy[fin++]=ny;
                    }
                }
            }
        }
        delete[] vis;
        delete[] qx;
        delete[] qy;
        return QPixmap::fromImage(img);
    }

    return PopupSonido::limpiarFondoSprite(orig);
}

void VentanaMenu::crearBarraUsuario(){
    lblUsuarioActivo=new QLabel(this);
    lblUsuarioActivo->setStyleSheet("background-color: rgba(43, 23, 9, 210); color: #fff2cc; font-weight: bold; "
                                    "font-size: 13px; border: 2px solid #e5a93c; border-radius: 5px; padding: 4px 10px;");

    cajaDineroMenu=new QWidget(this);
    cajaDineroMenu->setStyleSheet("background-color: rgba(43, 23, 9, 215); border: 2px solid #f4c552; border-radius: 7px;");
    QVBoxLayout* layDinero=new QVBoxLayout(cajaDineroMenu);
    layDinero->setContentsMargins(6,4,6,4);
    layDinero->setSpacing(1);
    layDinero->setAlignment(Qt::AlignCenter);

    lblDineroImg=new QLabel(cajaDineroMenu);
    lblDineroImg->setFixedSize(40,40);
    lblDineroImg->setAlignment(Qt::AlignCenter);
    lblDineroImg->setStyleSheet("border: none; background: transparent;");
    lblDineroImg->setPixmap(PopupTrofeos::obtenerSpriteDoblones(38));

    lblDineroValor=new QLabel("0",cajaDineroMenu);
    lblDineroValor->setAlignment(Qt::AlignCenter);
    lblDineroValor->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 12px; border: none; background: transparent;");

    layDinero->addWidget(lblDineroImg,0,Qt::AlignCenter);
    layDinero->addWidget(lblDineroValor);

    btnCerrarSesion=new QPushButton("Cambiar Cuenta",this);
    btnCerrarSesion->setStyleSheet("QPushButton{ background-color: #b86f28; color: white; font-weight: bold; font-size: 12px; "
                                   "border: 2px solid #f4c552; border-radius: 5px; }");

    btnTrofeos=new QPushButton("Trofeos",this);
    btnTrofeos->setStyleSheet("QPushButton{ background-color: #8c5219; color: #ffd86b; font-weight: bold; font-size: 12px; "
                              "border: 2px solid #f4c552; border-radius: 5px; }");

    connect(btnCerrarSesion,&QPushButton::clicked,this,&VentanaMenu::onCerrarSesion);
    connect(btnTrofeos,&QPushButton::clicked,this,&VentanaMenu::onAbrirTrofeos);
}

void VentanaMenu::onAbrirTrofeos(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    popupTrofeos->abrir();
}

void VentanaMenu::onActualizarHud(){
    alRedimensionar();
    update();
}

void VentanaMenu::onCerrarSesion(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    hide();
    emit cerrarSesionSolicitado();
}

void VentanaMenu::onVolverDeJuego(){
    if(ventanaJuego!=nullptr){
        ventanaJuego->disconnect();
        ventanaJuego->deleteLater();
        ventanaJuego=nullptr;
    }
    ranking->cargar();
    cuentas->cargar();
    avisoNivelBloqueado="";
    cambiarEstado(0);
    showFullScreen();
}

void VentanaMenu::cambiarEstado(int nuevoEstado){
    estadoPantalla=nuevoEstado;
    botonHover=0;
    avisoNivelBloqueado="";
    bocinaActiva=(estadoPantalla!=2);

    if(estadoPantalla==0){
        imgFondo=imgMenu;
    }else if(estadoPantalla==1){
        imgFondo=imgRanking;
    }else{
        imgFondo=imgNiveles;
    }

    actualizarFondoEscalado();
    alRedimensionar();
    update();
}

void VentanaMenu::alRedimensionar(){
    lblUsuarioActivo->setGeometry(18,16,420,34);
    btnCerrarSesion->setGeometry(18,56,135,30);
    btnTrofeos->setGeometry(162,56,155,30);
    cajaDineroMenu->setGeometry(448,14,104,72);

    if(popupInstrucciones!=nullptr && popupInstrucciones->isVisible()){
        popupInstrucciones->setGeometry(0,0,width(),height());
    }
    if(popupTrofeos!=nullptr && popupTrofeos->isVisible()){
        popupTrofeos->setGeometry(0,0,width(),height());
    }

    bool mostrar=(estadoPantalla==0 && cuentas!=nullptr && cuentas->haySesionActiva());
    if(mostrar){
        CuentaUsuario* u=cuentas->getUsuarioActual();
        lblUsuarioActivo->setText(QString("Comandante: %1  |  ★ %2/9  |  Nivel Max: %3")
                                      .arg(QString::fromStdString(u->nombre))
                                      .arg(cuentas->getTotalEstrellas())
                                      .arg(u->nivelDesbloqueado));
        lblDineroValor->setText(QString("%1 Dobl.").arg(cuentas->getDoblones()));
        btnTrofeos->setText(QString("Trofeos (%1/4)").arg(cuentas->getCantidadTrofeos()));
        lblUsuarioActivo->show();
        cajaDineroMenu->show();
        btnCerrarSesion->show();
        btnTrofeos->show();
    }else{
        lblUsuarioActivo->hide();
        cajaDineroMenu->hide();
        btnCerrarSesion->hide();
        btnTrofeos->hide();
    }
}

void VentanaMenu::abrirNiveles(){
    if(cuentas!=nullptr && cuentas->tienePartidaGuardada()){
        QMessageBox::StandardButton resp=QMessageBox::question(
            this,
            "Partida Guardada",
            "Tienes una partida guardada a medias. ¿Deseas reanudarla?",
            QMessageBox::Yes | QMessageBox::No
            );
        if(resp==QMessageBox::Yes){
            iniciarPartida(1,true);
            return;
        }
    }
    cambiarEstado(2);
}

void VentanaMenu::iniciarPartida(int nivel, bool cargarGuardada){
    if(!cargarGuardada && cuentas!=nullptr && cuentas->haySesionActiva()){
        int maxDesb=cuentas->getUsuarioActual()->nivelDesbloqueado;
        if(nivel>maxDesb){
            avisoNivelBloqueado=QString("¡Nivel %1 bloqueado! Gana primero el Nivel %2.").arg(nivel).arg(nivel-1);
            update();
            return;
        }
    }

    if(ventanaJuego!=nullptr){
        ventanaJuego->disconnect();
        ventanaJuego->deleteLater();
        ventanaJuego=nullptr;
    }

    ventanaJuego=new VentanaJuego(cuentas,audio,ranking,nivel,cargarGuardada);
    connect(ventanaJuego,&VentanaJuego::volverAlMenu,this,&VentanaMenu::onVolverDeJuego);
    ventanaJuego->showFullScreen();
    hide();
}

void VentanaMenu::dibujarInfoIsla(QPainter& painter, int nivel, const QRect& rectIsla,
                                  bool desbloqueado, int estrellas){
    if(!desbloqueado){
        painter.setPen(QPen(QColor(255,70,70,180),2));
        painter.setBrush(QColor(15,8,8,140));
        painter.drawRoundedRect(rectIsla,14,14);

        QRect selloCentro(rectIsla.center().x()-68,rectIsla.center().y()-18,136,36);
        painter.setPen(QPen(QColor(255,95,95),2));
        painter.setBrush(QColor(50,12,12,225));
        painter.drawRoundedRect(selloCentro,8,8);
        painter.setPen(QColor(255,190,190));
        painter.setFont(QFont("Arial",11,QFont::Bold));
        painter.drawText(selloCentro,Qt::AlignCenter,"BLOQUEADO");
    }

    QRect etiqueta(rectIsla.center().x()-85,rectIsla.bottom()+6,170,30);
    if(!desbloqueado){
        painter.setPen(QPen(QColor(255,90,90),2));
        painter.setBrush(QColor(35,10,10,215));
        painter.drawRoundedRect(etiqueta,6,6);
        painter.setPen(QColor(255,160,160));
        painter.setFont(QFont("Arial",10,QFont::Bold));
        painter.drawText(etiqueta,Qt::AlignCenter,QString("Gana Nivel %1 primero").arg(nivel-1));
    }else{
        painter.setPen(QPen(QColor(229,169,60),2));
        painter.setBrush(QColor(35,18,6,210));
        painter.drawRoundedRect(etiqueta,6,6);
        QString estTxt;
        for(int i=0; i<3; i++){
            estTxt+=(i<estrellas) ? "★ ":"☆ ";
        }
        painter.setPen(QColor(255,225,70));
        painter.setFont(QFont("Arial",13,QFont::Bold));
        painter.drawText(etiqueta,Qt::AlignCenter,estTxt.trimmed());
    }
}

void VentanaMenu::dibujarContenido(QPainter& painter){
    if(estadoPantalla==0){
        QRect rInst=obtenerRectAbsoluto(rectInstrucciones);
        if(!imgBtnInstrucciones.isNull()){
            painter.drawPixmap(rInst,imgBtnInstrucciones.scaled(rInst.size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation));
        }else{
            painter.setPen(QPen(QColor(244,197,82),3));
            painter.setBrush(QColor(184,111,40));
            painter.drawRoundedRect(rInst,10,10);
            painter.setPen(Qt::white);
            painter.setFont(QFont("Arial",16,QFont::Bold));
            painter.drawText(rInst,Qt::AlignCenter,"INSTRUCCIONES");
        }
    }else if(estadoPantalla==1){
        QRect areaPergamino=obtenerRectAbsoluto(QRectF(0.375,0.245,0.250,0.535));
        painter.setPen(QColor(65,35,15));
        int fontSize=(width()>1300) ? 13:9;
        painter.setFont(QFont("Courier New",fontSize,QFont::Bold));

        int y=areaPergamino.top()+24;
        int altoFila=areaPergamino.height()/12;

        if(ranking->getCantidad()==0){
            painter.drawText(areaPergamino,Qt::AlignCenter,"Sin puntajes\nregistrados aun");
        }else{
            painter.drawText(areaPergamino.left()+6,y,"#  JUGADOR    PTS   T");
            y+=10;
            painter.drawLine(areaPergamino.left(),y,areaPergamino.right(),y);
            y+=altoFila;

            int maxFilas=(ranking->getCantidad()<10) ? ranking->getCantidad():10;
            for(int i=0; i<maxFilas; i++){
                RegistroRanking r=ranking->getRegistro(i);
                QString nom=QString::fromStdString(r.nombre).left(9);
                QString tiempoTxt=(r.mejorTiempo>0.0) ? QString("%1s").arg(static_cast<int>(r.mejorTiempo)):"--";
                QString filaTexto=QString("%1 %2 %3 %4")
                                        .arg(i+1,2).arg(nom,-9).arg(r.puntaje,4).arg(tiempoTxt,4);
                painter.drawText(areaPergamino.left()+6,y,filaTexto);
                y+=altoFila;
            }
        }
    }else if(estadoPantalla==2){
        int maxDesb=(cuentas!=nullptr && cuentas->haySesionActiva())
        ? cuentas->getUsuarioActual()->nivelDesbloqueado:1;

        dibujarInfoIsla(painter,1,obtenerRectAbsoluto(rectNivel1),1<=maxDesb,cuentas->getEstrellasNivel(1));
        dibujarInfoIsla(painter,2,obtenerRectAbsoluto(rectNivel2),2<=maxDesb,cuentas->getEstrellasNivel(2));
        dibujarInfoIsla(painter,3,obtenerRectAbsoluto(rectNivel3),3<=maxDesb,cuentas->getEstrellasNivel(3));

        QRect bannerInfo=obtenerRectAbsoluto(QRectF(0.16,0.845,0.68,0.120));
        painter.setPen(QPen(QColor(229,169,60),2));
        painter.setBrush(QColor(38,20,8,225));
        painter.drawRoundedRect(bannerInfo,10,10);

        QString textoInfo=avisoNivelBloqueado.isEmpty()
                                ? "Haz clic sobre una isla desbloqueada para iniciar la batalla"
                                : avisoNivelBloqueado;
        if(botonHover==6 || botonHover==7 || botonHover==8){
            int nSel=(botonHover==6) ? 1:((botonHover==7) ? 2:3);
            if(nSel>maxDesb){
                textoInfo=QString("NIVEL %1 BLOQUEADO — Debes ganar el Nivel %2 primero.").arg(nSel).arg(nSel-1);
            }else{
                ConfigNivel cfg=Nivel::obtenerConfig(nSel);
                QString desc=QString(cfg.descripcion).replace('\n',"  |  ");
                textoInfo=QString("NIVEL %1: %2 (%3) — %4\n2★: <=%5s y >=%6% punt.  |  3★: <=%7s, >=%8% punt. y <=%9 perdidos")
                                .arg(cfg.numero).arg(cfg.titulo).arg(cfg.dificultad).arg(desc)
                                .arg(cfg.tiempo2Estrellas).arg(cfg.punteria2Estrellas)
                                .arg(cfg.tiempo3Estrellas).arg(cfg.punteria3Estrellas).arg(cfg.maxPerdidos3Estrellas);
            }
        }

        painter.setPen(QColor(255,236,175));
        int fontSize=(width()>1300) ? 11:9;
        painter.setFont(QFont("Arial",fontSize,QFont::Bold));
        painter.drawText(bannerInfo,Qt::AlignCenter,textoInfo);
    }

    if(botonHover!=0 && !popupSonido->isVisible() &&
        !popupInstrucciones->isVisible() && !popupTrofeos->isVisible()){
        QRect r;
        if(botonHover==1) r=obtenerRectAbsoluto(rectJugar);
        else if(botonHover==2) r=obtenerRectAbsoluto(rectRanking);
        else if(botonHover==3) r=obtenerRectAbsoluto(rectSalir);
        else if(botonHover==4) r=obtenerRectAbsoluto(rectInstrucciones);
        else if(botonHover==5) r=obtenerRectAbsoluto(rectVolver);
        else if(botonHover==6) r=obtenerRectAbsoluto(rectNivel1);
        else if(botonHover==7) r=obtenerRectAbsoluto(rectNivel2);
        else if(botonHover==8) r=obtenerRectAbsoluto(rectNivel3);
        else if(botonHover==9) r=obtenerRectAbsoluto(rectNivelesBack);
        dibujarResaltado(painter,r,14);
    }
}

void VentanaMenu::alMoverMouse(const QPoint& pos){
    if(popupInstrucciones->isVisible() || popupTrofeos->isVisible()){
        return;
    }
    int nuevoHover=0;

    if(estadoPantalla==0){
        if(obtenerRectAbsoluto(rectJugar).contains(pos)) nuevoHover=1;
        else if(obtenerRectAbsoluto(rectRanking).contains(pos)) nuevoHover=2;
        else if(obtenerRectAbsoluto(rectSalir).contains(pos)) nuevoHover=3;
        else if(obtenerRectAbsoluto(rectInstrucciones).contains(pos)) nuevoHover=4;
    }else if(estadoPantalla==1){
        if(obtenerRectAbsoluto(rectVolver).contains(pos)) nuevoHover=5;
    }else if(estadoPantalla==2){
        if(obtenerRectAbsoluto(rectNivelesBack).contains(pos)) nuevoHover=9;
        else if(obtenerRectAbsoluto(rectNivel1).contains(pos)) nuevoHover=6;
        else if(obtenerRectAbsoluto(rectNivel2).contains(pos)) nuevoHover=7;
        else if(obtenerRectAbsoluto(rectNivel3).contains(pos)) nuevoHover=8;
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

void VentanaMenu::alHacerClic(const QPoint& pos){
    if(popupInstrucciones->isVisible() || popupTrofeos->isVisible()){
        return;
    }

    if(estadoPantalla==0){
        if(obtenerRectAbsoluto(rectJugar).contains(pos)){
            audio->reproducirClic();
            abrirNiveles();
        }else if(obtenerRectAbsoluto(rectRanking).contains(pos)){
            audio->reproducirClic();
            ranking->cargar();
            cambiarEstado(1);
        }else if(obtenerRectAbsoluto(rectSalir).contains(pos)){
            audio->reproducirClic();
            close();
        }else if(obtenerRectAbsoluto(rectInstrucciones).contains(pos)){
            audio->reproducirClic();
            popupInstrucciones->abrir();
        }
    }else if(estadoPantalla==1){
        if(obtenerRectAbsoluto(rectVolver).contains(pos)){
            audio->reproducirClic();
            cambiarEstado(0);
        }
    }else if(estadoPantalla==2){
        int maxDesb=(cuentas!=nullptr && cuentas->haySesionActiva())
        ? cuentas->getUsuarioActual()->nivelDesbloqueado:1;

        if(obtenerRectAbsoluto(rectNivelesBack).contains(pos)){
            audio->reproducirClic();
            cambiarEstado(0);
        }else if(obtenerRectAbsoluto(rectNivel1).contains(pos)){
            audio->reproducirClic();
            iniciarPartida(1,false);
        }else if(obtenerRectAbsoluto(rectNivel2).contains(pos)){
            audio->reproducirClic();
            if(2<=maxDesb){
                iniciarPartida(2,false);
            }else{
                avisoNivelBloqueado="¡Nivel 2 bloqueado! Gana primero el Nivel 1.";
                update();
            }
        }else if(obtenerRectAbsoluto(rectNivel3).contains(pos)){
            audio->reproducirClic();
            if(3<=maxDesb){
                iniciarPartida(3,false);
            }else{
                avisoNivelBloqueado="¡Nivel 3 bloqueado! Gana primero el Nivel 2.";
                update();
            }
        }
    }
}

void VentanaMenu::alPresionarEscape(){
    if(popupInstrucciones->isVisible()){
        popupInstrucciones->hide();
        return;
    }
    if(popupTrofeos->isVisible()){
        popupTrofeos->hide();
        return;
    }
    if(estadoPantalla!=0){
        cambiarEstado(0);
    }
}