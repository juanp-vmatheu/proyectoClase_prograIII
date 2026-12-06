#ifndef ENEMIGOPERSEGUIDOR_H
#define ENEMIGOPERSEGUIDOR_H

#include "Enemigo.h"


class EnemigoPerseguidor : public Enemigo
{
public:
    EnemigoPerseguidor(Posicion inicio, double rapidez);

    TipoEnemigo tipo() const override;
    int puntos() const override;
    double multiplicadorVelocidad() const override;

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;

    Direccion lineaDeVision(const MapaBomberman &mapa, Posicion jugador) const;

    bool persiguiendo;
};

#endif // ENEMIGOPERSEGUIDOR_H
