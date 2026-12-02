#include "ventanajuego.h"
#include "nivel.h"
#include <QPainter>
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
    escenaEnemigo(nullptr) {

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (cuentas != nullptr && cuentas->haySesionActiva()) {
        jugador->setNombre(cuentas->getUsuarioActual()->nombre);
    }

    setWindowTitle("Batalla Naval - Combate");
    setMinimumSize(1024, 576);

    QString estiloPanel = "background-color: rgba(43, 23, 9, 215); color: #fff2cc; font-weight: bold; font-size: 11px; border: 2px solid #e5a93c; border-radius: 6px; padding: 3px;";
    QString estiloBoton = "QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 5px 6px; font-size: 11px; }"
                          "QPushButton:hover{ background-color: #d68535; }"
                          "QPushButton:disabled{ background-color: #3d2412; color: #8c7b6b; border-color: #6b5340; }";

    vistaEnemigo = new QGraphicsView(this);
    vistaEnemigo->setFrameShape(QFrame::NoFrame);
    vistaEnemigo->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaEnemigo->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaEnemigo->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    vistaEnemigo->setContentsMargins(0, 0, 0, 0);
    vistaEnemigo->setMouseTracking(true);
    vistaEnemigo->setStyleSheet("background: transparent;");

    vistaJugador = new QGraphicsView(this);
    vistaJugador->setFrameShape(QFrame::NoFrame);
    vistaJugador->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaJugador->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    vistaJugador->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    vistaJugador->setContentsMargins(0, 0, 0, 0);
    vistaJugador->setMouseTracking(true);
    vistaJugador->setStyleSheet("background: transparent;");

    // Panel central entre los dos marcos de madera
    panelCentro = new QWidget(this);
    panelCentro->setStyleSheet("background-color: rgba(25, 13, 5, 200); border: 2px solid #e5a93c; border-radius: 8px;");

    QVBoxLayout* layoutCentro = new QVBoxLayout(panelCentro);
    layoutCentro->setContentsMargins(6, 8, 6, 8);
    layoutCentro->setSpacing(6);

    lblNivelTitulo = new QLabel(panelCentro);
    lblNivelTitulo->setAlignment(Qt::AlignCenter);
    lblNivelTitulo->setWordWrap(true);
    lblNivelTitulo->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 12px; border: none; background: transparent;");

    lblEstado = new QLabel("Despliegue", panelCentro);
    lblEstado->setAlignment(Qt::AlignCenter);
    lblEstado->setWordWrap(true);
    lblEstado->setStyleSheet(estiloPanel);

    lblTiempo = new QLabel("20s", panelCentro);
    lblTiempo->setAlignment(Qt::AlignCenter);
    lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");

    lblFlotaEstado = new QLabel("Flota: 0/0", panelCentro);
    lblFlotaEstado->setAlignment(Qt::AlignCenter);
    lblFlotaEstado->setWordWrap(true);
    lblFlotaEstado->setStyleSheet(estiloPanel);

    lblRacha = new QLabel("", panelCentro);
    lblRacha->setAlignment(Qt::AlignCenter);
    lblRacha->setStyleSheet("color: #7ee8ff; font-weight: bold; font-size: 11px; border: none; background: transparent;");

    btnRotar = new QPushButton("Rotar: Horiz.", panelCentro);
    btnAleatorio = new QPushButton("Aleatorio", panelCentro);
    btnAtaqueNormal = new QPushButton("Normal", panelCentro);
    btnAtaqueCruz = new QPushButton("Cruz (0)", panelCentro);
    btnAtaqueSonar = new QPushButton("Sonar (0)", panelCentro);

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

    // Barra inferior sobre la cubierta de madera
    barraInferior = new QWidget(this);
    barraInferior->setStyleSheet("background-color: rgba(30, 16, 6, 220); border: 2px solid #e5a93c; border-radius: 8px;");

    QHBoxLayout* layoutInf = new QHBoxLayout(barraInferior);
    layoutInf->setContentsMargins(14, 4, 14, 4);
    layoutInf->setSpacing(10);

    lblEstadisticas = new QLabel("Disparos: 0 | Aciertos: 0 | Puntos: 0", barraInferior);
    lblEstadisticas->setStyleSheet("color: #fff2cc; font-weight: bold; font-size: 13px; border: none; background: transparent;");

    btnSonido = new QPushButton("Sonido", barraInferior);
    btnGuardarSalir = new QPushButton("Guardar y Salir", barraInferior);
    btnVolver = new QPushButton("Menu", barraInferior);

    btnSonido->setStyleSheet(estiloBoton);
    btnGuardarSalir->setStyleSheet(estiloBoton);
    btnVolver->setStyleSheet(estiloBoton);

    layoutInf->addWidget(lblEstadisticas);
    layoutInf->addStretch();
    layoutInf->addWidget(btnSonido);
    layoutInf->addWidget(btnGuardarSalir);
    layoutInf->addWidget(btnVolver);

    popupSonido = new PopupSonido(audio, this);

    connect(btnRotar, &QPushButton::clicked, this, &VentanaJuego::rotarBarco);
    connect(btnAleatorio, &QPushButton::clicked, this, &VentanaJuego::despliegueAleatorio);
    connect(btnGuardarSalir, &QPushButton::clicked, this, &VentanaJuego::guardarYSalir);
    connect(btnVolver, &QPushButton::clicked, this, &VentanaJuego::close);
    connect(btnSonido, &QPushButton::clicked, this, [this]() {
        if (this->audio != nullptr) this->audio->reproducirClic();
        popupSonido->abrir();
    });
    connect(timerTurno, &QTimer::timeout, this, &VentanaJuego::tickTimer);
    connect(enemigoIA, &Enemigo::disparoCalculado, this, &VentanaJuego::procesarDisparoIA);

    connect(btnAtaqueNormal, &QPushButton::clicked, this, [this]() {
        modoAtaque = 0;
        actualizarEtiquetas();
    });
    connect(btnAtaqueCruz, &QPushButton::clicked, this, [this]() {
        if (jugador->tieneAtaqueEspecial()) {
            modoAtaque = 1;
            actualizarEtiquetas();
        }
    });
    connect(btnAtaqueSonar, &QPushButton::clicked, this, [this]() {
        if (jugador->tieneAtaqueEspecial()) {
            modoAtaque = 2;
            actualizarEtiquetas();
        }
    });

    if (cargarGuardada && cuentas != nullptr && cuentas->tienePartidaGuardada()) {
        if (!cargarPartidaDesdeArchivo(cuentas->getUsuarioActual()->archivoPartida)) {
            iniciarNivel(nivelInicial);
        }
    } else {
        iniciarNivel(nivelInicial);
    }
    actualizarLayoutProporcional();
}

