#include "ventanajuego.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

VentanaJuego::VentanaJuego(GestorCuentas* cuentas, GestorAudio* audio, Ranking* ranking, int nivelInicial, bool cargarGuardada, QWidget* parent)
    : QMainWindow(parent),
    jugador(new Jugador("Lider")),
    tableroEnemigo(nullptr),
    enemigoIA(new Enemigo(this)),
    cuentas(cuentas),
    audio(audio),
    ranking(ranking),
    nivelActual(nivelInicial),
    modoAtaque(0),
    faseCombate(false),
    turnoJugador(false),
    timerTurno(new QTimer(this)),
    segundosRestantes(20),
    segundosPartida(0),
    escenaJugador(nullptr),
    escenaEnemigo(nullptr){

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if(cuentas!=nullptr && cuentas->haySesionActiva()){
        jugador->setNombre(cuentas->getUsuarioActual()->nombre);
    }

    setWindowTitle("Batalla Naval - Combate");
    setStyleSheet("background-color: #0b192c; color: white;");

    QWidget* central=new QWidget(this);
    QVBoxLayout* layoutPrincipal=new QVBoxLayout(central);

    QHBoxLayout* barraSuperior=new QHBoxLayout();
    lblEstado=new QLabel("Despliegue",this);
    lblTiempo=new QLabel("Tiempo: 20s",this);
    lblEstadisticas=new QLabel("Disparos: 0 | Aciertos: 0",this);
    lblFlotaEstado=new QLabel("Flota: 0/0",this);

    btnRotar=new QPushButton("Rotar: Horizontal",this);
    btnAleatorio=new QPushButton("Colocar Aleatorio",this);
    btnGuardarSalir=new QPushButton("Guardar y Salir",this);
    btnVolver=new QPushButton("Menu",this);

    barraSuperior->addWidget(lblEstado);
    barraSuperior->addWidget(lblTiempo);
    barraSuperior->addWidget(lblEstadisticas);
    barraSuperior->addWidget(lblFlotaEstado);
    barraSuperior->addWidget(btnRotar);
    barraSuperior->addWidget(btnAleatorio);
    barraSuperior->addWidget(btnGuardarSalir);
    barraSuperior->addWidget(btnVolver);
    layoutPrincipal->addLayout(barraSuperior);

    QHBoxLayout* barraEspecial=new QHBoxLayout();
    btnAtaqueNormal=new QPushButton("Disparo Normal",this);
    btnAtaqueCruz=new QPushButton("Ataque Cruz (0)",this);
    btnAtaqueSonar=new QPushButton("Sonar 3x3 (0)",this);
    barraEspecial->addWidget(btnAtaqueNormal);
    barraEspecial->addWidget(btnAtaqueCruz);
    barraEspecial->addWidget(btnAtaqueSonar);
    barraEspecial->addStretch();
    layoutPrincipal->addLayout(barraEspecial);

    QHBoxLayout* zonaTableros=new QHBoxLayout();
    vistaJugador=new QGraphicsView(this);
    vistaEnemigo=new QGraphicsView(this);
    vistaJugador->setFixedSize(506,506);
    vistaEnemigo->setFixedSize(506,506);

    zonaTableros->addWidget(vistaJugador);
    zonaTableros->addWidget(vistaEnemigo);
    layoutPrincipal->addLayout(zonaTableros);

    setCentralWidget(central);

    connect(btnRotar,&QPushButton::clicked,this,&VentanaJuego::rotarBarco);
    connect(btnAleatorio,&QPushButton::clicked,this,&VentanaJuego::despliegueAleatorio);
    connect(btnGuardarSalir,&QPushButton::clicked,this,&VentanaJuego::guardarYSalir);
    connect(btnVolver,&QPushButton::clicked,this,&VentanaJuego::close);
    connect(timerTurno,&QTimer::timeout,this,&VentanaJuego::tickTimer);
    connect(enemigoIA,&Enemigo::disparoCalculado,this,&VentanaJuego::procesarDisparoIA);

    connect(btnAtaqueNormal,&QPushButton::clicked,this,[this](){
        modoAtaque=0;
        actualizarEtiquetas();
    });
    connect(btnAtaqueCruz,&QPushButton::clicked,this,[this](){
        if(jugador->tieneAtaqueEspecial()){
            modoAtaque=1;
            actualizarEtiquetas();
        }
    });
    connect(btnAtaqueSonar,&QPushButton::clicked,this,[this](){
        if(jugador->tieneAtaqueEspecial()){
            modoAtaque=2;
            actualizarEtiquetas();
        }
    });

    if(cargarGuardada && cuentas!=nullptr && cuentas->tienePartidaGuardada()){
        if(!cargarPartidaDesdeArchivo(cuentas->getUsuarioActual()->archivoPartida)){
            iniciarNivel(nivelInicial);
        }
    }else{
        iniciarNivel(nivelInicial);
    }
}

