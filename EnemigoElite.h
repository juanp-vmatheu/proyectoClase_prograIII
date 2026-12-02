#ifndef ENEMIGOELITE_H
#define ENEMIGOELITE_H

#include "EnemigoPerseguidor.h"

//Explicacion: salen 3 en el nivel 3 cuando el tiempo llega a cero.
//Hereda de EnemigoPerseguidor (herencia de varios niveles:
//Enemigo -> EnemigoPerseguidor -> EnemigoElite). Reutiliza todo lo del
//perseguidor y solo cambia tres cosas:
// - no necesita linea de vision: siempre sabe donde esta el jugador
// - es invulnerable (las llamas no lo matan)
// - va siempre acelerado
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
