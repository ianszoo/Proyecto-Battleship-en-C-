#ifndef NIVEL_H
#define NIVEL_H

struct ConfigNivel {
    int numero;
    const char* titulo;
    const char* dificultad;
    int tamTablero;
    int cantidadBarcos;
    int tiempoTurno;
    bool tieneMinas;
    bool tieneAtaqueEspecial;
    const char* fondoImagen;
    const char* descripcion;
};

class Nivel {
public:
    Nivel();
    static ConfigNivel obtenerConfig(int numeroNivel);
};

#endif // NIVEL_H