VentanaJuego::~VentanaJuego(){
    timerTurno->stop();
    if(enemigoIA!=nullptr){
        enemigoIA->cancelarTurno();
    }
    delete jugador;
    delete tableroEnemigo;
}

void VentanaJuego::closeEvent(QCloseEvent* event){
    timerTurno->stop();
    if(enemigoIA!=nullptr){
        enemigoIA->cancelarTurno();
    }
    emit volverAlMenu();
    event->accept();
}

int VentanaJuego::tiempoPorNivel(int nivel) const{
    if(nivel==1) return 20;
    if(nivel==2) return 15;
    return 10;
}

void VentanaJuego::iniciarNivel(int nivel){
    timerTurno->stop();
    enemigoIA->cancelarTurno();

    nivelActual=nivel;
    modoAtaque=0;
    faseCombate=false;
    turnoJugador=false;
    segundosRestantes=tiempoPorNivel(nivel);
    segundosPartida=0;

    jugador->reiniciarStats();
    jugador->configurarNivel(nivel);

    delete tableroEnemigo;
    tableroEnemigo=new Tablero(Tablero::tamanoPorNivel(nivel),Tablero::maxNavesPorNivel(nivel));
    tableroEnemigo->cargarFlotaNivel(nivel);
    tableroEnemigo->colocarFlotaAleatoria();
    if(nivel>=2){
        tableroEnemigo->colocarMinas(3);
    }

    enemigoIA->configurarNivel(nivel,jugador->getTablero());

    delete escenaJugador;
    delete escenaEnemigo;
    escenaJugador=new EscenaTablero(jugador->getTablero(),false,this);
    escenaEnemigo=new EscenaTablero(tableroEnemigo,true,this);

    vistaJugador->setScene(escenaJugador);
    vistaEnemigo->setScene(escenaEnemigo);

    connect(escenaJugador,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicJugador);
    connect(escenaJugador,&EscenaTablero::clicDerechoRotar,this,&VentanaJuego::rotarBarco);
    connect(escenaEnemigo,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicEnemigo);

    btnRotar->setEnabled(true);
    btnAleatorio->setEnabled(true);
    btnGuardarSalir->setEnabled(false);
    btnRotar->setText("Rotar: Horizontal");

    bool mostrarEspecial=(nivel==3);
    btnAtaqueNormal->setVisible(mostrarEspecial);
    btnAtaqueCruz->setVisible(mostrarEspecial);
    btnAtaqueSonar->setVisible(mostrarEspecial);

    escenaJugador->actualizarVista();
    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();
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
    out<<jugador->getDisparosRealizados()<<" "
        <<jugador->getDisparosAcertados()<<" "
        <<jugador->getBarcosHundidos()<<" "
        <<jugador->getPuntaje()<<" "
        <<jugador->getRachaHits()<<" "
        <<jugador->getCargasEspeciales()<<"\n";

    Tablero* tabJ=jugador->getTablero();
    int nJ=tabJ->getN();
    int cantJ=tabJ->getCantidadNaves();
    out<<nJ<<" "<<cantJ<<" "<<cantJ<<"\n";
    for(int i=0; i<cantJ; i++){
        Naves* nv=tabJ->getNave(i);
        out<<nv->getNombre()<<"|"<<nv->getTamano()<<"|"<<nv->getImpactos()<<"|"
            <<(nv->esHorizontal() ? 1:0)<<"|"<<nv->getFila()<<"|"<<nv->getCol()<<"\n";
    }
    for(int f=0; f<nJ; f++){
        for(int c=0; c<nJ; c++){
            out<<tabJ->getEstado(f,c)<<" "<<tabJ->getIdBarco(f,c)<<" "
                <<(tabJ->tieneMina(f,c) ? 1:0)<<" "<<(tabJ->estaRevelada(f,c) ? 1:0)<<"\n";
        }
    }

    int nE=tableroEnemigo->getN();
    int cantE=tableroEnemigo->getCantidadNaves();
    out<<nE<<" "<<cantE<<" "<<cantE<<"\n";
    for(int i=0; i<cantE; i++){
        Naves* nv=tableroEnemigo->getNave(i);
        out<<nv->getNombre()<<"|"<<nv->getTamano()<<"|"<<nv->getImpactos()<<"|"
            <<(nv->esHorizontal() ? 1:0)<<"|"<<nv->getFila()<<"|"<<nv->getCol()<<"\n";
    }
    for(int f=0; f<nE; f++){
        for(int c=0; c<nE; c++){
            out<<tableroEnemigo->getEstado(f,c)<<" "<<tableroEnemigo->getIdBarco(f,c)<<" "
                <<(tableroEnemigo->tieneMina(f,c) ? 1:0)<<" "<<(tableroEnemigo->estaRevelada(f,c) ? 1:0)<<"\n";
        }
    }

    out.close();
    return true;
}

