#include "ventanajuego.h"
#include "nivel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QIcon>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

VentanaJuego::VentanaJuego(GestorCuentas* cuentas, GestorAudio* audioExterno, Ranking* ranking, int nivelInicial, bool cargarGuardada, QWidget* parent)
    : VentanaBase(parent),
    jugador(new Jugador("Lider")),
    tableroEnemigo(nullptr),
    enemigoIA(new Enemigo(this)),
    historialCombate(new Historial()),
    cuentas(cuentas),
    ranking(ranking),
    nivelActual(nivelInicial),
    modoAtaque(0),
    contadorTurnos(1),
    sonidoPendiente(0),
    faseCombate(false),
    turnoJugador(false),
    partidaTerminada(false),
    timerTurno(new QTimer(this)),
    timerSonido(new QTimer(this)),
    timerTurnoIA(new QTimer(this)),
    timerAnimacion(new QTimer(this)),
    segundosRestantes(20),
    segundosPartida(0),
    escenaJugador(nullptr),
    escenaEnemigo(nullptr),
    popupInstrucciones(nullptr),
    overlayResultado(nullptr){

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if(cuentas!=nullptr && cuentas->haySesionActiva()){
        jugador->setNombre(cuentas->getUsuarioActual()->nombre);
    }

    setWindowTitle("Batalla Naval - Combate");
    timerSonido->setSingleShot(true);
    timerTurnoIA->setSingleShot(true);
    timerAnimacion->start(150);

    QString estiloPanel="background-color: rgba(43, 23, 9, 215); color: #fff2cc; font-weight: bold; "
                          "font-size: 11px; border: 2px solid #e5a93c; border-radius: 6px; padding: 3px;";
    QString estiloBoton="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; "
                          "border: 2px solid #f4c552; border-radius: 6px; padding: 4px 6px; font-size: 11px; }"
                          "QPushButton:disabled{ background-color: #3d2412; color: #8c7b6b; border-color: #6b5340; }";

    vistaEnemigo=new QGraphicsView(this);
    vistaEnemigo->setFrameShape(QFrame::NoFrame);
    vistaEnemigo->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaEnemigo->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaEnemigo->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    vistaEnemigo->setMouseTracking(true);
    vistaEnemigo->setStyleSheet("background: transparent;");

    vistaJugador=new QGraphicsView(this);
    vistaJugador->setFrameShape(QFrame::NoFrame);
    vistaJugador->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaJugador->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaJugador->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    vistaJugador->setMouseTracking(true);
    vistaJugador->setStyleSheet("background: transparent;");

    panelCentro=new QWidget(this);
    panelCentro->setStyleSheet("background-color: rgba(25, 13, 5, 200); border: 2px solid #e5a93c; border-radius: 8px;");

    QVBoxLayout* layoutCentro=new QVBoxLayout(panelCentro);
    layoutCentro->setContentsMargins(6,6,6,6);
    layoutCentro->setSpacing(5);

    lblNivelTitulo=new QLabel(panelCentro);
    lblNivelTitulo->setAlignment(Qt::AlignCenter);
    lblNivelTitulo->setWordWrap(true);
    lblNivelTitulo->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 12px; border: none; background: transparent;");

    lblEstado=new QLabel("Despliegue",panelCentro);
    lblEstado->setAlignment(Qt::AlignCenter);
    lblEstado->setWordWrap(true);
    lblEstado->setStyleSheet(estiloPanel);

    lblTiempo=new QLabel("20s",panelCentro);
    lblTiempo->setAlignment(Qt::AlignCenter);
    lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; "
                             "border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");

    lblFlotaEstado=new QLabel("Flota: 0/0",panelCentro);
    lblFlotaEstado->setAlignment(Qt::AlignCenter);
    lblFlotaEstado->setWordWrap(true);
    lblFlotaEstado->setStyleSheet(estiloPanel);

    lblRacha=new QLabel("",panelCentro);
    lblRacha->setAlignment(Qt::AlignCenter);
    lblRacha->setStyleSheet("color: #7ee8ff; font-weight: bold; font-size: 11px; border: none; background: transparent;");

    btnRotar=new QPushButton("Rotar (R)",panelCentro);
    btnAleatorio=new QPushButton("Aleatorio",panelCentro);
    btnAtaqueNormal=new QPushButton("Normal [1]",panelCentro);
    btnAtaqueCruz=new QPushButton("Cruz (0)",panelCentro);
    btnAtaqueSonar=new QPushButton("Sonar (0)",panelCentro);

    btnAtaqueNormal->setIcon(QIcon(EscenaTablero::generarSpritePowerUp(0,24)));
    btnAtaqueNormal->setIconSize(QSize(20,20));
    btnAtaqueCruz->setIcon(QIcon(EscenaTablero::generarSpritePowerUp(1,24)));
    btnAtaqueCruz->setIconSize(QSize(20,20));
    btnAtaqueSonar->setIcon(QIcon(EscenaTablero::generarSpritePowerUp(2,24)));
    btnAtaqueSonar->setIconSize(QSize(20,20));

    btnRotar->setStyleSheet(estiloBoton);
    btnAleatorio->setStyleSheet(estiloBoton);
    btnAtaqueNormal->setStyleSheet(estiloBoton);
    btnAtaqueCruz->setStyleSheet(estiloBoton);
    btnAtaqueSonar->setStyleSheet(estiloBoton);

    layoutCentro->addWidget(lblNivelTitulo);
    layoutCentro->addWidget(lblEstado);
    layoutCentro->addWidget(lblTiempo);
    layoutCentro->addWidget(lblFlotaEstado);
    layoutCentro->addWidget(btnRotar);
    layoutCentro->addWidget(btnAleatorio);
    layoutCentro->addWidget(lblRacha);
    layoutCentro->addWidget(btnAtaqueNormal);
    layoutCentro->addWidget(btnAtaqueCruz);
    layoutCentro->addWidget(btnAtaqueSonar);
    layoutCentro->addStretch();

    barraInferior=new QWidget(this);
    barraInferior->setStyleSheet("background-color: rgba(30, 16, 6, 225); border: 2px solid #e5a93c; border-radius: 8px;");

    QVBoxLayout* layoutInfPrincipal=new QVBoxLayout(barraInferior);
    layoutInfPrincipal->setContentsMargins(12,4,12,4);
    layoutInfPrincipal->setSpacing(2);

    QHBoxLayout* layoutInf=new QHBoxLayout();
    layoutInf->setSpacing(8);

    lblEstadisticas=new QLabel("Disparos: 0 | Aciertos: 0 | Puntos: 0",barraInferior);
    lblEstadisticas->setStyleSheet("color: #fff2cc; font-weight: bold; font-size: 13px; border: none; background: transparent;");

    btnInstrucciones=new QPushButton("Instruc.",barraInferior);
    btnHistorial=new QPushButton("Historial",barraInferior);
    btnSonido=new QPushButton("Sonido",barraInferior);
    btnGuardarSalir=new QPushButton("Guardar y Salir",barraInferior);
    btnVolver=new QPushButton("Menu",barraInferior);

    btnInstrucciones->setStyleSheet(estiloBoton);
    btnHistorial->setStyleSheet(estiloBoton);
    btnSonido->setStyleSheet(estiloBoton);
    btnGuardarSalir->setStyleSheet(estiloBoton);
    btnVolver->setStyleSheet(estiloBoton);

    layoutInf->addWidget(lblEstadisticas);
    layoutInf->addStretch();
    layoutInf->addWidget(btnInstrucciones);
    layoutInf->addWidget(btnHistorial);
    layoutInf->addWidget(btnSonido);
    layoutInf->addWidget(btnGuardarSalir);
    layoutInf->addWidget(btnVolver);

    lblFlotaDetallada=new QLabel("",barraInferior);
    lblFlotaDetallada->setTextFormat(Qt::RichText);
    lblFlotaDetallada->setStyleSheet("font-size: 11px; font-weight: bold; border: none; background: transparent;");

    layoutInfPrincipal->addLayout(layoutInf);
    layoutInfPrincipal->addWidget(lblFlotaDetallada);

    inicializarAudioYPopup(audioExterno,false);
    popupInstrucciones=new PopupInstrucciones(audio,this);
    crearOverlayResultado();

    connect(btnRotar,&QPushButton::clicked,this,&VentanaJuego::rotarBarco);
    connect(btnAleatorio,&QPushButton::clicked,this,&VentanaJuego::despliegueAleatorio);
    connect(btnInstrucciones,&QPushButton::clicked,this,&VentanaJuego::abrirInstrucciones);
    connect(popupInstrucciones,&PopupInstrucciones::cerrado,this,&VentanaJuego::cerrarInstrucciones);
    connect(btnHistorial,&QPushButton::clicked,this,&VentanaJuego::mostrarHistorial);
    connect(btnSonido,&QPushButton::clicked,this,&VentanaJuego::abrirSonido);
    connect(btnGuardarSalir,&QPushButton::clicked,this,&VentanaJuego::guardarYSalir);
    connect(btnVolver,&QPushButton::clicked,this,&VentanaJuego::onMenuResultadoClick);
    connect(btnAtaqueNormal,&QPushButton::clicked,this,&VentanaJuego::usarModoNormal);
    connect(btnAtaqueCruz,&QPushButton::clicked,this,&VentanaJuego::usarModoCruz);
    connect(btnAtaqueSonar,&QPushButton::clicked,this,&VentanaJuego::usarModoSonar);
    connect(timerTurno,&QTimer::timeout,this,&VentanaJuego::tickTimer);
    connect(timerSonido,&QTimer::timeout,this,&VentanaJuego::reproducirSonidoPendiente);
    connect(timerTurnoIA,&QTimer::timeout,this,&VentanaJuego::iniciarCalculoIA);
    connect(timerAnimacion,&QTimer::timeout,this,&VentanaJuego::actualizarAnimaciones);
    connect(enemigoIA,&Enemigo::disparoCalculado,this,&VentanaJuego::procesarDisparoIA);

    if(cargarGuardada && cuentas!=nullptr && cuentas->tienePartidaGuardada()){
        if(!cargarPartidaDesdeArchivo(cuentas->getUsuarioActual()->archivoPartida)){
            iniciarNivel(nivelInicial);
        }
    }else{
        iniciarNivel(nivelInicial);
    }
    alRedimensionar();
}

