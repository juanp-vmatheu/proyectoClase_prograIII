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
    int copiarFoto(FotoEnemigo *destino, int capacidad) const;

private:
    NodoEnemigo *cabeza;
    NodoEnemigo *cola;
    int total;
};

#endif // COLAENEMIGOS_H
