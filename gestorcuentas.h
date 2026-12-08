#ifndef GESTORCUENTAS_H
#define GESTORCUENTAS_H

#include <string>
#include "ranking.h"

struct CuentaUsuario {
    std::string nombre;
    std::string password;
    int nivelDesbloqueado;
    int victorias;
    int derrotas;
    int mejorPuntaje;
    double mejorTiempo;
    std::string archivoPartida;
    int estrellasN1;
    int estrellasN2;
    int estrellasN3;
    int doblones;
    int trofeosMask;
};

class GestorCuentas {
private:
    CuentaUsuario* cuentas;
    int cantidad;
    int capacidad;
    int indiceActual;
    std::string rutaArchivo;

    void expandir();
    int buscarIndice(const std::string& nombre) const;
    void crearCuentasIniciales();
    void crearPartidaEjemploCorsario(const std::string& rutaPartida);

public:
    GestorCuentas(std::string rutaArchivo = "cuentas.txt");
    ~GestorCuentas();

    bool cargar();
    bool guardar() const;

    bool iniciarSesion(const std::string& nombre, const std::string& password);
    bool registrarCuenta(const std::string& nombre, const std::string& password);
    void cerrarSesion();

    CuentaUsuario* getUsuarioActual();
    bool haySesionActiva() const;
    bool tienePartidaGuardada() const;
    std::string getRutaPartidaUsuario() const;
    void asignarPartidaGuardada(const std::string& ruta);
    void limpiarPartidaGuardada();

    void actualizarDespuesDePartida(int nivelJugado, bool gano, int puntaje, double tiempoSegundos,
                                    int estrellasGanadas = 0, int doblonesGanados = 0);

    int getEstrellasNivel(int nivel) const;
    int getTotalEstrellas() const;
    int getDoblones() const;
    std::string getRangoActual() const;
    bool tieneTrofeo(int idTrofeo) const;
    bool comprarTrofeo(int idTrofeo, int costo);
    int getCantidadTrofeos() const;
};

#endif