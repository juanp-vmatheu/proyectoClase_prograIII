//FuentePixel: escribe texto con la hoja de letras pixel del juego.
//Funciones: dibujar y dibujarCentrado en una escala, ancho del texto.
//Estructura: una hoja de letras teñida del color pedido.
//Relacion: la usan todas las pantallas dibujadas a mano (menu, tienda, records, sesion, panel).
#ifndef FUENTEPIXEL_H
#define FUENTEPIXEL_H

#include <QColor>
#include <QPixmap>
#include <QRect>
#include <QString>

class QPainter;

class FuentePixel
{
public:
    explicit FuentePixel(const QColor &relleno = Qt::white);

    void dibujar(QPainter &p, int x, int y, const QString &texto, int escala) const;
    void dibujarCentrado(QPainter &p, int centroX, int y, const QString &texto,
                         int escala) const;
    int ancho(const QString &texto, int escala) const;
    int alto(int escala) const { return ALTO_LETRA * escala; }

private:
    static const int ALTO_LETRA = 16;
    static const int ANCHO_CELDA = 8;
    static const int ESPACIO = 5;

    static QString limpiar(const QString &texto);

    QPixmap m_hoja;
    QRect m_letra[128];
};

#endif
