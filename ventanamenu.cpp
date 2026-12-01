#include "ventanamenu.h"
#include "nivel.h"
#include <QPainter>
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFont>

VentanaMenu::VentanaMenu(GestorCuentas* cuentas, GestorAudio* audioExterno, QWidget* parent)
    : QMainWindow(parent),
    cuentas(cuentas),
    audio(audioExterno),
    ranking(new Ranking(10, "ranking.txt")),
    ventanaJuego(nullptr),
    mostrandoRanking(false),
    botonHover(0) {

    setWindowTitle("Battleship - Menu Principal");
    setFixedSize(1024, 576);
    setMouseTracking(true);

    if (audio == nullptr) {
        audio = new GestorAudio(this);
        audio->iniciarMusicaPirates();
    }

    imgMenu = PopupSonido::cargarImagen("menu_principal");
    imgRanking = PopupSonido::cargarImagen("fondo_ranking");
    imgNiveles = PopupSonido::cargarImagen("NivelesImg");
    imgMute = PopupSonido::quitarFondoVerde(PopupSonido::cargarImagen("sonido_mute"), true);

    rectJugar = QRectF(0.362, 0.481, 0.281, 0.108);
    rectRanking = QRectF(0.362, 0.618, 0.281, 0.108);
    rectSalir = QRectF(0.362, 0.755, 0.281, 0.108);
    rectBocina = QRectF(0.913, 0.023, 0.074, 0.132);
    rectVolver = QRectF(0.385, 0.856, 0.230, 0.124);

    crearBarraUsuario();
    crearPopupNiveles();

    popupSonido = new PopupSonido(audio, this);
    connect(popupSonido, &PopupSonido::volumenCambiado, this, [this]() {
        update();
    });
}

VentanaMenu::~VentanaMenu() {
    delete ventanaJuego;
    delete ranking;
}

QRect VentanaMenu::obtenerRectAbsoluto(const QRectF& rel) const {
    return QRect(static_cast<int>(rel.x() * width()),
                 static_cast<int>(rel.y() * height()),
                 static_cast<int>(rel.width() * width()),
                 static_cast<int>(rel.height() * height()));
}

void VentanaMenu::crearBarraUsuario() {
    lblUsuarioActivo = new QLabel(this);
    lblUsuarioActivo->setGeometry(14, 12, 340, 30);
    lblUsuarioActivo->setStyleSheet("background-color: rgba(43, 23, 9, 200); color: #fff2cc; font-weight: bold; font-size: 12px; border: 2px solid #e5a93c; border-radius: 5px; padding: 2px 8px;");

    btnCerrarSesion = new QPushButton("Cambiar Cuenta", this);
    btnCerrarSesion->setGeometry(14, 46, 120, 26);
    btnCerrarSesion->setStyleSheet("QPushButton{ background-color: #b86f28; color: white; font-weight: bold; font-size: 11px; border: 2px solid #f4c552; border-radius: 5px; }"
                                   "QPushButton:hover{ background-color: #d68535; }");

    connect(btnCerrarSesion, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        this->hide();
        emit cerrarSesionSolicitado();
    });

    actualizarBarraUsuario();
}

void VentanaMenu::actualizarBarraUsuario() {
    if (cuentas != nullptr && cuentas->haySesionActiva()) {
        CuentaUsuario* u = cuentas->getUsuarioActual();
        lblUsuarioActivo->setText(QString("%1 | Nv.Max: %2 | Wins: %3 | Best: %4")
                                      .arg(QString::fromStdString(u->nombre))
                                      .arg(u->nivelDesbloqueado)
                                      .arg(u->victorias)
                                      .arg(u->mejorPuntaje));
        lblUsuarioActivo->show();
        btnCerrarSesion->show();
    } else {
        lblUsuarioActivo->hide();
        btnCerrarSesion->hide();
    }
}

