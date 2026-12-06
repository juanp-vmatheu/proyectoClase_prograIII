#ifndef PROGRESONIVELES_H
#define PROGRESONIVELES_H

#include "ConfigNivel.h"

//Explicacion: guarda que niveles ya supero el jugador y decide cuales
//se pueden elegir en el mapa de niveles. Es solo logica (no dibuja nada):
//la pantalla del mapa le pregunta y dibuja segun la respuesta.
//
//Regla: los niveles 1, 2 y 3 siempre se pueden elegir (el enunciado pide
//"seleccionar niveles o avanzar progresivamente"). El nivel oculto se
//desbloquea cuando se supera el nivel 3, en cualquier modo de juego.
//El progreso dura mientras el programa este abierto.
class ProgresoNiveles
{
public:
    ProgresoNiveles();

    bool desbloqueado(int nivel) const;
    bool superado(int nivel) const;
    void registrarVictoria(int nivel);   //lo llama main cuando se gana un nivel

    static const char *condicionOculto();   //texto para explicar como abrirlo

private:
    static const int TOTAL = NIVEL_OCULTO + 1;   //posiciones 0..4 (0 = tutorial)
    bool ganados[TOTAL];
};

#endif // PROGRESONIVELES_H
