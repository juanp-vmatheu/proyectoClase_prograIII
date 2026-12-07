//Movimiento.h: movimiento de celda a celda, igual para el jugador y los enemigos.
//Funciones: deltaFila/deltaColumna, opuesta, vecina, mismaCelda, celdaOcupada y fila/columnaExacta
//(posicion con decimales para dibujar el paso a medias).
//Estructura: enum Direccion y struct Movimiento (celda, paso, orientacion, progreso de 0 a 1).
//Relacion: lo usan JuegoEngine (jugador), Enemigo (enemigos) y VistaJuego (dibujar en su lugar).
#ifndef MOVIMIENTO_H
#define MOVIMIENTO_H

#include "Tipos.h"

enum class Direccion { Ninguna, Arriba, Abajo, Izquierda, Derecha };

constexpr int deltaFila(Direccion d) {
    return d == Direccion::Arriba ? -1 : (d == Direccion::Abajo ? 1 : 0);
}
constexpr int deltaColumna(Direccion d) {
    return d == Direccion::Izquierda ? -1 : (d == Direccion::Derecha ? 1 : 0);
}
constexpr Direccion opuesta(Direccion d) {
    return d == Direccion::Arriba    ? Direccion::Abajo
           : d == Direccion::Abajo     ? Direccion::Arriba
           : d == Direccion::Izquierda ? Direccion::Derecha
           : d == Direccion::Derecha   ? Direccion::Izquierda
                                       : Direccion::Ninguna;
}
constexpr Posicion vecina(Posicion p, Direccion d) {
    return { p.filas + deltaFila(d), p.columnas + deltaColumna(d) };
}
constexpr bool mismaCelda(Posicion a, Posicion b) {
    return a.filas == b.filas && a.columnas == b.columnas;
}

struct Movimiento {
    Posicion celda = { 0, 0 };
    Direccion paso = Direccion::Ninguna;
    Direccion orientacion = Direccion::Abajo;
    double progreso = 0.0;
};

inline bool enMovimiento(const Movimiento &m) {
    return m.paso != Direccion::Ninguna; }

inline Posicion destino(const Movimiento &m) {
    return vecina(m.celda, m.paso); }

inline Posicion celdaOcupada(const Movimiento &m) {
    return (enMovimiento(m) && m.progreso >= 0.5) ? destino(m) : m.celda; }

inline double filaExacta(const Movimiento &m) {
    return m.celda.filas + deltaFila(m.paso) * m.progreso; }
inline double columnaExacta(const Movimiento &m) {
    return m.celda.columnas + deltaColumna(m.paso) * m.progreso; }

#endif
