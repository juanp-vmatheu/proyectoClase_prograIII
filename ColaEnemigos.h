#ifndef COLAENEMIGOS_H
#define COLAENEMIGOS_H

#include "Tipos.h"
#include "Enemigo.h"

//[cambio] Este archivo estaba vacio (era de Bella). Se lleno con la lista
//de enemigos. Mismo estilo que ColaBombas: lista enlazada simple a mano.
//
//Explicacion: cada nodo guarda un puntero a la CLASE BASE (Enemigo*).
//Ese puntero puede apuntar a un EnemigoBasico, EnemigoPerseguidor o
//EnemigoEspectral. Cuando la lista llama aux->dato->actualizar(...) cada
//enemigo decide su movimiento con su propia IA: eso es polimorfismo.
//La lista es duena de los enemigos: los borra con delete al quitarlos.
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

    void agregar(Enemigo *nuevo);   //se inserta al final (como una cola)
    void actualizarTodos(double dt, const MapaBomberman &mapa, Posicion jugador);

    //Mata a los enemigos que estan en esa celda y los saca de la lista
    //(menos a los invulnerables, que siguen vivos).
    //Devuelve los puntos ganados y en "eliminados" cuantos murieron.
    int eliminarEn(int f, int c, int &eliminados);
    //Igual, pero mata a los que estan parados sobre una llama del mapa
    int eliminarEnLlamas(const MapaBomberman &mapa, int &eliminados);
    bool hayEnemigoEn(Posicion p) const;

    int cantidad() const;      //todos, para dibujarlos
    int vulnerables() const;   //los que se pueden matar (para abrir el portal)
    void limpiar();   //borra todos (al cambiar o reiniciar el nivel)

    //Para que la vista recorra la lista sin poder cambiarla
    const NodoEnemigo *primero() const;

private:
    NodoEnemigo *cabeza;
    NodoEnemigo *cola;
    int total;
};

#endif // COLAENEMIGOS_H