VentanaJuego::~VentanaJuego() {
    timerTurno->stop();
    if (enemigoIA != nullptr) {
        enemigoIA->cancelarTurno();
    }
    delete jugador;
    delete tableroEnemigo;
}

void VentanaJuego::actualizarLayoutProporcional() {
    double xL = 0.114, xR = 0.562, wL = 0.330, wR = 0.334;
    double yTop = 0.246, hGrid = 0.588;
    double xCentro = 0.455, wCentro = 0.082;

    if (nivelActual == 1) {
        xL = 0.124;
        xR = 0.564;
        wL = 0.329;
        wR = 0.337;
        yTop = 0.270;
        hGrid = 0.568;
        xCentro = 0.460;
        wCentro = 0.082;
    } else if (nivelActual == 2) {
        xL = 0.114;
        xR = 0.562;
        wL = 0.330;
        wR = 0.334;
        yTop = 0.246;
        hGrid = 0.588;
        xCentro = 0.455;
        wCentro = 0.082;
    } else {
        xL = 0.109;
        xR = 0.561;
        wL = 0.334;
        wR = 0.341;
        yTop = 0.242;
        hGrid = 0.592;
        xCentro = 0.451;
        wCentro = 0.082;
    }

    vistaEnemigo->setGeometry(
        static_cast<int>(width() * xL),
        static_cast<int>(height() * yTop),
        static_cast<int>(width() * wL),
        static_cast<int>(height() * hGrid)
        );
    vistaJugador->setGeometry(
        static_cast<int>(width() * xR),
        static_cast<int>(height() * yTop),
        static_cast<int>(width() * wR),
        static_cast<int>(height() * hGrid)
        );
    panelCentro->setGeometry(
        static_cast<int>(width() * xCentro),
        static_cast<int>(height() * yTop),
        static_cast<int>(width() * wCentro),
        static_cast<int>(height() * hGrid)
        );
    barraInferior->setGeometry(
        static_cast<int>(width() * 0.030),
        static_cast<int>(height() * 0.880),
        static_cast<int>(width() * 0.940),
        static_cast<int>(height() * 0.088)
        );
    if (popupSonido != nullptr) {
        popupSonido->setGeometry(0, 0, width(), height());
    }

    if (escenaEnemigo != nullptr && vistaEnemigo->width() > 0 && vistaEnemigo->height() > 0) {
        vistaEnemigo->setSceneRect(0, 0, 400, 400);
        vistaEnemigo->resetTransform();
        vistaEnemigo->scale(vistaEnemigo->width() / 400.0, vistaEnemigo->height() / 400.0);
    }
    if (escenaJugador != nullptr && vistaJugador->width() > 0 && vistaJugador->height() > 0) {
        vistaJugador->setSceneRect(0, 0, 400, 400);
        vistaJugador->resetTransform();
        vistaJugador->scale(vistaJugador->width() / 400.0, vistaJugador->height() / 400.0);
    }
}

