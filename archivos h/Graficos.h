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
//[cambio] Boton "volver" (flecha de IconoBoton::Volver): esquina de arriba a la izquierda
static const int TAM_BOTON_VOLVER = 44;
QRect rectBotonVolver();
void dibujarBotonAyuda(QPainter &p, const QPixmap &hojaFuentes, const FuentePixel &fuente,
                       const QRect &destino);

//Sprite propio de assets/propios (":/propios/nombre.png"), escalado a
//tam x tam sin deformarlo. Si no existe se dibuja un cuadro del color marcador.
QPixmap cargarPropio(const QString &nombre, int tam, const QColor &marcador);

//[cambio] Hoja propia completa (":/propios/nombre.png") con el fondo
//transparente. Devuelve un QPixmap vacio si el archivo no existe.
QPixmap cargarHojaPropia(const QString &nombre);

//[cambio] Recorta un cuadro de la hoja y lo pone en una celda tam x tam,
//con los pies abajo. Si "espejo" es true lo voltea (izquierda <-> derecha).
//Si la hoja esta vacia sale un cuadro del color marcador.
QPixmap cuadroEnCelda(const QPixmap &hoja, const QRect &origen, int tam, bool espejo,
                      const QColor &marcador);

//Fuente de las pantallas de game over y opciones. Si en recursos.qrc
//existe ":/propios/fuente.ttf" se usa esa; si no, Consolas.
QFont fuentePropia(int puntos, bool negrita = false);

#endif // GRAFICOS_H
