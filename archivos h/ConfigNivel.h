//ConfigNivel: datos de cada nivel (tamano, terreno, enemigos, tiempo y oleadas).
//Funciones: obtenerConfigNivel(n) devuelve la configuracion del nivel n (0 tutorial, 1 a 3 historia,
//4 oculto, 5 reto).
//Estructura: struct ConfigNivel con solo datos y las constantes TOTAL_NIVELES, NIVEL_TUTORIAL,
//NIVEL_OCULTO y NIVEL_RETO.
//Relacion: JuegoEngine la lee al cargar un nivel; MapaBomberman solo recibe sus ParametrosTerreno.
#ifndef CONFIGNIVEL_H
#define CONFIGNIVEL_H
#include <string>
#include "Tipos.h"

using namespace std;

constexpr int TOTAL_NIVELES=3;
constexpr int NIVEL_TUTORIAL = 0;
constexpr int NIVEL_OCULTO = 4;
constexpr int NIVEL_RETO = 5;
struct ConfigNivel{
    int numero=0;
    string nombre;
    int filas=0;
    int columnas=0;
    ParametrosTerreno terreno;

    int enemigosBasicos = 0;
    int enemigosPerseguidores = 0;
    int enemigosEspectrales = 0;
    double factorVelocidadEnemigos = 1.0;

    int tiempoLimite = 0;
    int eliteAlAgotarTiempo = 0;
    bool enemigosSueltanBonus = false;

    int segundosOleada = 0;
    int enemigosPorOleada = 0;

};

ConfigNivel obtenerConfigNivel(int numero);

#endif
