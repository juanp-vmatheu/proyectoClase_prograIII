//ProgresoNiveles: que niveles de historia estan abiertos y cuales ya se ganaron.
//Funciones: desbloqueado, superado, registrarVictoria, reiniciar y condicion() (texto para abrirlo).
//Estructura: arreglo fijo de bool ganados, uno por nivel.
//Relacion: Aplicacion lo llena desde el PerfilJugador y PantallaNiveles lo lee para dibujar el mapa.
#ifndef PROGRESONIVELES_H
#define PROGRESONIVELES_H

#include <QString>
#include "ConfigNivel.h"

class ProgresoNiveles
{
public:
    ProgresoNiveles();

    bool desbloqueado(int nivel) const;
    bool superado(int nivel) const;
    void registrarVictoria(int nivel);
    void reiniciar();

    static QString condicion(int nivel);

private:
    static const int TOTAL = NIVEL_OCULTO + 1;
    bool ganados[TOTAL];
};

#endif
