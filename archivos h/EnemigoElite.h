//EnemigoElite: hijo de EnemigoPerseguidor que sale cuando se acaba el tiempo.
//Funciones: siempre persigue, es mas rapido, da mas puntos y es invulnerable a las llamas.
//Estructura: no agrega datos; solo redefine metodos virtuales.
//Relacion: lo suelta JuegoEngine (soltarElite) y lo guarda ColaEnemigos.
#ifndef ENEMIGOELITE_H
#define ENEMIGOELITE_H

#include "EnemigoPerseguidor.h"

class EnemigoElite : public EnemigoPerseguidor
{
public:
    EnemigoElite(Posicion inicio, double rapidez);

    int puntos() const override;
    bool esInvulnerable() const override;
    double multiplicadorVelocidad() const override;

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;
};

#endif