void VentanaJuego::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    actualizarLayoutProporcional();
}

void VentanaJuego::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    actualizarLayoutProporcional();
}

void VentanaJuego::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    if (!imgFondoNivel.isNull()) {
        painter.drawPixmap(rect(), imgFondoNivel.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        painter.fillRect(rect(), QColor(11, 25, 44));
    }
}

void VentanaJuego::closeEvent(QCloseEvent* event) {
    timerTurno->stop();
    if (enemigoIA != nullptr) {
        enemigoIA->cancelarTurno();
    }
    emit volverAlMenu();
    event->accept();
}

int VentanaJuego::tiempoPorNivel(int nivel) const {
    return Nivel::obtenerConfig(nivel).tiempoTurno;
}

void VentanaJuego::iniciarNivel(int nivel) {
    timerTurno->stop();
    enemigoIA->cancelarTurno();

    ConfigNivel cfg = Nivel::obtenerConfig(nivel);
    nivelActual = cfg.numero;
    modoAtaque = 0;
    faseCombate = false;
    turnoJugador = false;
    segundosRestantes = cfg.tiempoTurno;
    segundosPartida = 0;

    imgFondoNivel = PopupSonido::cargarImagen(cfg.fondoImagen);
    lblNivelTitulo->setText(QString("Nivel %1\n%2").arg(cfg.numero).arg(cfg.titulo));
    setWindowTitle(QString("Batalla Naval - Nivel %1: %2").arg(cfg.numero).arg(cfg.titulo));

    jugador->reiniciarStats();
    jugador->configurarNivel(nivelActual);

    delete tableroEnemigo;
    tableroEnemigo = new Tablero(cfg.tamTablero, cfg.cantidadBarcos);
    tableroEnemigo->cargarFlotaNivel(nivelActual);
    tableroEnemigo->colocarFlotaAleatoria();
    if (cfg.tieneMinas) {
        tableroEnemigo->colocarMinas(3);
    }

    enemigoIA->configurarNivel(nivelActual, jugador->getTablero());

    delete escenaJugador;
    delete escenaEnemigo;
    escenaJugador = new EscenaTablero(jugador->getTablero(), false, this);
    escenaEnemigo = new EscenaTablero(tableroEnemigo, true, this);

    vistaJugador->setScene(escenaJugador);
    vistaEnemigo->setScene(escenaEnemigo);

    connect(escenaJugador, &EscenaTablero::celdaClickeada, this, &VentanaJuego::manejarClicJugador);
    connect(escenaJugador, &EscenaTablero::clicDerechoRotar, this, &VentanaJuego::rotarBarco);
    connect(escenaEnemigo, &EscenaTablero::celdaClickeada, this, &VentanaJuego::manejarClicEnemigo);

    btnRotar->setEnabled(true);
    btnAleatorio->setEnabled(true);
    btnGuardarSalir->setEnabled(false);
    btnRotar->setText("Rotar: Horiz.");

    bool mostrarEspecial = cfg.tieneAtaqueEspecial;
    lblRacha->setVisible(mostrarEspecial);
    btnAtaqueNormal->setVisible(mostrarEspecial);
    btnAtaqueCruz->setVisible(mostrarEspecial);
    btnAtaqueSonar->setVisible(mostrarEspecial);

    actualizarPreviewDespliegue();
    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();
    actualizarLayoutProporcional();
    update();
}

