//MenuInicio: menu principal (historia, reto, tienda, records, opciones, cerrar sesion, salir).
//Funciones: dibuja las opciones con cursor, responde a teclado y raton, boton de ayuda y saludo al jugador.
//Estructura: QWidget pintado a mano en paintEvent.
//Relacion: Aplicacion escucha sus senales para abrir el mapa, el reto, la tienda, los records o cerrar sesion.
#ifndef MENUINICIO_H
#define MENUINICIO_H

#include <QPixmap>
#include <QRect>
#include <QWidget>
#include "FuentePixel.h"

class QTimer;

class MenuInicio : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    explicit MenuInicio(QWidget *parent = nullptr);
    void setJugador(const QString &nombre);

signals:
    void jugarHistoria();
    void jugarReto();
    void abrirTienda();
    void abrirRecords();
    void abrirOpciones();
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
    QRect m_rectAyuda;
    QString m_aviso;
    QString m_jugador;

    QTimer *m_animacion;
    int m_cuadro = 0;
};

#endif
