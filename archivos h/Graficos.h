//Graficos: funciones de dibujo compartidas por todas las pantallas.
//Funciones: dibujarSprite, dibujarMarco, dibujarBarra, rellenarTextura, iconos de botones
//(ayuda, volver, reiniciar, salir), rectBotonVolver y fuentePropia.
//Estructura: solo funciones libres que reciben un QPainter; no guardan estado.
//Relacion: las usan MenuInicio, PantallaNiveles, Tienda, PantallaRecords, PantallaSesion,
//PanelInfo, PantallaGameOver y VentanaInstrucciones.
#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <QColor>
#include <QFont>
#include <QPixmap>
#include <QRect>
#include "FuentePixel.h"

class QPainter;

enum class IconoBoton { Ayuda, Volver, Reiniciar, Salir };
void dibujarIconoBoton(QPainter &p, IconoBoton tipo, const QRect &destino,
                       const QPixmap &hojaFuentes, const FuentePixel &fuente);
QPixmap iconoBoton(IconoBoton tipo, int tam);

QPixmap cargarHoja(const QString &ruta, const QColor &fondo1 = QColor(),
                   const QColor &fondo2 = QColor());

void dibujarSprite(QPainter &p, const QPixmap &hoja, const QRect &origen,
                   int x, int y, int escala);

void dibujarMarco(QPainter &p, const QPixmap &hojaFuentes, const QRect &destino,
                  int escala);

void dibujarBarra(QPainter &p, const QPixmap &hojaNombre, const QRect &destino,
                  int escala);

void rellenarTextura(QPainter &p, const QPixmap &hoja, const QRect &origen,
                     const QRect &destino, int escala);

static const int TAM_BOTON_AYUDA = 48;
QRect rectBotonAyuda(int anchoVentana);
static const int TAM_BOTON_VOLVER = 44;
QRect rectBotonVolver();
void dibujarBotonAyuda(QPainter &p, const QPixmap &hojaFuentes, const FuentePixel &fuente,
                       const QRect &destino);

QPixmap cargarPropio(const QString &nombre, int tam, const QColor &marcador);

QPixmap cargarHojaPropia(const QString &nombre);

QPixmap cuadroEnCelda(const QPixmap &hoja, const QRect &origen, int tam, bool espejo,
                      const QColor &marcador);

QFont fuentePropia(int puntos, bool negrita = false);

#endif
