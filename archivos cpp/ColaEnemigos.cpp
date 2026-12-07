#include "ColaEnemigos.h"

ColaEnemigos::ColaEnemigos()
    : cabeza(nullptr),
    cola(nullptr),
    total(0)
{
}

ColaEnemigos::~ColaEnemigos()
{
    limpiar();
}

void ColaEnemigos::agregar(Enemigo *nuevo)
{
    if (nuevo == nullptr)
        return;
    NodoEnemigo *nodo = new NodoEnemigo;
    nodo->dato = nuevo;
    nodo->siguiente = nullptr;

    if (cabeza == nullptr) {
        cabeza = nodo;
        cola = nodo;
    } else {
        cola->siguiente = nodo;
        cola = nodo;
    }
    ++total;
}

void ColaEnemigos::actualizarTodos(double dt, const MapaBomberman &mapa, Posicion jugador)
{
    for (NodoEnemigo *aux = cabeza; aux != nullptr; aux = aux->siguiente)
        aux->dato->actualizar(dt, mapa, jugador);   //llamada polimorfica
}

//Recorre con dos punteros (anterior y actual) para poder sacar nodos
//de en medio de la lista sin perder el resto. lista soblemente enlazada
int ColaEnemigos::eliminarEn(int f, int c, int &eliminados)
{
    int puntos = 0;
    eliminados = 0;
    NodoEnemigo *anterior = nullptr;
    NodoEnemigo *actual = cabeza;

    while (actual != nullptr) {
        Posicion p = actual->dato->celda();
        if (p.filas == f && p.columnas == c && !actual->dato->esInvulnerable()) {
            NodoEnemigo *borrar = actual;
            puntos += borrar->dato->puntos();   //cada tipo da puntos distintos
            ++eliminados;

            if (anterior == nullptr)
                cabeza = actual->siguiente;
            else
                anterior->siguiente = actual->siguiente;
            if (borrar == cola)
                cola = anterior;
            actual = actual->siguiente;

            delete borrar->dato;
            delete borrar;
            --total;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
    return puntos;
}

//Revisa uno por uno; si alguno esta en llamas usa eliminarEn() con su celda
int ColaEnemigos::eliminarEnLlamas(const MapaBomberman &mapa, int &eliminados)
{
    int puntos = 0;
    eliminados = 0;
    NodoEnemigo *aux = cabeza;
    while (aux != nullptr) {
        Posicion p = aux->dato->celda();
        if (!aux->dato->esInvulnerable() && mapa.enLimites(p.filas, p.columnas)
            && mapa.celda(p.filas, p.columnas).enLlamas) {
            int muertos = 0;
            puntos += eliminarEn(p.filas, p.columnas, muertos);
            eliminados += muertos;
            aux = cabeza;   //la lista cambio: se vuelve a empezar
        } else {
            aux = aux->siguiente;
        }
    }
    return puntos;
}

bool ColaEnemigos::hayEnemigoEn(Posicion p) const
{
    for (NodoEnemigo *aux = cabeza; aux != nullptr; aux = aux->siguiente)
        if (mismaCelda(aux->dato->celda(), p))
            return true;
    return false;
}

int ColaEnemigos::cantidad() const
{
    return total;
}

int ColaEnemigos::vulnerables() const
{
    int cant = 0;
    for (NodoEnemigo *aux = cabeza; aux != nullptr; aux = aux->siguiente)
        if (!aux->dato->esInvulnerable())
            ++cant;
    return cant;
}

void ColaEnemigos::limpiar()
{
    while (cabeza != nullptr) {
        NodoEnemigo *borrar = cabeza;
        cabeza = cabeza->siguiente;
        delete borrar->dato;
        delete borrar;
    }
    cola = nullptr;
    total = 0;
}

const NodoEnemigo *ColaEnemigos::primero() const
{
    return cabeza;
}

int ColaEnemigos::copiarFoto(FotoEnemigo *destino, int capacidad) const
{
    int i = 0;
    for (NodoEnemigo *aux = cabeza; aux != nullptr && i < capacidad; aux = aux->siguiente) {
        destino[i].mov = aux->dato->movimiento();
        destino[i].tipo = aux->dato->tipo();
        destino[i].invulnerable = aux->dato->esInvulnerable();
        ++i;
    }
    return i;
}
