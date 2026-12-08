#ifndef VENTANALOGIN_H
#define VENTANALOGIN_H

#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "ventanabase.h"
#include "gestorcuentas.h"
#include "ventanamenu.h"

class VentanaLogin : public VentanaBase{
    Q_OBJECT

private:
    GestorCuentas* gestorCuentas;
    VentanaMenu* ventanaMenu;
    bool passwordVisible;

    QWidget* cajaLogin;
    QLineEdit* txtUsuario;
    QLineEdit* txtPassword;
    QPushButton* btnVerPassword;
    QPushButton* btnIngresar;
    QPushButton* btnRegistrar;
    QPushButton* btnSalirApp;
    QLabel* lblMensaje;

    void abrirMenuPrincipal();

protected:
    void alRedimensionar() override;
    void alPresionarEscape() override;

private slots:
    void alternarVerPassword();
    void intentarLogin();
    void intentarRegistro();
    void salirAplicacion();
    void alCerrarSesionMenu();

public:
    explicit VentanaLogin(QWidget* parent=nullptr);
    ~VentanaLogin() override;
};

#endif //VENTANALOGIN_H