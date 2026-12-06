#ifndef PANTALLAGAMEOVER_H
#define PANTALLAGAMEOVER_H

#include <QRect>
#include <QWidget>

//Explicacion: se pone encima del juego cuando el jugador muere.
//Solo avisa que opcion se eligio, la ventana decide que hacer.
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

#endif // PANTALLAGAMEOVER_H
