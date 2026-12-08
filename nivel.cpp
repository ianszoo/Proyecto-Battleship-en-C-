#include "nivel.h"

Nivel::Nivel(){
}

ConfigNivel Nivel::obtenerConfig(int numeroNivel){
    if(numeroNivel==1){
        ConfigNivel cfg={
            1,
            "Patrulla Costera",
            "Facil",
            8,
            3,
            20,
            20,
            150,
            false,
            false,
            "nivel1",
            "Tablero 8x8 | 3 Barcos\n20s despliegue | 20s turno\nIA: Disparo Aleatorio",
            120,
            25,
            75,
            40,
            1
        };
        return cfg;
    }

    if(numeroNivel==2){
        ConfigNivel cfg={
            2,
            "Escuadra Tactica",
            "Medio",
            10,
            5,
            15,
            15,
            300,
            true,
            false,
            "nivel2",
            "Tablero 10x10 | 5 Barcos\n15s despliegue | 15s turno | Minas 3x3\nIA: Rastreo Adyacente",
            180,
            30,
            120,
            45,
            1
        };
        return cfg;
    }

    ConfigNivel cfg={
        3,
        "Guerra Total en Alta Mar",
        "Experto",
        14,
        7,
        10,
        10,
        500,
        true,
        true,
        "nivel3",
        "Tablero 14x14 | 7 Barcos\n10s despliegue | 10s turno | Cruz y Sonar\nIA: Mapa de Probabilidad",
        260,
        35,
        180,
        50,
        2
    };
    return cfg;
}

int Nivel::calcularEstrellas(int numeroNivel, int tiempoSegundos, double punteria, int barcosPerdidos){
    ConfigNivel cfg=obtenerConfig(numeroNivel);

    bool cumple3=(tiempoSegundos<=cfg.tiempo3Estrellas &&
                    punteria>=cfg.punteria3Estrellas &&
                    barcosPerdidos<=cfg.maxPerdidos3Estrellas);
    if(cumple3){
        return 3;
    }

    bool cumple2=(tiempoSegundos<=cfg.tiempo2Estrellas &&
                    punteria>=cfg.punteria2Estrellas);
    if(cumple2){
        return 2;
    }

    return 1;
}