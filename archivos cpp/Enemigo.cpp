//Implementacion de Enemigo: avance del paso y direcciones validas al azar.
#include "Enemigo.h"
#include <QRandomGenerator>

Enemigo::Enemigo(Posicion inicio, double rapidez)
    : mov(),
    velocidad(rapidez)
{
    mov.celda = inicio;
}

Enemigo::~Enemigo()
{

}

void Enemigo::actualizar(double dt, const MapaBomberman &mapa, Posicion jugador)
{
    if (!enMovimiento(mov)) {
        Direccion d = decidirDireccion(mapa, jugador);
        if (d == Direccion::Ninguna || !puedePisar(mapa, vecina(mov.celda, d)))
            return;
        mov.paso = d;
        mov.orientacion = d;
    }

    if (!puedePisar(mapa, destino(mov)) && mov.progreso < 0.5) {
        mov.celda = destino(mov);
        mov.paso = opuesta(mov.paso);
        mov.orientacion = mov.paso;
        mov.progreso = 1.0 - mov.progreso;
    }

    mov.progreso += velocidad * multiplicadorVelocidad() * dt;
    if (mov.progreso >= 1.0) {
        mov.celda = destino(mov);
        mov.paso = Direccion::Ninguna;
        mov.progreso = 0.0;
    }
}

bool Enemigo::puedePisar(const MapaBomberman &mapa, Posicion p) const
{
    return mapa.esTransitable(p.filas, p.columnas);
}

double Enemigo::multiplicadorVelocidad() const
{
    return 1.0;
}

bool Enemigo::esInvulnerable() const
{
    return false;
}

Direccion Enemigo::direccionAleatoriaValida(const MapaBomberman &mapa) const
{
    const Direccion todas[4] = { Direccion::Arriba, Direccion::Abajo,
                                 Direccion::Izquierda, Direccion::Derecha };
    Direccion libres[4];
    int cant = 0;
    for (int i = 0; i < 4; ++i) {
        if (puedePisar(mapa, vecina(mov.celda, todas[i]))) {
            libres[cant] = todas[i];
            ++cant;
        }
    }
    if (cant == 0)
        return Direccion::Ninguna;
    return libres[QRandomGenerator::global()->bounded(cant)];
}

int Enemigo::pasosLibres(const MapaBomberman &mapa) const
{
    const Direccion todas[4] = { Direccion::Arriba, Direccion::Abajo,
                                 Direccion::Izquierda, Direccion::Derecha };
    int cant = 0;
    for (int i = 0; i < 4; ++i)
        if (puedePisar(mapa, vecina(mov.celda, todas[i])))
            ++cant;
    return cant;
}

const Movimiento &Enemigo::movimiento() const
{
    return mov;
}

Posicion Enemigo::celda() const
{
    return celdaOcupada(mov);
}
