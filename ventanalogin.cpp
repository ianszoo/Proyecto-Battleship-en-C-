#include "ventanalogin.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>

VentanaLogin::VentanaLogin(QWidget* parent)
    : VentanaBase(parent),
    gestorCuentas(new GestorCuentas("cuentas.txt")),
    ventanaMenu(nullptr),
    passwordVisible(false){

    setWindowTitle("Battleship - Iniciar Sesion");
    imgFondo=PopupSonido::cargarImagen("fondo_login");

    cajaLogin=new QWidget(this);
    if(imgFondo.isNull()) cajaLogin->setStyleSheet("background-color: #5c3317; border: 4px solid #e5a93c; border-radius: 10px;");
    else cajaLogin->setStyleSheet("background: transparent;");

    QVBoxLayout* layoutCaja=new QVBoxLayout(cajaLogin);
    layoutCaja->setContentsMargins(28,18,28,14);
    layoutCaja->setSpacing(6);

    QString estiloLabel="color: #fff2cc; font-weight: bold; font-size: 15px; background: transparent;";
    QString estiloInput="QLineEdit{ background-color: #2b1709; color: white; border: 2px solid #e5a93c; border-radius: 6px; padding: 6px 10px; font-size: 14px; }";
    QString estiloBoton="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 7px 14px; font-size: 13px; }";

    QLabel* lblUser=new QLabel("Usuario:",cajaLogin);
    lblUser->setStyleSheet(estiloLabel);
    txtUsuario=new QLineEdit(cajaLogin);
    txtUsuario->setPlaceholderText("Ingresa tu nombre de comandante");
    txtUsuario->setStyleSheet(estiloInput);

    QLabel* lblPass=new QLabel("Contrasena:",cajaLogin);
    lblPass->setStyleSheet(estiloLabel);

    QHBoxLayout* filaPass=new QHBoxLayout();
    txtPassword=new QLineEdit(cajaLogin);
    txtPassword->setPlaceholderText("Ingresa tu contrasena");
    txtPassword->setEchoMode(QLineEdit::Password);
    txtPassword->setStyleSheet(estiloInput);

    btnVerPassword=new QPushButton("Ver",cajaLogin);
    btnVerPassword->setFixedWidth(82);
    btnVerPassword->setStyleSheet(estiloBoton);

    filaPass->addWidget(txtPassword);
    filaPass->addWidget(btnVerPassword);

    lblMensaje=new QLabel("",cajaLogin);
    lblMensaje->setAlignment(Qt::AlignCenter);
    lblMensaje->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 13px; background: transparent;");

    QHBoxLayout* filaBotones=new QHBoxLayout();
    btnIngresar=new QPushButton("INICIAR SESION",cajaLogin);
    btnRegistrar=new QPushButton("CREAR CUENTA",cajaLogin);
    btnIngresar->setStyleSheet(estiloBoton);
    btnRegistrar->setStyleSheet(estiloBoton);
    filaBotones->addWidget(btnIngresar);
    filaBotones->addWidget(btnRegistrar);

    QLabel* lblDemo=new QLabel("Cuentas demo (clave 1234): cadete | teniente | almirante | corsario",cajaLogin);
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

    btnSalirApp=new QPushButton("Salir",this);
    btnSalirApp->setStyleSheet(estiloBoton);

    connect(btnSalirApp,&QPushButton::clicked,this,&VentanaLogin::salirAplicacion);
    connect(btnVerPassword,&QPushButton::clicked,this,&VentanaLogin::alternarVerPassword);
    connect(btnIngresar,&QPushButton::clicked,this,&VentanaLogin::intentarLogin);
    connect(btnRegistrar,&QPushButton::clicked,this,&VentanaLogin::intentarRegistro);
    connect(txtPassword,&QLineEdit::returnPressed,this,&VentanaLogin::intentarLogin);

    inicializarAudioYPopup(nullptr,true);
    alRedimensionar();
}

VentanaLogin::~VentanaLogin(){
    delete ventanaMenu;
    delete gestorCuentas;
}

void VentanaLogin::alRedimensionar(){
    cajaLogin->setGeometry(obtenerRectAbsoluto(QRectF(0.290,0.462,0.420,0.403)));
    btnSalirApp->setGeometry(20,20,100,36);
}

void VentanaLogin::alPresionarEscape(){
    QApplication::quit();
}

void VentanaLogin::salirAplicacion(){
    QApplication::quit();
}

void VentanaLogin::alCerrarSesionMenu(){
    gestorCuentas->cerrarSesion();
    txtPassword->clear();
    lblMensaje->setText("");
    update();
    showFullScreen();
}

void VentanaLogin::alternarVerPassword(){
    audio->reproducirClic();
    passwordVisible=!passwordVisible;
    if(passwordVisible){
        txtPassword->setEchoMode(QLineEdit::Normal);
        btnVerPassword->setText("Ocultar");
    }else{
        txtPassword->setEchoMode(QLineEdit::Password);
        btnVerPassword->setText("Ver");
    }
}

void VentanaLogin::intentarLogin(){
    audio->reproducirClic();
    QString user=txtUsuario->text().trimmed();
    QString pass=txtPassword->text();

    if(user.isEmpty() || pass.isEmpty()){
        lblMensaje->setText("Completa usuario y contrasena.");
        return;
    }

    if(gestorCuentas->iniciarSesion(user.toStdString(),pass.toStdString())){
        lblMensaje->setText("");
        abrirMenuPrincipal();
    }else{
        lblMensaje->setText("Usuario o contrasena incorrectos.");
    }
}

void VentanaLogin::intentarRegistro(){
    audio->reproducirClic();
    QString user=txtUsuario->text().trimmed();
    QString pass=txtPassword->text();

    if(user.isEmpty() || pass.isEmpty()){
        lblMensaje->setText("Escribe un usuario y contrasena para registrarte.");
        return;
    }

    if(gestorCuentas->registrarCuenta(user.toStdString(),pass.toStdString())){
        lblMensaje->setText("");
        abrirMenuPrincipal();
    }else{
        lblMensaje->setText("Ese usuario ya existe o usa el simbolo |.");
    }
}

void VentanaLogin::abrirMenuPrincipal(){
    if(ventanaMenu!=nullptr){
        delete ventanaMenu;
        ventanaMenu=nullptr;
    }

    ventanaMenu=new VentanaMenu(gestorCuentas,audio);
    connect(ventanaMenu,&VentanaMenu::cerrarSesionSolicitado,this,&VentanaLogin::alCerrarSesionMenu);

    ventanaMenu->showFullScreen();
    hide();
}