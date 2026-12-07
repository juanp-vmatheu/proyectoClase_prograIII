//Implementacion de EnemigoBasico: patrulla al azar.
#include "EnemigoBasico.h"

namespace {
constexpr int PUNTOS_BASICO = 100;
}

EnemigoBasico::EnemigoBasico(Posicion inicio, double rapidez)
    : Enemigo(inicio, rapidez)
{
}

TipoEnemigo EnemigoBasico::tipo() const
{
    return TipoEnemigo::Basico;
}

int EnemigoBasico::puntos() const
{
    return PUNTOS_BASICO;
}

Direccion EnemigoBasico::decidirDireccion(const MapaBomberman &mapa, Posicion)
{
    Direccion actual = mov.orientacion;
    if (puedePisar(mapa, vecina(mov.celda, actual)))
        return actual;
    if (puedePisar(mapa, vecina(mov.celda, opuesta(actual))))
        return opuesta(actual);
    return direccionAleatoriaValida(mapa);
}