VentanaJuego::~VentanaJuego(){
    detenerTodoCombate();
    timerAnimacion->stop();
    delete historialCombate;
    delete jugador;
    delete tableroEnemigo;
}

void VentanaJuego::detenerTodoCombate(){
    timerTurno->stop();
    timerSonido->stop();
    timerTurnoIA->stop();
    if(enemigoIA!=nullptr){
        enemigoIA->cancelarTurno();
    }
    if(audio!=nullptr){
        audio->detenerEfectosCombate();
    }
}

void VentanaJuego::crearOverlayResultado(){
    overlayResultado=new QWidget(this);
    overlayResultado->setObjectName("overlayResultado");
    overlayResultado->setStyleSheet("#overlayResultado{ background-color: rgba(0, 0, 0, 185); }");

    QVBoxLayout* layFondo=new QVBoxLayout(overlayResultado);
    layFondo->setAlignment(Qt::AlignCenter);

    QWidget* caja=new QWidget(overlayResultado);
    caja->setFixedSize(520,390);
    caja->setStyleSheet("background-color: #2b1709; border: 4px solid #e5a93c; border-radius: 14px;");

    QVBoxLayout* layCaja=new QVBoxLayout(caja);
    layCaja->setContentsMargins(24,20,24,20);
    layCaja->setSpacing(10);

    lblResTitulo=new QLabel("¡VICTORIA!",caja);
    lblResTitulo->setAlignment(Qt::AlignCenter);
    lblResTitulo->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 26px; border: none;");

    lblResEstrellas=new QLabel("★ ★ ★",caja);
    lblResEstrellas->setAlignment(Qt::AlignCenter);
    lblResEstrellas->setStyleSheet("color: #ffdf4d; font-weight: bold; font-size: 32px; border: none;");

    lblResDetalle=new QLabel("",caja);
    lblResDetalle->setAlignment(Qt::AlignCenter);
    lblResDetalle->setWordWrap(true);
    lblResDetalle->setStyleSheet("color: #fff2cc; font-size: 13px; font-weight: bold; "
                                 "background-color: #1c0e05; border: 2px solid #9e6a26; border-radius: 8px; padding: 10px;");

    QHBoxLayout* filaBtn=new QHBoxLayout();
    QString estBtn="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; "
                     "border: 2px solid #f4c552; border-radius: 6px; padding: 8px 14px; font-size: 13px; }";

    btnResSiguiente=new QPushButton("Siguiente Nivel >",caja);
    btnResReintentar=new QPushButton("Reintentar",caja);
    btnResMenu=new QPushButton("Volver al Menu",caja);
    btnResSiguiente->setStyleSheet("QPushButton{ background-color: #23783b; color: white; font-weight: bold; "
                                   "border: 2px solid #6bf08e; border-radius: 6px; padding: 8px 14px; font-size: 13px; }");
    btnResReintentar->setStyleSheet(estBtn);
    btnResMenu->setStyleSheet(estBtn);

    filaBtn->addWidget(btnResSiguiente);
    filaBtn->addWidget(btnResReintentar);
    filaBtn->addWidget(btnResMenu);

    layCaja->addWidget(lblResTitulo);
    layCaja->addWidget(lblResEstrellas);
    layCaja->addWidget(lblResDetalle);
    layCaja->addStretch();
    layCaja->addLayout(filaBtn);
    layFondo->addWidget(caja);

    connect(btnResSiguiente,&QPushButton::clicked,this,&VentanaJuego::onSiguienteNivelClick);
    connect(btnResReintentar,&QPushButton::clicked,this,&VentanaJuego::onReintentarClick);
    connect(btnResMenu,&QPushButton::clicked,this,&VentanaJuego::onMenuResultadoClick);

    overlayResultado->hide();
}