void VentanaMenu::crearPopupNiveles() {
    overlayNiveles = new QWidget(this);
    overlayNiveles->setGeometry(0, 0, width(), height());

    fondoNiveles = new QLabel(overlayNiveles);
    fondoNiveles->setGeometry(0, 0, width(), height());
    fondoNiveles->setScaledContents(true);
    if (!imgNiveles.isNull()) {
        fondoNiveles->setPixmap(imgNiveles.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        fondoNiveles->setStyleSheet("background-color: #0e243d;");
    }

    QVBoxLayout* layoutPrincipal = new QVBoxLayout(overlayNiveles);
    layoutPrincipal->setContentsMargins(40, 115, 40, 24);
    layoutPrincipal->setSpacing(14);

    QLabel* lblSubtitulo = new QLabel("Haz clic en el nivel que deseas jugar (o avanza progresivamente):", overlayNiveles);
    lblSubtitulo->setAlignment(Qt::AlignCenter);
    lblSubtitulo->setStyleSheet("background-color: rgba(43, 23, 9, 200); color: #ffd86b; font-weight: bold; font-size: 14px; border: 2px solid #e5a93c; border-radius: 8px; padding: 6px 14px;");
    layoutPrincipal->addWidget(lblSubtitulo, 0, Qt::AlignCenter);

    QHBoxLayout* filaTarjetas = new QHBoxLayout();
    filaTarjetas->setSpacing(22);

    QString estiloTarjeta =
        "QPushButton{ background-color: rgba(65, 35, 15, 225); color: #fff2cc; font-weight: bold; "
        "border: 3px solid #f4c552; border-radius: 14px; padding: 16px; font-size: 13px; text-align: center; }"
        "QPushButton:hover{ background-color: rgba(145, 82, 26, 240); border: 3px solid #ffffff; }"
        "QPushButton:pressed{ background-color: rgba(184, 111, 40, 250); }";

    auto crearTextoBoton = [](int numNivel) -> QString {
        ConfigNivel cfg = Nivel::obtenerConfig(numNivel);
        return QString("NIVEL %1\n%2\n(%3)\n\n%4")
            .arg(cfg.numero)
            .arg(cfg.titulo)
            .arg(cfg.dificultad)
            .arg(cfg.descripcion);
    };

    btnNivel1 = new QPushButton(crearTextoBoton(1), overlayNiveles);
    btnNivel2 = new QPushButton(crearTextoBoton(2), overlayNiveles);
    btnNivel3 = new QPushButton(crearTextoBoton(3), overlayNiveles);

    btnNivel1->setFixedSize(280, 250);
    btnNivel2->setFixedSize(280, 250);
    btnNivel3->setFixedSize(280, 250);

    btnNivel1->setCursor(Qt::PointingHandCursor);
    btnNivel2->setCursor(Qt::PointingHandCursor);
    btnNivel3->setCursor(Qt::PointingHandCursor);

    btnNivel1->setStyleSheet(estiloTarjeta);
    btnNivel2->setStyleSheet(estiloTarjeta);
    btnNivel3->setStyleSheet(estiloTarjeta);

    filaTarjetas->addWidget(btnNivel1);
    filaTarjetas->addWidget(btnNivel2);
    filaTarjetas->addWidget(btnNivel3);

    layoutPrincipal->addStretch();
    layoutPrincipal->addLayout(filaTarjetas);
    layoutPrincipal->addStretch();

    btnCerrarNiveles = new QPushButton("VOLVER AL MENU", overlayNiveles);
    btnCerrarNiveles->setFixedSize(190, 42);
    btnCerrarNiveles->setCursor(Qt::PointingHandCursor);
    btnCerrarNiveles->setStyleSheet(
        "QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 8px; font-size: 14px; }"
        "QPushButton:hover{ background-color: #d68535; }"
        );
    layoutPrincipal->addWidget(btnCerrarNiveles, 0, Qt::AlignCenter);

    connect(btnNivel1, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        overlayNiveles->hide();
        iniciarPartida(1, false);
    });
    connect(btnNivel2, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        overlayNiveles->hide();
        iniciarPartida(2, false);
    });
    connect(btnNivel3, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        overlayNiveles->hide();
        iniciarPartida(3, false);
    });
    connect(btnCerrarNiveles, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        overlayNiveles->hide();
    });

    overlayNiveles->hide();
}

void VentanaMenu::abrirNiveles() {
    if (cuentas != nullptr && cuentas->tienePartidaGuardada()) {
        QMessageBox::StandardButton resp = QMessageBox::question(
            this,
            "Partida Guardada",
            "Tienes una partida guardada a medias. ¿Deseas reanudarla?",
            QMessageBox::Yes | QMessageBox::No
            );
        if (resp == QMessageBox::Yes) {
            iniciarPartida(1, true);
            return;
        }
    }

    // Todos los niveles habilitados para que el usuario pueda clickear cualquiera
    btnNivel1->setEnabled(true);
    btnNivel2->setEnabled(true);
    btnNivel3->setEnabled(true);

    overlayNiveles->raise();
    overlayNiveles->show();
}

void VentanaMenu::iniciarPartida(int nivel, bool cargarGuardada) {
    if (ventanaJuego != nullptr) {
        delete ventanaJuego;
        ventanaJuego = nullptr;
    }

    ventanaJuego = new VentanaJuego(cuentas, audio, ranking, nivel, cargarGuardada);
    connect(ventanaJuego, &VentanaJuego::volverAlMenu, this, [this]() {
        ranking->cargar();
        actualizarBarraUsuario();
        this->update();
        this->show();
    });
    this->hide();
    ventanaJuego->show();
}

