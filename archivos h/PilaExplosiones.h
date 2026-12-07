//PilaExplosiones: pila enlazada (LIFO) de NodoPila* para la reaccion en cadena.
//Funciones: apilar, desapilar, verTope, estaVacia, cantidad y vaciar.
//Estructura: puntero tope y contador; el destructor libera los nodos pero no las bombas.
//Relacion: ColaBombas apila cada bomba alcanzada por una llama y las detona una por una sin recursion.
#ifndef PILAEXPLOSIONES_H
#define PILAEXPLOSIONES_H

struct NodoBomba;

struct NodoPila {
    NodoBomba *bomba = nullptr;
    NodoPila *siguiente = nullptr;
};

class PilaExplosiones
{
public:
    PilaExplosiones();
    ~PilaExplosiones();

    PilaExplosiones(const PilaExplosiones &) = delete;
    PilaExplosiones &operator=(const PilaExplosiones &) = delete;

    void apilar(NodoBomba *bomba);
    NodoBomba *desapilar();
    NodoBomba *verTope() const;
    bool estaVacia() const;
    int cantidad() const;
    void vaciar();

private:
    NodoPila *tope;
    int total;
};

#endif
