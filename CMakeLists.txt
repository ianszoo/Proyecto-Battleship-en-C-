cmake_minimum_required(VERSION 3.16)

project(Battleship LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Multimedia)

add_executable(Battleship
    main.cpp
    recursos.qrc
    enemigo.h enemigo.cpp
    historial.h historial.cpp
    jugador.h jugador.cpp
    naves.h naves.cpp
    nivel.h nivel.cpp
    tablero.h tablero.cpp
    escenatablero.h escenatablero.cpp
    ventanajuego.h ventanajuego.cpp
    ranking.h ranking.cpp
    gestoraudio.h gestoraudio.cpp
    ventanamenu.h ventanamenu.cpp
    gestorcuentas.h gestorcuentas.cpp
    ventanalogin.h ventanalogin.cpp
    popupsonido.h popupsonido.cpp
    ventanabase.h ventanabase.cpp
    popupextras.h
    popupextras.cpp
    utilidadesmemoria.h
)

target_link_libraries(Battleship PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
)