void VentanaMenu::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    QPixmap fondoActual = mostrandoRanking ? imgRanking : imgMenu;
    if (!fondoActual.isNull()) {
        painter.drawPixmap(rect(), fondoActual.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }

    if (audio->estaAudioGeneralSilenciado() && !imgMute.isNull()) {
        painter.drawPixmap(obtenerRectAbsoluto(rectBocina), imgMute);
    }

    if (mostrandoRanking) {
        QRect areaPergamino(static_cast<int>(width() * 0.375),
                            static_cast<int>(height() * 0.245),
                            static_cast<int>(width() * 0.250),
                            static_cast<int>(height() * 0.535));

        painter.setPen(QColor(65, 35, 15));
        QFont fuenteTitulo("Courier New", 9, QFont::Bold);
        painter.setFont(fuenteTitulo);

        int y = areaPergamino.top() + 18;
        int altoFila = 26;

        if (ranking->getCantidad() == 0) {
            painter.drawText(areaPergamino, Qt::AlignCenter, "Sin puntajes\nregistrados aun");
        } else {
            painter.drawText(areaPergamino.left() + 4, y, "#  JUGADOR    PTS   T");
            y += 10;
            painter.drawLine(areaPergamino.left(), y, areaPergamino.right(), y);
            y += 22;

            QFont fuenteDatos("Courier New", 9, QFont::Bold);
            painter.setFont(fuenteDatos);

            int maxFilas = (ranking->getCantidad() < 10) ? ranking->getCantidad() : 10;
            for (int i = 0; i < maxFilas; i++) {
                RegistroRanking r = ranking->getRegistro(i);
                QString nom = QString::fromStdString(r.nombre).left(9);
                QString tiempoTxt = (r.mejorTiempo > 0.0) ? QString("%1s").arg(static_cast<int>(r.mejorTiempo)) : "--";
                QString filaTexto = QString("%1 %2 %3 %4")
                                        .arg(i + 1, 2)
                                        .arg(nom, -9)
                                        .arg(r.puntaje, 4)
                                        .arg(tiempoTxt, 4);
                painter.drawText(areaPergamino.left() + 4, y, filaTexto);
                y += altoFila;
            }
        }
    }

    if (botonHover != 0 && !popupSonido->isVisible() && !overlayNiveles->isVisible()) {
        QRect r;
        if (botonHover == 1) r = obtenerRectAbsoluto(rectJugar);
        else if (botonHover == 2) r = obtenerRectAbsoluto(rectRanking);
        else if (botonHover == 3) r = obtenerRectAbsoluto(rectSalir);
        else if (botonHover == 4) r = obtenerRectAbsoluto(rectBocina);
        else if (botonHover == 5) r = obtenerRectAbsoluto(rectVolver);

        painter.setPen(QPen(QColor(255, 220, 90, 180), 2));
        painter.setBrush(QColor(255, 220, 90, 45));
        painter.drawRoundedRect(r, 6, 6);
    }
}

void VentanaMenu::mouseMoveEvent(QMouseEvent* event) {
    if (popupSonido->isVisible() || overlayNiveles->isVisible()) {
        unsetCursor();
        return;
    }

    QPoint pos = event->pos();
    int nuevoHover = 0;

    if (obtenerRectAbsoluto(rectBocina).contains(pos)) {
        nuevoHover = 4;
    } else if (!mostrandoRanking) {
        if (obtenerRectAbsoluto(rectJugar).contains(pos)) nuevoHover = 1;
        else if (obtenerRectAbsoluto(rectRanking).contains(pos)) nuevoHover = 2;
        else if (obtenerRectAbsoluto(rectSalir).contains(pos)) nuevoHover = 3;
    } else {
        if (obtenerRectAbsoluto(rectVolver).contains(pos)) nuevoHover = 5;
    }

    if (nuevoHover != 0) setCursor(Qt::PointingHandCursor);
    else unsetCursor();

    if (nuevoHover != botonHover) {
        botonHover = nuevoHover;
        update();
    }
}

void VentanaMenu::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || popupSonido->isVisible() || overlayNiveles->isVisible()) {
        return;
    }

    QPoint pos = event->pos();

    if (obtenerRectAbsoluto(rectBocina).contains(pos)) {
        audio->reproducirClic();
        popupSonido->abrir();
        return;
    }

    if (!mostrandoRanking) {
        if (obtenerRectAbsoluto(rectJugar).contains(pos)) {
            audio->reproducirClic();
            abrirNiveles();
        } else if (obtenerRectAbsoluto(rectRanking).contains(pos)) {
            audio->reproducirClic();
            ranking->cargar();
            mostrandoRanking = true;
            botonHover = 0;
            update();
        } else if (obtenerRectAbsoluto(rectSalir).contains(pos)) {
            audio->reproducirClic();
            close();
        }
    } else {
        if (obtenerRectAbsoluto(rectVolver).contains(pos)) {
            audio->reproducirClic();
            mostrandoRanking = false;
            botonHover = 0;
            update();
        }
    }
}