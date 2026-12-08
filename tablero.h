#ifndef TABLERO_H
#define TABLERO_H
#include "naves.h"
#include "utilidadesmemoria.h"

struct Casilla{
    char estado;
    int idBarco;
    bool hayMina;
    bool revelada;
    bool minaDetonada;
    int turnosRevelada;
    int frameAnimacion;
};

class Tablero{
private:
    Casilla** celdas;
    int n;
    Naves** flota;
    int cantidadNaves;
    int maxNaves;
    Naves* ultimoBarcoHundido;

public:
    Tablero(int n, int maxNaves);
    ~Tablero();

    static int tamanoPorNivel(int nivel);
    static int maxNavesPorNivel(int nivel);
    static Naves* crearNavePorNombre(const char* nombre, int tam);

    void inicializar();
    void cargarFlotaNivel(int nivel);
    bool coordenadaValida(int fila, int col) const;
    int getN() const;
    int getCantidadNaves() const;
    Naves* getNave(int indice) const;
    Naves* getUltimoBarcoHundido() const;
    char getEstado(int fila, int col) const;
    int getIdBarco(int fila, int col) const;
    bool tieneMina(int fila, int col) const;
    bool estaMinaDetonada(int fila, int col) const;
    int getTurnosRevelada(int fila, int col) const;
    int getFrameAnimacion(int fila, int col) const;
    bool casillaHundida(int fila, int col) const;
    bool estaRevelada(int fila, int col) const;
    void cargarEstadoCasilla(int fila, int col, char estado, int idBarco, bool hayMina, bool revelada, bool minaDetonada=false, int turnosRevelada=-1);
    bool agregarNave(Naves* nave);
    bool validarNave(int fila, int col, int tam, bool horizontal) const;
    bool colocarNave(int idNave, int fila, int col, bool horizontal);
    void colocarFlotaAleatoria();
    void colocarMinas(int cantidad);
    int disparar(int fila, int col);
    bool avanzarAnimaciones();
    bool flotaDestruida() const;
    int navesActivas() const;
    void revelarZona3x3(int fila, int col, int duracionTurnos=2);
    void decrementarRevelaciones();
};

#endif //TABLERO_H