//VistaJuego: dibuja el nivel con QGraphicsView; no tiene logica del juego.
//Funciones: cargar() arma la escena del mapa, sincronizar() mueve sprites del jugador y enemigos,
//actualizarCelda() redibuja una celda, moverCamara() sigue al jugador en el modo reto y
//el teclado se traduce en las senales intencionCambiada, bombaSolicitada y manzanaSolicitada.
//Estructura: matriz dinamica de items por celda, arreglo de items de enemigos que crece, sprites cargados una vez.
//Relacion: lee JuegoEngine por puntero const (incluida la foto de enemigos); VentanaJuego la crea.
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
    void manzanaSolicitada();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private:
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
    void asegurarItemsEnemigo(int cantidad);
    void sincronizarEnemigos();

    QGraphicsScene *m_escena;
    const JuegoEngine *m_engine = nullptr;

    int m_filas = 0;
    int m_columnas = 0;
    QGraphicsPixmapItem ***m_items = nullptr;
    QGraphicsPixmapItem ***m_encima = nullptr;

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
    QPixmap m_spMonedaVerde;
    QPixmap m_spMonedaAzul;
    QPixmap m_spMonedaRoja;
    static const int TOTAL_ENEMIGOS = 3;
    static const int CUADROS_ENEMIGO = 2;
    QPixmap m_spEnemigo[TOTAL_ENEMIGOS][4][CUADROS_ENEMIGO];
    static int indiceDireccion(Direccion d);
    bool m_portalAbierto = false;

    static const int CUADROS_LINK = 8;
    QPixmap m_spLink[4][CUADROS_LINK];
    QGraphicsPixmapItem *m_jugador = nullptr;

    QGraphicsPixmapItem **itemsEnemigo = nullptr;
    int capacidadEnemigos = 0;
    double m_tiempoAnim = 0.0;

    Direccion m_teclaActual = Direccion::Ninguna;
};

#endif
