//Tipos.h: tipos basicos que comparten la logica y la parte visual.
//Funciones: aPixel() pasa de celda a pixeles; valorMoneda() y esMoneda() dan el valor de cada rupia.
//Estructura: enums TipoCelda, Contenido y ResultadoDaño; structs Posicion, CeldaMapa, EstadoJugador,
//ParametrosTerreno y ResumenPartida; constantes del tablero (TAM_CELDA, FILAS_MAXIMAS, INICIO_JUGADOR...).
//Relacion: lo incluyen casi todas las clases (MapaBomberman, Jugador, JuegoEngine, VistaJuego, Archivos).
#ifndef TIPOS_H
#define TIPOS_H

constexpr int TAM_CELDA = 48;
inline int aPixel(int indice) {
    return indice * TAM_CELDA; }

enum class ResultadoDaño { noDañable,
                           Dañado,
                           Destruido };

struct EstadoJugador{
    int vidas;
    int monedas;
    int bombaMaximas;
    int alcanceLlamas;
    double velocidad;
};

enum class TipoCelda {
    Vacio,
    MuroFijo,
    Destructible,
    Reforzado
};

enum class Contenido {
    Nada,
    PowerUpFlama,
    PowerUpBomba,
    PowerUpVelocidad,
    MonedaVerde,
    MonedaAzul,
    MonedaRoja,
    Portal
};

constexpr int valorMoneda(Contenido c) {
    return c == Contenido::MonedaVerde ? 1
         : c == Contenido::MonedaAzul  ? 5
         : c == Contenido::MonedaRoja  ? 20 : 0;
}
constexpr bool esMoneda(Contenido c) { return valorMoneda(c) > 0; }

struct Posicion {
    int filas;
    int columnas;
};

struct ParametrosTerreno {
    int porcentajeDestructibles;
    int porcentajeReforzado;
    int powerUpsFlama;
    int powerUpsBomba;
    int powerUpsVelocidad;
    int monedas;
    int portales = 1;
};

struct CeldaMapa {
    TipoCelda tipo = TipoCelda::Vacio;
    Contenido contenido = Contenido::Nada;
    int resistencia = 0;
    bool tieneBomba = false;
    bool enLlamas = false;
};

struct ResumenPartida {
    int celdasRecorridas = 0;
    int bombasColocadas = 0;
    int bloquesDestruidos = 0;
    int objetosRecogidos = 0;
    int enemigosEliminados = 0;
    bool portalAlcanzado = false;
};

constexpr int RESISTENCIA_DESTRUCTIBLE = 1;
constexpr int RESISTENCIA_REFORZADO = 2;
constexpr Posicion INICIO_JUGADOR={1,1};
constexpr int DIMENSION_MINIMA = 5;
constexpr int FILAS_MAXIMAS = 21;
constexpr int COLUMNAS_MAXIMAS = 31;

#endif
