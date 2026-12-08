#include "gestorcuentas.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;

GestorCuentas::GestorCuentas(string rutaArchivo) {
    this->rutaArchivo = rutaArchivo;
    this->capacidad = 10;
    this->cantidad = 0;
    this->indiceActual = -1;
    this->cuentas = new CuentaUsuario[this->capacidad];

    if (!cargar() || cantidad == 0) {
        crearCuentasIniciales();
    }
}

GestorCuentas::~GestorCuentas() {
    if (cuentas != nullptr) {
        delete[] cuentas;
        cuentas = nullptr;
    }
}

void GestorCuentas::expandir() {
    int nuevaCap = capacidad * 2;
    CuentaUsuario* nuevoArreglo = new CuentaUsuario[nuevaCap];
    for (int i = 0; i < cantidad; i++) {
        *(nuevoArreglo + i) = *(cuentas + i);
    }
    delete[] cuentas;
    cuentas = nuevoArreglo;
    capacidad = nuevaCap;
}

int GestorCuentas::buscarIndice(const string& nombre) const {
    for (int i = 0; i < cantidad; i++) {
        if ((cuentas + i)->nombre == nombre) {
            return i;
        }
    }
    return -1;
}

bool GestorCuentas::cargar() {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return false;

    cantidad = 0;
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string campo;
        CuentaUsuario c;

        if (!getline(ss, c.nombre, '|')) continue;
        if (!getline(ss, c.password, '|')) continue;
        if (!getline(ss, campo, '|')) continue; c.nivelDesbloqueado = atoi(campo.c_str());
        if (!getline(ss, campo, '|')) continue; c.victorias = atoi(campo.c_str());
        if (!getline(ss, campo, '|')) continue; c.derrotas = atoi(campo.c_str());
        if (!getline(ss, campo, '|')) continue; c.mejorPuntaje = atoi(campo.c_str());
        if (!getline(ss, campo, '|')) continue; c.mejorTiempo = atof(campo.c_str());
        if (!getline(ss, c.archivoPartida, '|')) c.archivoPartida = "";

        c.estrellasN1 = getline(ss, campo, '|') ? atoi(campo.c_str()) : 0;
        c.estrellasN2 = getline(ss, campo, '|') ? atoi(campo.c_str()) : 0;
        c.estrellasN3 = getline(ss, campo, '|') ? atoi(campo.c_str()) : 0;
        c.doblones    = getline(ss, campo, '|') ? atoi(campo.c_str()) : 0;
        c.trofeosMask = getline(ss, campo, '|') ? atoi(campo.c_str()) : 0;

        if (cantidad >= capacidad) expandir();
        *(cuentas + cantidad) = c;
        cantidad++;
    }

    archivo.close();
    return true;
}

bool GestorCuentas::guardar() const {
    ofstream archivo(rutaArchivo.c_str(), ios::trunc);
    if (!archivo.is_open()) return false;

    for (int i = 0; i < cantidad; i++) {
        CuentaUsuario c = *(cuentas + i);
        archivo << c.nombre << "|" << c.password << "|" << c.nivelDesbloqueado << "|"
                << c.victorias << "|" << c.derrotas << "|" << c.mejorPuntaje << "|"
                << c.mejorTiempo << "|" << c.archivoPartida << "|"
                << c.estrellasN1 << "|" << c.estrellasN2 << "|" << c.estrellasN3 << "|"
                << c.doblones << "|" << c.trofeosMask << "\n";
    }

    archivo.close();
    return true;
}

void GestorCuentas::crearCuentasIniciales() {
    cantidad = 0;

    CuentaUsuario c1 = {"cadete",    "1234", 1, 0, 0, 0,    0.0,  "",                    0, 0, 0, 0,    0};
    CuentaUsuario c2 = {"teniente",  "1234", 2, 2, 1, 1450, 74.0, "",                    3, 1, 0, 420,  1};
    CuentaUsuario c3 = {"almirante", "1234", 3, 6, 1, 2650, 58.0, "",                    3, 3, 2, 1100, 7};
    CuentaUsuario c4 = {"corsario",  "1234", 2, 1, 0, 900,  85.0, "partida_corsario.txt",2, 0, 0, 260,  0};

    *(cuentas + cantidad++) = c1;
    *(cuentas + cantidad++) = c2;
    *(cuentas + cantidad++) = c3;
    *(cuentas + cantidad++) = c4;

    guardar();
    crearPartidaEjemploCorsario("partida_corsario.txt");

    ifstream checkRank("ranking.txt");
    if (!checkRank.is_open()) {
        Ranking r(10, "ranking.txt");
        r.agregarRegistro("almirante", 2650, 78.5, 7, 3, 58.0);
        r.agregarRegistro("teniente", 1450, 62.0, 5, 2, 74.0);
        r.agregarRegistro("corsario", 900, 55.0, 3, 1, 85.0);
    } else {
        checkRank.close();
    }
}

