//Implementacion de EnemigoEspectral: paso a traves de bloques destructibles.
#include "EnemigoEspectral.h"

namespace {
constexpr int PUNTOS_ESPECTRAL = 300;
}

EnemigoEspectral::EnemigoEspectral(Posicion inicio, double rapidez)
    : Enemigo(inicio, rapidez)
{
}

TipoEnemigo EnemigoEspectral::tipo() const
{
    return TipoEnemigo::Espectral;
}

int EnemigoEspectral::puntos() const
{
    return PUNTOS_ESPECTRAL;
}

bool EnemigoEspectral::puedePisar(const MapaBomberman &mapa, Posicion p) const
{
    if (!mapa.enLimites(p.filas, p.columnas))
        return false;
    const CeldaMapa &c = mapa.celda(p.filas, p.columnas);
    return (c.tipo == TipoCelda::Vacio || c.tipo == TipoCelda::Destructible) && !c.tieneBomba;
}

Direccion EnemigoEspectral::decidirDireccion(const MapaBomberman &mapa, Posicion)
{
    Direccion actual = mov.orientacion;
    bool esInterseccion = pasosLibres(mapa) >= 3;
    if (!esInterseccion && puedePisar(mapa, vecina(mov.celda, actual)))
        return actual;
    return direccionAleatoriaValida(mapa);
}
