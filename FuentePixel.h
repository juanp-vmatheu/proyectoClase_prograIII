#ifndef FUENTEPIXEL_H
#define FUENTEPIXEL_H

#include <QColor>
#include <QPixmap>
#include <QRect>
#include <QString>

class QPainter;

//Explicacion: dibuja texto usando las letras de la hoja de fuentes
//(cada letra mide 8x16 en la hoja). El ancho de cada letra se calcula
//buscando la ultima columna con pixeles, asi la "i" ocupa menos que la "m".
//Las tildes y la ñ se cambian por la letra sin tilde porque la hoja no las trae.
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
    QRect m_letra[128];//rectangulo de cada caracter ASCII en la hoja
};

#endif // FUENTEPIXEL_H
