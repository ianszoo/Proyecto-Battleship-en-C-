#ifndef UTILIDADESMEMORIA_H
#define UTILIDADESMEMORIA_H

template <typename T>
T** crearMatriz2D(int filas, int cols, T valorInicial){
    T** matriz=new T*[filas];
    for(int i=0; i<filas; i++){
        matriz[i]=new T[cols];
        for(int j=0; j<cols; j++){
            matriz[i][j]=valorInicial;
        }
    }
    return matriz;
}

template <typename T>
void liberarMatriz2D(T**& matriz, int filas){
    if(matriz!=nullptr){
        for(int i=0; i<filas; i++){
            delete[] matriz[i];
            matriz[i]=nullptr;
        }
        delete[] matriz;
        matriz=nullptr;
    }
}

#endif //UTILIDADESMEMORIA_H