void VentanaJuego::actualizarPreviewDespliegue() {
    if (escenaJugador == nullptr) return;
    Naves* nave = jugador->getNavePorColocar();
    if (!faseCombate && nave != nullptr) {
        escenaJugador->setPreviewDespliegue(true, nave->getTamano(), jugador->siesHorizontal());
    } else {
        escenaJugador->setPreviewDespliegue(false, 0, true);
    }
}

bool VentanaJuego::guardarPartidaEnArchivo(const string& ruta) const {
    if (jugador->getTablero() == nullptr || tableroEnemigo == nullptr) return false;

    ofstream out(ruta.c_str(), ios::trunc);
    if (!out.is_open()) return false;

    out << nivelActual << " " << segundosPartida << "\n";
    out << jugador->getDisparosRealizados() << " "
        << jugador->getDisparosAcertados() << " "
        << jugador->getBarcosHundidos() << " "
        << jugador->getPuntaje() << " "
        << jugador->getRachaHits() << " "
        << jugador->getCargasEspeciales() << "\n";

    Tablero* tabJ = jugador->getTablero();
    int nJ = tabJ->getN();
    int cantJ = tabJ->getCantidadNaves();
    out << nJ << " " << cantJ << " " << cantJ << "\n";
    for (int i = 0; i < cantJ; i++) {
        Naves* nv = tabJ->getNave(i);
        out << nv->getNombre() << "|" << nv->getTamano() << "|" << nv->getImpactos() << "|"
            << (nv->esHorizontal() ? 1 : 0) << "|" << nv->getFila() << "|" << nv->getCol() << "\n";
    }
    for (int f = 0; f < nJ; f++) {
        for (int c = 0; c < nJ; c++) {
            out << tabJ->getEstado(f, c) << " " << tabJ->getIdBarco(f, c) << " "
                << (tabJ->tieneMina(f, c) ? 1 : 0) << " " << (tabJ->estaRevelada(f, c) ? 1 : 0) << "\n";
        }
    }

    int nE = tableroEnemigo->getN();
    int cantE = tableroEnemigo->getCantidadNaves();
    out << nE << " " << cantE << " " << cantE << "\n";
    for (int i = 0; i < cantE; i++) {
        Naves* nv = tableroEnemigo->getNave(i);
        out << nv->getNombre() << "|" << nv->getTamano() << "|" << nv->getImpactos() << "|"
            << (nv->esHorizontal() ? 1 : 0) << "|" << nv->getFila() << "|" << nv->getCol() << "\n";
    }
    for (int f = 0; f < nE; f++) {
        for (int c = 0; c < nE; c++) {
            out << tableroEnemigo->getEstado(f, c) << " " << tableroEnemigo->getIdBarco(f, c) << " "
                << (tableroEnemigo->tieneMina(f, c) ? 1 : 0) << " " << (tableroEnemigo->estaRevelada(f, c) ? 1 : 0) << "\n";
        }
    }

    out.close();
    return true;
}

