//VentanaJuego: ventana de una partida; es el controlador entre logica y vista.
//Funciones: tick() del QTimer de 16 ms llama a engine.actualizar(dt) y luego a vista y panel;
//maneja ayuda, manzana, sonidos, reintentar, game over y guardar la partida al cerrar.
//Estructura: contiene JuegoEngine, PanelInfo, VistaJuego, PantallaGameOver y el QTimer.
//Relacion: la abre Aplicacion; usa Archivos para guardar partidas y rupias; avisa con
//nivelSuperado y partidaTerminada.
#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QElapsedTimer>
#include <QMainWindow>
#include <QString>
#include "JuegoEngine.h"
#include "PanelInfo.h"
#include "Archivos.h"

class QGraphicsScene;
class QPushButton;
class QTimer;
class VistaJuego;
class PantallaGameOver;
class Sonido;

class VentanaJuego : public QMainWindow
{
    Q_OBJECT

public:
    static const int MS_POR_TICK = 16;

    VentanaJuego(Sonido *sonido, PerfilJugador *perfil, int nivelInicial = 1,
                 QWidget *parent = nullptr);
    ~VentanaJuego() override;

    VentanaJuego(const VentanaJuego &) = delete;
    VentanaJuego &operator=(const VentanaJuego &) = delete;

    QGraphicsScene *escena() const;

signals:
    void nivelSuperado(int nivel);
    void partidaTerminada(int puntaje, int nivel, int segundos);

private slots:
    void tick();
    void alCambiarEstado(EstadoPartida estado);
    void abrirAyuda();
    void reintentar();
    void sonarCelda(int fila, int columna);
    void sonarJugador();
    void usarManzana();
    void reiniciarNivel();
    void salirDelJuego();

private:
    void mostrarNivel();
    void actualizarTitulo();
    void mostrarAviso(const QString &texto);
    void guardarRupias();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    JuegoEngine m_engine;
    PanelInfo *m_panel;
    VistaJuego *m_vista;
    QTimer *m_bucle;
    QElapsedTimer m_reloj;
    QPushButton *m_botonAyuda;
    PantallaGameOver *m_gameOver;
    Sonido *m_sonido;
    int m_vidasAntes = 0;
    int m_puntajeAntes = 0;
    QString m_aviso;
    QString m_titulo;

    PerfilJugador *m_perfil;
    int m_monedasInicioNivel = 0;
    int m_puntajeMaximo = 0;
    bool m_avisoCierre = false;
};

#endif
