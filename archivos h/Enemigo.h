//Enemigo: clase base abstracta de todos los enemigos (polimorfismo).
//Funciones: actualizar(dt) avanza el paso y pide una nueva direccion; cada hijo redefine
//decidirDireccion(), tipo(), puntos() y, si quiere, puedePisar(), multiplicadorVelocidad() o esInvulnerable().
//Estructura: guarda su Movimiento y su velocidad; destructor virtual; no se puede copiar.
//Relacion: hijos EnemigoBasico, EnemigoPerseguidor, EnemigoEspectral y EnemigoElite; viven en
//ColaEnemigos y se mueven dentro del hilo de IAEnemigos leyendo el MapaBomberman.
#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Tipos.h"
#include "Movimiento.h"
#include "MapaTemporal.h"

enum class TipoEnemigo {
    Basico = 1,
    Perseguidor = 2,
    Espectral = 3
};

class Enemigo
{
public:
    Enemigo(Posicion inicio, double rapidez);
    virtual ~Enemigo();
    Enemigo(const Enemigo &) = delete;
    Enemigo &operator=(const Enemigo &) = delete;

    void actualizar(double dt, const MapaBomberman &mapa, Posicion jugador);

    virtual TipoEnemigo tipo() const = 0;
    virtual int puntos() const = 0;

    virtual bool puedePisar(const MapaBomberman &mapa, Posicion p) const;
    virtual double multiplicadorVelocidad() const;
    virtual bool esInvulnerable() const;

    const Movimiento &movimiento() const;
    Posicion celda() const;

protected:
    virtual Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) = 0;

    Direccion direccionAleatoriaValida(const MapaBomberman &mapa) const;
    int pasosLibres(const MapaBomberman &mapa) const;

    Movimiento mov;

private:
    double velocidad;
};

#endif
