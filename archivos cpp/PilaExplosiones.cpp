//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#include "PilaExplosiones.h"

PilaExplosiones::PilaExplosiones()
    : tope(nullptr), total(0)
{
}

PilaExplosiones::~PilaExplosiones()
{
    vaciar();
}

//El nodo nuevo queda arriba y apunta al que estaba arriba antes
void PilaExplosiones::apilar(NodoBomba *bomba)
{
    NodoPila *nuevo = new NodoPila;
    nuevo->bomba = bomba;
    nuevo->siguiente = tope;
    tope = nuevo;
    total++;
}

//Saca el de arriba, libera su nodo y devuelve la bomba que guardaba.
//La bomba no se borra: es de ColaBombas.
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
