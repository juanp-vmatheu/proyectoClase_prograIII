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
    //tipo() NO se sobreescribe: hereda el de EnemigoPerseguidor

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;
};

#endif // ENEMIGOELITE_H