void VentanaJuego::mostrarResultadoFinal(bool gano, int estrellas, int doblones){
    partidaTerminada=true;
    detenerTodoCombate();
    overlayResultado->setGeometry(0,0,width(),height());

    if(gano){
        lblResTitulo->setText(nivelActual<3 ? QString("¡VICTORIA NIVEL %1!").arg(nivelActual):"¡VICTORIA TOTAL!");
        lblResTitulo->setStyleSheet("color: #7dff9b; font-weight: bold; font-size: 24px; border: none;");
        QString estTxt;
        for(int i=0; i<3; i++){
            estTxt+=(i<estrellas) ? "★ ":"☆ ";
        }
        lblResEstrellas->setText(estTxt.trimmed());
        lblResEstrellas->show();
        btnResSiguiente->setVisible(nivelActual<3);
    }else{
        lblResTitulo->setText("DERROTA");
        lblResTitulo->setStyleSheet("color: #ff6b6b; font-weight: bold; font-size: 26px; border: none;");
        lblResEstrellas->hide();
        btnResSiguiente->hide();
    }

    ConfigNivel cfg=Nivel::obtenerConfig(nivelActual);
    double punt=jugador->getPorcentajePunteria();
    int perdidos=jugador->getMaxNaves()-jugador->getNavesActivas();

    QString c1=gano ? "✓":"✗";
    QString c2=(gano && segundosPartida<=cfg.tiempo2Estrellas && punt>=cfg.punteria2Estrellas) ? "✓":"✗";
    QString c3=(gano && segundosPartida<=cfg.tiempo3Estrellas && punt>=cfg.punteria3Estrellas && perdidos<=cfg.maxPerdidos3Estrellas) ? "✓":"✗";

    lblResDetalle->setText(QString("Puntaje: %1  |  Punteria: %2%  |  Tiempo: %3s  |  Doblones: +%4\n\n"
                                   "Desbloqueo de Estrellas (Nivel %5):\n"
                                   "1★: Ganar la batalla [%6]\n"
                                   "2★: <=%7s y >=%8% punteria [%9]\n"
                                   "3★: <=%10s, >=%11% punteria y <=%12 perdidos [%13]")
                               .arg(jugador->getPuntaje())
                               .arg(QString::number(punt,'f',1))
                               .arg(segundosPartida)
                               .arg(doblones)
                               .arg(nivelActual)
                               .arg(c1)
                               .arg(cfg.tiempo2Estrellas).arg(cfg.punteria2Estrellas).arg(c2)
                               .arg(cfg.tiempo3Estrellas).arg(cfg.punteria3Estrellas).arg(cfg.maxPerdidos3Estrellas).arg(c3));

    overlayResultado->raise();
    overlayResultado->show();
}

