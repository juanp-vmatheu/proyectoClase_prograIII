//PantallaNiveles: mapa del modo historia para elegir nivel.
//Funciones: dibuja el camino y los marcadores, marca los niveles con partida guardada y
//emite nivelElegido o volver.
//Estructura: QWidget pintado a mano; guarda que niveles tienen partida al mostrarse.
//Relacion: lee ProgresoNiveles y usa hayPartida() de Archivos; Aplicacion abre el juego.
#ifndef PANTALLANIVELES_H
#define PANTALLANIVELES_H

#include <QPixmap>
#include <QPointF>
#include <QRect>
#include <QWidget>
#include "FuentePixel.h"
#include "ConfigNivel.h"
#include <string>

class QTimer;
class ProgresoNiveles;
struct PerfilJugador;

class PantallaNiveles : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;
    static const int TOTAL_MARCADORES = 4;

    PantallaNiveles(const ProgresoNiveles *progreso, QWidget *parent = nullptr);

    void mostrar();
    void setUsuario(const string &nombre);
    void setPerfil(const PerfilJugador *perfilJugador);

signals:
    void nivelElegido(int nivel);
    void volver();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    static const QPointF POSICION[TOTAL_MARCADORES];
    static const int RADIO = 22;
    static const int RADIO_OCULTO = 16;

    static const int PANEL_DERECHA = 470;
    static const int PANEL_ABAJO = 121;
    static const int ARBOLEDA_ANCHO = 39;
    static const int ARBOLEDA_ARRIBA = 60;

    static QRect rectVolver();
    static int nivelDe(int marcador);
    QPoint centro(int marcador) const;
    static int radio(int marcador);
    bool abierto(int nivel) const;
    int marcadorEn(const QPoint &punto) const;
    void elegir(int marcador);
    void mostrarAviso(const QString &texto);

    void dibujarFondo(QPainter &p);
    void dibujarCamino(QPainter &p);
    void dibujarMarcador(QPainter &p, int marcador);
    void dibujarPanel(QPainter &p);

    const ProgresoNiveles *progreso;
    FuentePixel fuente;
    FuentePixel fuenteOro;
    QPixmap fondo;
    QPixmap hojaFuentes;
    QPixmap hojaRupia;

    int seleccion = 0;
    string usuario;
    const PerfilJugador *perfil = nullptr;
    bool guardada[TOTAL_MARCADORES] = {};
    QString aviso;
    QTimer *animacion;
    int cuadro = 0;
};

#endif
