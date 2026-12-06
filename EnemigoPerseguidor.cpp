#include "EnemigoPerseguidor.h"

namespace {
constexpr int PUNTOS_PERSEGUIDOR = 200;
constexpr double ACELERACION = 1.6;   //cuanto mas rapido va al ver al jugador
}

EnemigoPerseguidor::EnemigoPerseguidor(Posicion inicio, double rapidez)
    : Enemigo(inicio, rapidez),
    persiguiendo(false)
{
}

TipoEnemigo EnemigoPerseguidor::tipo() const
{
    return TipoEnemigo::Perseguidor;
}

int EnemigoPerseguidor::puntos() const
{
    return PUNTOS_PERSEGUIDOR;
}

double EnemigoPerseguidor::multiplicadorVelocidad() const
{
    return persiguiendo ? ACELERACION : 1.0;
}

//Camina celda por celda desde el enemigo hacia el jugador.
//Si encuentra algo que no puede pisar antes de llegar, no lo ve.
Direccion EnemigoPerseguidor::lineaDeVision(const MapaBomberman &mapa, Posicion jugador) const
{
    Direccion d = Direccion::Ninguna;
    if (jugador.filas == mov.celda.filas && jugador.columnas != mov.celda.columnas)
        d = (jugador.columnas < mov.celda.columnas) ? Direccion::Izquierda : Direccion::Derecha;
    else if (jugador.columnas == mov.celda.columnas && jugador.filas != mov.celda.filas)
        d = (jugador.filas < mov.celda.filas) ? Direccion::Arriba : Direccion::Abajo;
    if (d == Direccion::Ninguna)
        return Direccion::Ninguna;

    Posicion p = vecina(mov.celda, d);
    while (!mismaCelda(p, jugador)) {
        if (!puedePisar(mapa, p))
            return Direccion::Ninguna;   //hay un bloque o bomba en medio
        p = vecina(p, d);
    }
    return d;
}

Direccion EnemigoPerseguidor::decidirDireccion(const MapaBomberman &mapa, Posicion jugador)
{
    Direccion haciaJugador = lineaDeVision(mapa, jugador);
    persiguiendo = (haciaJugador != Direccion::Ninguna);
    if (persiguiendo)
        return haciaJugador;

    //no lo ve: patrulla igual que el basico
    Direccion actual = mov.orientacion;
    if (puedePisar(mapa, vecina(mov.celda, actual)))
        return actual;
    if (puedePisar(mapa, vecina(mov.celda, opuesta(actual))))
        return opuesta(actual);
    return direccionAleatoriaValida(mapa);
}
