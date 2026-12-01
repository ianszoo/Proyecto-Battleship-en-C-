#include "ranking.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

Ranking::Ranking(int capacidadMax, string rutaArchivo){
    this->capacidadMax=(capacidadMax>0) ? capacidadMax:10;
    this->rutaArchivo=rutaArchivo;
    this->cantidad=0;
    this->registros=new RegistroRanking[this->capacidadMax];
    cargar();
}

Ranking::~Ranking(){
    if(registros!=nullptr){
        delete[] registros;
        registros=nullptr;
    }
}

void Ranking::ordenar(int tam){
    if(registros==nullptr || tam<=1){
        return;
    }
    for(int i=0; i<tam-1; i++){
        for(int j=0; j<tam-i-1; j++){
            bool cambiar=false;
            if((registros+j)->puntaje<(registros+j+1)->puntaje){
                cambiar=true;
            }else if((registros+j)->puntaje==(registros+j+1)->puntaje &&
                       (registros+j)->punteria<(registros+j+1)->punteria){
                cambiar=true;
            }
            if(cambiar){
                RegistroRanking temp=*(registros+j);
                *(registros+j)=*(registros+j+1);
                *(registros+j+1)=temp;
            }
        }
    }
}

bool Ranking::entrarAlRanking(int puntaje) const{
    if(registros==nullptr){
        return false;
    }
    if(cantidad<capacidadMax){
        return true;
    }
    int puntajeMin=(registros+cantidad-1)->puntaje;
    return (puntaje>puntajeMin);
}

bool Ranking::agregarRegistro(const Jugador &jugador, double tiempoVictoria){
    return agregarRegistro(jugador.getNombre(),
                           jugador.getPuntaje(),
                           jugador.getPorcentajePunteria(),
                           jugador.getBarcosHundidos(),
                           jugador.getNivelActual(),
                           tiempoVictoria);
}

bool Ranking::agregarRegistro(string nombre, int puntaje, double punteria, int barcosHundidos, int nivel, double mejorTiempo){
    if(registros==nullptr || !entrarAlRanking(puntaje)){
        return false;
    }

    RegistroRanking nuevo;
    nuevo.nombre=nombre.empty() ? "Lider":nombre;
    nuevo.puntaje=puntaje;
    nuevo.punteria=punteria;
    nuevo.barcosHundidos=barcosHundidos;
    nuevo.nivel=nivel;
    nuevo.mejorTiempo=mejorTiempo;

    if(cantidad<capacidadMax){
        *(registros+cantidad)=nuevo;
        cantidad++;
    }else{
        *(registros+capacidadMax-1)=nuevo;
    }

    ordenar(cantidad);
    guardar();
    return true;
}

void Ranking::limpiar(){
    cantidad=0;
    guardar();
}

bool Ranking::guardar() const{
    ofstream archivo(rutaArchivo.c_str(),ios::trunc);
    if(!archivo.is_open()){
        return false;
    }
    for(int i=0; i<cantidad; i++){
        RegistroRanking r=*(registros+i);
        archivo<<r.nombre<<"|"<<r.puntaje<<"|"<<r.punteria<<"|"<<r.barcosHundidos<<"|"<<r.nivel<<"|"<<r.mejorTiempo<<"\n";
    }
    archivo.close();
    return true;
}

bool Ranking::cargar(){
    ifstream archivo(rutaArchivo.c_str());
    if(!archivo.is_open()){
        return false;
    }

    cantidad=0;
    string linea;
    while(getline(archivo,linea) && cantidad<capacidadMax){
        if(linea.empty()){
            continue;
        }
        stringstream ss(linea);
        string campo;
        RegistroRanking r;

        if(!getline(ss,r.nombre,'|')) continue;
        if(!getline(ss,campo,'|')) continue;
        r.puntaje=atoi(campo.c_str());
        if(!getline(ss,campo,'|')) continue;
        r.punteria=atof(campo.c_str());
        if(!getline(ss,campo,'|')) continue;
        r.barcosHundidos=atoi(campo.c_str());
        if(!getline(ss,campo,'|')) continue;
        r.nivel=atoi(campo.c_str());
        if(getline(ss,campo,'|')){
            r.mejorTiempo=atof(campo.c_str());
        }else{
            r.mejorTiempo=0.0;
        }

        *(registros+cantidad)=r;
        cantidad++;
    }

    archivo.close();
    ordenar(cantidad);
    return true;
}

int Ranking::getCantidad() const{
    return cantidad;
}

RegistroRanking Ranking::getRegistro(int indice) const{
    if(registros==nullptr || indice<0 || indice>=cantidad){
        return {"",0,0.0,0,1,0.0};
    }
    return *(registros+indice);
}

int Ranking::getMejorPuntaje() const{
    if(registros==nullptr || cantidad==0){
        return 0;
    }
    return registros->puntaje;
}

int Ranking::buscarPosicion(const string &nombre) const{
    for(int i=0; i<cantidad; i++){
        if((registros+i)->nombre==nombre){
            return i;
        }
    }
    return -1;
}