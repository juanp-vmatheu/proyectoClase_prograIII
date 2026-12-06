#ifndef ENEMIGOESPECTRAL_H
#define ENEMIGOESPECTRAL_H

#include "Enemigo.h"

class EnemigoEspectral : public Enemigo
{
public:
    EnemigoEspectral(Posicion inicio, double rapidez);

    TipoEnemigo tipo() const override;
    int puntos() const override;
    bool puedePisar(const MapaBomberman &mapa, Posicion p) const override;

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;
};

#endif // ENEMIGOESPECTRAL_H
