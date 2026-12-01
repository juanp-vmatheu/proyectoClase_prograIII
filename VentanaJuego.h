#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QElapsedTimer>
#include <QMainWindow>
#include <QString>
#include "JuegoEngine.h"

class QGraphicsScene;
class QPushButton;
class QTimer;
class VistaJuego;


class VentanaJuego : public QMainWindow
{
    Q_OBJECT

public:
    static const int MS_POR_TICK = 16;   //~60 cuadros por segundo

    explicit VentanaJuego(QWidget *parent = nullptr);
    ~VentanaJuego() override;

    VentanaJuego(const VentanaJuego &) = delete;
    VentanaJuego &operator=(const VentanaJuego &) = delete;

    QGraphicsScene *escena() const;

private slots:
    void tick();
    void alCambiarEstado(EstadoPartida estado);
    void abrirAyuda();

private:
    void mostrarNivel();
    void actualizarTitulo();
    void mostrarAviso(const QString &texto);

    JuegoEngine m_engine;
    VistaJuego *m_vista;
    QTimer *m_bucle;
    QElapsedTimer m_reloj;
    QPushButton *m_botonAyuda;
    QString m_aviso;
    QString m_titulo;
};

#endif
