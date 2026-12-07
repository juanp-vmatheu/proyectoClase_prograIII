//ColaEnemigos: lista enlazada simple de NodoEnemigo* con todos los enemigos vivos.
//Funciones: agregar al final, actualizarTodos (moverlos), eliminarEnLlamas, hayEnemigoEn,
//contar, limpiar y copiarFoto() que copia su estado a un arreglo para dibujarlos.
//Estructura: punteros cabeza y cola mas el total; cada nodo es dueno de su Enemigo (delete al quitarlo).
//Relacion: JuegoEngine es su dueno; el hilo de IAEnemigos la recorre con el candado puesto y
//VistaJuego solo ve la foto (FotoEnemigo) que arma JuegoEngine en el hilo principal.
#ifndef COLAENEMIGOS_H
#define COLAENEMIGOS_H

#include "Tipos.h"
#include "Enemigo.h"

struct FotoEnemigo {
    Movimiento mov;
    TipoEnemigo tipo = TipoEnemigo::Basico;
    bool invulnerable = false;
};

struct NodoEnemigo {
    Enemigo *dato = nullptr;
    NodoEnemigo *siguiente = nullptr;
};

class ColaEnemigos
{
public:
    ColaEnemigos();
    ~ColaEnemigos();

    ColaEnemigos(const ColaEnemigos &) = delete;
    ColaEnemigos &operator=(const ColaEnemigos &) = delete;

    void agregar(Enemigo *nuevo);
    void actualizarTodos(double dt, const MapaBomberman &mapa, Posicion jugador);

    int eliminarEn(int f, int c, int &eliminados);
    int eliminarEnLlamas(const MapaBomberman &mapa, int &eliminados);
    bool hayEnemigoEn(Posicion p) const;

    int cantidad() const;
    int vulnerables() const;
    void limpiar();

    const NodoEnemigo *primero() const;
    int copiarFoto(FotoEnemigo *destino, int capacidad) const;

private:
    NodoEnemigo *cabeza;
    NodoEnemigo *cola;
    int total;
};

#endif