bool VentanaJuego::cargarPartidaDesdeArchivo(const string& ruta){
    ifstream in(ruta.c_str());
    if(!in.is_open()){
        return false;
    }

    int nivel=1,tiempo=0;
    int disp=0,hits=0,hund=0,pts=0,racha=0,cargas=0;
    if(!(in>>nivel>>tiempo)) return false;
    if(!(in>>disp>>hits>>hund>>pts>>racha>>cargas)) return false;

    int nJ=0,cantJ=0,maxNJ=0;
    if(!(in>>nJ>>cantJ>>maxNJ)) return false;
    in.ignore(1000,'\n');

    Tablero* tabJ=new Tablero(nJ,maxNJ);
    for(int i=0; i<cantJ; i++){
        string linea,nom,campo;
        getline(in,linea);
        stringstream ss(linea);
        getline(ss,nom,'|');
        getline(ss,campo,'|'); int tam=atoi(campo.c_str());
        getline(ss,campo,'|'); int imp=atoi(campo.c_str());
        getline(ss,campo,'|'); int hor=atoi(campo.c_str());
        getline(ss,campo,'|'); int fil=atoi(campo.c_str());
        getline(ss,campo,'|'); int col=atoi(campo.c_str());

        Naves* nv=new Naves(nom.c_str(),tam);
        nv->colocar(fil,col,hor==1);
        for(int k=0; k<imp; k++){
            nv->recibirImpacto();
        }
        tabJ->agregarNave(nv);
    }
    for(int f=0; f<nJ; f++){
        for(int c=0; c<nJ; c++){
            char est;
            int id,mina,rev;
            in>>est>>id>>mina>>rev;
            tabJ->cargarEstadoCasilla(f,c,est,id,mina==1,rev==1);
        }
    }

    int nE=0,cantE=0,maxNE=0;
    if(!(in>>nE>>cantE>>maxNE)){
        delete tabJ;
        return false;
    }
    in.ignore(1000,'\n');

    Tablero* tabE=new Tablero(nE,maxNE);
    for(int i=0; i<cantE; i++){
        string linea,nom,campo;
        getline(in,linea);
        stringstream ss(linea);
        getline(ss,nom,'|');
        getline(ss,campo,'|'); int tam=atoi(campo.c_str());
        getline(ss,campo,'|'); int imp=atoi(campo.c_str());
        getline(ss,campo,'|'); int hor=atoi(campo.c_str());
        getline(ss,campo,'|'); int fil=atoi(campo.c_str());
        getline(ss,campo,'|'); int col=atoi(campo.c_str());

        Naves* nv=new Naves(nom.c_str(),tam);
        nv->colocar(fil,col,hor==1);
        for(int k=0; k<imp; k++){
            nv->recibirImpacto();
        }
        tabE->agregarNave(nv);
    }
    for(int f=0; f<nE; f++){
        for(int c=0; c<nE; c++){
            char est;
            int id,mina,rev;
            in>>est>>id>>mina>>rev;
            tabE->cargarEstadoCasilla(f,c,est,id,mina==1,rev==1);
        }
    }
    in.close();

    timerTurno->stop();
    enemigoIA->cancelarTurno();

    nivelActual=nivel;
    modoAtaque=0;
    segundosPartida=tiempo;
    segundosRestantes=tiempoPorNivel(nivel);

    jugador->restaurarPartida(tabJ,nivel,cantJ,disp,hits,hund,pts,racha,cargas);
    delete tableroEnemigo;
    tableroEnemigo=tabE;

    enemigoIA->configurarNivel(nivel,jugador->getTablero());
    enemigoIA->sincronizarDesdeTablero(jugador->getTablero());

    delete escenaJugador;
    delete escenaEnemigo;
    escenaJugador=new EscenaTablero(jugador->getTablero(),false,this);
    escenaEnemigo=new EscenaTablero(tableroEnemigo,true,this);

    vistaJugador->setScene(escenaJugador);
    vistaEnemigo->setScene(escenaEnemigo);

    connect(escenaJugador,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicJugador);
    connect(escenaJugador,&EscenaTablero::clicDerechoRotar,this,&VentanaJuego::rotarBarco);
    connect(escenaEnemigo,&EscenaTablero::celdaClickeada,this,&VentanaJuego::manejarClicEnemigo);

    bool mostrarEspecial=(nivel==3);
    btnAtaqueNormal->setVisible(mostrarEspecial);
    btnAtaqueCruz->setVisible(mostrarEspecial);
    btnAtaqueSonar->setVisible(mostrarEspecial);

    escenaJugador->actualizarVista();
    escenaEnemigo->actualizarVista();
    comenzarCombate();
    return true;
}

