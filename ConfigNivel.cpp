#include "ConfigNivel.h"


ConfigNivel obtenerConfigNivel(int numero)
{
    ConfigNivel c;
    c.numero = numero;

    switch (numero) {
    case NIVEL_TUTORIAL:
        //Practica: pocos bloques, muchas mejoras, un enemigo lento y sin reloj
        c.nombre = "Tutorial";
        c.filas = 11;
        c.columnas = 13;
        c.terreno = { 20, 0, 3, 3, 2, 4 };
        c.enemigosBasicos = 1;
        c.factorVelocidadEnemigos = 0.6;
        c.tiempoLimite = 0;                  //0 = sin limite
        break;

    case 1:
        //Fortaleza Basica: densidad baja, 3 basicos que patrullan en linea recta
        c.nombre = "Fortaleza Basica";
        c.filas = 11;
        c.columnas = 13;
        c.terreno = { 30, 0, 2, 2, 1, 4 };
        c.enemigosBasicos = 3;
        c.factorVelocidadEnemigos = 1.0;
        c.tiempoLimite = 180;
        break;

    case 2:
        //Laberinto Subterraneo: densidad alta, reforzados, 5 perseguidores que sueltan bonus
        c.nombre = "Laberinto Subterraneo";
        c.filas = 13;
        c.columnas = 15;
        c.terreno = { 55, 25, 2, 2, 1, 5 };
        c.enemigosPerseguidores = 5;
        c.factorVelocidadEnemigos = 1.15;
        c.tiempoLimite = 150;                //el enunciado no lo fija
        c.enemigosSueltanBonus = true;
        break;

    case 3:
        //Ciudadela Infernal: 7 enemigos avanzados (con espectrales), mas rapidos,
        //120 s y 3 elite si se acaba el tiempo
        c.nombre = "Ciudadela Infernal";
        c.filas = 15;
        c.columnas = 19;
        c.terreno = { 45, 30, 2, 2, 2, 6 };  //densidad: el enunciado no la fija
        c.enemigosBasicos = 2;
        c.enemigosPerseguidores = 2;
        c.enemigosEspectrales = 3;
        c.factorVelocidadEnemigos = 1.3;
        c.tiempoLimite = 120;
        c.eliteAlAgotarTiempo = 3;
        break;

    default:

        c.nombre = "Nivel invalido";
        break;
    }
    return c;
}