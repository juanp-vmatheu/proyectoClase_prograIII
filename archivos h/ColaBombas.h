//ColaBombas: cola enlazada de NodoBomba* con las bombas puestas y sus llamas.
//Funciones: colocar una bomba, explotarla al terminar su mecha (QTimer de un solo disparo),
//reaccion en cadena con PilaExplosiones, apagar las llamas y limpiar todo al cambiar de nivel.
//Estructura: cada NodoBomba guarda celda, alcance, sus dos QTimer y un arreglo dinamico de llamas;
//las bombas nuevas entran al final, asi la mas vieja (la primera en explotar) queda en la cabeza.
//Relacion: JuegoEngine la crea y le pasa su MapaBomberman y su candado; avisa con las senales
//celdaCambio, llamaEn y bloqueDestruido.
#ifndef COLABOMBAS_H
#define COLABOMBAS_H

#include <QObject>
#include <QRecursiveMutex>
#include "Tipos.h"
#include "MapaTemporal.h"

class QTimer;
class PilaExplosiones;

struct NodoBomba {
    int fila = 0;
    int columna = 0;
    int alcance = 1;
    bool exploto = false;

    QTimer *mecha = nullptr;
    QTimer *llama = nullptr;

    Posicion *celdasLlama = nullptr;
    int cantLlamas = 0;

    NodoBomba *siguiente = nullptr;
};

class ColaBombas : public QObject
{
    Q_OBJECT

public:
    static const int MS_MECHA = 3000;
    static const int MS_LLAMA = 500;

    ColaBombas(MapaBomberman *mapa, QRecursiveMutex *candadoMapa, QObject *parent = nullptr);
    ~ColaBombas() override;

    ColaBombas(const ColaBombas &) = delete;
    ColaBombas &operator=(const ColaBombas &) = delete;

    bool colocar(int f, int c, int alcance);
    int bombasActivas() const;
    void limpiar();

signals:
    void celdaCambio(int f, int c);
    void llamaEn(int f, int c);
    void bloqueDestruido(int f, int c);

private:
    void explotar(NodoBomba *nodo);
    void detonar(NodoBomba *nodo, PilaExplosiones &pendientes);
    void apagarLlamas(NodoBomba *nodo);
    void agregarLlama(NodoBomba *nodo, int f, int c);
    NodoBomba *buscar(int f, int c) const;
    void quitarDeLista(NodoBomba *nodo);
    void borrarNodo(NodoBomba *nodo);

    MapaBomberman *m_mapa;
    QRecursiveMutex *m_candado;
    NodoBomba *m_cabeza = nullptr;
};

#endif
