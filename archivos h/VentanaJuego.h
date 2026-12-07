#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QElapsedTimer>
#include <QMainWindow>
#include <QString>
#include "JuegoEngine.h"
#include "PanelInfo.h"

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
    static const int MS_POR_TICK = 16;   //~60 cuadros por segundo

    //[cambio] nivelInicial: 1 = modo historia; otro = el que se eligio en el mapa
    explicit VentanaJuego(Sonido *sonido, int nivelInicial = 1, QWidget *parent = nullptr);
    ~VentanaJuego() override;

    VentanaJuego(const VentanaJuego &) = delete;
    VentanaJuego &operator=(const VentanaJuego &) = delete;

    QGraphicsScene *escena() const;

signals:
    void nivelSuperado(int nivel);   //[cambio] avisa a main para el progreso del mapa

private slots:
    void tick();
    void alCambiarEstado(EstadoPartida estado);
    void abrirAyuda();
    void reintentar();
    void sonarCelda(int fila, int columna);
    void sonarJugador();

private:
    void mostrarNivel();
    void actualizarTitulo();
    void mostrarAviso(const QString &texto);

    JuegoEngine m_engine;
    PanelInfo *m_panel;
    VistaJuego *m_vista;
    QTimer *m_bucle;
    QElapsedTimer m_reloj;
    QPushButton *m_botonAyuda;
    PantallaGameOver *m_gameOver;
    Sonido *m_sonido;   //es de main, aqui solo se usa
    int m_vidasAntes = 0;
    int m_puntajeAntes = 0;
    QString m_aviso;
    QString m_titulo;
};

#endif
