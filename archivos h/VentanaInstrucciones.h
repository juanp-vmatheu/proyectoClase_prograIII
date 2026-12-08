//VentanaInstrucciones: ventana de ayuda "Como jugar" con varias paginas.
//Funciones: dibuja cada pagina con sprites y texto y cambia de pagina con flechas o clic.
//Estructura: QDialog pintado a mano.
//Relacion: la abren MenuInicio, PantallaNiveles y VentanaJuego (boton ? o F1).
#ifndef VENTANAINSTRUCCIONES_H
#define VENTANAINSTRUCCIONES_H

#include <QDialog>
#include <QPixmap>
#include "FuentePixel.h"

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
    QPixmap m_hojaRupiaVerde;
    QPixmap m_hojaRupiaAzul;
    QPixmap m_hojaRupiaRoja;

    int m_pagina = 0;
};

#endif
