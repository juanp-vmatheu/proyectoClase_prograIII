#ifndef VENTANAINSTRUCCIONES_H
#define VENTANAINSTRUCCIONES_H

#include <QDialog>
#include <QPixmap>
#include "FuentePixel.h"

//Explicacion: ventana de ayuda que explica como se juega. Se abre con el
//boton "?" o con F1 desde cualquier ventana. Tiene 3 paginas que se cambian
//con las flechas. Cada renglon tiene un icono (de las hojas de sprites) y su texto.
class VentanaInstrucciones : public QDialog
{
    Q_OBJECT

public:
    static const int ANCHO = 720;
    static const int ALTO = 680;
    static const int TOTAL_PAGINAS = 3;

    explicit VentanaInstrucciones(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    //un renglon: de que hoja sale el icono, que pedazo, y el texto
    struct Renglon {
        const QPixmap *hoja;
        QRect icono;
        QString texto;
        bool esTitulo;
    };

    void dibujarRenglon(QPainter &p, const Renglon &r, int y) const;
    void cambiarPagina(int paso);

    FuentePixel m_fuente;
    FuentePixel m_fuenteOro;

    QPixmap m_hojaFuentes;
    QPixmap m_hojaNombre;
    QPixmap m_hojaLink;
    QPixmap m_hojaBombas;
    QPixmap m_hojaOverworld;
    QPixmap m_hojaCastillo;
    QPixmap m_hojaItems;

    int m_pagina = 0;
};

#endif // VENTANAINSTRUCCIONES_H
