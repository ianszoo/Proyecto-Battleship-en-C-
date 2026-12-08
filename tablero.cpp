#include "tablero.h"
#include <cstdlib>
#include <cstring>
using namespace std;

Tablero::Tablero(int n, int maxNaves){
    this->n=n;
    this->maxNaves=maxNaves;
    cantidadNaves=0;
    ultimoBarcoHundido=nullptr;

    Casilla vacia={'~',-1,false,false,false,0,2};
    celdas=crearMatriz2D<Casilla>(n,n,vacia);

    flota=new Naves*[maxNaves];
    for(int i=0; i<maxNaves; i++){
        flota[i]=nullptr;
    }
}

Tablero::~Tablero(){
    liberarMatriz2D(celdas,n);
    for(int i=0; i<cantidadNaves; i++){
        delete flota[i];
    }
    delete[] flota;
    flota=nullptr;
    ultimoBarcoHundido=nullptr;
}

int Tablero::tamanoPorNivel(int nivel){
    if(nivel==1){
        return 8;
    }
    if(nivel==2){
        return 10;
    }
    return 14;
}

int Tablero::maxNavesPorNivel(int nivel){
    if(nivel==1){
        return 3;
    }
    if(nivel==2){
        return 5;
    }
    return 7;
}

Naves* Tablero::crearNavePorNombre(const char* nombre, int tam){
    if(nombre!=nullptr){
        if(std::strstr(nombre,"Portaaviones")!=nullptr){
            return new Portaaviones();
        }
        if(std::strstr(nombre,"Acorazado")!=nullptr){
            return new Acorazado();
        }
        if(std::strstr(nombre,"Submarino")!=nullptr){
            return new Submarino();
        }
        if(std::strstr(nombre,"Crucero")!=nullptr){
            return new Crucero(nombre);
        }
        if(std::strstr(nombre,"Destructor")!=nullptr){
            return new Destructor(nombre);
        }
    }
    return new Naves(nombre,tam);
}

void Tablero::inicializar(){
    ultimoBarcoHundido=nullptr;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            celdas[i][j].estado='~';
            celdas[i][j].idBarco=-1;
            celdas[i][j].hayMina=false;
            celdas[i][j].revelada=false;
            celdas[i][j].minaDetonada=false;
            celdas[i][j].turnosRevelada=0;
            celdas[i][j].frameAnimacion=2;
        }
    }
    for(int i=0; i<cantidadNaves; i++){
        if(flota[i]!=nullptr){
            flota[i]->reiniciar();
        }
    }
}

void Tablero::cargarFlotaNivel(int nivel){
    if(cantidadNaves>0){
        return;
    }

    if(nivel==1){
        agregarNave(new Crucero());
        agregarNave(new Submarino());
        agregarNave(new Destructor());
    }else if(nivel==2){
        agregarNave(new Portaaviones());
        agregarNave(new Acorazado());
        agregarNave(new Crucero());
        agregarNave(new Submarino());
        agregarNave(new Destructor());
    }else{
        agregarNave(new Portaaviones());
        agregarNave(new Acorazado());
        agregarNave(new Crucero("Crucero 1"));
        agregarNave(new Crucero("Crucero 2"));
        agregarNave(new Submarino());
        agregarNave(new Destructor("Destructor 1"));
        agregarNave(new Destructor("Destructor 2"));
    }
}

bool Tablero::coordenadaValida(int fila, int col) const{
    return (fila>=0 && fila<n && col>=0 && col<n);
}

int Tablero::getN() const{
    return n;
}

int Tablero::getCantidadNaves() const{
    return cantidadNaves;
}

Naves* Tablero::getNave(int indice) const{
    if(indice<0 || indice>=cantidadNaves){
        return nullptr;
    }
    return *(flota+indice);
}

Naves* Tablero::getUltimoBarcoHundido() const{
    return ultimoBarcoHundido;
}

char Tablero::getEstado(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return '?';
    }
    return celdas[fila][col].estado;
}

int Tablero::getIdBarco(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return -1;
    }
    return celdas[fila][col].idBarco;
}

bool Tablero::tieneMina(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return false;
    }
    return celdas[fila][col].hayMina;
}

bool Tablero::estaMinaDetonada(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return false;
    }
    return celdas[fila][col].minaDetonada;
}

int Tablero::getTurnosRevelada(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return 0;
    }
    return celdas[fila][col].turnosRevelada;
}

int Tablero::getFrameAnimacion(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return 2;
    }
    return celdas[fila][col].frameAnimacion;
}

bool Tablero::casillaHundida(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return false;
    }
    int id=celdas[fila][col].idBarco;
    if(id<0 || id>=cantidadNaves){
        return false;
    }
    return (*(flota+id))->estaHundida();
}

bool Tablero::estaRevelada(int fila, int col) const{
    if(!coordenadaValida(fila,col)){
        return false;
    }
    return celdas[fila][col].revelada;
}

void Tablero::cargarEstadoCasilla(int fila, int col, char estado, int idBarco, bool hayMina, bool revelada, bool minaDetonada, int turnosRevelada){
    if(!coordenadaValida(fila,col)){
        return;
    }
    celdas[fila][col].estado=estado;
    celdas[fila][col].idBarco=idBarco;
    celdas[fila][col].hayMina=hayMina;
    celdas[fila][col].revelada=revelada;
    celdas[fila][col].minaDetonada=minaDetonada;
    celdas[fila][col].turnosRevelada=(turnosRevelada>=0) ? turnosRevelada:(revelada ? 2:0);
    celdas[fila][col].frameAnimacion=2;
}

