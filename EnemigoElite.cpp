#include "EnemigoElite.h"

namespace {
constexpr double ACELERACION_ELITE = 1.8;
}

EnemigoElite::EnemigoElite(Posicion inicio, double rapidez)
    : EnemigoPerseguidor(inicio, rapidez)   //llama al constructor del padre
{
}

int EnemigoElite::puntos() const
{
    return 0;   //no se puede matar, no da puntos
}

bool EnemigoElite::esInvulnerable() const
{
    return true;
}

double EnemigoElite::multiplicadorVelocidad() const
{
    return ACELERACION_ELITE;
}

//IA "golosa": de las direcciones libres escoge la que lo deja mas cerca
//del jugador (distancia en filas + columnas). Si ve al jugador en linea
//recta usa la funcion heredada del perseguidor.
Direccion EnemigoElite::decidirDireccion(const MapaBomberman &mapa, Posicion jugador)
{
    Direccion recta = lineaDeVision(mapa, jugador);   //metodo heredado (protected)
    if (recta != Direccion::Ninguna)
        return recta;

    const Direccion todas[4] = { Direccion::Arriba, Direccion::Abajo,
                                 Direccion::Izquierda, Direccion::Derecha };
    Direccion mejor = Direccion::Ninguna;
    int mejorDistancia = 1000000;
    for (int i = 0; i < 4; ++i) {
        Posicion p = vecina(mov.celda, todas[i]);
        if (!puedePisar(mapa, p) || todas[i] == opuesta(mov.orientacion))
            continue;   //no se devuelve, para no quedarse temblando en un rincon
        int df = p.filas - jugador.filas;
        int dc = p.columnas - jugador.columnas;
        int distancia = (df < 0 ? -df : df) + (dc < 0 ? -dc : dc);
        if (distancia < mejorDistancia) {
            mejorDistancia = distancia;
            mejor = todas[i];
        }
    }
    if (mejor == Direccion::Ninguna)
        return direccionAleatoriaValida(mapa);   //callejon sin salida
    return mejor;
}
