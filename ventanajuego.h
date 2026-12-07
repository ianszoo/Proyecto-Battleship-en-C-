#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QGraphicsView>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QCloseEvent>
#include <QShowEvent>
#include <fstream>
#include "ventanabase.h"
#include "jugador.h"
#include "enemigo.h"
#include "escenatablero.h"
#include "gestorcuentas.h"
#include "historial.h"
#include "ranking.h"

class VentanaJuego : public VentanaBase{
    Q_OBJECT

private:
    Jugador* jugador;
    Tablero* tableroEnemigo;
    Enemigo* enemigoIA;
    Historial* historialCombate;
    GestorCuentas* cuentas;
    Ranking* ranking;

    int nivelActual;
    int modoAtaque;
    int contadorTurnos;
    int sonidoPendiente;
    bool faseCombate;
    bool turnoJugador;

    QTimer* timerTurno;
    QTimer* timerSonido;
    int segundosRestantes;
    int segundosPartida;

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
    QPushButton* btnHistorial;
    QPushButton* btnSonido;
    QPushButton* btnGuardarSalir;
    QPushButton* btnVolver;

    void iniciarNivel(int nivel);
    void prepararEscenasCombate(int nivel);
    void guardarTableroArchivo(std::ofstream& out, Tablero* tab) const;
    Tablero* cargarTableroArchivo(std::ifstream& in);
    bool guardarPartidaEnArchivo(const std::string& ruta) const;
    bool cargarPartidaDesdeArchivo(const std::string& ruta);
    void comenzarCombate();
    void iniciarTurnoEnemigo(const QString& mensaje);
    void actualizarEtiquetas();
    void actualizarPreviewDespliegue();
    void reproducirEfectoResultado(int res);

protected:
    void alRedimensionar() override;
    void showEvent(QShowEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void manejarClicJugador(int fila, int col);
    void manejarClicEnemigo(int fila, int col);
    void rotarBarco();
    void despliegueAleatorio();
    void guardarYSalir();
    void mostrarHistorial();
    void abrirSonido();
    void usarModoNormal();
    void usarModoCruz();
    void usarModoSonar();
    void reproducirSonidoPendiente();
    void tickTimer();
    void procesarDisparoIA(int fila, int col);

public:
    explicit VentanaJuego(GestorCuentas* cuentas=nullptr, GestorAudio* audioExterno=nullptr, Ranking* ranking=nullptr, int nivelInicial=1, bool cargarGuardada=false, QWidget* parent=nullptr);
    ~VentanaJuego() override;

signals:
    void volverAlMenu();
};

#endif