#ifndef NIVEL_H
#define NIVEL_H

struct ConfigNivel{
    int numero;
    const char* titulo;
    const char* dificultad;
    int tamTablero;
    int cantidadBarcos;
    int tiempoDespliegue;
    int tiempoTurno;
    int recompensaDoblones;
    bool tieneMinas;
    bool tieneAtaqueEspecial;
    const char* fondoImagen;
    const char* descripcion;
    int tiempo2Estrellas;
    int punteria2Estrellas;
    int tiempo3Estrellas;
    int punteria3Estrellas;
    int maxPerdidos3Estrellas;
};

class Nivel{
public:
    Nivel();
    static ConfigNivel obtenerConfig(int numeroNivel);
    static int calcularEstrellas(int numeroNivel, int tiempoSegundos, double punteria, int barcosPerdidos);
};

#endif // NIVEL_H