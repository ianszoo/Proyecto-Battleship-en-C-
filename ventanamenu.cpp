#include "ventanamenu.h"
#include "nivel.h"
#include <QPainter>
#include <QMouseEvent>
#include <QMessageBox>
#include <QFont>

VentanaMenu::VentanaMenu(GestorCuentas* cuentas, GestorAudio* audioExterno, QWidget* parent)
    : QMainWindow(parent),
    cuentas(cuentas),
    audio(audioExterno),
    ranking(new Ranking(10, "ranking.txt")),
    ventanaJuego(nullptr),
    estadoPantalla(0),
    botonHover(0) {

    setWindowTitle("Battleship - Menu Principal");
    setMinimumSize(1024, 576);
    setMouseTracking(true);

    if (audio == nullptr) {
        audio = new GestorAudio(this);
        audio->iniciarMusicaPirates();
    }

    imgMenu = PopupSonido::cargarImagen("menu_principal");
    imgRanking = PopupSonido::cargarImagen("fondo_ranking");
    imgNiveles = PopupSonido::cargarImagen("NivelesImg");
    imgMute = PopupSonido::quitarFondoVerde(PopupSonido::cargarImagen("sonido_mute"), true);

    // Zonas del Menu Principal y Ranking
    rectJugar = QRectF(0.362, 0.481, 0.281, 0.108);
    rectRanking = QRectF(0.362, 0.618, 0.281, 0.108);
    rectSalir = QRectF(0.362, 0.755, 0.281, 0.108);
    rectBocina = QRectF(0.913, 0.023, 0.074, 0.132);
    rectVolver = QRectF(0.385, 0.856, 0.230, 0.124);

    // Zonas exactas sobre la imagen NivelesImg (3 islas + boton <- BACK)
    rectNivelesBack = QRectF(0.028, 0.098, 0.158, 0.094);
    rectNivel1 = QRectF(0.075, 0.370, 0.255, 0.410);
    rectNivel2 = QRectF(0.375, 0.355, 0.250, 0.455);
    rectNivel3 = QRectF(0.670, 0.325, 0.255, 0.445);

    crearBarraUsuario();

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
    lblUsuarioActivo->setStyleSheet("background-color: rgba(43, 23, 9, 200); color: #fff2cc; font-weight: bold; font-size: 13px; border: 2px solid #e5a93c; border-radius: 5px; padding: 4px 10px;");

    btnCerrarSesion = new QPushButton("Cambiar Cuenta", this);
    btnCerrarSesion->setStyleSheet("QPushButton{ background-color: #b86f28; color: white; font-weight: bold; font-size: 12px; border: 2px solid #f4c552; border-radius: 5px; }"
                                   "QPushButton:hover{ background-color: #d68535; }");

    connect(btnCerrarSesion, &QPushButton::clicked, this, [this]() {
        audio->reproducirClic();
        this->hide();
        emit cerrarSesionSolicitado();
    });

    actualizarBarraUsuario();
}

