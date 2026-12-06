#ifndef ENEMIGOBASICO_H
#define ENEMIGOBASICO_H

#include "Enemigo.h"

//Explicacion: enemigo del nivel 1 (y 2 basicos del nivel 3).
//IA mas simple: patrullaje lineal. Camina derecho y cuando choca
//"rebota" (se da la vuelta). Hereda de Enemigo y escribe sus
//metodos virtuales puros.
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
