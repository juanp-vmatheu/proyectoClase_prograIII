#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QPixmap>
#include "Tipos.h"
#include "Movimiento.h"

class QGraphicsScene;
class QGraphicsPixmapItem;
class JuegoEngine;


class VistaJuego : public QGraphicsView
{
    Q_OBJECT

public:
    explicit VistaJuego(QWidget *parent = nullptr);
    ~VistaJuego() override;

    VistaJuego(const VistaJuego &) = delete;
    VistaJuego &operator=(const VistaJuego &) = delete;

    void cargar(const JuegoEngine *engine);
    const QPixmap &spriteEnemigo(int nivel, Direccion mirada = Direccion::Abajo, int cuadro = 0) const;
    void sincronizar(double dt);

public slots:
    void actualizarCelda(int fila, int columna);

signals:
    void intencionCambiada(Direccion direccion);
    void bombaSolicitada();
    void manzanaSolicitada();   //[cambio] tecla E

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
    //[cambio] lo que se ve a la vez. Si el mapa es mas grande (modo reto)
    //la camara sigue al jugador.
    static const int FILAS_VISIBLES = 15;
    static const int COLUMNAS_VISIBLES = 19;
    void moverCamara();

    static Direccion direccionDeTecla(int tecla);
    static QColor colorDe(const CeldaMapa &celda);


    static QPixmap recortar(const QPixmap &hoja, int x, int y, int ancho, int alto,
                            const QColor &respaldo);

    static QPixmap recortarCentrado(const QPixmap &hoja, int x, int y, int ancho, int alto,
                                    const QColor &respaldo);
    void cargarSprites();
    void cargarSpritesLink();
    const QPixmap &spriteDe(const CeldaMapa &celda) const;
    const QPixmap *spriteEncimaDe(const CeldaMapa &celda) const;
    void actualizarSpriteJugador();
    void setPortalAbierto(bool abierto);
    void liberarItems();
    //[cambio] enemigos: un item de la escena por enemigo
    void asegurarItemsEnemigo(int cantidad);
    void sincronizarEnemigos();

    QGraphicsScene *m_escena;
    const JuegoEngine *m_engine = nullptr;   //solo lectura

    int m_filas = 0;
    int m_columnas = 0;
    QGraphicsPixmapItem ***m_items = nullptr;   //suelo o bloque de cada celda
    QGraphicsPixmapItem ***m_encima = nullptr;  //bomba, llama u objeto encima de la celda

    QPixmap m_spPasto;
    QPixmap m_spMuro;
    QPixmap m_spArbusto;
    QPixmap m_spRoca;
    QPixmap m_spRocaDanada;
    QPixmap m_spBomba;
    QPixmap m_spLlama;
    QPixmap m_spPortal;
    QPixmap m_spMejorFlama;
    QPixmap m_spMejorBomba;
    QPixmap m_spMejorVelocidad;
    QPixmap m_spMonedaVerde;   //[cambio] vale 1
    QPixmap m_spMonedaAzul;    //vale 5
    QPixmap m_spMonedaRoja;    //vale 20
    static const int TOTAL_ENEMIGOS = 3;
    //[cambio] cada enemigo: 4 direcciones x 2 cuadros de caminata.
    //Direcciones: 0 abajo, 1 arriba, 2 izquierda, 3 derecha.
    static const int CUADROS_ENEMIGO = 2;
    QPixmap m_spEnemigo[TOTAL_ENEMIGOS][4][CUADROS_ENEMIGO];
    static int indiceDireccion(Direccion d);
    bool m_portalAbierto = false;

    //Link: 4 direcciones (arriba, abajo, izquierda, derecha) x 8 cuadros.
    //El cuadro 0 es Link quieto, los demas son la caminata.
    static const int CUADROS_LINK = 8;
    QPixmap m_spLink[4][CUADROS_LINK];
    QGraphicsPixmapItem *m_jugador = nullptr;

    //[cambio] arreglo dinamico de items para dibujar a los enemigos.
    //Los items son de la escena (ella los borra); el arreglo es nuestro.
    QGraphicsPixmapItem **itemsEnemigo = nullptr;
    int capacidadEnemigos = 0;
    double m_tiempoAnim = 0.0;

    Direccion m_teclaActual = Direccion::Ninguna;
};

#endif
