//Implementacion de PilaExplosiones: apilar y desapilar nodos.
#include "PilaExplosiones.h"

PilaExplosiones::PilaExplosiones()
    : tope(nullptr), total(0)
{
}

PilaExplosiones::~PilaExplosiones()
{
    vaciar();
}

void PilaExplosiones::apilar(NodoBomba *bomba)
{
    NodoPila *nuevo = new NodoPila;
    nuevo->bomba = bomba;
    nuevo->siguiente = tope;
    tope = nuevo;
    total++;
}

NodoBomba *PilaExplosiones::desapilar()
{
    if (tope == nullptr)
        return nullptr;
    NodoPila *aux = tope;
    NodoBomba *bomba = aux->bomba;
    tope = tope->siguiente;
    delete aux;
    aux = nullptr;
    total--;
    return bomba;
}

NodoBomba *PilaExplosiones::verTope() const
{
    return (tope == nullptr) ? nullptr : tope->bomba;
}

bool PilaExplosiones::estaVacia() const
{
    return tope == nullptr;
}

int PilaExplosiones::cantidad() const
{
    return total;
}

void PilaExplosiones::vaciar()
{
    while (tope != nullptr) {
        NodoPila *aux = tope;
        tope = tope->siguiente;
        delete aux;
    }
    tope = nullptr;
    total = 0;
}