void VentanaMenu::actualizarBarraUsuario() {
    lblUsuarioActivo->setGeometry(18, 16, 400, 34);
    btnCerrarSesion->setGeometry(18, 56, 140, 30);

    bool mostrar = (estadoPantalla == 0 && cuentas != nullptr && cuentas->haySesionActiva());
    if (mostrar) {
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

void VentanaMenu::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    actualizarBarraUsuario();
    if (popupSonido != nullptr) {
        popupSonido->setGeometry(0, 0, width(), height());
    }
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

    estadoPantalla = 2;
    botonHover = 0;
    actualizarBarraUsuario();
    update();
}

void VentanaMenu::iniciarPartida(int nivel, bool cargarGuardada) {
    if (ventanaJuego != nullptr) {
        delete ventanaJuego;
        ventanaJuego = nullptr;
    }

    ventanaJuego = new VentanaJuego(cuentas, audio, ranking, nivel, cargarGuardada);
    connect(ventanaJuego, &VentanaJuego::volverAlMenu, this, [this]() {
        ranking->cargar();
        estadoPantalla = 0;
        actualizarBarraUsuario();
        this->update();
        this->showFullScreen();
    });
    this->hide();
    ventanaJuego->showFullScreen();
}

void VentanaMenu::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    QPixmap fondoActual = imgMenu;
    if (estadoPantalla == 1) fondoActual = imgRanking;
    else if (estadoPantalla == 2) fondoActual = imgNiveles;

    if (!fondoActual.isNull()) {
        painter.drawPixmap(rect(), fondoActual.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        painter.fillRect(rect(), QColor(11, 25, 44));
    }

    if (estadoPantalla != 2 && audio->estaAudioGeneralSilenciado() && !imgMute.isNull()) {
        painter.drawPixmap(obtenerRectAbsoluto(rectBocina), imgMute);
    }

    if (estadoPantalla == 1) {
        QRect areaPergamino = obtenerRectAbsoluto(QRectF(0.375, 0.245, 0.250, 0.535));
        painter.setPen(QColor(65, 35, 15));
        int fontSize = (width() > 1300) ? 13 : 9;
        painter.setFont(QFont("Courier New", fontSize, QFont::Bold));

        int y = areaPergamino.top() + 24;
        int altoFila = areaPergamino.height() / 12;

        if (ranking->getCantidad() == 0) {
            painter.drawText(areaPergamino, Qt::AlignCenter, "Sin puntajes\nregistrados aun");
        } else {
            painter.drawText(areaPergamino.left() + 6, y, "#  JUGADOR    PTS   T");
            y += 10;
            painter.drawLine(areaPergamino.left(), y, areaPergamino.right(), y);
            y += altoFila;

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
                painter.drawText(areaPergamino.left() + 6, y, filaTexto);
                y += altoFila;
            }
        }
    } else if (estadoPantalla == 2) {
        // Banner inferior informativo sin tapar ninguna de las 3 islas
        QRect bannerInfo = obtenerRectAbsoluto(QRectF(0.21, 0.855, 0.58, 0.105));
        painter.setPen(QPen(QColor(229, 169, 60), 2));
        painter.setBrush(QColor(38, 20, 8, 220));
        painter.drawRoundedRect(bannerInfo, 10, 10);

        QString textoInfo = "Haz clic sobre una isla (Nivel 1, 2 o 3) para iniciar la batalla";
        if (botonHover == 6 || botonHover == 7 || botonHover == 8) {
            int nSel = (botonHover == 6) ? 1 : ((botonHover == 7) ? 2 : 3);
            ConfigNivel cfg = Nivel::obtenerConfig(nSel);
            QString desc = QString(cfg.descripcion).replace('\n', "  |  ");
            textoInfo = QString("NIVEL %1: %2 (%3)\n%4")
                            .arg(cfg.numero)
                            .arg(cfg.titulo)
                            .arg(cfg.dificultad)
                            .arg(desc);
        }

        painter.setPen(QColor(255, 236, 175));
        int fontSize = (width() > 1300) ? 12 : 10;
        painter.setFont(QFont("Arial", fontSize, QFont::Bold));
        painter.drawText(bannerInfo, Qt::AlignCenter, textoInfo);
    }

    if (botonHover != 0 && !popupSonido->isVisible()) {
        QRect r;
        if (botonHover == 1) r = obtenerRectAbsoluto(rectJugar);
        else if (botonHover == 2) r = obtenerRectAbsoluto(rectRanking);
        else if (botonHover == 3) r = obtenerRectAbsoluto(rectSalir);
        else if (botonHover == 4) r = obtenerRectAbsoluto(rectBocina);
        else if (botonHover == 5) r = obtenerRectAbsoluto(rectVolver);
        else if (botonHover == 6) r = obtenerRectAbsoluto(rectNivel1);
        else if (botonHover == 7) r = obtenerRectAbsoluto(rectNivel2);
        else if (botonHover == 8) r = obtenerRectAbsoluto(rectNivel3);
        else if (botonHover == 9) r = obtenerRectAbsoluto(rectNivelesBack);

        painter.setPen(QPen(QColor(255, 225, 90, 210), 3));
        painter.setBrush(QColor(255, 220, 90, 35));
        painter.drawRoundedRect(r, 14, 14);
    }
}

