//PantallaRecords: tablas top 5 de historia y reto y los mejores del jugador.
//Funciones: mostrar() carga los records desde archivo y resalta el ultimo record nuevo.
//Estructura: QWidget pintado a mano con dos TablaRecords.
//Relacion: lee Archivos y el PerfilJugador; Aplicacion la abre desde el menu o al terminar.
#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H

#include <QPixmap>
#include <QWidget>
#include "Archivos.h"
#include "FuentePixel.h"

class PantallaRecords : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    explicit PantallaRecords(QWidget *parent = nullptr);

    void mostrar(ModoJuego modoNuevo = ModoJuego::Historia, int posicionNueva = -1);
    void setPerfil(const PerfilJugador *perfilJugador);

signals:
    void volver();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void dibujarTabla(QPainter &p, int y, const QString &titulo, const TablaRecords &tabla,
                      bool resaltar);
    static QString textoTiempo(int segundos);
    static QString textoNivel(int nivel);

    FuentePixel fuente;
    FuentePixel fuenteOro;
    FuentePixel fuenteGris;
    QPixmap hojaFuentes;
    QPixmap hojaNombre;

    TablaRecords historia;
    TablaRecords reto;
    ModoJuego modoResaltado = ModoJuego::Historia;
    int renglonResaltado = -1;
    const PerfilJugador *perfil = nullptr;
};

#endif
