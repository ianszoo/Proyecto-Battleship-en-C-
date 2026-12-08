#include "nivel.h"

Nivel::Nivel() {
}

ConfigNivel Nivel::obtenerConfig(int numeroNivel) {
    if (numeroNivel == 1) {
        return {
            1,
            "Patrulla Costera",
            "Facil",
            8,
            3,
            45,
            20,
            150,
            false,
            false,
            "nivel1",
            "Tablero 8x8 | 3 Barcos\n45s despliegue | 20s turno\nIA: Disparo Aleatorio"
        };
    }
    if (numeroNivel == 2) {
        return {
            2,
            "Escuadra Tactica",
            "Medio",
            10,
            5,
            40,
            15,
            300,
            true,
            false,
            "nivel2",
            "Tablero 10x10 | 5 Barcos\n40s despliegue | 15s turno | Minas 3x3\nIA: Rastreo Adyacente"
        };
    }
    return {
        3,
        "Guerra Total en Alta Mar",
        "Experto",
        14,
        7,
        35,
        10,
        500,
        true,
        true,
        "nivel3",
        "Tablero 14x14 | 7 Barcos\n35s despliegue | 10s turno | Cruz y Sonar\nIA: Mapa de Probabilidad"
    };
}