void VentanaJuego::onSiguienteNivelClick(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    overlayResultado->hide();
    iniciarNivel(nivelActual+1);
}

void VentanaJuego::onReintentarClick(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    overlayResultado->hide();
    iniciarNivel(nivelActual);
}

void VentanaJuego::onMenuResultadoClick(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    detenerTodoCombate();
    close();
}

void VentanaJuego::abrirInstrucciones(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    timerTurno->stop();
    popupInstrucciones->abrir();
}

void VentanaJuego::cerrarInstrucciones(){
    if(!partidaTerminada && (turnoJugador || !faseCombate)){
        timerTurno->start(1000);
    }
}

void VentanaJuego::abrirSonido(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    popupSonido->abrir();
}

void VentanaJuego::usarModoNormal(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    modoAtaque=0;
    actualizarEtiquetas();
}

void VentanaJuego::usarModoCruz(){
    if(jugador->tieneAtaqueEspecial()){
        if(audio!=nullptr){
            audio->reproducirClic();
        }
        modoAtaque=1;
        actualizarEtiquetas();
    }
}

void VentanaJuego::usarModoSonar(){
    if(jugador->tieneAtaqueEspecial()){
        if(audio!=nullptr){
            audio->reproducirClic();
        }
        modoAtaque=2;
        actualizarEtiquetas();
    }
}

void VentanaJuego::reproducirSonidoPendiente(){
    if(audio==nullptr || partidaTerminada){
        return;
    }
    if(sonidoPendiente==2){
        audio->reproducirHundido();
    }else if(sonidoPendiente==1){
        audio->reproducirImpacto();
    }else{
        audio->reproducirAgua();
    }
}

void VentanaJuego::reproducirEfectoResultado(int res){
    if(audio==nullptr || partidaTerminada){
        return;
    }
    sonidoPendiente=(res==2) ? 2:((res==1) ? 1:0);
    if(audio->tieneDisparo()){
        audio->reproducirDisparo();
        timerSonido->start(170);
    }else{
        reproducirSonidoPendiente();
    }
}

void VentanaJuego::iniciarCalculoIA(){
    if(!partidaTerminada && faseCombate){
        if(enemigoIA->isRunning()){
            enemigoIA->wait();
        }
        enemigoIA->start();
    }
}

void VentanaJuego::actualizarAnimaciones(){
    if(jugador->getTablero()!=nullptr && jugador->getTablero()->avanzarAnimaciones()){
        if(escenaJugador!=nullptr){
            escenaJugador->actualizarVista();
        }
    }
    if(tableroEnemigo!=nullptr && tableroEnemigo->avanzarAnimaciones()){
        if(escenaEnemigo!=nullptr){
            escenaEnemigo->actualizarVista();
        }
    }
}

void VentanaJuego::alRedimensionar(){
    double xL=0.114;
    double xR=0.562;
    double wL=0.330;
    double wR=0.334;
    double yTop=0.246;
    double hGrid=0.588;
    double xCentro=0.455;

    if(nivelActual==1){
        xL=0.124;
        xR=0.564;
        wL=0.329;
        wR=0.337;
        yTop=0.270;
        hGrid=0.568;
        xCentro=0.460;
    }else if(nivelActual==3){
        xL=0.109;
        xR=0.561;
        wL=0.334;
        wR=0.341;
        yTop=0.242;
        hGrid=0.592;
        xCentro=0.451;
    }

    vistaEnemigo->setGeometry(obtenerRectAbsoluto(QRectF(xL,yTop,wL,hGrid)));
    vistaJugador->setGeometry(obtenerRectAbsoluto(QRectF(xR,yTop,wR,hGrid)));
    panelCentro->setGeometry(obtenerRectAbsoluto(QRectF(xCentro,yTop,0.082,hGrid)));
    barraInferior->setGeometry(obtenerRectAbsoluto(QRectF(0.030,0.870,0.940,0.105)));

    if(popupInstrucciones!=nullptr && popupInstrucciones->isVisible()){
        popupInstrucciones->setGeometry(0,0,width(),height());
    }
    if(overlayResultado!=nullptr && overlayResultado->isVisible()){
        overlayResultado->setGeometry(0,0,width(),height());
    }

    if(escenaEnemigo!=nullptr && vistaEnemigo->width()>0 && vistaEnemigo->height()>0){
        vistaEnemigo->setSceneRect(0,0,400,400);
        vistaEnemigo->resetTransform();
        vistaEnemigo->scale(vistaEnemigo->width()/400.0,vistaEnemigo->height()/400.0);
    }
    if(escenaJugador!=nullptr && vistaJugador->width()>0 && vistaJugador->height()>0){
        vistaJugador->setSceneRect(0,0,400,400);
        vistaJugador->resetTransform();
        vistaJugador->scale(vistaJugador->width()/400.0,vistaJugador->height()/400.0);
    }
}

