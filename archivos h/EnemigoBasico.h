#ifndef ENEMIGOBASICO_H
#define ENEMIGOBASICO_H

#include "Enemigo.h"


class EnemigoBasico : public Enemigo
{
public:
    EnemigoBasico(Posicion inicio, double rapidez);

    TipoEnemigo tipo() const override;
    int puntos() const override;

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;
};

#endif // ENEMIGOBASICO_H
