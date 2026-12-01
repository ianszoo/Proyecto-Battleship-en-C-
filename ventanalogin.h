#ifndef VENTANALOGIN_H
#define VENTANALOGIN_H

#include <QMainWindow>
#include <QPixmap>
#include <QRectF>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QResizeEvent>
#include <QKeyEvent>
#include "gestorcuentas.h"
#include "gestoraudio.h"
#include "popupsonido.h"
#include "ventanamenu.h"

class VentanaLogin : public QMainWindow {
    Q_OBJECT

private:
    GestorCuentas* gestorCuentas;
    GestorAudio* audio;
    VentanaMenu* ventanaMenu;
    PopupSonido* popupSonido;

    QPixmap imgFondo;
    QPixmap imgMute;
    QRectF rectBocina;
    bool hoverBocina;
    bool passwordVisible;

    QWidget* cajaLogin;
    QLineEdit* txtUsuario;
    QLineEdit* txtPassword;
    QPushButton* btnVerPassword;
    QPushButton* btnIngresar;
    QPushButton* btnRegistrar;
    QPushButton* btnSalirApp;
    QLabel* lblMensaje;

    QRect obtenerRectBocina() const;
    void abrirMenuPrincipal();
    void actualizarLayoutProporcional();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void alternarVerPassword();
    void intentarLogin();
    void intentarRegistro();

public:
    explicit VentanaLogin(QWidget* parent = nullptr);
    ~VentanaLogin() override;
};

#endif