void VentanaMenu::mouseMoveEvent(QMouseEvent* event) {
    if (popupSonido->isVisible()) {
        unsetCursor();
        return;
    }

    QPoint pos = event->pos();
    int nuevoHover = 0;

    if (estadoPantalla != 2 && obtenerRectAbsoluto(rectBocina).contains(pos)) {
        nuevoHover = 4;
    } else if (estadoPantalla == 0) {
        if (obtenerRectAbsoluto(rectJugar).contains(pos)) nuevoHover = 1;
        else if (obtenerRectAbsoluto(rectRanking).contains(pos)) nuevoHover = 2;
        else if (obtenerRectAbsoluto(rectSalir).contains(pos)) nuevoHover = 3;
    } else if (estadoPantalla == 1) {
        if (obtenerRectAbsoluto(rectVolver).contains(pos)) nuevoHover = 5;
    } else if (estadoPantalla == 2) {
        if (obtenerRectAbsoluto(rectNivelesBack).contains(pos)) nuevoHover = 9;
        else if (obtenerRectAbsoluto(rectNivel1).contains(pos)) nuevoHover = 6;
        else if (obtenerRectAbsoluto(rectNivel2).contains(pos)) nuevoHover = 7;
        else if (obtenerRectAbsoluto(rectNivel3).contains(pos)) nuevoHover = 8;
    }

    if (nuevoHover != 0) setCursor(Qt::PointingHandCursor);
    else unsetCursor();

    if (nuevoHover != botonHover) {
        botonHover = nuevoHover;
        update();
    }
}

void VentanaMenu::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || popupSonido->isVisible()) {
        return;
    }

    QPoint pos = event->pos();

    if (estadoPantalla != 2 && obtenerRectAbsoluto(rectBocina).contains(pos)) {
        audio->reproducirClic();
        popupSonido->abrir();
        return;
    }

    if (estadoPantalla == 0) {
        if (obtenerRectAbsoluto(rectJugar).contains(pos)) {
            audio->reproducirClic();
            abrirNiveles();
        } else if (obtenerRectAbsoluto(rectRanking).contains(pos)) {
            audio->reproducirClic();
            ranking->cargar();
            estadoPantalla = 1;
            botonHover = 0;
            actualizarBarraUsuario();
            update();
        } else if (obtenerRectAbsoluto(rectSalir).contains(pos)) {
            audio->reproducirClic();
            close();
        }
    } else if (estadoPantalla == 1) {
        if (obtenerRectAbsoluto(rectVolver).contains(pos)) {
            audio->reproducirClic();
            estadoPantalla = 0;
            botonHover = 0;
            actualizarBarraUsuario();
            update();
        }
    } else if (estadoPantalla == 2) {
        if (obtenerRectAbsoluto(rectNivelesBack).contains(pos)) {
            audio->reproducirClic();
            estadoPantalla = 0;
            botonHover = 0;
            actualizarBarraUsuario();
            update();
        } else if (obtenerRectAbsoluto(rectNivel1).contains(pos)) {
            audio->reproducirClic();
            iniciarPartida(1, false);
        } else if (obtenerRectAbsoluto(rectNivel2).contains(pos)) {
            audio->reproducirClic();
            iniciarPartida(2, false);
        } else if (obtenerRectAbsoluto(rectNivel3).contains(pos)) {
            audio->reproducirClic();
            iniciarPartida(3, false);
        }
    }
}

void VentanaMenu::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        if (popupSonido->isVisible()) {
            popupSonido->hide();
        } else if (estadoPantalla != 0) {
            estadoPantalla = 0;
            botonHover = 0;
            actualizarBarraUsuario();
            update();
        }
        return;
    }
    QMainWindow::keyPressEvent(event);
}