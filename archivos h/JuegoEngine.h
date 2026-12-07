#ifndef JUEGOENGINE_H
#define JUEGOENGINE_H

#include <QObject>
#include "Tipos.h"
#include "Movimiento.h"
#include "MapaTemporal.h"
#include "ConfigNivel.h"
#include "Jugador.h"
#include "ColaEnemigos.h"
class ColaBombas;

enum class EstadoPartida {
    SinIniciar,
    Jugando,
    NivelCompletado,
    JuegoTerminado,
    GameOver
};


enum class EventoCelda {
    Nada,
    ObjetoRecogido,
    PortalCerrado,
    NivelCompletado,
    JuegoTerminado
};

constexpr int PUNTOS_MONEDA = 50;
constexpr int PUNTOS_POWERUP = 20;
constexpr int PUNTOS_NIVEL_COMPLETADO = 1000;
constexpr int PUNTOS_POR_SEGUNDO_RESTANTE = 10;

constexpr double VELOCIDAD_ENEMIGO = 2.0;


class JuegoEngine : public QObject
{
    Q_OBJECT

public:
    explicit JuegoEngine(QObject *parent = nullptr);
    ~JuegoEngine() override;


    bool nuevaPartida();
    bool iniciarEnNivel(int numero);
    bool iniciarTutorial();
    bool avanzarNivel();
    bool reintentarNivel();
    void actualizar(double dt);


    void setIntencion(Direccion d);
    void colocarBomba();

    //[cambio] tienda: mejoras compradas que se suman al empezar cada partida
    void setMejoras(int bombasExtra, int alcanceExtra, double velocidadExtra);
    bool curarJugador();   //manzana: +1 vida (false si ya tiene todas)


    const MapaBomberman &mapa() const { return m_mapa; }
    const Jugador &jugador() const { return m_jugador; }
    const Movimiento &movimientoJugador() const { return m_movJugador; }
    Posicion celdaJugador() const;        //la celda que ocupa (la mas cercana)
    EstadoPartida estado() const { return m_estado; }
    int nivel() const { return m_nivel; }
    bool esTutorial() const { return m_esTutorial; }
    bool portalAbierto() const;
    bool hayNivelSiguiente() const;
    int puntaje() const { return m_puntaje; }
    int puntajeDelNivel() const { return m_puntaje - m_puntajeInicioNivel; }

    int tiempoRestante() const;           //segundos enteros, para el panel
    double tiempoJugado() const { return m_tiempoJugado; }
    const ResumenPartida &resumen() const { return m_resumen; }
    const ColaEnemigos &enemigos() const { return listaEnemigos; }
    int enemigosVivos() const;
    int tiempoJugado() const { return static_cast<int>(m_tiempoJugado); }   //[cambio] para los records
    int oleada() const { return m_oleada; }   //[cambio] modo reto

signals:
    void celdaCambio(int fila, int columna);
    void jugadorCambio();
    void estadoCambio(EstadoPartida estado);
    void portalCerrado();
    void oleadaLlego(int numero);   //[cambio] modo reto

private:
    bool cargarNivel(int numero);
    void completarNivel();
    void herirJugador();
    void alHaberLlama(int fila, int columna);

    //Movimiento del jugador
    void moverJugador(double dt);
    bool puedeEntrar(Posicion p) const;
    bool intentarPaso(Direccion d);
    void procesarLlegada(int fila, int columna);
    EventoCelda jugadorLlegoA(int fila, int columna);

    void actualizarTiempo(double dt);

    //[cambio] enemigos
    void crearEnemigos(const ConfigNivel &cfg);
    void soltarElite(int cantidad);
    Posicion celdaParaEnemigo() const;
    void moverEnemigos(double dt);
    void sumarEnemigosEliminados(int puntos, int eliminados);
    void soltarBonus(int fila, int columna);
    //[cambio] modo reto y tienda
    void actualizarOleadas(double dt);
    void soltarOleada(int cantidad);
    void reiniciarJugador();

    MapaBomberman m_mapa;
    Jugador m_jugador;
    ColaBombas *m_bombas;
    ColaEnemigos listaEnemigos;
    Movimiento m_movJugador;
    Direccion m_intencion;

    ConfigNivel m_config;
    ResumenPartida m_resumen;
    EstadoPartida m_estado;
    int m_nivel;
    bool m_esTutorial;
    int m_puntaje;
    int m_puntajeInicioNivel;
    double m_tiempoRestante;
    bool m_tiempoAgotado;
    double m_tiempoJugado;

    //[cambio] mejoras de la tienda y oleadas del modo reto
    int m_bombasExtra;
    int m_alcanceExtra;
    double m_velocidadExtra;
    double m_tiempoOleada;
    int m_oleada;
};

#endif // JUEGOENGINE_H
