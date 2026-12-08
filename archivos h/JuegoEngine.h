//JuegoEngine: el motor del juego; coordina toda la logica sin dibujar nada.
//Funciones: cargar niveles, mover al jugador, poner bombas, recoger objetos, tiempo, oleadas,
//puntaje, estados de la partida, guardarEstado()/continuarPartida() y pausa.
//Estructura: es dueno de MapaBomberman, Jugador, ColaBombas, ColaEnemigos y del hilo de enemigos
//(QThread + IAEnemigos); un QRecursiveMutex protege mapa y enemigos; FotoEnemigo* es la copia
//que lee la vista.
//Relacion: VentanaJuego lo controla; VistaJuego y PanelInfo lo leen por puntero const y se
//enteran de los cambios con sus senales.
#ifndef JUEGOENGINE_H
#define JUEGOENGINE_H

#include <QObject>
#include <QRecursiveMutex>
#include "Tipos.h"
#include "Movimiento.h"
#include "MapaTemporal.h"
#include "ConfigNivel.h"
#include "Jugador.h"
#include "ColaEnemigos.h"
class ColaBombas;
struct PartidaGuardada;
class IAEnemigos;
class QThread;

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

    void setMejoras(int bombasExtra, int alcanceExtra, double velocidadExtra);
    bool curarJugador();

    const MapaBomberman &mapa() const { return m_mapa; }
    const Jugador &jugador() const { return m_jugador; }
    const Movimiento &movimientoJugador() const { return m_movJugador; }
    Posicion celdaJugador() const;
    EstadoPartida estado() const { return m_estado; }
    int nivel() const { return m_nivel; }
    bool esTutorial() const { return m_esTutorial; }
    bool portalAbierto() const;
    bool hayNivelSiguiente() const;
    int puntaje() const { return m_puntaje; }
    int puntajeDelNivel() const { return m_puntaje - m_puntajeInicioNivel; }

    int tiempoRestante() const;
    double tiempoJugado() const { return m_tiempoJugado; }
    const ResumenPartida &resumen() const { return m_resumen; }
    int cantidadEnemigos() const { return m_cantFoto; }
    const FotoEnemigo &enemigo(int i) const { return m_foto[i]; }
    int enemigosVivos() const;

    bool moverEnemigosEnHilo(double dt);
    bool guardarEstado(PartidaGuardada &partida) const;
    bool continuarPartida(const PartidaGuardada &partida);
    void setPausa(bool pausa);
    int oleada() const { return m_oleada; }

signals:
    void celdaCambio(int fila, int columna);
    void jugadorCambio();
    void estadoCambio(EstadoPartida estado);
    void portalCerrado();
    void enemigosCambiaron();
    void oleadaLlego(int numero);

private slots:
    void alMoverseEnemigos();

private:
    bool cargarNivel(int numero);
    void actualizarFoto();
    void completarNivel();
    void herirJugador();
    void alHaberLlama(int fila, int columna);

    void moverJugador(double dt);
    bool puedeEntrar(Posicion p) const;
    bool intentarPaso(Direccion d);
    void procesarLlegada(int fila, int columna);
    EventoCelda jugadorLlegoA(int fila, int columna);

    void actualizarTiempo(double dt);

    void crearEnemigos(const ConfigNivel &cfg);
    void soltarElite(int cantidad);
    Posicion celdaParaEnemigo() const;
    void sumarEnemigosEliminados(int puntos, int eliminados);
    void soltarBonus(int fila, int columna);
    void actualizarOleadas(double dt);
    void soltarOleada(int cantidad);
    void reiniciarJugador();
    void aplicarMejorasTienda();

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

    int m_bombasExtra;
    int m_alcanceExtra;
    double m_velocidadExtra;
    double m_tiempoOleada;
    int m_oleada;

    mutable QRecursiveMutex m_candado;
    QThread *m_hiloEnemigos;
    IAEnemigos *m_ia;
    bool m_pausado;
    FotoEnemigo *m_foto;
    int m_cantFoto;
    int m_capFoto;
};

#endif