void VentanaJuego::showEvent(QShowEvent* event){
    QMainWindow::showEvent(event);
    alRedimensionar();
}

void VentanaJuego::closeEvent(QCloseEvent* event){
    detenerTodoCombate();
    timerAnimacion->stop();
    emit volverAlMenu();
    event->accept();
}

void VentanaJuego::keyPressEvent(QKeyEvent* event){
    if(event->key()==Qt::Key_R && !faseCombate && !partidaTerminada){
        rotarBarco();
        return;
    }
    if(nivelActual==3 && faseCombate && turnoJugador && !partidaTerminada){
        if(event->key()==Qt::Key_1){
            usarModoNormal();
            return;
        }
        if(event->key()==Qt::Key_2){
            usarModoCruz();
            return;
        }
        if(event->key()==Qt::Key_3){
            usarModoSonar();
            return;
        }
    }
    VentanaBase::keyPressEvent(event);
}

void VentanaJuego::prepararEscenasCombate(int nivel){
    ConfigNivel cfg=Nivel::obtenerConfig(nivel);
    nivelActual=cfg.numero;
    imgFondo=PopupSonido::cargarImagen(cfg.fondoImagen);
    actualizarFondoEscalado();
    lblNivelTitulo->setText(QString("Nivel %1\n%2").arg(cfg.numero).arg(cfg.titulo));
    setWindowTitle(QString("Batalla Naval - Nivel %1: %2").arg(cfg.numero).arg(cfg.titulo));

    if(escenaJugador!=nullptr){
        escenaJugador->disconnect();
        escenaJugador->deleteLater();
        escenaJugador=nullptr;
    }
    if(escenaEnemigo!=nullptr){
        escenaEnemigo->disconnect();
        escenaEnemigo->deleteLater();
        escenaEnemigo=nullptr;
    }

    escenaJugador=new EscenaTablero(jugador->getTablero(),false,this);
    escenaEnemigo=new EscenaTablero(tableroEnemigo,true,this);

    vistaJugador->setScene(escenaJugador);
    vistaEnemigo->setScene(escenaEnemigo);

    connect(escenaJugador,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicJugador);
    connect(escenaJugador,&EscenaTablero::clicDerechoRotar,this,&VentanaJuego::rotarBarco);
    connect(escenaEnemigo,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicEnemigo);

    bool mostrarEspecial=cfg.tieneAtaqueEspecial;
    lblRacha->setVisible(mostrarEspecial);
    btnAtaqueNormal->setVisible(mostrarEspecial);
    btnAtaqueCruz->setVisible(mostrarEspecial);
    btnAtaqueSonar->setVisible(mostrarEspecial);
}

void VentanaJuego::iniciarNivel(int nivel){
    detenerTodoCombate();
    historialCombate->limpiar();

    if(cuentas!=nullptr && cuentas->haySesionActiva()){
        int maxDesb=cuentas->getUsuarioActual()->nivelDesbloqueado;
        if(nivel>maxDesb){
            nivel=maxDesb;
        }
    }

    ConfigNivel cfg=Nivel::obtenerConfig(nivel);
    modoAtaque=0;
    contadorTurnos=1;
    faseCombate=false;
    turnoJugador=false;
    partidaTerminada=false;
    segundosRestantes=cfg.tiempoDespliegue;
    segundosPartida=0;

    jugador->reiniciarStats();
    jugador->configurarNivel(cfg.numero);

    delete tableroEnemigo;
    tableroEnemigo=new Tablero(cfg.tamTablero,cfg.cantidadBarcos);
    tableroEnemigo->cargarFlotaNivel(cfg.numero);
    tableroEnemigo->colocarFlotaAleatoria();
    if(cfg.tieneMinas){
        tableroEnemigo->colocarMinas(3);
    }

    enemigoIA->configurarNivel(cfg.numero,jugador->getTablero());
    prepararEscenasCombate(cfg.numero);

    btnRotar->setEnabled(true);
    btnAleatorio->setEnabled(true);
    btnGuardarSalir->setEnabled(false);
    btnRotar->setText("Rotar (R)");

    actualizarPreviewDespliegue();
    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();
    alRedimensionar();
    update();

    timerTurno->start(1000);
}

void VentanaJuego::actualizarPreviewDespliegue(){
    if(escenaJugador==nullptr){
        return;
    }
    Naves* nave=jugador->getNavePorColocar();
    if(!faseCombate && nave!=nullptr){
        escenaJugador->setPreviewDespliegue(true,nave->getTamano(),jugador->siesHorizontal());
    }else{
        escenaJugador->setPreviewDespliegue(false,0,true);
    }
}