void VentanaJuego::rotarBarco(){
    if(faseCombate){
        return;
    }
    if(audio!=nullptr) audio->reproducirClic();
    jugador->rotarOrientacion();
    btnRotar->setText(jugador->siesHorizontal() ? "Rotar: Horizontal":"Rotar: Vertical");
}

void VentanaJuego::despliegueAleatorio(){
    if(faseCombate){
        return;
    }
    if(audio!=nullptr) audio->reproducirClic();
    jugador->colocarFlotaRandom();
    escenaJugador->actualizarVista();
    comenzarCombate();
}

void VentanaJuego::guardarYSalir(){
    if(!faseCombate || cuentas==nullptr || !cuentas->haySesionActiva()){
        return;
    }
    string ruta=cuentas->getRutaPartidaUsuario();
    if(guardarPartidaEnArchivo(ruta)){
        cuentas->asignarPartidaGuardada(ruta);
        QMessageBox::information(this,"Partida Guardada","Tu partida ha sido guardada en "+QString::fromStdString(ruta));
        close();
    }
}

void VentanaJuego::manejarClicJugador(int fila, int col){
    if(faseCombate || jugador->flotaCompletada()){
        return;
    }

    if(jugador->colocarNave(fila,col)){
        if(audio!=nullptr) audio->reproducirClic();
        escenaJugador->actualizarVista();

        if(jugador->flotaCompletada()){
            comenzarCombate();
        }else{
            actualizarEtiquetas();
        }
    }
}

void VentanaJuego::comenzarCombate(){
    faseCombate=true;
    turnoJugador=true;
    btnRotar->setEnabled(false);
    btnAleatorio->setEnabled(false);
    btnGuardarSalir->setEnabled(true);

    segundosRestantes=tiempoPorNivel(nivelActual);
    timerTurno->start(1000);
    actualizarEtiquetas();
}

void VentanaJuego::iniciarTurnoEnemigo(const QString& mensaje){
    turnoJugador=false;
    timerTurno->stop();
    lblEstado->setText(mensaje);

    if(enemigoIA->isRunning()){
        enemigoIA->wait();
    }
    enemigoIA->start();
}

