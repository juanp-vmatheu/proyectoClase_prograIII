#include "EnemigoBasico.h"

namespace {
constexpr int PUNTOS_BASICO = 100;
}

EnemigoBasico::EnemigoBasico(Posicion inicio, double rapidez)
    : Enemigo(inicio, rapidez)   //primero se construye la parte de la clase base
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

//Sigue derecho mientras pueda. Si choca, rebota (direccion contraria).
//Si tambien esta tapado atras, prueba cualquier direccion libre.
//No usa la posicion del jugador (por eso el parametro no tiene nombre).
Direccion EnemigoBasico::decidirDireccion(const MapaBomberman &mapa, Posicion)
{
    Direccion actual = mov.orientacion;
    if (puedePisar(mapa, vecina(mov.celda, actual)))
        return actual;
    if (puedePisar(mapa, vecina(mov.celda, opuesta(actual))))
        return opuesta(actual);
    return direccionAleatoriaValida(mapa);
}
