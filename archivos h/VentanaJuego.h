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
    static const int MS_POR_TICK = 16;   //~60 cuadros por segundo

    //[cambio] nivelInicial: el que se eligio en el mapa o NIVEL_RETO.
    //perfil: rupias y compras de la tienda (es de main)
    VentanaJuego(Sonido *sonido, PerfilJugador *perfil, int nivelInicial = 1,
                 QWidget *parent = nullptr);
    ~VentanaJuego() override;

    VentanaJuego(const VentanaJuego &) = delete;
    VentanaJuego &operator=(const VentanaJuego &) = delete;

    QGraphicsScene *escena() const;

signals:
    void nivelSuperado(int nivel);   //[cambio] avisa a main para el progreso del mapa
    //[cambio] al cerrar la ventana: main revisa si entra a los records
    void partidaTerminada(int puntaje, int nivel, int segundos);

private slots:
    void tick();
    void alCambiarEstado(EstadoPartida estado);
    void abrirAyuda();
    void reintentar();
    void sonarCelda(int fila, int columna);
    void sonarJugador();
    void usarManzana();   //[cambio]
    void reiniciarNivel();   //[cambio] boton del panel
    void salirDelJuego();    //[cambio] boton del panel

private:
    void mostrarNivel();
    void actualizarTitulo();
    void mostrarAviso(const QString &texto);
    void guardarRupias();   //[cambio]

protected:
    void closeEvent(QCloseEvent *event) override;   //[cambio]

private:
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

    //[cambio] tienda y records
    PerfilJugador *m_perfil;   //es de main
    int m_monedasInicioNivel = 0;
    int m_puntajeMaximo = 0;
    bool m_avisoCierre = false;
};

#endif