void VentanaJuego::manejarClicEnemigo(int fila, int col){
    if(!faseCombate || !turnoJugador){
        return;
    }

    int res=0;
    if(modoAtaque==1 && jugador->tieneAtaqueEspecial()){
        res=jugador->usarAtaqueCruz(tableroEnemigo,fila,col);
        if(res==-1) return;
        modoAtaque=0;
        if(audio!=nullptr) audio->reproducirImpacto();
    }else if(modoAtaque==2 && jugador->tieneAtaqueEspecial()){
        int detectados=jugador->usarAtaqueSonar(tableroEnemigo,fila,col);
        if(detectados==-1) return;
        modoAtaque=0;
        if(audio!=nullptr) audio->reproducirClic();
        escenaEnemigo->actualizarVista();
        actualizarEtiquetas();
        QMessageBox::information(this,"Sonar 3x3",QString("Celdas enemigas detectadas: %1").arg(detectados));
        iniciarTurnoEnemigo("Turno del Enemigo...");
        return;
    }else{
        res=jugador->realizarDisparo(tableroEnemigo,fila,col);
        if(res==-1) return;
        if(audio!=nullptr){
            if(res==1 || res==2) audio->reproducirImpacto();
            else audio->reproducirAgua();
        }
    }

    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();

    if(tableroEnemigo->flotaDestruida()){
        faseCombate=false;
        turnoJugador=false;
        timerTurno->stop();
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("¡Victoria!");

        if(cuentas!=nullptr){
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual,true,jugador->getPuntaje(),segundosPartida);
        }
        if(ranking!=nullptr){
            ranking->agregarRegistro(*jugador,segundosPartida);
        }

        if(nivelActual<3){
            QMessageBox::StandardButton resp=QMessageBox::question(
                this,
                "¡Victoria!",
                QString("Has hundido la flota enemiga en %1s.\n¿Deseas avanzar al Nivel %2?").arg(segundosPartida).arg(nivelActual+1),
                QMessageBox::Yes | QMessageBox::No
                );
            if(resp==QMessageBox::Yes){
                iniciarNivel(nivelActual+1);
                return;
            }
        }else{
            QMessageBox::information(this,"¡Victoria Total!",QString("Completaste el Nivel 3 en %1s con %2 puntos.").arg(segundosPartida).arg(jugador->getPuntaje()));
        }
        return;
    }

    QString msg=(res==3) ? "¡Mina! Zona 3x3 revelada. Turno Enemigo...":"Turno del Enemigo...";
    iniciarTurnoEnemigo(msg);
}

void VentanaJuego::tickTimer(){
    if(!faseCombate){
        return;
    }
    segundosPartida++;
    if(!turnoJugador){
        return;
    }

    segundosRestantes--;
    lblTiempo->setText(QString("Tiempo: %1s").arg(segundosRestantes));

    if(segundosRestantes<=0){
        iniciarTurnoEnemigo("¡Tiempo agotado! Turno del Enemigo...");
    }
}

void VentanaJuego::procesarDisparoIA(int fila, int col){
    if(!faseCombate){
        return;
    }

    int res=jugador->getTablero()->disparar(fila,col);
    enemigoIA->registrarResultadoDisparo(fila,col,res);

    if(audio!=nullptr){
        if(res==1 || res==2) audio->reproducirImpacto();
        else audio->reproducirAgua();
    }

    escenaJugador->actualizarVista();

    if(jugador->perdio()){
        faseCombate=false;
        turnoJugador=false;
        timerTurno->stop();
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("Derrota.");

        if(cuentas!=nullptr){
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual,false,jugador->getPuntaje(),segundosPartida);
        }

        QMessageBox::critical(this,"Derrota","Tu flota ha sido destruida.");
        return;
    }

    turnoJugador=true;
    segundosRestantes=tiempoPorNivel(nivelActual);
    timerTurno->start(1000);
    actualizarEtiquetas();
}

void VentanaJuego::actualizarEtiquetas(){
    Naves* naveActual=jugador->getNavePorColocar();
    if(!faseCombate && naveActual!=nullptr){
        lblEstado->setText(QString("Coloca tu %1 (%2 celdas)")
                               .arg(naveActual->getNombre())
                               .arg(naveActual->getTamano()));
    }else if(turnoJugador){
        if(modoAtaque==1) lblEstado->setText("Modo: ATAQUE CRUZ listo");
        else if(modoAtaque==2) lblEstado->setText("Modo: SONAR 3x3 listo");
        else lblEstado->setText(QString("Nivel %1 | Tu turno").arg(nivelActual));
    }

    lblTiempo->setText(QString("Tiempo: %1s").arg(segundosRestantes));
    lblEstadisticas->setText(QString("Disp: %1 | Hit: %2 | Pts: %3")
                                 .arg(jugador->getDisparosRealizados())
                                 .arg(jugador->getDisparosAcertados())
                                 .arg(jugador->getPuntaje()));
    lblFlotaEstado->setText(QString("Tuya: %1 | Enemigo: %2")
                                .arg(jugador->getNavesActivas())
                                .arg(tableroEnemigo!=nullptr ? tableroEnemigo->navesActivas():0));

    int cargas=jugador->getCargasEspeciales();
    btnAtaqueCruz->setText(QString("Ataque Cruz (%1)").arg(cargas));
    btnAtaqueSonar->setText(QString("Sonar 3x3 (%1)").arg(cargas));
    btnAtaqueCruz->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
    btnAtaqueSonar->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
}