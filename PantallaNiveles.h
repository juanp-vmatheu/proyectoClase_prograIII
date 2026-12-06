#ifndef PANTALLANIVELES_H
#define PANTALLANIVELES_H

#include <QPixmap>
#include <QPointF>
#include <QRect>
#include <QWidget>
#include "FuentePixel.h"
#include "ConfigNivel.h"

class QTimer;
class ProgresoNiveles;

//Explicacion: mapa para elegir nivel (modo libre). Dibuja la imagen
//assets/propios/mapa_niveles.png de fondo y encima un marcador por nivel:
//1, 2, 3 y el nivel oculto. Se maneja con flechas/WASD + Enter o con el
//mouse; Esc vuelve al menu.
//No decide que niveles estan abiertos: se lo pregunta a ProgresoNiveles.
class PantallaNiveles : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;
    static const int TOTAL_MARCADORES = 4;   //niveles 1, 2, 3 y oculto

    PantallaNiveles(const ProgresoNiveles *progreso, QWidget *parent = nullptr);

    void mostrar();   //se llama cada vez que se abre (por si cambio el progreso)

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

    static int nivelDe(int marcador);   //marcador 3 -> NIVEL_OCULTO
    QPoint centro(int marcador) const;
    int marcadorEn(const QPoint &punto) const;
    void elegir(int marcador);
    void mostrarAviso(const QString &texto);

    void dibujarFondo(QPainter &p);
    void dibujarCamino(QPainter &p);
    void dibujarMarcador(QPainter &p, int marcador);

    const ProgresoNiveles *progreso;   //es de main, aqui solo se lee
    FuentePixel fuente;
    FuentePixel fuenteOro;
    QPixmap fondo;          //mapa_niveles.png (puede estar vacio)
    QPixmap hojaNombre;     //barra de troncos para el titulo
    QPixmap hojaFuentes;    //corazon del cursor

    int seleccion = 0;
    QString aviso;
    QTimer *animacion;
    int cuadro = 0;
};

#endif // PANTALLANIVELES_H
