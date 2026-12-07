//Jugador: la ficha del personaje (vidas, rupias, bombas, alcance, velocidad, inmunidad).
//Funciones: reiniciar, prepararNivel, actualizar(dt) para la inmunidad, perderVidas, recogerObjeto,
//puedeColocarBomba y estado()/restaurar() para pasar los datos a un EstadoJugador.
//Estructura: solo datos y reglas, sin posicion, sin Qt y sin dibujar; limites en constantes privadas.
//Relacion: JuegoEngine es dueno de un Jugador; PanelInfo y VistaJuego lo leen; Archivos guarda
//su EstadoJugador dentro de la partida guardada.
#ifndef JUGADOR_H
#define JUGADOR_H
#include "Tipos.h"

class Jugador{
public:
    Jugador();

    void reiniciar();
    void prepararNivel();
    void actualizar(double tiempoPasado);

    bool perderVidas();
    bool estaVivo() const{
        return m_vidas>0;
    }
    bool esInvulnerable() const;
    double tiempoInvulnerable() const;

    bool puedeColocarBomba(int bombasPuestas) const;
    void recogerObjeto(Contenido c);

    int vidas() const;
    int monedas() const;
    int bombasMaximas() const;
    int alcanceLlama() const;
    double velocidad() const;

    EstadoJugador estado()const;
    void restaurar(const EstadoJugador& e);

    static int vidasMaximas(){
        return VIDAS_MAXIMAS;
    }
    int nivelVelocidad()const;

private:

    static constexpr int VIDAS_INICIALES = 3;
    static constexpr int VIDAS_MAXIMAS = VIDAS_INICIALES;
    static constexpr int BOMBAS_INICIALES = 1;
    static constexpr int BOMBAS_TOPE = 8;
    static constexpr int ALCANCE_INICIAL = 1;
    static constexpr int ALCANCE_TOPE = 8;
    static constexpr double VELOCIDAD_INICIAL = 4.0;
    static constexpr double VELOCIDAD_TOPE = 8.0;
    static constexpr double INCREMENTO_VELOCIDAD = 1.0;
    static constexpr double TIEMPO_INMUNIDAD = 2.0;

    int m_vidas;
    int m_monedas;
    int m_bombasMaximas;
    int m_alcanceLlama;
    double m_velocidad;
    double m_tiempoInvulnerable;

};

#endif