void VentanaJuego::guardarTableroArchivo(ofstream& out, Tablero* tab) const{
    int n=tab->getN();
    int cant=tab->getCantidadNaves();
    out<<n<<" "<<cant<<" "<<cant<<"\n";
    for(int i=0; i<cant; i++){
        Naves* nv=tab->getNave(i);
        out<<nv->getNombre()<<"|"<<nv->getTamano()<<"|"<<nv->getImpactos()<<"|"
            <<(nv->esHorizontal() ? 1:0)<<"|"<<nv->getFila()<<"|"<<nv->getCol()<<"\n";
    }
    for(int f=0; f<n; f++){
        for(int c=0; c<n; c++){
            out<<tab->getEstado(f,c)<<" "<<tab->getIdBarco(f,c)<<" "
                <<(tab->tieneMina(f,c) ? 1:0)<<" "<<(tab->estaRevelada(f,c) ? 1:0)<<" "
                <<(tab->estaMinaDetonada(f,c) ? 1:0)<<" "<<tab->getTurnosRevelada(f,c)<<"\n";
        }
    }
}

Tablero* VentanaJuego::cargarTableroArchivo(ifstream& in){
    int n=0;
    int cant=0;
    int maxN=0;
    if(!(in>>n>>cant>>maxN)){
        return nullptr;
    }
    in.ignore(1000,'\n');

    Tablero* tab=new Tablero(n,maxN);
    for(int i=0; i<cant; i++){
        string linea;
        string nom;
        string campo;
        getline(in,linea);
        stringstream ss(linea);
        getline(ss,nom,'|');
        getline(ss,campo,'|');
        int tam=atoi(campo.c_str());
        getline(ss,campo,'|');
        int imp=atoi(campo.c_str());
        getline(ss,campo,'|');
        int hor=atoi(campo.c_str());
        getline(ss,campo,'|');
        int fil=atoi(campo.c_str());
        getline(ss,campo,'|');
        int col=atoi(campo.c_str());

        Naves* nv=Tablero::crearNavePorNombre(nom.c_str(),tam);
        nv->colocar(fil,col,hor==1);
        for(int k=0; k<imp; k++){
            nv->recibirImpacto();
        }
        tab->agregarNave(nv);
    }

    for(int f=0; f<n; f++){
        for(int c=0; c<n; c++){
            string lineaCelda;
            while(getline(in,lineaCelda) && lineaCelda.empty()){
            }
            stringstream ss(lineaCelda);
            char est='~';
            int id=-1;
            int mina=0;
            int rev=0;
            int det=0;
            int turnos=-1;
            ss>>est>>id>>mina>>rev;
            if(ss>>det>>turnos){
                tab->cargarEstadoCasilla(f,c,est,id,mina==1,rev==1,det==1,turnos);
            }else{
                tab->cargarEstadoCasilla(f,c,est,id,mina==1,rev==1);
            }
        }
    }
    return tab;
}

bool VentanaJuego::guardarPartidaEnArchivo(const string& ruta) const{
    if(jugador->getTablero()==nullptr || tableroEnemigo==nullptr){
        return false;
    }
    ofstream out(ruta.c_str(),ios::trunc);
    if(!out.is_open()){
        return false;
    }
    out<<nivelActual<<" "<<segundosPartida<<"\n";
    out<<jugador->getDisparosRealizados()<<" "<<jugador->getDisparosAcertados()<<" "
        <<jugador->getBarcosHundidos()<<" "<<jugador->getPuntaje()<<" "
        <<jugador->getRachaHits()<<" "<<jugador->getCargasEspeciales()<<"\n";
    guardarTableroArchivo(out,jugador->getTablero());
    guardarTableroArchivo(out,tableroEnemigo);
    out.close();
    return true;
}

bool VentanaJuego::cargarPartidaDesdeArchivo(const string& ruta){
    ifstream in(ruta.c_str());
    if(!in.is_open()){
        return false;
    }
    int nivel=1;
    int tiempo=0;
    int disp=0;
    int hits=0;
    int hund=0;
    int pts=0;
    int racha=0;
    int cargas=0;
    if(!(in>>nivel>>tiempo) || !(in>>disp>>hits>>hund>>pts>>racha>>cargas)){
        return false;
    }

    Tablero* tabJ=cargarTableroArchivo(in);
    if(tabJ==nullptr){
        return false;
    }
    Tablero* tabE=cargarTableroArchivo(in);
    if(tabE==nullptr){
        delete tabJ;
        return false;
    }
    in.close();

    detenerTodoCombate();
    historialCombate->limpiar();

    modoAtaque=0;
    contadorTurnos=disp+1;
    segundosPartida=tiempo;
    partidaTerminada=false;
    segundosRestantes=Nivel::obtenerConfig(nivel).tiempoTurno;

    jugador->restaurarPartida(tabJ,nivel,tabJ->getCantidadNaves(),disp,hits,hund,pts,racha,cargas);
    delete tableroEnemigo;
    tableroEnemigo=tabE;

    enemigoIA->configurarNivel(nivel,jugador->getTablero());
    enemigoIA->sincronizarDesdeTablero(jugador->getTablero());
    prepararEscenasCombate(nivel);

    escenaJugador->actualizarVista();
    escenaEnemigo->actualizarVista();
    comenzarCombate();
    alRedimensionar();
    update();
    return true;
}