bool Tablero::agregarNave(Naves* nave){
    if(nave==nullptr || cantidadNaves>=maxNaves){
        return false;
    }
    *(flota+cantidadNaves)=nave;
    cantidadNaves++;
    return true;
}

bool Tablero::validarNave(int fila, int col, int tam, bool horizontal) const{
    if(!coordenadaValida(fila,col)){
        return false;
    }

    int filaFinal=horizontal ? fila:fila+tam-1;
    int colFinal=horizontal ? col+tam-1:col;
    if(!coordenadaValida(filaFinal,colFinal)){
        return false;
    }

    for(int i=0; i<tam; i++){
        int f=horizontal ? fila:fila+i;
        int c=horizontal ? col+i:col;
        Casilla* casilla=*(celdas+f)+c;
        if(casilla->estado=='B'){
            return false;
        }
    }
    return true;
}

bool Tablero::colocarNave(int idNave, int fila, int col, bool horizontal){
    if(idNave<0 || idNave>=cantidadNaves){
        return false;
    }
    Naves* nave=*(flota+idNave);

    int tam=nave->getTamano();
    if(!validarNave(fila,col,tam,horizontal)){
        return false;
    }

    for(int i=0; i<tam; i++){
        int f=horizontal ? fila:fila+i;
        int c=horizontal ? col+i:col;
        Casilla* casilla=*(celdas+f)+c;
        casilla->estado='B';
        casilla->idBarco=idNave;
    }

    nave->colocar(fila,col,horizontal);
    return true;
}

int Tablero::disparar(int fila, int col){
    if(!coordenadaValida(fila,col)){
        return -1;
    }

    Casilla* casilla=*(celdas+fila)+col;
    if(casilla->estado=='X' || casilla->estado=='O'){
        return -1;
    }

    if(casilla->estado=='~'){
        casilla->estado='O';
        casilla->frameAnimacion=0;
        if(casilla->hayMina){
            casilla->hayMina=false;
            casilla->minaDetonada=true;
            revelarZona3x3(fila,col,2);
            return 3;
        }
        return 0;
    }

    if(casilla->estado=='B'){
        casilla->estado='X';
        casilla->frameAnimacion=0;
        int id=casilla->idBarco;
        if(id>=0 && id<cantidadNaves){
            Naves* nave=*(flota+id);
            if(nave!=nullptr){
                nave->recibirImpacto();
                if(nave->estaHundida()){
                    ultimoBarcoHundido=nave;
                    return 2;
                }
            }
        }
        return 1;
    }

    return -1;
}

bool Tablero::avanzarAnimaciones(){
    bool huboCambio=false;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if((celdas[i][j].estado=='O' || celdas[i][j].estado=='X') && celdas[i][j].frameAnimacion<2){
                celdas[i][j].frameAnimacion++;
                huboCambio=true;
            }
        }
    }
    return huboCambio;
}

bool Tablero::flotaDestruida() const{
    if(cantidadNaves==0){
        return false;
    }
    for(int i=0; i<cantidadNaves; i++){
        Naves* nave=*(flota+i);
        if(nave!=nullptr && !nave->estaHundida()){
            return false;
        }
    }
    return true;
}

int Tablero::navesActivas() const{
    int activas=0;
    for(int i=0; i<cantidadNaves; i++){
        Naves* nave=*(flota+i);
        if(nave!=nullptr && !nave->estaHundida()){
            activas++;
        }
    }
    return activas;
}

void Tablero::revelarZona3x3(int fila, int col, int duracionTurnos){
    for(int i=-1; i<=1; i++){
        for(int j=-1; j<=1; j++){
            int f=fila+i;
            int c=col+j;
            if(coordenadaValida(f,c)){
                Casilla* casilla=*(celdas+f)+c;
                casilla->revelada=true;
                if(casilla->turnosRevelada<duracionTurnos){
                    casilla->turnosRevelada=duracionTurnos;
                }
            }
        }
    }
}

void Tablero::decrementarRevelaciones(){
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            Casilla* casilla=*(celdas+i)+j;
            if(casilla->revelada && casilla->turnosRevelada>0){
                casilla->turnosRevelada--;
                if(casilla->turnosRevelada<=0){
                    casilla->revelada=false;
                }
            }
        }
    }
}

void Tablero::colocarFlotaAleatoria(){
    bool completado=false;
    int reintentos=0;

    while(!completado && reintentos<20){
        inicializar();
        completado=true;

        for(int i=0; i<cantidadNaves; i++){
            Naves* nave=*(flota+i);
            if(nave==nullptr){
                continue;
            }

            bool colocada=false;
            int intentos=0;
            while(!colocada && intentos<250){
                int fila=rand()%n;
                int col=rand()%n;
                bool horizontal=(rand()%2==0);
                if(colocarNave(i,fila,col,horizontal)){
                    colocada=true;
                }
                intentos++;
            }

            if(!colocada){
                completado=false;
                break;
            }
        }
        reintentos++;
    }
}

void Tablero::colocarMinas(int cantidad){
    if(cantidad<=0){
        return;
    }

    int disponibles=0;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            Casilla* casilla=*(celdas+i)+j;
            if(casilla->estado=='~' && !casilla->hayMina){
                disponibles++;
            }
        }
    }

    int porColocar=(cantidad<disponibles) ? cantidad:disponibles;
    int colocadas=0;

    while(colocadas<porColocar){
        int fila=rand()%n;
        int col=rand()%n;
        Casilla* casilla=*(celdas+fila)+col;

        if(casilla->estado=='~' && !casilla->hayMina){
            casilla->hayMina=true;
            colocadas++;
        }
    }
}