bool VentanaJuego::cargarPartidaDesdeArchivo(const string& ruta) {
    ifstream in(ruta.c_str());
    if (!in.is_open()) return false;

    int nivel = 1, tiempo = 0;
    int disp = 0, hits = 0, hund = 0, pts = 0, racha = 0, cargas = 0;
    if (!(in >> nivel >> tiempo)) return false;
    if (!(in >> disp >> hits >> hund >> pts >> racha >> cargas)) return false;

    int nJ = 0, cantJ = 0, maxNJ = 0;
    if (!(in >> nJ >> cantJ >> maxNJ)) return false;
    in.ignore(1000, '\n');

    Tablero* tabJ = new Tablero(nJ, maxNJ);
    for (int i = 0; i < cantJ; i++) {
        string linea, nom, campo;
        getline(in, linea);
        stringstream ss(linea);
        getline(ss, nom, '|');
        getline(ss, campo, '|'); int tam = atoi(campo.c_str());
        getline(ss, campo, '|'); int imp = atoi(campo.c_str());
        getline(ss, campo, '|'); int hor = atoi(campo.c_str());
        getline(ss, campo, '|'); int fil = atoi(campo.c_str());
        getline(ss, campo, '|'); int col = atoi(campo.c_str());

        Naves* nv = new Naves(nom.c_str(), tam);
        nv->colocar(fil, col, hor == 1);
        for (int k = 0; k < imp; k++) nv->recibirImpacto();
        tabJ->agregarNave(nv);
    }
    for (int f = 0; f < nJ; f++) {
        for (int c = 0; c < nJ; c++) {
            char est;
            int id, mina, rev;
            in >> est >> id >> mina >> rev;
            tabJ->cargarEstadoCasilla(f, c, est, id, mina == 1, rev == 1);
        }
    }

    int nE = 0, cantE = 0, maxNE = 0;
    if (!(in >> nE >> cantE >> maxNE)) {
        delete tabJ;
        return false;
    }
    in.ignore(1000, '\n');

    Tablero* tabE = new Tablero(nE, maxNE);
    for (int i = 0; i < cantE; i++) {
        string linea, nom, campo;
        getline(in, linea);
        stringstream ss(linea);
        getline(ss, nom, '|');
        getline(ss, campo, '|'); int tam = atoi(campo.c_str());
        getline(ss, campo, '|'); int imp = atoi(campo.c_str());
        getline(ss, campo, '|'); int hor = atoi(campo.c_str());
        getline(ss, campo, '|'); int fil = atoi(campo.c_str());
        getline(ss, campo, '|'); int col = atoi(campo.c_str());

        Naves* nv = new Naves(nom.c_str(), tam);
        nv->colocar(fil, col, hor == 1);
        for (int k = 0; k < imp; k++) nv->recibirImpacto();
        tabE->agregarNave(nv);
    }
    for (int f = 0; f < nE; f++) {
        for (int c = 0; c < nE; c++) {
            char est;
            int id, mina, rev;
            in >> est >> id >> mina >> rev;
            tabE->cargarEstadoCasilla(f, c, est, id, mina == 1, rev == 1);
        }
    }
    in.close();

    timerTurno->stop();
    enemigoIA->cancelarTurno();

    ConfigNivel cfg = Nivel::obtenerConfig(nivel);
    nivelActual = cfg.numero;
    modoAtaque = 0;
    segundosPartida = tiempo;
    segundosRestantes = cfg.tiempoTurno;

    imgFondoNivel = PopupSonido::cargarImagen(cfg.fondoImagen);
    lblNivelTitulo->setText(QString("Nivel %1\n%2").arg(cfg.numero).arg(cfg.titulo));
    setWindowTitle(QString("Batalla Naval - Nivel %1: %2").arg(cfg.numero).arg(cfg.titulo));

    jugador->restaurarPartida(tabJ, nivelActual, cantJ, disp, hits, hund, pts, racha, cargas);
    delete tableroEnemigo;
    tableroEnemigo = tabE;

    enemigoIA->configurarNivel(nivelActual, jugador->getTablero());
    enemigoIA->sincronizarDesdeTablero(jugador->getTablero());

    delete escenaJugador;
    delete escenaEnemigo;
    escenaJugador = new EscenaTablero(jugador->getTablero(), false, this);
    escenaEnemigo = new EscenaTablero(tableroEnemigo, true, this);

    vistaJugador->setScene(escenaJugador);
    vistaEnemigo->setScene(escenaEnemigo);

    connect(escenaJugador, &EscenaTablero::celdaClickeada, this, &VentanaJuego::manejarClicJugador);
    connect(escenaJugador, &EscenaTablero::clicDerechoRotar, this, &VentanaJuego::rotarBarco);
    connect(escenaEnemigo, &EscenaTablero::celdaClickeada, this, &VentanaJuego::manejarClicEnemigo);

    bool mostrarEspecial = cfg.tieneAtaqueEspecial;
    lblRacha->setVisible(mostrarEspecial);
    btnAtaqueNormal->setVisible(mostrarEspecial);
    btnAtaqueCruz->setVisible(mostrarEspecial);
    btnAtaqueSonar->setVisible(mostrarEspecial);

    escenaJugador->actualizarVista();
    escenaEnemigo->actualizarVista();
    comenzarCombate();
    actualizarLayoutProporcional();
    update();
    return true;
}

