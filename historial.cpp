#include "historial.h"
#include <cstring>
#include <sstream>
using namespace std;

Historial::Historial():cabeza(nullptr),cola(nullptr),cantidad(0){
}

Historial::~Historial(){
    limpiar();
}

void Historial::agregar(int turno, const char* atacante, int fila, int col, int resultado){
    RegistroDisparo reg;
    reg.turno=turno;
    reg.fila=fila;
    reg.col=col;
    reg.resultado=resultado;

    if(atacante!=nullptr){
        std::strncpy(reg.atacante,atacante,15);
        reg.atacante[15]='\0';
    }else{
        std::strcpy(reg.atacante,"Jugador");
    }

    NodoHistorial* nuevo=new NodoHistorial(reg);
    if(cabeza==nullptr){
        cabeza=nuevo;
        cola=nuevo;
    }else{
        cola->siguiente=nuevo;
        cola=nuevo;
    }
    cantidad++;
}

void Historial::limpiar(){
    NodoHistorial* actual=cabeza;
    while(actual!=nullptr){
        NodoHistorial* temp=actual;
        actual=actual->siguiente;
        delete temp;
    }
    cabeza=nullptr;
    cola=nullptr;
    cantidad=0;
}

int Historial::getCantidad() const{
    return cantidad;
}

string Historial::obtenerTexto(int maxRegistros) const{
    if(cabeza==nullptr){
        return "Aun no hay disparos registrados en esta partida.";
    }

    int omitir=(cantidad>maxRegistros) ? (cantidad-maxRegistros):0;
    NodoHistorial* actual=cabeza;
    int indice=0;

    ostringstream ss;
    while(actual!=nullptr){
        if(indice>=omitir){
            RegistroDisparo d=actual->dato;
            const char* resTxt="Agua";
            if(d.resultado==1) resTxt="Impacto";
            else if(d.resultado==2) resTxt="Hundido";
            else if(d.resultado==3) resTxt="Mina 3x3";

            char letraFila='A'+d.fila;
            ss<<"#"<<d.turno<<" ["<<d.atacante<<"] "<<letraFila<<(d.col+1)<<" -> "<<resTxt<<"\n";
        }
        actual=actual->siguiente;
        indice++;
    }
    return ss.str();
}