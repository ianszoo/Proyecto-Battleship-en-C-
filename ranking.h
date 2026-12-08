#ifndef RANKING_H
#define RANKING_H
#include <string>
#include "jugador.h"

struct RegistroRanking{
    std::string nombre;
    int puntaje;
    double punteria;
    int barcosHundidos;
    int nivel;
    double mejorTiempo;
};

class Ranking{
private:
    RegistroRanking* registros;
    int cantidad;
    int capacidadMax;
    std::string rutaArchivo;

public:
    Ranking(int capacidadMax=10, std::string rutaArchivo="ranking.txt");
    ~Ranking();

    void ordenar(int tam);
    bool entrarAlRanking(int puntaje) const;
    bool agregarRegistro(const Jugador &jugador, double tiempoVictoria=0.0);
    bool agregarRegistro(std::string nombre, int puntaje, double punteria, int barcosHundidos, int nivel, double mejorTiempo=0.0);
    void limpiar();

    bool guardar() const;
    bool cargar();

    int getCantidad() const;
    RegistroRanking getRegistro(int indice) const;
    int getMejorPuntaje() const;
    int buscarPosicion(const std::string &nombre) const;
};

#endif //RANKING_H