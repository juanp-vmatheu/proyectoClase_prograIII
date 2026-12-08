//PanelInfo: panel izquierdo de la partida (nivel, vidas, rupias, tiempo, puntaje y avisos).
//Funciones: dibuja los datos y tiene los botones volver, reiniciar y salir.
//Estructura: QWidget pintado a mano con tres QPushButton.
//Relacion: lee JuegoEngine por puntero const; VentanaJuego conecta sus senales.
#ifndef PANELINFO_H
#define PANELINFO_H
#include <QPainter>
#include <QString>
#include <QWidget>
#include "Graficos.h"

class JuegoEngine;
class QPushButton;

class PanelInfo:public QWidget{
    Q_OBJECT
public:
    static const int ANCHO=200;
    static const int ALTO_MINIMO=528;

    explicit PanelInfo(const JuegoEngine *engine, QWidget *parent=nullptr);

    void actualizar(double dt);
    void alCargarNivel();
     void setAviso(const QString &texto);
    void setReiniciarActivo(bool activo);
    void setRupias(int rupiasNivel);
    void setManzana(bool tiene);

    signals:
    void volverPresionado();
    void reiniciarPresionado();
    void salirPresionado();
protected:
    void paintEvent(QPaintEvent *event)override;
    void resizeEvent(QResizeEvent *event) override;
private:
    QPushButton *crearBotones(IconoBoton, const QString &ayuda);
    QString textoNivel()const;
    int dibujarTitulo(QPainter &p, int y) const;
    int dibujarVidas(QPainter &p, int y) const;
    int dibujarPowerUps(QPainter &p, int y) const;
    int dibujarTiempo(QPainter &p, int y) const;
    int dibujarPuntaje(QPainter &p, int y) const;
    void dibujarAviso(QPainter &p, int y) const;

    void dibujarReloj(QPainter &p, int centroX, int y, int segundos,
                      const FuentePixel &fuente, const QColor &color, int escala) const;
    const JuegoEngine *m_engine;
    FuentePixel m_blanca;
    FuentePixel m_oro;
    FuentePixel m_roja;
    QPixmap m_hojaFuentes;
    QPixmap m_hojaItems;
    QPixmap m_hojaRupia;
    QPushButton *m_botonVolver;
    QPushButton *m_botonReiniciar;
    QPushButton *m_botonSalir;
    QString m_aviso;

    int m_vidasAntes = 0;
    int m_indiceParpadeo = -1;
    double m_parpadeo = 0.0;

    int m_puntaje = -1;
    int m_segJugados = -1;
    int m_segRestantes = -1;
    int m_bombas = -1;
    int m_alcance = -1;
    int m_velocidad = -1;
    int m_rupiasNivel = 0;
    bool m_tieneManzana = false;

};
#endif
