#ifndef CONFIGNIVEL_H
#define CONFIGNIVEL_H
#include <string>
#include "Tipos.h"

using namespace std;

//eestructura encargada de guardar las configuraciones de los
//distintos niiveles. Esta informacion se envia a
//Mapatemporal

constexpr int TOTAL_NIVELES=3;
constexpr int NIVEL_TUTORIAL = 0;
//[cambio] (mapa de niveles) nivel extra que se abre al superar el nivel 3
constexpr int NIVEL_OCULTO = 4;
//[cambio] modo reto: un solo nivel grande y dificil (no esta en el mapa)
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

    //[cambio] modo reto: cada "segundosOleada" llegan mas enemigos (0 = nunca)
    int segundosOleada = 0;
    int enemigosPorOleada = 0;


};

ConfigNivel obtenerConfigNivel(int numero);

#endif // CONFIGNIVEL_H
