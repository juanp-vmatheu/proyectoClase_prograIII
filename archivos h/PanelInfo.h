#ifndef PANELINFO_H
#define PANELINFO_H
// esta clase es la que contiene la informacion
//d la partidad y del jugador durante una partida
//aparece: vidas, puntaje, timepo, powers ups
#include <QPainter>
#include <Qstring>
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

    signals:// anuncia que ocurrio, y no necesita saber
    //que otros componentes deben conocer la informaion
    void volverPresionado(); //es una señal que se emite para avisar que el boton
        //de volver esta presionado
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
    const JuegoEngine *m_engine; //consultamos a la logica del jeugo como van los
    //resulatdos para tener datos actualizados
    FuentePixel m_blanca;
    FuentePixel m_oro;
    FuentePixel m_roja;
    QPixmap m_hojaFuentes;
    QPixmap m_hojaItems;
    //objetos QPushButton para botones presionables
    QPushButton *m_botonVolver;
    QPushButton *m_botonReiniciar;
    QPushButton *m_botonSalir;
    QString m_aviso;

    //variables para controlar el parpedeo de los corazones
    //y darle realismo al jeugo credo xd
    int m_vidasAntes = 0;
    int m_indiceParpadeo = -1;
    double m_parpadeo = 0.0;

    //varaibles que se actuializan al haber cambios en la partida:
    int m_puntaje = -1;
    int m_segJugados = -1;
    int m_segRestantes = -1;
    int m_bombas = -1;
    int m_alcance = -1;
    int m_velocidad = -1;

};
#endif // PANELINFO_H
