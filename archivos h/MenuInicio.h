#ifndef MENUINICIO_H
#define MENUINICIO_H

#include <QPixmap>
#include <QRect>
#include <QWidget>
#include "FuentePixel.h"

class QTimer;

//Explicacion: pantalla de inicio. Todo se dibuja en paintEvent con las
//hojas de sprites. Se maneja con flechas/WASD + Enter o con el mouse.
class MenuInicio : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    explicit MenuInicio(QWidget *parent = nullptr);
    void setJugador(const QString &nombre);

signals:
    void jugarHistoria();//se eligio "Modo historia"
    void jugarReto();//se eligio "Modo reto" (antes modo libre)
    void abrirTienda();//se eligio "Tienda"
    void abrirRecords();//se eligio "Records"
    void abrirOpciones();//se eligio "Opciones"
    void cerrarSesion();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    enum Opcion { Historia, Reto, Tienda, Records, Opciones, Sesion, Salir, TOTAL_OPCIONES };

    void activar(int opcion);
    int opcionEn(const QPoint &punto) const;
    void abrirAyuda();
    void mostrarAviso(const QString &texto);

    FuentePixel m_fuente;
    FuentePixel m_fuenteOro;

    QPixmap m_hojaTitulo;
    QPixmap m_hojaFuentes;
    QPixmap m_hojaNombre;
    QPixmap m_hojaLink;
    QPixmap m_hojaBombas;

    int m_opcion = Historia;
    QRect m_rectOpcion[TOTAL_OPCIONES];
    QRect m_rectAyuda;//boton "?" de la esquina
    QString m_aviso;//texto que se muestra un rato abajo
    QString m_jugador;

    QTimer *m_animacion;
    int m_cuadro = 0;//sube y baja el corazon del cursor
};

#endif // MENUINICIO_H
