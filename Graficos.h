#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <QColor>
#include <QPixmap>
#include <QRect>
#include "FuentePixel.h"

class QPainter;

//Funciones de apoyo para dibujar con las hojas de sprites.
//Se usan en el menu y en la ventana de instrucciones.

//Carga una hoja y vuelve transparentes hasta dos colores de fondo
QPixmap cargarHoja(const QString &ruta, const QColor &fondo1 = QColor(),
                   const QColor &fondo2 = QColor());

//Dibuja un pedazo de la hoja multiplicado por "escala" (sin suavizar)
void dibujarSprite(QPainter &p, const QPixmap &hoja, const QRect &origen,
                   int x, int y, int escala);

//Marco dorado (de la hoja de fuentes) con fondo negro adentro
void dibujarMarco(QPainter &p, const QPixmap &hojaFuentes, const QRect &destino,
                  int escala);

//Barra de troncos (de la pantalla de nombre) que sirve de cartel
void dibujarBarra(QPainter &p, const QPixmap &hojaNombre, const QRect &destino,
                  int escala);

//Rellena un rectangulo repitiendo una textura de la hoja
void rellenarTextura(QPainter &p, const QPixmap &hoja, const QRect &origen,
                     const QRect &destino, int escala);

//Boton "?" de ayuda: marco dorado chico con el signo adentro.
//Todas las ventanas lo ponen en la esquina de arriba a la derecha.
static const int TAM_BOTON_AYUDA = 48;
QRect rectBotonAyuda(int anchoVentana);
void dibujarBotonAyuda(QPainter &p, const QPixmap &hojaFuentes, const FuentePixel &fuente,
                       const QRect &destino);

#endif // GRAFICOS_H
