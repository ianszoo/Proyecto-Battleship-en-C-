#ifndef HISTORIAL_H
#define HISTORIAL_H

#include <string>

struct RegistroDisparo{
    int turno;
    char atacante[16];
    int fila;
    int col;
    int resultado;
};

struct NodoHistorial{
    RegistroDisparo dato;
    NodoHistorial* siguiente;

    NodoHistorial(RegistroDisparo d) : dato(d), siguiente(nullptr){}
};

class Historial{
private:
    NodoHistorial* cabeza;
    NodoHistorial* cola;
    int cantidad;

public:
    Historial();
    ~Historial();

    void agregar(int turno, const char* atacante, int fila, int col, int resultado);
    void limpiar();
    int getCantidad() const;
    std::string obtenerTexto(int maxRegistros=18) const;
};

#endif //HISTORIAL_H