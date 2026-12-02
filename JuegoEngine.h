#ifndef JUEGOENGINE_H
#define JUEGOENGINE_H

#include <QObject>
#include "Tipos.h"
#include "Movimiento.h"
#include "MapaTemporal.h"
#include "ConfigNivel.h"
#include "Jugador.h"
#include "ColaEnemigos.h"   //[cambio] enemigos

class ColaBombas;

enum class EstadoPartida {
    SinIniciar,
    Jugando,
    NivelCompletado,
    JuegoTerminado,
    GameOver
};

//Lo que paso cuando el jugador llego a una celda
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
//[cambio] velocidad base de los enemigos (celdas por segundo);
//se multiplica por factorVelocidadEnemigos de cada nivel. El jugador camina a 4.
constexpr double VELOCIDAD_ENEMIGO = 2.0;


class JuegoEngine : public QObject
{
    Q_OBJECT

public:
    explicit JuegoEngine(QObject *parent = nullptr);
    ~JuegoEngine() override;

    //ciclo
    bool nuevaPartida();
    bool iniciarEnNivel(int numero);   //[cambio] desde el mapa de niveles (1..4)
    bool iniciarTutorial();
    bool avanzarNivel();
    bool reintentarNivel();
    void actualizar(double dt);


    void setIntencion(Direccion d);
    void colocarBomba();

    // ---- Consultas: la vista y la ventana reguntan ----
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
    const ResumenPartida &resumen() const { return m_resumen; }
    const ColaEnemigos &enemigos() const { return listaEnemigos; }   //[cambio] la vista los dibuja
    int enemigosVivos() const;   //[cambio] paso a public para el panel

signals:
    void celdaCambio(int fila, int columna);
    void jugadorCambio();
    void estadoCambio(EstadoPartida estado);
    void portalCerrado();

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

    MapaBomberman m_mapa;
    Jugador m_jugador;
    ColaBombas *m_bombas;
    ColaEnemigos listaEnemigos;   //[cambio] lista enlazada de Enemigo* (polimorfica)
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
};

#endif // JUEGOENGINE_H
