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
            20,
            false,
            false,
            "nivel1",
            "Tablero 8x8 | 3 Barcos\n20s por turno\nIA: Disparo Aleatorio"
        };
    }
    if (numeroNivel == 2) {
        return {
            2,
            "Escuadra Tactica",
            "Medio",
            10,
            5,
            15,
            true,
            false,
            "nivel2",
            "Tablero 10x10 | 5 Barcos\n15s por turno | Minas 3x3\nIA: Rastreo Adyacente"
        };
    }
    return {
        3,
        "Guerra Total en Alta Mar",
        "Experto",
        14,
        7,
        10,
        true,
        true,
        "nivel3",
        "Tablero 14x14 | 7 Barcos\n10s por turno | Cruz y Sonar\nIA: Mapa de Probabilidad"
    };
}