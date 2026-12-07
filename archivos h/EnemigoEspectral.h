//EnemigoEspectral: hijo de Enemigo que atraviesa bloques destructibles.
//Funciones: puedePisar() le deja entrar a bloques que no son muro fijo; decidirDireccion() vaga al azar.
//Estructura: no agrega datos.
//Relacion: usa esTransitableEspectral() de MapaBomberman; vive en ColaEnemigos.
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

#endif