void VentanaJuego::rotarBarco() {
    if (faseCombate) return;
    if (audio != nullptr) audio->reproducirClic();
    jugador->rotarOrientacion();
    btnRotar->setText(jugador->siesHorizontal() ? "Rotar: Horiz." : "Rotar: Vert.");
    actualizarPreviewDespliegue();
}

void VentanaJuego::despliegueAleatorio() {
    if (faseCombate) return;
    if (audio != nullptr) audio->reproducirClic();
    jugador->colocarFlotaRandom();
    comenzarCombate();
    actualizarPreviewDespliegue();
}

void VentanaJuego::guardarYSalir() {
    if (!faseCombate || cuentas == nullptr || !cuentas->haySesionActiva()) return;
    string ruta = cuentas->getRutaPartidaUsuario();
    if (guardarPartidaEnArchivo(ruta)) {
        cuentas->asignarPartidaGuardada(ruta);
        QMessageBox::information(this, "Partida Guardada", "Tu partida ha sido guardada en " + QString::fromStdString(ruta));
        close();
    }
}

void VentanaJuego::manejarClicJugador(int fila, int col) {
    if (faseCombate || jugador->flotaCompletada()) return;

    if (jugador->colocarNave(fila, col)) {
        if (audio != nullptr) audio->reproducirClic();
        if (jugador->flotaCompletada()) {
            comenzarCombate();
        }
        actualizarPreviewDespliegue();
        actualizarEtiquetas();
    }
}

void VentanaJuego::comenzarCombate() {
    faseCombate = true;
    turnoJugador = true;
    btnRotar->setEnabled(false);
    btnAleatorio->setEnabled(false);
    btnGuardarSalir->setEnabled(true);

    actualizarPreviewDespliegue();
    segundosRestantes = tiempoPorNivel(nivelActual);
    timerTurno->start(1000);
    actualizarEtiquetas();
}

void VentanaJuego::iniciarTurnoEnemigo(const QString& mensaje) {
    turnoJugador = false;
    timerTurno->stop();
    lblEstado->setText(mensaje);

    if (enemigoIA->isRunning()) {
        enemigoIA->wait();
    }
    enemigoIA->start();
}