void VentanaJuego::rotarBarco(){
    if(faseCombate || partidaTerminada){
        return;
    }
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    jugador->rotarOrientacion();
    btnRotar->setText(jugador->siesHorizontal() ? "Rotar: Horiz.":"Rotar: Vert.");
    actualizarPreviewDespliegue();
}

void VentanaJuego::despliegueAleatorio(){
    if(faseCombate || partidaTerminada){
        return;
    }
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    jugador->colocarFlotaRandom();
    comenzarCombate();
    actualizarPreviewDespliegue();
}

void VentanaJuego::guardarYSalir(){
    if(!faseCombate || cuentas==nullptr || !cuentas->haySesionActiva()){
        return;
    }
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    string ruta=cuentas->getRutaPartidaUsuario();
    if(guardarPartidaEnArchivo(ruta)){
        cuentas->asignarPartidaGuardada(ruta);
        QMessageBox::information(this,"Partida Guardada","Tu partida ha sido guardada en "+QString::fromStdString(ruta));
        close();
    }
}

void VentanaJuego::mostrarHistorial(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    QMessageBox::information(this,"Historial de Disparos",QString::fromStdString(historialCombate->obtenerTexto(18)));
}

void VentanaJuego::manejarClicJugador(int fila, int col){
    if(faseCombate || partidaTerminada || jugador->flotaCompletada()){
        return;
    }
    if(jugador->colocarNave(fila,col)){
        if(audio!=nullptr){
            audio->reproducirClic();
        }
        if(jugador->flotaCompletada()){
            comenzarCombate();
        }
        actualizarPreviewDespliegue();
        actualizarEtiquetas();
    }
}

void VentanaJuego::comenzarCombate(){
    faseCombate=true;
    turnoJugador=true;
    btnRotar->setEnabled(false);
    btnAleatorio->setEnabled(false);
    btnGuardarSalir->setEnabled(true);

    actualizarPreviewDespliegue();
    segundosRestantes=Nivel::obtenerConfig(nivelActual).tiempoTurno;
    timerTurno->start(1000);
    actualizarEtiquetas();
}

void VentanaJuego::iniciarTurnoEnemigo(const QString& mensaje){
    if(partidaTerminada){
        return;
    }
    turnoJugador=false;
    modoAtaque=0;
    timerTurno->stop();
    lblEstado->setText(mensaje);
    timerTurnoIA->start(550);
}

void VentanaJuego::manejarClicEnemigo(int fila, int col){
    if(!faseCombate || !turnoJugador || partidaTerminada){
        return;
    }

    int res=0;
    if(modoAtaque==1 && jugador->tieneAtaqueEspecial()){
        tableroEnemigo->decrementarRevelaciones();
        res=jugador->usarAtaqueCruz(tableroEnemigo,fila,col);
        if(res==-1){
            return;
        }
        modoAtaque=0;
        historialCombate->agregar(contadorTurnos++,"Jugador (Cruz)",fila,col,(res>0) ? 1:0);
        reproducirEfectoResultado((res>0) ? 1:0);
    }else if(modoAtaque==2 && jugador->tieneAtaqueEspecial()){
        tableroEnemigo->decrementarRevelaciones();
        int detectados=jugador->usarAtaqueSonar(tableroEnemigo,fila,col);
        if(detectados==-1){
            return;
        }
        modoAtaque=0;
        historialCombate->agregar(contadorTurnos++,"Jugador (Sonar)",fila,col,3);
        if(audio!=nullptr){
            audio->reproducirClic();
        }
        escenaEnemigo->actualizarVista();
        actualizarEtiquetas();
        QMessageBox::information(this,"Sonar 3x3",QString("Celdas enemigas detectadas: %1").arg(detectados));
        iniciarTurnoEnemigo("Turno del Enemigo...");
        return;
    }else{
        res=jugador->realizarDisparo(tableroEnemigo,fila,col);
        if(res==-1){
            return;
        }
        if(res!=3){
            tableroEnemigo->decrementarRevelaciones();
        }
        historialCombate->agregar(contadorTurnos++,"Jugador",fila,col,res);
        reproducirEfectoResultado(res);
    }

    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();

    if(tableroEnemigo->flotaDestruida()){
        faseCombate=false;
        turnoJugador=false;
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("¡Victoria!");

        double punt=jugador->getPorcentajePunteria();
        int perdidos=jugador->getMaxNaves()-jugador->getNavesActivas();
        int estrellas=Nivel::calcularEstrellas(nivelActual,segundosPartida,punt,perdidos);

        ConfigNivel cfg=Nivel::obtenerConfig(nivelActual);
        int doblones=cfg.recompensaDoblones+(estrellas*50);

        if(cuentas!=nullptr){
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual,true,jugador->getPuntaje(),segundosPartida,estrellas,doblones);
        }
        if(ranking!=nullptr){
            ranking->agregarRegistro(*jugador,segundosPartida);
        }

        mostrarResultadoFinal(true,estrellas,doblones);
        return;
    }

    QString msg="Turno Enemigo";
    if(res==2 && tableroEnemigo->getUltimoBarcoHundido()!=nullptr){
        msg=QString("¡Hundiste:\n%1!").arg(tableroEnemigo->getUltimoBarcoHundido()->getNombre());
    }else if(res==3){
        msg="¡Mina marina!\n3x3 revelado";
    }
    iniciarTurnoEnemigo(msg);
}

