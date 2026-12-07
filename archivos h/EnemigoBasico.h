//EnemigoBasico: hijo de Enemigo que patrulla.
//Funciones: decidirDireccion() sigue recto y en cruces o choques elige otra direccion libre al azar.
//Estructura: no agrega datos; solo redefine tipo, puntos y la decision.
//Relacion: lo crea JuegoEngine y lo guarda ColaEnemigos.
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

#endif
