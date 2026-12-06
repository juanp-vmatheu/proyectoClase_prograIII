//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#ifndef TIENDA_H
#define TIENDA_H

#include <QPixmap>
#include <QRect>
#include <QWidget>
#include "Archivos.h"
#include "FuentePixel.h"

class QTimer;

//Explicacion: pantalla de la tienda. Se compran mejoras con las rupias
//que se ganan en los niveles. Todo se dibuja en paintEvent con las hojas
//de sprites y la fuente pixel (como el menu). Lo comprado se guarda en
//perfil.txt al momento. Flechas/WASD + Enter o mouse; Esc vuelve al menu.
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

    int nivelDe(int articulo) const;     //cuantos tiene comprados
    int maximoDe(int articulo) const;
    int precioDe(int articulo) const;    //precio del siguiente, -1 si ya esta al maximo
    void comprar(int articulo);
    int articuloEn(const QPoint &punto) const;
    void mostrarAviso(const QString &texto);
    void dibujarArticulo(QPainter &p, int articulo);

    PerfilJugador *perfil;   //es de main, aqui se cambia y se guarda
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

#endif // TIENDA_H