void VentanaJuego::manejarClicEnemigo(int fila, int col) {
    if (!faseCombate || !turnoJugador) return;

    int res = 0;
    if (modoAtaque == 1 && jugador->tieneAtaqueEspecial()) {
        tableroEnemigo->decrementarRevelaciones();
        res = jugador->usarAtaqueCruz(tableroEnemigo, fila, col);
        if (res == -1) return;
        modoAtaque = 0;
        if (audio != nullptr) {
            int delay = audio->tieneDisparo() ? 220 : 0;
            if (audio->tieneDisparo()) audio->reproducirDisparo();
            QTimer::singleShot(delay, this, [this, res]() {
                if (audio != nullptr) {
                    if (res > 0) audio->reproducirImpacto();
                    else audio->reproducirAgua();
                }
            });
        }
    } else if (modoAtaque == 2 && jugador->tieneAtaqueEspecial()) {
        tableroEnemigo->decrementarRevelaciones();
        int detectados = jugador->usarAtaqueSonar(tableroEnemigo, fila, col);
        if (detectados == -1) return;
        modoAtaque = 0;
        if (audio != nullptr) audio->reproducirClic();
        escenaEnemigo->actualizarVista();
        actualizarEtiquetas();
        QMessageBox::information(this, "Sonar 3x3", QString("Celdas enemigas detectadas (temporal): %1").arg(detectados));
        iniciarTurnoEnemigo("Turno del Enemigo...");
        return;
    } else {
        res = jugador->realizarDisparo(tableroEnemigo, fila, col);
        if (res == -1) return;
        if (res != 3) {
            tableroEnemigo->decrementarRevelaciones();
        }
        if (audio != nullptr) {
            int delay = audio->tieneDisparo() ? 220 : 0;
            if (audio->tieneDisparo()) audio->reproducirDisparo();
            QTimer::singleShot(delay, this, [this, res]() {
                if (audio != nullptr) {
                    if (res == 2) audio->reproducirHundido();
                    else if (res == 1) audio->reproducirImpacto();
                    else audio->reproducirAgua();
                }
            });
        }
    }

    escenaEnemigo->actualizarVista();
    actualizarEtiquetas();

    if (tableroEnemigo->flotaDestruida()) {
        faseCombate = false;
        turnoJugador = false;
        timerTurno->stop();
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("¡Victoria!");

        if (cuentas != nullptr) {
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual, true, jugador->getPuntaje(), segundosPartida);
        }
        if (ranking != nullptr) {
            ranking->agregarRegistro(*jugador, segundosPartida);
        }

        if (nivelActual < 3) {
            QMessageBox::StandardButton resp = QMessageBox::question(
                this,
                "¡Victoria!",
                QString("Has hundido la flota enemiga en %1s (Punteria: %2%).\n¿Deseas avanzar al Nivel %3?")
                    .arg(segundosPartida)
                    .arg(QString::number(jugador->getPorcentajePunteria(), 'f', 1))
                    .arg(nivelActual + 1),
                QMessageBox::Yes | QMessageBox::No
                );
            if (resp == QMessageBox::Yes) {
                iniciarNivel(nivelActual + 1);
                return;
            }
        } else {
            QMessageBox::information(
                this,
                "¡Victoria Total!",
                QString("Completaste el Nivel 3 en %1s con %2 puntos y %3% de punteria.")
                    .arg(segundosPartida)
                    .arg(jugador->getPuntaje())
                    .arg(QString::number(jugador->getPorcentajePunteria(), 'f', 1))
                );
        }
        return;
    }

    QString msg = (res == 3) ? "¡Mina marina!\n3x3 revelado" : "Turno Enemigo";
    iniciarTurnoEnemigo(msg);
}