void VentanaJuego::tickTimer(){
    if(partidaTerminada){
        return;
    }

    if(!faseCombate){
        segundosRestantes--;
        lblTiempo->setText(QString("%1s").arg(segundosRestantes));
        if(segundosRestantes<=10){
            lblTiempo->setStyleSheet("background-color: #4a0e0e; color: #ff8080; font-weight: bold; font-size: 15px; border: 2px solid #ff4d4d; border-radius: 6px; padding: 3px;");
        }else{
            lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");
        }
        if(segundosRestantes<=0){
            despliegueAleatorio();
        }
        return;
    }

    segundosPartida++;
    if(!turnoJugador){
        return;
    }

    segundosRestantes--;
    lblTiempo->setText(QString("%1s").arg(segundosRestantes));
    if(segundosRestantes<=5){
        lblTiempo->setStyleSheet("background-color: #4a0e0e; color: #ff8080; font-weight: bold; font-size: 15px; border: 2px solid #ff4d4d; border-radius: 6px; padding: 3px;");
    }else{
        lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");
    }

    if(segundosRestantes<=0){
        iniciarTurnoEnemigo("Tiempo agotado");
    }
}

void VentanaJuego::procesarDisparoIA(int fila, int col){
    if(!faseCombate || partidaTerminada){
        return;
    }

    int res=jugador->getTablero()->disparar(fila,col);
    enemigoIA->registrarResultadoDisparo(fila,col,res);
    historialCombate->agregar(contadorTurnos++,"IA",fila,col,res);

    if(audio!=nullptr){
        if(res==2){
            audio->reproducirHundido();
        }else if(res==1){
            audio->reproducirImpacto();
        }else{
            audio->reproducirAgua();
        }
    }

    escenaJugador->actualizarVista();

    if(jugador->perdio()){
        faseCombate=false;
        turnoJugador=false;
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("Derrota");

        int consuelo=25;
        if(cuentas!=nullptr){
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual,false,jugador->getPuntaje(),segundosPartida,0,consuelo);
        }

        mostrarResultadoFinal(false,0,consuelo);
        return;
    }

    turnoJugador=true;
    segundosRestantes=Nivel::obtenerConfig(nivelActual).tiempoTurno;
    lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");
    timerTurno->start(1000);
    actualizarEtiquetas();
}

QString VentanaJuego::construirHtmlFlota(const QString& titulo, Tablero* tab) const{
    if(tab==nullptr){
        return "";
    }
    QString html=QString("<span style='color:#ffd86b;'>%1:</span> ").arg(titulo);
    int cant=tab->getCantidadNaves();
    for(int i=0; i<cant; i++){
        Naves* nv=tab->getNave(i);
        if(nv==nullptr){
            continue;
        }
        QString nombreCorto=QString(nv->getNombre()).left(4);
        if(nv->estaHundida()){
            html+=QString("<span style='color:#ff6b6b; text-decoration:line-through;'>[✕ %1(%2)]</span> ")
                        .arg(nombreCorto).arg(nv->getTamano());
        }else{
            html+=QString("<span style='color:#7dff9b;'>[● %1(%2)]</span> ")
                        .arg(nombreCorto).arg(nv->getTamano());
        }
    }
    return html;
}

void VentanaJuego::actualizarEtiquetas(){
    Naves* naveActual=jugador->getNavePorColocar();
    if(!faseCombate && naveActual!=nullptr){
        lblEstado->setText(QString("Pon (%1s):\n%2 (%3)")
                               .arg(segundosRestantes)
                               .arg(naveActual->getNombre())
                               .arg(naveActual->getTamano()));
    }else if(turnoJugador){
        if(modoAtaque==1){
            lblEstado->setText("CRUZ listo");
        }else if(modoAtaque==2){
            lblEstado->setText("SONAR listo");
        }else{
            lblEstado->setText("¡Tu Turno!");
        }
    }

    lblTiempo->setText(QString("%1s").arg(segundosRestantes));
    lblEstadisticas->setText(QString("Disparos: %1 | Aciertos: %2 (%3%) | Pts: %4 | Tiempo: %5s")
                                 .arg(jugador->getDisparosRealizados())
                                 .arg(jugador->getDisparosAcertados())
                                 .arg(QString::number(jugador->getPorcentajePunteria(),'f',1))
                                 .arg(jugador->getPuntaje())
                                 .arg(segundosPartida));
    lblFlotaEstado->setText(QString("Enemigo: %1/%2\nTuya: %3/%4")
                                .arg(tableroEnemigo!=nullptr ? tableroEnemigo->navesActivas():0)
                                .arg(tableroEnemigo!=nullptr ? tableroEnemigo->getCantidadNaves():0)
                                .arg(jugador->getNavesActivas())
                                .arg(jugador->getMaxNaves()));

    lblFlotaDetallada->setText(construirHtmlFlota("TU FLOTA",jugador->getTablero())+"   |   "+construirHtmlFlota("ENEMIGO",tableroEnemigo));

    int cargas=jugador->getCargasEspeciales();
    lblRacha->setText(QString("Racha: %1/3").arg(jugador->getRachaHits()));
    btnAtaqueCruz->setText(QString("Cruz (%1)").arg(cargas));
    btnAtaqueSonar->setText(QString("Sonar (%1)").arg(cargas));
    btnAtaqueCruz->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
    btnAtaqueSonar->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
}