#include "ranking.h"
#include <fstream>

Ranking::Ranking(int capacidadMax, string rutaArchivo) {
    this->capacidadMax=(capacidadMax>0) ? capacidadMax:10;
    this->rutaArchivo=rutaArchivo;
    this->cantidad=0;
    this->registros=new RegistroRanking[this->capacidadMax];
}

void Ranking::ordenar(int tam){
    for(int i=0; i<tam-1; i++){
        for(int j=0; j<tam-i; j++){
            if((registros+j)->puntaje>(registros+j+1)->puntaje){
                RegistroRanking temp=*(registros+j);
                *(registros+j)=*(registros+j+1);
                *(registros+j+1)=temp;
            }
        }
    }
}

bool Ranking::entrarAlRanking(int puntaje){
    int puntajeMin;
    if(puntaje>puntajeMin){
    return true;
    }
    return false;
}