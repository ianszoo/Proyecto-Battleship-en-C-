#ifndef NAVES_H
#define NAVES_H

class Naves{
private:
    char nombre[20];
    int tamano;
    int impactos;
    bool horizontal;
    int fila, col;

public:
    Naves();
    Naves(const char* nombre, int tamano);
    virtual ~Naves();

    void colocar(int fila, int col, bool horizontal);
    void rotar();
    void recibirImpacto();
    bool estaHundida() const;
    bool estaColocada() const;
    void reiniciar();
    int getTamano() const;
    int getImpactos() const;
    int getFila() const;
    int getCol() const;
    bool esHorizontal() const;
    const char* getNombre() const;

    virtual int getPuntosHundimiento() const;
    virtual const char* getTipoClase() const;
};

class Portaaviones : public Naves{
public:
    Portaaviones();
    int getPuntosHundimiento() const override;
    const char* getTipoClase() const override;
};

class Acorazado : public Naves{
public:
    Acorazado();
    int getPuntosHundimiento() const override;
    const char* getTipoClase() const override;
};

class Crucero : public Naves{
public:
    Crucero(const char* nombre="Crucero");
    int getPuntosHundimiento() const override;
    const char* getTipoClase() const override;
};

class Submarino : public Naves{
public:
    Submarino();
    int getPuntosHundimiento() const override;
    const char* getTipoClase() const override;
};

class Destructor : public Naves{
public:
    Destructor(const char* nombre="Destructor");
    int getPuntosHundimiento() const override;
    const char* getTipoClase() const override;
};

#endif //NAVES_H