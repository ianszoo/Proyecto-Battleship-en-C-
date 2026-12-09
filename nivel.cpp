#include "nivel.h"

Nivel::Nivel(){
}

ConfigNivel Nivel::obtenerConfig(int numeroNivel){
    if(numeroNivel==1){
        ConfigNivel cfg={
            1,                                                  // num de nivel
            "Patrulla Costera",                                 // titulo
            "Facil",                                            // dificultad
            8,                                                  // tamano del tablero
            3,                                                  // cantidad de barcos
            20,                                                 // tiempo para colocar los barcos
            20,                                                 // tiempo por turno
            150,                                                // doblones base al ganar
            false,                                              // tiene minas
            false,                                              // tiene ataque especial
            "nivel1",                                           // nombre imagen de fondo
            "Tablero 8x8 | 3 Barcos\n20s despliegue | 20s turno\nIA: Disparo Aleatorio", // descripcion del nivel
            120,                                                // tiempo maximo para 2 estrellas
            25,                                                 // punteria minima para 2 estrellas en %
            75,                                                 // tiempo maximo para 3 estrellas
            40,                                                 // punteria minima para 3 estrellas en %
            1                                                   // maximo barcos perdidos para 3 estrellas
        };
        return cfg;
    }

    if(numeroNivel==2){
        ConfigNivel cfg={
            2,                                                  // numero de nivel
            "Escuadra Tactica",                                 // titulo del nivel
            "Medio",                                            // dificultad
            10,                                                 // tamano del tablero
            5,                                                  // cantidad de barcos
            15,                                                 // tiempo para poner barcos
            15,                                                 // tiempo por turno
            300,                                                // doblones base al ganar
            true,                                               // tiene minas
            false,                                              // tiene ataque especial
            "nivel2",                                           // nombre imagen de fondo
            "Tablero 10x10 | 5 Barcos\n15s despliegue | 15s turno | Minas 3x3\nIA: Rastreo Adyacente", // descripcion nivel
            180,                                                // tiempo maximo para 2 estrellas
            30,                                                 // punteria minima para 2 estrellas en %
            120,                                                // tiempo maximo para 3 estrellas
            45,                                                 // punteria minima para 3 estrellas en %
            1                                                   // maximo barcos perdidos para 3 estrellas
        };
        return cfg;
    }

    ConfigNivel cfg={
        3,                                                      // numero de nivel
        "Guerra Total en Alta Mar",                             // titulo del nivel
        "Experto",                                              // dificultad
        14,                                                     // tamano del tablero (14x14)
        7,                                                      // cantidad de barcos
        10,                                                     // tiempo para poner barcos
        10,                                                     // tiempo por turno
        500,                                                    // doblones base al ganar
        true,                                                   // tiene minas
        true,                                                   // tiene ataque especial
        "nivel3",                                               // nombre imagen de fondo
        "Tablero 14x14 | 7 Barcos\n10s despliegue | 10s turno | Cruz y Sonar\nIA: Mapa de Probabilidad", // descripcion
        260,                                                    // tiempo maximo para 2 estrellas
        35,                                                     // punteria minima para 2 estrellas en %
        180,                                                    // tiempo maximo para 3 estrellas
        50,                                                     // punteria minima para 3 estrellas en %
        2                                                       // maximo barcos perdidos para 3 estrellas
    };
    return cfg;
}

int Nivel::calcularEstrellas(int numeroNivel, int tiempoSegundos, double punteria, int barcosPerdidos){
    ConfigNivel cfg=obtenerConfig(numeroNivel);

    bool cumple3=(tiempoSegundos<=cfg.tiempo3Estrellas && punteria>=cfg.punteria3Estrellas && barcosPerdidos<=cfg.maxPerdidos3Estrellas);
    if(cumple3){
        return 3;
    }

    bool cumple2=(tiempoSegundos<=cfg.tiempo2Estrellas && punteria>=cfg.punteria2Estrellas);
    if(cumple2){
        return 2;
    }

    return 1;
}