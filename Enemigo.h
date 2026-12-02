#ifndef ENEMIGO_H
#define ENEMIGO_H

#include "Tipos.h"
#include "Movimiento.h"
#include "MapaTemporal.h"

//Explicacion: clase base ABSTRACTA de todos los enemigos.
//Guarda lo que todos tienen en comun (posicion y velocidad)
//y el ciclo de movimiento celda por celda (igual al del jugador).
//Lo que cambia entre enemigos es COMO deciden a donde ir: eso es el
//metodo virtual puro decidirDireccion(). Por tener un metodo virtual puro
//no se puede hacer "new Enemigo", solo new de una clase hija.

//Tipo de enemigo. Tambien dice que sprite usar (enemigo1, 2 o 3).
//(el elite es un perseguidor, por eso usa el mismo tipo)
enum class TipoEnemigo {
    Basico = 1,
    Perseguidor = 2,
    Espectral = 3
};

class Enemigo
{
public:
    Enemigo(Posicion inicio, double rapidez);
    virtual ~Enemigo();   //virtual: al borrar un Enemigo* se llama al destructor de la hija

    Enemigo(const Enemigo &) = delete;
    Enemigo &operator=(const Enemigo &) = delete;

    //Mueve al enemigo "dt" segundos. NO es virtual: es igual para todos,
    //pero adentro llama a decidirDireccion() y puedePisar(), que si lo son.
    void actualizar(double dt, const MapaBomberman &mapa, Posicion jugador);

    //---- Metodos que cada hija DEBE escribir (virtuales puros) ----
    virtual TipoEnemigo tipo() const = 0;
    virtual int puntos() const = 0;   //puntos que da al morir

    //---- Metodos virtuales con comportamiento por defecto ----
    //(las hijas pueden sobreescribirlos o dejarlos como estan)

    //Por defecto camina por donde camina el jugador.
    //El espectral lo sobreescribe para atravesar bloques.
    virtual bool puedePisar(const MapaBomberman &mapa, Posicion p) const;
    //Por defecto 1 (velocidad normal). El perseguidor acelera al ver al jugador.
    virtual double multiplicadorVelocidad() const;
    //Por defecto las llamas lo matan. El elite lo sobreescribe (true).
    virtual bool esInvulnerable() const;

    //Consultas
    const Movimiento &movimiento() const;
    Posicion celda() const;   //celda que ocupa (la mas cercana)

protected:
    //La "IA": cada hija elige la direccion del siguiente paso.
    //Solo se llama cuando el enemigo esta quieto en una celda.
    virtual Direccion decidirDireccion(const MapaBomberman &mapa, Posicion jugador) = 0;

    //Ayudas para las hijas
    Direccion direccionAleatoriaValida(const MapaBomberman &mapa) const;
    int pasosLibres(const MapaBomberman &mapa) const;   //cuantas direcciones puede tomar

    Movimiento mov;   //protected: las hijas leen hacia donde mira (mov.orientacion)

private:
    double velocidad;   //celdas por segundo
};

#endif // ENEMIGO_H
