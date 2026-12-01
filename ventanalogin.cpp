#include "ventanalogin.h"
#include <QPainter>
#include <QMouseEvent>
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>

VentanaLogin::VentanaLogin(QWidget* parent)
    : QMainWindow(parent),
    gestorCuentas(new GestorCuentas("cuentas.txt")),
    audio(new GestorAudio(this)),
    ventanaMenu(nullptr),
    hoverBocina(false),
    passwordVisible(false) {

    setWindowTitle("Battleship - Iniciar Sesion");
    setMinimumSize(1024, 576);
    setMouseTracking(true);

    imgFondo = PopupSonido::cargarImagen("fondo_login");
    imgMute = PopupSonido::quitarFondoVerde(PopupSonido::cargarImagen("sonido_mute"), true);
    rectBocina = QRectF(0.913, 0.023, 0.074, 0.132);

    cajaLogin = new QWidget(this);
    if (imgFondo.isNull()) {
        cajaLogin->setStyleSheet("background-color: #5c3317; border: 4px solid #e5a93c; border-radius: 10px;");
    } else {
        cajaLogin->setStyleSheet("background: transparent;");
    }

    QVBoxLayout* layoutCaja = new QVBoxLayout(cajaLogin);
    layoutCaja->setContentsMargins(28, 18, 28, 14);
    layoutCaja->setSpacing(6);

    QString estiloLabel = "color: #fff2cc; font-weight: bold; font-size: 15px; background: transparent;";
    QString estiloInput = "QLineEdit{ background-color: #2b1709; color: white; border: 2px solid #e5a93c; border-radius: 6px; padding: 6px 10px; font-size: 14px; }";
    QString estiloBoton = "QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 7px 14px; font-size: 13px; }"
                          "QPushButton:hover{ background-color: #d68535; }";

    QLabel* lblUser = new QLabel("Usuario:", cajaLogin);
    lblUser->setStyleSheet(estiloLabel);
    txtUsuario = new QLineEdit(cajaLogin);
    txtUsuario->setPlaceholderText("Ingresa tu nombre de comandante");
    txtUsuario->setStyleSheet(estiloInput);

    QLabel* lblPass = new QLabel("Contrasena:", cajaLogin);
    lblPass->setStyleSheet(estiloLabel);

    QHBoxLayout* filaPass = new QHBoxLayout();
    txtPassword = new QLineEdit(cajaLogin);
    txtPassword->setPlaceholderText("Ingresa tu contrasena");
    txtPassword->setEchoMode(QLineEdit::Password);
    txtPassword->setStyleSheet(estiloInput);

    btnVerPassword = new QPushButton("Ver", cajaLogin);
    btnVerPassword->setFixedWidth(82);
    btnVerPassword->setStyleSheet(estiloBoton);

    filaPass->addWidget(txtPassword);
    filaPass->addWidget(btnVerPassword);

    lblMensaje = new QLabel("", cajaLogin);
    lblMensaje->setAlignment(Qt::AlignCenter);
    lblMensaje->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 13px; background: transparent;");

    QHBoxLayout* filaBotones = new QHBoxLayout();
    btnIngresar = new QPushButton("INICIAR SESION", cajaLogin);
    btnRegistrar = new QPushButton("CREAR CUENTA", cajaLogin);
    btnIngresar->setStyleSheet(estiloBoton);
    btnRegistrar->setStyleSheet(estiloBoton);
    filaBotones->addWidget(btnIngresar);
    filaBotones->addWidget(btnRegistrar);

    QLabel* lblDemo = new QLabel("Cuentas demo (clave 1234): cadete | teniente | almirante | corsario", cajaLogin);
    lblDemo->setAlignment(Qt::AlignCenter);
    lblDemo->setStyleSheet("color: #d9c3a3; font-size: 12px; background: transparent;");

    layoutCaja->addStretch();
    layoutCaja->addWidget(lblUser);
    layoutCaja->addWidget(txtUsuario);
    layoutCaja->addWidget(lblPass);
    layoutCaja->addLayout(filaPass);
    layoutCaja->addWidget(lblMensaje);
    layoutCaja->addLayout(filaBotones);
    layoutCaja->addWidget(lblDemo);
    layoutCaja->addStretch();

    btnSalirApp = new QPushButton("Salir", this);
    btnSalirApp->setStyleSheet(estiloBoton);
    connect(btnSalirApp, &QPushButton::clicked, this, []() {
        QApplication::quit();
    });

    popupSonido = new PopupSonido(audio, this);
    connect(popupSonido, &PopupSonido::volumenCambiado, this, [this]() {
        update();
    });

    connect(btnVerPassword, &QPushButton::clicked, this, &VentanaLogin::alternarVerPassword);
    connect(btnIngresar, &QPushButton::clicked, this, &VentanaLogin::intentarLogin);
    connect(btnRegistrar, &QPushButton::clicked, this, &VentanaLogin::intentarRegistro);
    connect(txtPassword, &QLineEdit::returnPressed, this, &VentanaLogin::intentarLogin);

    actualizarLayoutProporcional();
    audio->iniciarMusicaPirates();
}

