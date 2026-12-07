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

//Explicacion: mapa para elegir nivel del modo historia. Dibuja
//la imagen assets/propios/mapa_niveles.png de fondo y encima un marcador por
//nivel: 1 (montana), 2 (templo), 3 (torre en el agua) y el oculto (arboleda).
//La franja gris de la imagen se tapa con el panel del titulo.
//Se maneja con flechas/WASD + Enter o con el mouse; Esc vuelve al menu.
//No decide que niveles estan abiertos: se lo pregunta a ProgresoNiveles.
class PantallaNiveles : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;
    static const int TOTAL_MARCADORES = 4;   //niveles 1, 2, 3 y oculto

    PantallaNiveles(const ProgresoNiveles *progreso, QWidget *parent = nullptr);

    //se llama cada vez que se abre (por si cambio el progreso).
    //[cambio] ya no hay modo libre: el modo reto no usa este mapa
    void mostrar();
    void setUsuario(const string &nombre);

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
    //Donde va cada marcador, en fraccion del ancho y alto de la ventana
    //(0.5, 0.5 = el centro). Cambialos para que caigan sobre tu mapa.
    static const QPointF POSICION[TOTAL_MARCADORES];
    static const int RADIO = 22;
    static const int RADIO_OCULTO = 16;   //la arboleda es chica

    //Panel que tapa la franja gris del mapa (en pixeles de la ventana).
    //Tiene forma de L: deja libre la arboleda de arriba a la izquierda.
    static const int PANEL_DERECHA = 470;   //donde termina la franja gris
    static const int PANEL_ABAJO = 121;
    static const int ARBOLEDA_ANCHO = 39;   //la arboleda va de x=0 a 39
    static const int ARBOLEDA_ARRIBA = 60;  //y de y=60 a 121

    static QRect rectVolver();   //[cambio]
    static int nivelDe(int marcador);   //marcador 3 -> NIVEL_OCULTO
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

    const ProgresoNiveles *progreso;   //es de main, aqui solo se lee
    FuentePixel fuente;
    FuentePixel fuenteOro;
    QPixmap fondo;          //mapa_niveles.png (puede estar vacio)
    QPixmap hojaFuentes;    //corazon del cursor

    int seleccion = 0;
    string usuario;
    bool guardada[TOTAL_MARCADORES] = {};
    QString aviso;
    QTimer *animacion;
    int cuadro = 0;
};

#endif // PANTALLANIVELES_H
