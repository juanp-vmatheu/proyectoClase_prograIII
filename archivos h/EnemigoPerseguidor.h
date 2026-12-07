//EnemigoPerseguidor: hijo de Enemigo que persigue al jugador cuando lo ve.
//Funciones: lineaDeVision() revisa la fila o columna del jugador hasta topar con un muro;
//si lo ve lo sigue y va mas rapido, si no patrulla como el basico.
//Estructura: agrega el dato persiguiendo.
//Relacion: EnemigoElite hereda de esta clase; vive en ColaEnemigos.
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

#endif