VentanaLogin::~VentanaLogin() {
    delete ventanaMenu;
    delete gestorCuentas;
}

void VentanaLogin::actualizarLayoutProporcional() {
    cajaLogin->setGeometry(
        static_cast<int>(width() * 0.290),
        static_cast<int>(height() * 0.462),
        static_cast<int>(width() * 0.420),
        static_cast<int>(height() * 0.403)
        );
    btnSalirApp->setGeometry(20, 20, 100, 36);
    if (popupSonido != nullptr) {
        popupSonido->setGeometry(0, 0, width(), height());
    }
}

void VentanaLogin::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    actualizarLayoutProporcional();
}

QRect VentanaLogin::obtenerRectBocina() const {
    return QRect(static_cast<int>(rectBocina.x() * width()),
                 static_cast<int>(rectBocina.y() * height()),
                 static_cast<int>(rectBocina.width() * width()),
                 static_cast<int>(rectBocina.height() * height()));
}

void VentanaLogin::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    if (!imgFondo.isNull()) {
        painter.drawPixmap(rect(), imgFondo.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    } else {
        painter.fillRect(rect(), QColor(11, 25, 44));
    }

    if (audio->estaAudioGeneralSilenciado() && !imgMute.isNull()) {
        painter.drawPixmap(obtenerRectBocina(), imgMute);
    }

    if (hoverBocina && !popupSonido->isVisible()) {
        painter.setPen(QPen(QColor(255, 220, 90, 180), 2));
        painter.setBrush(QColor(255, 220, 90, 45));
        painter.drawRoundedRect(obtenerRectBocina(), 6, 6);
    }
}

void VentanaLogin::mouseMoveEvent(QMouseEvent* event) {
    if (popupSonido->isVisible()) {
        unsetCursor();
        return;
    }

    bool nuevoHover = obtenerRectBocina().contains(event->pos());
    if (nuevoHover) setCursor(Qt::PointingHandCursor);
    else unsetCursor();

    if (nuevoHover != hoverBocina) {
        hoverBocina = nuevoHover;
        update();
    }
}

void VentanaLogin::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || popupSonido->isVisible()) {
        return;
    }

    if (obtenerRectBocina().contains(event->pos())) {
        audio->reproducirClic();
        popupSonido->abrir();
    }
}

void VentanaLogin::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        if (popupSonido->isVisible()) popupSonido->hide();
        else QApplication::quit();
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void VentanaLogin::alternarVerPassword() {
    audio->reproducirClic();
    passwordVisible = !passwordVisible;
    if (passwordVisible) {
        txtPassword->setEchoMode(QLineEdit::Normal);
        btnVerPassword->setText("Ocultar");
    } else {
        txtPassword->setEchoMode(QLineEdit::Password);
        btnVerPassword->setText("Ver");
    }
}

void VentanaLogin::intentarLogin() {
    audio->reproducirClic();
    QString user = txtUsuario->text().trimmed();
    QString pass = txtPassword->text();

    if (user.isEmpty() || pass.isEmpty()) {
        lblMensaje->setText("Completa usuario y contrasena.");
        return;
    }

    if (gestorCuentas->iniciarSesion(user.toStdString(), pass.toStdString())) {
        lblMensaje->setText("");
        abrirMenuPrincipal();
    } else {
        lblMensaje->setText("Usuario o contrasena incorrectos.");
    }
}

void VentanaLogin::intentarRegistro() {
    audio->reproducirClic();
    QString user = txtUsuario->text().trimmed();
    QString pass = txtPassword->text();

    if (user.isEmpty() || pass.isEmpty()) {
        lblMensaje->setText("Escribe un usuario y contrasena para registrarte.");
        return;
    }

    if (gestorCuentas->registrarCuenta(user.toStdString(), pass.toStdString())) {
        lblMensaje->setText("");
        abrirMenuPrincipal();
    } else {
        lblMensaje->setText("Ese usuario ya existe o usa el simbolo |.");
    }
}

void VentanaLogin::abrirMenuPrincipal() {
    if (ventanaMenu != nullptr) {
        delete ventanaMenu;
        ventanaMenu = nullptr;
    }

    ventanaMenu = new VentanaMenu(gestorCuentas, audio);
    connect(ventanaMenu, &VentanaMenu::cerrarSesionSolicitado, this, [this]() {
        gestorCuentas->cerrarSesion();
        txtPassword->clear();
        lblMensaje->setText("");
        this->update();
        this->showFullScreen();
    });

    this->hide();
    ventanaMenu->showFullScreen();
}