void VentanaJuego::tickTimer() {
    if (!faseCombate) return;
    segundosPartida++;
    if (!turnoJugador) return;

    segundosRestantes--;
    lblTiempo->setText(QString("%1s").arg(segundosRestantes));
    if (segundosRestantes <= 5) {
        lblTiempo->setStyleSheet("background-color: #4a0e0e; color: #ff8080; font-weight: bold; font-size: 15px; border: 2px solid #ff4d4d; border-radius: 6px; padding: 3px;");
    } else {
        lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");
    }

    if (segundosRestantes <= 0) {
        iniciarTurnoEnemigo("Tiempo agotado");
    }
}

void VentanaJuego::procesarDisparoIA(int fila, int col) {
    if (!faseCombate) return;

    int res = jugador->getTablero()->disparar(fila, col);
    enemigoIA->registrarResultadoDisparo(fila, col, res);

    if (audio != nullptr) {
        if (res == 2) audio->reproducirHundido();
        else if (res == 1) audio->reproducirImpacto();
        else audio->reproducirAgua();
    }

    escenaJugador->actualizarVista();

    if (jugador->perdio()) {
        faseCombate = false;
        turnoJugador = false;
        timerTurno->stop();
        btnGuardarSalir->setEnabled(false);
        lblEstado->setText("Derrota");

        if (cuentas != nullptr) {
            cuentas->limpiarPartidaGuardada();
            cuentas->actualizarDespuesDePartida(nivelActual, false, jugador->getPuntaje(), segundosPartida);
        }

        QMessageBox::critical(this, "Derrota", "Tu flota ha sido destruida.");
        return;
    }

    turnoJugador = true;
    segundosRestantes = tiempoPorNivel(nivelActual);
    lblTiempo->setStyleSheet("background-color: #2b1709; color: #7dff9b; font-weight: bold; font-size: 15px; border: 2px solid #f4c552; border-radius: 6px; padding: 3px;");
    timerTurno->start(1000);
    actualizarEtiquetas();
}

void VentanaJuego::actualizarEtiquetas() {
    Naves* naveActual = jugador->getNavePorColocar();
    if (!faseCombate && naveActual != nullptr) {
        lblEstado->setText(QString("Coloca:\n%1 (%2)")
                               .arg(naveActual->getNombre())
                               .arg(naveActual->getTamano()));
    } else if (turnoJugador) {
        if (modoAtaque == 1) lblEstado->setText("CRUZ listo");
        else if (modoAtaque == 2) lblEstado->setText("SONAR listo");
        else lblEstado->setText("¡Tu Turno!");
    }

    lblTiempo->setText(QString("%1s").arg(segundosRestantes));
    lblEstadisticas->setText(QString("Disparos: %1 | Aciertos: %2 (%3%) | Pts: %4 | Tiempo Total: %5s")
                                 .arg(jugador->getDisparosRealizados())
                                 .arg(jugador->getDisparosAcertados())
                                 .arg(QString::number(jugador->getPorcentajePunteria(), 'f', 1))
                                 .arg(jugador->getPuntaje())
                                 .arg(segundosPartida));
    lblFlotaEstado->setText(QString("Enemigo: %1/%2\nTuya: %3/%4")
                                .arg(tableroEnemigo != nullptr ? tableroEnemigo->navesActivas() : 0)
                                .arg(tableroEnemigo != nullptr ? tableroEnemigo->getCantidadNaves() : 0)
                                .arg(jugador->getNavesActivas())
                                .arg(jugador->getMaxNaves()));

    int cargas = jugador->getCargasEspeciales();
    lblRacha->setText(QString("Racha: %1/3").arg(jugador->getRachaHits()));
    btnAtaqueCruz->setText(QString("Cruz (%1)").arg(cargas));
    btnAtaqueSonar->setText(QString("Sonar (%1)").arg(cargas));
    btnAtaqueCruz->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
    btnAtaqueSonar->setEnabled(faseCombate && turnoJugador && jugador->tieneAtaqueEspecial());
}