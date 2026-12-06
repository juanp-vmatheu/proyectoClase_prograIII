#ifndef ENEMIGOPERSEGUIDOR_H
#define ENEMIGOPERSEGUIDOR_H

#include "Enemigo.h"

//Explicacion: enemigo del nivel 2. Persecucion por linea de vision:
//si el jugador esta en su misma fila o columna y no hay nada en medio,
//lo "ve", camina hacia el y acelera. Si no lo ve, patrulla como el
//basico (derecho y rebota al chocar).
class EnemigoPerseguidor : public Enemigo
{
public:
    EnemigoPerseguidor(Posicion inicio, double rapidez);

    TipoEnemigo tipo() const override;
    int puntos() const override;
    double multiplicadorVelocidad() const override;

protected:
    Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) override;

    //Devuelve hacia donde esta el jugador si se ve en linea recta, o Ninguna
    Direccion lineaDeVision(const MapaBomberman &mapa, Posicion jugador) const;

    bool persiguiendo;   //true mientras ve al jugador (para acelerar)
};

#endif // ENEMIGOPERSEGUIDOR_H
