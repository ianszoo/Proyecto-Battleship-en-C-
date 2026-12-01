#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QCloseEvent>
#include <QResizeEvent>
#include <QShowEvent>
#include <QPixmap>
#include "jugador.h"
#include "enemigo.h"
#include "escenatablero.h"
#include "gestoraudio.h"
#include "gestorcuentas.h"
#include "popupsonido.h"
#include "ranking.h"

class VentanaJuego : public QMainWindow {
    Q_OBJECT

private:
    Jugador* jugador;
    Tablero* tableroEnemigo;
    Enemigo* enemigoIA;
    GestorCuentas* cuentas;
    GestorAudio* audio;
    Ranking* ranking;
    PopupSonido* popupSonido;

    int nivelActual;
    int modoAtaque;
    bool faseCombate;
    bool turnoJugador;

    QTimer* timerTurno;
    int segundosRestantes;
    int segundosPartida;

    QPixmap imgFondoNivel;

    EscenaTablero* escenaJugador;
    EscenaTablero* escenaEnemigo;
    QGraphicsView* vistaJugador;
    QGraphicsView* vistaEnemigo;
    QWidget* panelCentro;
    QWidget* barraInferior;

    QLabel* lblNivelTitulo;
    QLabel* lblEstado;
    QLabel* lblTiempo;
    QLabel* lblEstadisticas;
    QLabel* lblFlotaEstado;
    QLabel* lblRacha;

    QPushButton* btnRotar;
    QPushButton* btnAleatorio;
    QPushButton* btnAtaqueNormal;
    QPushButton* btnAtaqueCruz;
    QPushButton* btnAtaqueSonar;
    QPushButton* btnSonido;
    QPushButton* btnGuardarSalir;
    QPushButton* btnVolver;

    int tiempoPorNivel(int nivel) const;
    void iniciarNivel(int nivel);
    bool guardarPartidaEnArchivo(const std::string& ruta) const;
    bool cargarPartidaDesdeArchivo(const std::string& ruta);
    void comenzarCombate();
    void iniciarTurnoEnemigo(const QString& mensaje);
    void actualizarEtiquetas();
    void actualizarPreviewDespliegue();
    void actualizarLayoutProporcional();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

private slots:
    void manejarClicJugador(int fila, int col);
    void manejarClicEnemigo(int fila, int col);
    void rotarBarco();
    void despliegueAleatorio();
    void guardarYSalir();
    void tickTimer();
    void procesarDisparoIA(int fila, int col);

public:
    explicit VentanaJuego(GestorCuentas* cuentas = nullptr, GestorAudio* audio = nullptr, Ranking* ranking = nullptr, int nivelInicial = 1, bool cargarGuardada = false, QWidget* parent = nullptr);
    ~VentanaJuego() override;

signals:
    void volverAlMenu();
};

#endif