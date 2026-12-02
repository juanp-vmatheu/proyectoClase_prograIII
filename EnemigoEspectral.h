#ifndef ENEMIGOESPECTRAL_H
#define ENEMIGOESPECTRAL_H

#include "Enemigo.h"

//Explicacion: enemigo del nivel 3. Es un "fantasma": atraviesa los
//bloques destructibles (no los reforzados, ni los muros fijos, ni las
//bombas) y en cada interseccion cambia de direccion al azar.
//Sobreescribe puedePisar() ademas de los virtuales puros.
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
