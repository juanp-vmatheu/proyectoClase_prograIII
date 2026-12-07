//MapaBomberman: el terreno del nivel en una matriz dinamica CeldaMapa** (sin vector).
//Funciones: generar el nivel al azar, consultar celdas (limites, transitable, muro), poner y quitar
//bombas y llamas, danar bloques, recoger o soltar objetos y restaurarCelda() al cargar una partida.
//Estructura: crea, redimensiona y libera la matriz con new[]/delete[]; no se puede copiar.
//Relacion: es unico dueno de las celdas; JuegoEngine lo coordina, ColaBombas lo modifica,
//los Enemigo lo consultan desde el hilo y VistaJuego solo lo lee para dibujar.
#ifndef MAPATEMPORAL_H
#define MAPATEMPORAL_H

#include "Tipos.h"

class MapaBomberman
{
    CeldaMapa** mapa;
    int filas;
    int columnas;
public:

    MapaBomberman(int nFilas = 0, int nCol = 0);
    ~MapaBomberman();
    MapaBomberman(const MapaBomberman&)=delete;
    MapaBomberman& operator=(const MapaBomberman&)=delete;

    void generarNivel(const ParametrosTerreno& parametros);
    bool generarNivel(int nFilas, int nCol, const ParametrosTerreno& parametros);

    bool enLimites(int f, int c) const;
    bool esTransitable(int f, int c) const;
    bool esTransitableEspectral(int f, int c) const;
    bool esMuroFijo(int f, int c) const;
    bool esDestructible(int f, int c)const;
    bool esZonaAparicion(int f, int c) const;
    const CeldaMapa& celda(int f, int c)const;
    Posicion celdaLibreAleatoria()const;
    int getFilas() const;
    int getColumnas()const;
    Posicion posicionAparicion() const;
    ResultadoDaño dañarBloque(int f, int c);
    bool ponerBomba(int f, int c);
    bool quitarBomba(int f, int c);
    bool ponerLlamas(int f, int c);
    void quitarLlama(int f, int c);
    Contenido recogerContenido(int f, int c);
    bool soltarContenido(int f, int c, Contenido contenido);
    bool restaurarCelda(int f, int c, TipoCelda tipo, Contenido contenido, int resistencia);

    void imprimir();

private:
    void vaciarCelda();
    void colocarCeldasFijas();
    void reservarZonaAparicion();
    int contarCeldasDisponibles() const;
    void colocarBloquesDestructibles(int cantidad);
    void marcarCeldasReforzadas(int cantidad);
    void colocarContenido(Contenido tipo, int cantidad);

    Posicion elegirCelda(TipoCelda tipoRequerido, bool soloSinContenido)const;
    void liberar();
    bool redimensionar(int nFilas, int nCol);

};

#endif