void GestorCuentas::crearPartidaEjemploCorsario(const string& rutaPartida) {
    ifstream existe(rutaPartida.c_str());
    if (existe.is_open()) { existe.close(); return; }

    ofstream out(rutaPartida.c_str(), ios::trunc);
    if (!out.is_open()) return;

    out << "2 42\n";
    out << "7 4 1 650 2 0\n";
    out << "10 5 5\n";
    out << "Portaaviones|5|2|1|1|1\nAcorazado|4|0|0|4|0\nCrucero|3|0|1|6|3\nSubmarino|3|0|0|3|7\nDestructor|2|0|1|8|7\n";

    for (int f = 0; f < 10; f++) {
        for (int c = 0; c < 10; c++) {
            char est = '~'; int id = -1;
            if (f == 1 && c >= 1 && c <= 5) { id = 0; est = (c == 2 || c == 3) ? 'X' : 'B'; }
            else if (c == 0 && f >= 4 && f <= 7) { id = 1; est = 'B'; }
            else if (f == 6 && c >= 3 && c <= 5) { id = 2; est = 'B'; }
            else if (c == 7 && f >= 3 && f <= 5) { id = 3; est = 'B'; }
            else if (f == 8 && (c == 7 || c == 8)) { id = 4; est = 'B'; }
            else if ((f == 0 && c == 0) || (f == 2 && c == 4) || (f == 5 && c == 2) || (f == 7 && c == 5)) est = 'O';
            out << est << " " << id << " 0 0\n";
        }
    }

    out << "10 5 5\n";
    out << "Portaaviones|5|0|1|0|2\nAcorazado|4|0|0|2|8\nCrucero|3|2|1|5|1\nSubmarino|3|0|1|7|4\nDestructor|2|2|1|3|4\n";

    for (int f = 0; f < 10; f++) {
        for (int c = 0; c < 10; c++) {
            char est = '~'; int id = -1; int mina = 0;
            if (f == 0 && c >= 2 && c <= 6) { id = 0; est = 'B'; }
            else if (c == 8 && f >= 2 && f <= 5) { id = 1; est = 'B'; }
            else if (f == 5 && c >= 1 && c <= 3) { id = 2; est = (c == 1 || c == 2) ? 'X' : 'B'; }
            else if (f == 7 && c >= 4 && c <= 6) { id = 3; est = 'B'; }
            else if (c == 4 && (f == 3 || f == 4)) { id = 4; est = 'X'; }
            else if ((f == 1 && c == 1) || (f == 3 && c == 2) || (f == 8 && c == 6)) est = 'O';
            if ((f == 2 && c == 2) || (f == 6 && c == 7) || (f == 8 && c == 1)) mina = 1;
            out << est << " " << id << " " << mina << " 0\n";
        }
    }
    out.close();
}

bool GestorCuentas::iniciarSesion(const string& nombre, const string& password) {
    int idx = buscarIndice(nombre);
    if (idx == -1 || (cuentas + idx)->password != password) return false;
    indiceActual = idx;
    return true;
}

bool GestorCuentas::registrarCuenta(const string& nombre, const string& password) {
    if (nombre.empty() || password.empty()) return false;
    if (nombre.find('|') != string::npos || password.find('|') != string::npos) return false;
    if (buscarIndice(nombre) != -1) return false;
    if (cantidad >= capacidad) expandir();

    CuentaUsuario nueva = {nombre, password, 1, 0, 0, 0, 0.0, "", 0, 0, 0, 0, 0};
    *(cuentas + cantidad) = nueva;
    indiceActual = cantidad;
    cantidad++;
    guardar();
    return true;
}

void GestorCuentas::cerrarSesion() { indiceActual = -1; }

CuentaUsuario* GestorCuentas::getUsuarioActual() {
    if (indiceActual < 0 || indiceActual >= cantidad) return nullptr;
    return (cuentas + indiceActual);
}

bool GestorCuentas::haySesionActiva() const { return (indiceActual >= 0 && indiceActual < cantidad); }

