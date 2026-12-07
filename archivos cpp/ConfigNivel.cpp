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
        //Ciudadela Infernal: 7 enemigos avanzados (solo espectrales), mas rapidos,
        //120 s y 3 elite si se acaba el tiempo.
        //[cambio] solo el enemigo 3; la mezcla de todos queda en el nivel oculto
        c.nombre = "Ciudadela Infernal";
        c.filas = 15;
        c.columnas = 19;
        c.terreno = { 45, 30, 2, 2, 2, 6 };  //densidad: el enunciado no la fija
        c.enemigosBasicos = 0;
        c.enemigosPerseguidores = 0;
        c.enemigosEspectrales = 7;
        c.factorVelocidadEnemigos = 1.3;
        c.tiempoLimite = 120;
        c.eliteAlAgotarTiempo = 3;
        break;

    case NIVEL_OCULTO:
        //[cambio] Nivel oculto (extra): mezcla los 3 tipos de enemigo,
        //mas rapidos que en el nivel 3, con reforzados, bonus y elite.
        c.nombre = "Camara Secreta";
        c.filas = 15;
        c.columnas = 19;
        c.terreno = { 50, 35, 2, 2, 2, 8 };
        c.enemigosBasicos = 3;
        c.enemigosPerseguidores = 3;
        c.enemigosEspectrales = 3;
        c.factorVelocidadEnemigos = 1.4;
        c.tiempoLimite = 150;
        c.eliteAlAgotarTiempo = 3;
        c.enemigosSueltanBonus = true;
        break;

    case NIVEL_RETO:
        //[cambio] Modo reto: el mapa mas grande del juego (la camara sigue
        //al jugador), los 3 tipos de enemigo, oleadas cada 40 s y elite
        //al acabarse el tiempo. El mapa sale distinto cada vez.
        c.nombre = "Torre de Ganon";
        c.filas = 21;
        c.columnas = 31;
        c.terreno = { 50, 35, 4, 4, 3, 14 };
        c.enemigosBasicos = 5;
        c.enemigosPerseguidores = 5;
        c.enemigosEspectrales = 4;
        c.factorVelocidadEnemigos = 1.35;
        c.tiempoLimite = 300;
        c.eliteAlAgotarTiempo = 4;
        c.enemigosSueltanBonus = true;
        c.segundosOleada = 40;
        c.enemigosPorOleada = 3;
        break;

    default:

        c.nombre = "Nivel invalido";
        break;
    }
    return c;
}