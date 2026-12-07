//Tienda: pantalla para comprar mejoras con rupias (saco, vara de fuego, botas, manzana).
//Funciones: dibuja los articulos con precio y nivel, compra con teclado o raton y guarda el perfil.
//Estructura: QWidget pintado a mano; las reglas de precio estan en Archivos.
//Relacion: modifica el PerfilJugador de Aplicacion; JuegoEngine aplica las mejoras con setMejoras.
#ifndef TIENDA_H
#define TIENDA_H

#include <QPixmap>
#include <QRect>
#include <QWidget>
#include "Archivos.h"
#include "FuentePixel.h"

class QTimer;

class Tienda : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    Tienda(PerfilJugador *perfilJugador, QWidget *parent = nullptr);

    void mostrar();

signals:
    void volver();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    enum Articulo { Saco, Vara, Botas, Manzana, TOTAL_ARTICULOS };

    int nivelDe(int articulo) const;
    int maximoDe(int articulo) const;
    int precioDe(int articulo) const;
    void comprar(int articulo);
    int articuloEn(const QPoint &punto) const;
    void mostrarAviso(const QString &texto);
    void dibujarArticulo(QPainter &p, int articulo);

    PerfilJugador *perfil;
    FuentePixel fuente;
    FuentePixel fuenteOro;
    FuentePixel fuenteGris;
    QPixmap hojaFuentes;
    QPixmap hojaNombre;
    QPixmap hojaItems;
    QPixmap hojaVendedor;

    int seleccion = Saco;
    QRect rectArticulo[TOTAL_ARTICULOS];
    QString aviso;
    QTimer *animacion;
    int cuadro = 0;
};

#endif
