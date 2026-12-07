//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#ifndef PILAEXPLOSIONES_H
#define PILAEXPLOSIONES_H

struct NodoBomba;

//Explicacion: pila (LIFO) hecha a mano con nodos y punteros.
//La usa ColaBombas para la reaccion en cadena: cuando una llama toca
//otra bomba, esa bomba se apila y explota despues, sin recursividad.
struct NodoPila {
    NodoBomba *bomba = nullptr;
    NodoPila *siguiente = nullptr;   //el de abajo en la pila
};

class PilaExplosiones
{
public:
    PilaExplosiones();
    ~PilaExplosiones();

    PilaExplosiones(const PilaExplosiones &) = delete;
    PilaExplosiones &operator=(const PilaExplosiones &) = delete;

    void apilar(NodoBomba *bomba);   //push: entra arriba
    NodoBomba *desapilar();          //pop: sale el de arriba (nullptr si esta vacia)
    NodoBomba *verTope() const;      //peek: mira el de arriba sin sacarlo
    bool estaVacia() const;
    int cantidad() const;
    void vaciar();                   //borra todos los nodos

private:
    NodoPila *tope;
    int total;
};

#endif // PILAEXPLOSIONES_H
