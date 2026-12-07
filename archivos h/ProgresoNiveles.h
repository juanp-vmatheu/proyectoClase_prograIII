#ifndef PROGRESONIVELES_H
#define PROGRESONIVELES_H

#include <QString>
#include "ConfigNivel.h"

//Explicacion: guarda que niveles ya supero el jugador y decide cuales
//se pueden elegir en el mapa de niveles. Es solo logica (no dibuja nada):
//la pantalla del mapa le pregunta y dibuja segun la respuesta.
//
//Reglas:
// - Modo historia: los niveles se abren uno tras otro. El 1 siempre esta
//   abierto, el 2 se abre al ganar el 1 y el 3 al ganar el 2.
// - El nivel oculto se abre al superar el nivel 3.
// - [cambio] El modo reto no pasa por aqui (siempre esta abierto).
//[cambio] main guarda los niveles ganados en perfil.txt y al abrir el
//juego se los vuelve a pasar con registrarVictoria().
class ProgresoNiveles
{
public:
    ProgresoNiveles();

    bool desbloqueado(int nivel) const;
    bool superado(int nivel) const;
    void registrarVictoria(int nivel);
    void reiniciar();   //lo llama main cuando se gana un nivel

    //texto para explicar como abrir un nivel cerrado
    static QString condicion(int nivel);

private:
    static const int TOTAL = NIVEL_OCULTO + 1;   //posiciones 0..4 (0 = tutorial)
    bool ganados[TOTAL];
};

#endif // PROGRESONIVELES_H
