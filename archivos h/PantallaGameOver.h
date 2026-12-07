//PantallaGameOver: capa que aparece al perder todas las vidas.
//Funciones: muestra el puntaje y las opciones Reintentar o Volver.
//Estructura: QWidget hijo de VentanaJuego pintado a mano.
//Relacion: VentanaJuego la muestra y escucha reintentar y salirAlMenu.
#ifndef PANTALLAGAMEOVER_H
#define PANTALLAGAMEOVER_H

#include <QRect>
#include <QWidget>

class PantallaGameOver : public QWidget
{
    Q_OBJECT

public:
    explicit PantallaGameOver(QWidget *parent = nullptr);

    void mostrar(int puntaje);

signals:
    void reintentar();
    void salirAlMenu();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    enum Opcion { Reintentar, Salir, TOTAL_OPCIONES };

    void activar(int opcion);
    int opcionEn(const QPoint &punto) const;

    int m_opcion = Reintentar;
    int m_puntaje = 0;
    QRect m_rectOpcion[TOTAL_OPCIONES];
};

#endif