bool GestorCuentas::tienePartidaGuardada() const {
    if (!haySesionActiva()) return false;
    string ruta = (cuentas + indiceActual)->archivoPartida;
    if (ruta.empty()) return false;
    ifstream f(ruta.c_str());
    bool ok = f.is_open();
    if (ok) f.close();
    return ok;
}

string GestorCuentas::getRutaPartidaUsuario() const {
    if (!haySesionActiva()) return "";
    return "partida_" + (cuentas + indiceActual)->nombre + ".txt";
}

void GestorCuentas::asignarPartidaGuardada(const string& ruta) {
    if (!haySesionActiva()) return;
    (cuentas + indiceActual)->archivoPartida = ruta;
    guardar();
}

void GestorCuentas::limpiarPartidaGuardada() {
    if (!haySesionActiva()) return;
    (cuentas + indiceActual)->archivoPartida = "";
    guardar();
}

void GestorCuentas::actualizarDespuesDePartida(int nivelJugado, bool gano, int puntaje, double tiempoSegundos,
                                               int estrellasGanadas, int doblonesGanados) {
    if (!haySesionActiva()) return;
    CuentaUsuario* u = (cuentas + indiceActual);
    u->doblones += doblonesGanados;

    if (gano) {
        u->victorias++;
        if (nivelJugado >= u->nivelDesbloqueado && u->nivelDesbloqueado < 3) {
            u->nivelDesbloqueado = nivelJugado + 1;
        }
        if (nivelJugado == 1 && estrellasGanadas > u->estrellasN1) u->estrellasN1 = estrellasGanadas;
        if (nivelJugado == 2 && estrellasGanadas > u->estrellasN2) u->estrellasN2 = estrellasGanadas;
        if (nivelJugado == 3 && estrellasGanadas > u->estrellasN3) u->estrellasN3 = estrellasGanadas;

        if (puntaje > u->mejorPuntaje) u->mejorPuntaje = puntaje;
        if (u->mejorTiempo <= 0.0 || tiempoSegundos < u->mejorTiempo) u->mejorTiempo = tiempoSegundos;
    } else {
        u->derrotas++;
        if (puntaje > u->mejorPuntaje) u->mejorPuntaje = puntaje;
    }
    guardar();
}

int GestorCuentas::getEstrellasNivel(int nivel) const {
    if (!haySesionActiva()) return 0;
    const CuentaUsuario* u = (cuentas + indiceActual);
    if (nivel == 1) return u->estrellasN1;
    if (nivel == 2) return u->estrellasN2;
    return u->estrellasN3;
}

int GestorCuentas::getTotalEstrellas() const {
    if (!haySesionActiva()) return 0;
    const CuentaUsuario* u = (cuentas + indiceActual);
    return u->estrellasN1 + u->estrellasN2 + u->estrellasN3;
}

int GestorCuentas::getDoblones() const {
    return haySesionActiva() ? (cuentas + indiceActual)->doblones : 0;
}

string GestorCuentas::getRangoActual() const {
    if (!haySesionActiva()) return "Grumete";
    int est = getTotalEstrellas();
    int vic = (cuentas + indiceActual)->victorias;
    int score = est * 2 + vic;

    if (score >= 18) return "Almirante Supremo";
    if (score >= 12) return "Comodoro Real";
    if (score >= 7)  return "Capitan de Navio";
    if (score >= 4)  return "Corsario";
    if (score >= 1)  return "Marinero";
    return "Grumete";
}

bool GestorCuentas::tieneTrofeo(int idTrofeo) const {
    if (!haySesionActiva() || idTrofeo < 0 || idTrofeo > 3) return false;
    return ((cuentas + indiceActual)->trofeosMask & (1 << idTrofeo)) != 0;
}

bool GestorCuentas::comprarTrofeo(int idTrofeo, int costo) {
    if (!haySesionActiva() || idTrofeo < 0 || idTrofeo > 3) return false;
    CuentaUsuario* u = (cuentas + indiceActual);
    if (tieneTrofeo(idTrofeo) || u->doblones < costo) return false;

    u->doblones -= costo;
    u->trofeosMask |= (1 << idTrofeo);
    guardar();
    return true;
}

int GestorCuentas::getCantidadTrofeos() const {
    int cont = 0;
    for (int i = 0; i < 4; i++) {
        if (tieneTrofeo(i)) cont++;
    }
    return cont;
}