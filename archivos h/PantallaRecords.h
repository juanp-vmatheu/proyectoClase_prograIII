//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H

#include <QPixmap>
#include <QWidget>
#include "Archivos.h"
#include "FuentePixel.h"

//Explicacion: muestra los 5 mejores puntajes del modo historia y los 5
//del modo reto. Cada vez que se abre vuelve a leer los archivos.
//Si se acaba de entrar a la tabla, ese renglon sale en dorado.
class PantallaRecords : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    explicit PantallaRecords(QWidget *parent = nullptr);

    //posicionNueva = renglon a resaltar (-1 = ninguno)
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

#endif // PANTALLARECORDS_H
