#include "VistaJuego.h"

#include <QBitmap>
#include <QBrush>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QImage>
#include <QKeyEvent>
#include <QPainter>

#include "Graficos.h"
#include "JuegoEngine.h"

namespace {
inline double aPixelExacto(double celdas) { return celdas * TAM_CELDA; }
}

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent),
    m_escena(new QGraphicsScene(this))
{
    setScene(m_escena);
    setBackgroundBrush(QColor(30, 30, 30));
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing, false);
    setFocusPolicy(Qt::StrongFocus);

    cargarSprites();
    cargarSpritesLink();
}

VistaJuego::~VistaJuego()
{
    liberarItems();
}

void VistaJuego::liberarItems()
{
    //[cambio] arreglo de enemigos (los items los borra la escena)
    delete[] itemsEnemigo;
    itemsEnemigo = nullptr;
    capacidadEnemigos = 0;

    if (!m_items)
        return;

    for (int f = 0; f < m_filas; ++f) {
        delete[] m_items[f];
        delete[] m_encima[f];
    }
    delete[] m_items;
    delete[] m_encima;
    m_items = nullptr;
    m_encima = nullptr;
}

QColor VistaJuego::colorDe(const CeldaMapa &celda)
{
    switch (celda.tipo) {
    case TipoCelda::MuroFijo:     return QColor(90, 90, 100);
    case TipoCelda::Destructible: return QColor(170, 110, 60);
    case TipoCelda::Reforzado:    return QColor(120, 70, 40);
    case TipoCelda::Vacio:        break;
    }
    return QColor(60, 140, 70);
}


//Recorta un pedazo de la hoja y lo escala al tamano de la celda.
//Se usa FastTransformation para que el pixel art no se vea borroso.
QPixmap VistaJuego::recortar(const QPixmap &hoja, int x, int y, int ancho, int alto,
                             const QColor &respaldo)
{
    if (hoja.isNull()) {
        QPixmap p(TAM_CELDA, TAM_CELDA);
        p.fill(respaldo);
        return p;
    }
    return hoja.copy(x, y, ancho, alto)
        .scaled(TAM_CELDA, TAM_CELDA, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}


QPixmap VistaJuego::recortarCentrado(const QPixmap &hoja, int x, int y, int ancho, int alto,
                                     const QColor &respaldo)
{
    if (hoja.isNull()) {
        QPixmap p(TAM_CELDA, TAM_CELDA);
        p.fill(respaldo);
        return p;
    }
    const int escala = TAM_CELDA / 16;
    QPixmap pieza = hoja.copy(x, y, ancho, alto)
                        .scaled(ancho * escala, alto * escala, Qt::IgnoreAspectRatio, Qt::FastTransformation);

    if (pieza.width() > TAM_CELDA || pieza.height() > TAM_CELDA)
        pieza = pieza.scaled(TAM_CELDA, TAM_CELDA, Qt::KeepAspectRatio, Qt::FastTransformation);

    QPixmap celda(TAM_CELDA, TAM_CELDA);
    celda.fill(Qt::transparent);
    QPainter p(&celda);
    p.drawPixmap((TAM_CELDA - pieza.width()) / 2, (TAM_CELDA - pieza.height()) / 2, pieza);
    p.end();
    return celda;
}

void VistaJuego::cargarSprites()
{
    QPixmap overworld(":/sprites/zelda/overworld.png");
    QPixmap castillo(":/sprites/zelda/castillos.png");
    QPixmap bombas(":/sprites/zelda/bombas.png");
    QPixmap objetos(":/sprites/zelda/items.png");

    if (!bombas.isNull())
        bombas.setMask(bombas.createMaskFromColor(QColor(255, 192, 255)));

    if (!objetos.isNull())
        objetos.setMask(objetos.createMaskFromColor(QColor(128, 0, 128)));

    m_spPasto      = recortar(overworld, 253, 57, 16, 16, QColor(60, 140, 70));
    m_spArbusto    = recortar(overworld, 304, 57, 16, 16, QColor(170, 110, 60));
    m_spRoca       = recortar(overworld, 320, 74, 16, 16, QColor(120, 70, 40));
    m_spRocaDanada = recortar(overworld, 304, 74, 16, 16, QColor(150, 90, 50));
    m_spMuro       = recortar(castillo, 211, 240, 16, 16, QColor(90, 90, 100));
    m_spBomba      = recortar(bombas, 2, 34, 16, 16, QColor(20, 20, 20));
    m_spLlama      = recortar(bombas, 177, 24, 32, 32, QColor(250, 160, 30));

    //Objetos (hoja items.png): recortarCentrado
    //                                       hoja     x    y  ancho alto  color si falla
    m_spMejorFlama     = recortarCentrado(objetos, 217,  56, 14, 16, QColor(230, 60, 60));   //bomba roja
    m_spMejorBomba     = recortarCentrado(objetos,  72,  56, 16, 16, QColor(70, 70, 230));   //grupo de bombas
    m_spMejorVelocidad = recortarCentrado(objetos, 185, 168, 15, 16, QColor(60, 200, 230));  //aletas
    m_spPortal         = recortarCentrado(objetos, 159, 193, 10, 14, QColor(150, 60, 200));  //cristal

    //sprites propios (assets/propios): si falta el archivo sale el color
    //[cambio] una moneda por color (si falta el archivo sale un cuadro de ese color)
    m_spMonedaVerde = cargarPropio("moneda_verde", TAM_CELDA, QColor(60, 190, 70));
    m_spMonedaAzul = cargarPropio("moneda_azul", TAM_CELDA, QColor(60, 110, 230));
    m_spMonedaRoja = cargarPropio("moneda_roja", TAM_CELDA, QColor(220, 50, 50));
    const QColor marcaEnemigo[TOTAL_ENEMIGOS] = { QColor(230, 230, 230), QColor(230, 140, 40),
                                                  QColor(200, 60, 60) };
    //[cambio] Las hojas enemigo1-3.png traen al enemigo viendo hacia abajo,
    //hacia arriba y de lado, con 2 cuadros de caminata cada uno. Aqui se
    //recorta cada cuadro (x, ancho); el alto y la "y" son iguales en toda la fila.
    //El lado derecho es el mismo dibujo del lado izquierdo volteado.
    struct HojaEnemigo {
        int y;
        int alto;
        int abajoX[2], abajoAncho[2];
        int arribaX[2], arribaAncho[2];
        int ladoX[2], ladoAncho[2];
        bool ladoMiraDerecha;   //hacia donde ve el dibujo de lado en la hoja
    };
    const HojaEnemigo hojas[TOTAL_ENEMIGOS] = {
        //enemigo1: fila "Moving" (abajo, abajo, lado, lado, arriba, arriba)
        { 78, 26, {8, 29}, {16, 16}, {88, 110}, {16, 16}, {51, 68}, {12, 14}, true },
        //enemigo2: fila de arriba (4 de frente, 3 de lado, 4 de espaldas)
        { 1, 27, {10, 39}, {22, 22}, {194, 221}, {22, 22}, {127, 149}, {15, 15}, true },
        //enemigo3: fila de arriba (4 de frente, 3 de lado, 4 de espaldas)
        { 9, 28, {8, 35}, {23, 23}, {194, 220}, {23, 23}, {121, 144}, {17, 17}, true }
    };
    for (int i = 0; i < TOTAL_ENEMIGOS; ++i) {
        QPixmap hoja = cargarHojaPropia(QString("enemigo%1").arg(i + 1));
        const HojaEnemigo &h = hojas[i];
        for (int c = 0; c < CUADROS_ENEMIGO; ++c) {
            QRect abajo(h.abajoX[c], h.y, h.abajoAncho[c], h.alto);
            QRect arriba(h.arribaX[c], h.y, h.arribaAncho[c], h.alto);
            QRect lado(h.ladoX[c], h.y, h.ladoAncho[c], h.alto);
            m_spEnemigo[i][0][c] = cuadroEnCelda(hoja, abajo, TAM_CELDA, false, marcaEnemigo[i]);
            m_spEnemigo[i][1][c] = cuadroEnCelda(hoja, arriba, TAM_CELDA, false, marcaEnemigo[i]);
            m_spEnemigo[i][2][c] = cuadroEnCelda(hoja, lado, TAM_CELDA, h.ladoMiraDerecha, marcaEnemigo[i]);
            m_spEnemigo[i][3][c] = cuadroEnCelda(hoja, lado, TAM_CELDA, !h.ladoMiraDerecha, marcaEnemigo[i]);
        }
    }
}


void VistaJuego::cargarSpritesLink()
{
    QPixmap hoja(":/sprites/zelda/link.png");
    const int escala = TAM_CELDA / 16;

    if (hoja.isNull()) {
        //respaldo: cuadro blanco en caso de que no carge png
        QPixmap p(TAM_CELDA, TAM_CELDA + 2 * escala * 4);
        p.fill(QColor(240, 240, 240));
        for (int d = 0; d < 4; ++d)
            for (int i = 0; i < CUADROS_LINK; ++i)
                m_spLink[d][i] = p;
        return;
    }


    QImage img = hoja.toImage().convertToFormat(QImage::Format_ARGB32);
    const QRgb fondo1 = qRgb(0, 128, 128);
    const QRgb fondo2 = qRgb(0, 64, 64);
    for (int y = 0; y < img.height(); ++y) {
        QRgb *fila = reinterpret_cast<QRgb *>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            QRgb sinAlfa = fila[x] | 0xFF000000;
            if (sinAlfa == fondo1 || sinAlfa == fondo2)
                fila[x] = qRgba(0, 0, 0, 0);
        }
    }


    const int xFrente[CUADROS_LINK] = { 1, 19, 36, 53, 70, 87, 104, 121 };
    const int xLado[CUADROS_LINK]   = { 1, 20, 38, 55, 73, 91, 109, 126 };
    const int yArriba = 111;
    const int yAbajo = 3;
    const int yLado = 58;

    for (int i = 0; i < CUADROS_LINK; ++i) {
        QImage arriba = img.copy(xFrente[i], yArriba, 16, 24);
        QImage abajo = img.copy(xFrente[i], yAbajo, 16, 24);
        QImage derecha = img.copy(xLado[i], yLado, 17, 24);
        QImage izquierda = derecha.flipped(Qt::Horizontal);

        m_spLink[0][i] = QPixmap::fromImage(arriba.scaled(16 * escala, 24 * escala));
        m_spLink[1][i] = QPixmap::fromImage(abajo.scaled(16 * escala, 24 * escala));
        m_spLink[2][i] = QPixmap::fromImage(izquierda.scaled(17 * escala, 24 * escala));
        m_spLink[3][i] = QPixmap::fromImage(derecha.scaled(17 * escala, 24 * escala));
    }
}

//Devuelve el sprite del suelo o bloque segun el tipo de celda
const QPixmap &VistaJuego::spriteDe(const CeldaMapa &celda) const
{
    switch (celda.tipo) {
    case TipoCelda::MuroFijo:
        return m_spMuro;
    case TipoCelda::Destructible:
        return m_spArbusto;
    case TipoCelda::Reforzado:

        return celda.resistencia >= RESISTENCIA_REFORZADO ? m_spRoca : m_spRocaDanada;
    case TipoCelda::Vacio:
        break;
    }
    return m_spPasto;
}


const QPixmap *VistaJuego::spriteEncimaDe(const CeldaMapa &celda) const
{
    if (celda.enLlamas)
        return &m_spLlama;
    if (celda.tieneBomba)
        return &m_spBomba;
    if (celda.tipo != TipoCelda::Vacio)
        return nullptr;
    switch (celda.contenido) {
    case Contenido::Portal:           return &m_spPortal;
    case Contenido::PowerUpFlama:     return &m_spMejorFlama;
    case Contenido::PowerUpBomba:     return &m_spMejorBomba;
    case Contenido::PowerUpVelocidad: return &m_spMejorVelocidad;
    case Contenido::MonedaVerde:      return &m_spMonedaVerde;   //[cambio]
    case Contenido::MonedaAzul:       return &m_spMonedaAzul;
    case Contenido::MonedaRoja:       return &m_spMonedaRoja;
    case Contenido::Nada:             break;
    }
    return nullptr;
}


void VistaJuego::cargar(const JuegoEngine *engine)
{
    m_escena->clear();
    m_jugador = nullptr;
    liberarItems();

    m_engine = engine;
    if (!m_engine)
        return;

    const MapaBomberman &mapa = m_engine->mapa();
    m_filas = mapa.getFilas();
    m_columnas = mapa.getColumnas();
    m_escena->setSceneRect(0, 0, aPixel(m_columnas), aPixel(m_filas));

    m_items = new QGraphicsPixmapItem **[m_filas];
    m_encima = new QGraphicsPixmapItem **[m_filas];
    m_portalAbierto = false;               //antes de dibujar las celdas del nivel nuevo
    for (int f = 0; f < m_filas; ++f) {
        m_items[f] = new QGraphicsPixmapItem *[m_columnas];
        m_encima[f] = new QGraphicsPixmapItem *[m_columnas];
        for (int c = 0; c < m_columnas; ++c) {
            QGraphicsPixmapItem *base = m_escena->addPixmap(m_spPasto);
            base->setPos(aPixel(c), aPixel(f));
            base->setZValue(0);
            m_items[f][c] = base;

            QGraphicsPixmapItem *arriba = m_escena->addPixmap(QPixmap());
            arriba->setPos(aPixel(c), aPixel(f));
            arriba->setZValue(5);
            m_encima[f][c] = arriba;

            actualizarCelda(f, c);
        }
    }

    m_jugador = m_escena->addPixmap(QPixmap());
    m_jugador->setZValue(10);
    m_tiempoAnim = 0.0;
    m_teclaActual = Direccion::Ninguna;
    sincronizar(0.0);

    //[cambio] la ventana mide como mucho FILAS_VISIBLES x COLUMNAS_VISIBLES
    const int filasVista = (m_filas < FILAS_VISIBLES) ? m_filas : FILAS_VISIBLES;
    const int columnasVista = (m_columnas < COLUMNAS_VISIBLES) ? m_columnas : COLUMNAS_VISIBLES;
    setFixedSize(aPixel(columnasVista) + 2 * frameWidth(),
                 aPixel(filasVista) + 2 * frameWidth());
    moverCamara();
    setFocus();
}


void VistaJuego::sincronizar(double dt)
{
    if (!m_engine || !m_jugador)
        return;

    const Movimiento &m = m_engine->movimientoJugador();
    if (enMovimiento(m))
        m_tiempoAnim += dt;
    else
        m_tiempoAnim = 0.0;
    actualizarSpriteJugador();

    m_jugador->setPos(aPixelExacto(columnaExacta(m)), aPixelExacto(filaExacta(m)));
    m_jugador->setVisible(m_engine->jugador().estaVivo());

    sincronizarEnemigos();   //[cambio]
    moverCamara();           //[cambio]


    setPortalAbierto(m_engine->portalAbierto());
}

void VistaJuego::actualizarSpriteJugador()
{
    if (!m_jugador || !m_engine)
        return;
    const Movimiento &m = m_engine->movimientoJugador();

    int dir = 1; //abajo
    switch (m.orientacion) {
    case Direccion::Arriba:    dir = 0; break;
    case Direccion::Abajo:     dir = 1; break;
    case Direccion::Izquierda: dir = 2; break;
    case Direccion::Derecha:   dir = 3; break;
    case Direccion::Ninguna:   break;
    }
    int cuadro = 0;
    if (enMovimiento(m)) {

        cuadro = 1 + static_cast<int>(m_tiempoAnim * 12) % (CUADROS_LINK - 1);
    }
    const QPixmap &sp = m_spLink[dir][cuadro];
    m_jugador->setPixmap(sp);

    m_jugador->setOffset((TAM_CELDA - sp.width()) / 2, TAM_CELDA - sp.height());
}

//Enemigo de cada nivel (1, 2 o 3).
//[cambio] se llama con el TipoEnemigo: Basico=1 (nivel 1), Perseguidor=2
//(nivel 2), Espectral=3 (nivel 3). Asi en el nivel 3 y en el oculto, que
//mezclan tipos, cada enemigo se ve con el sprite de su clase.
//[cambio] tambien recibe hacia donde mira y el cuadro de caminata.
const QPixmap &VistaJuego::spriteEnemigo(int nivel, Direccion mirada, int cuadro) const
{
    if (nivel < 1 || nivel > TOTAL_ENEMIGOS)
        nivel = 1;
    if (cuadro < 0 || cuadro >= CUADROS_ENEMIGO)
        cuadro = 0;
    return m_spEnemigo[nivel - 1][indiceDireccion(mirada)][cuadro];
}

//[cambio] Direccion -> fila del arreglo de sprites (0 abajo, 1 arriba, 2 izq, 3 der)
int VistaJuego::indiceDireccion(Direccion d)
{
    switch (d) {
    case Direccion::Arriba:    return 1;
    case Direccion::Izquierda: return 2;
    case Direccion::Derecha:   return 3;
    default:                   return 0;
    }
}

//[cambio] Crece el arreglo de items si hay mas enemigos que items
//(por ejemplo cuando salen los elite). Se copia a un arreglo nuevo.
void VistaJuego::asegurarItemsEnemigo(int cantidad)
{
    if (cantidad <= capacidadEnemigos)
        return;
    int nuevaCapacidad = cantidad + 4;
    QGraphicsPixmapItem **nuevo = new QGraphicsPixmapItem *[nuevaCapacidad];
    for (int i = 0; i < capacidadEnemigos; ++i)
        nuevo[i] = itemsEnemigo[i];
    for (int i = capacidadEnemigos; i < nuevaCapacidad; ++i) {
        nuevo[i] = m_escena->addPixmap(QPixmap());
        nuevo[i]->setZValue(8);   //encima de bombas/objetos, debajo del jugador
        nuevo[i]->setVisible(false);
    }
    delete[] itemsEnemigo;
    itemsEnemigo = nuevo;
    capacidadEnemigos = nuevaCapacidad;
}

//[cambio] Solo copia lo que dice el engine: posicion y tipo de cada enemigo.
//La vista no decide nada de los enemigos, solo los dibuja.
void VistaJuego::sincronizarEnemigos()
{
    const ColaEnemigos &lista = m_engine->enemigos();
    asegurarItemsEnemigo(lista.cantidad());

    int i = 0;
    for (const NodoEnemigo *aux = lista.primero(); aux != nullptr; aux = aux->siguiente) {
        const Enemigo *e = aux->dato;
        const Movimiento &m = e->movimiento();
        QGraphicsPixmapItem *item = itemsEnemigo[i];

        //[cambio] el dibujo depende de hacia donde mira; mientras camina
        //alterna los 2 cuadros (mitad del paso con uno, mitad con el otro)
        int cuadro = (m.paso != Direccion::Ninguna && m.progreso >= 0.5) ? 1 : 0;
        //los elite (salen al acabarse el tiempo) se dibujan como el enemigo 3,
        //asi el nivel 3 solo muestra al enemigo 3
        int sprite = e->esInvulnerable() ? TOTAL_ENEMIGOS : static_cast<int>(e->tipo());
        item->setPixmap(spriteEnemigo(sprite, m.orientacion, cuadro));
        item->setPos(aPixelExacto(columnaExacta(m)), aPixelExacto(filaExacta(m)));
        //el espectral se ve medio transparente cuando cruza un bloque
        Posicion p = e->celda();
        bool dentroDeBloque = m_engine->mapa().celda(p.filas, p.columnas).tipo != TipoCelda::Vacio;
        item->setOpacity(dentroDeBloque ? 0.55 : 1.0);
        item->setVisible(true);
        ++i;
    }
    for (; i < capacidadEnemigos; ++i)
        itemsEnemigo[i]->setVisible(false);
}

void VistaJuego::actualizarCelda(int fila, int columna)
{
    if (!m_items || !m_engine || !m_engine->mapa().enLimites(fila, columna))
        return;
    const CeldaMapa &celda = m_engine->mapa().celda(fila, columna);
    m_items[fila][columna]->setPixmap(spriteDe(celda));

    const QPixmap *encima = spriteEncimaDe(celda);
    m_encima[fila][columna]->setPixmap(encima ? *encima : QPixmap());
    m_encima[fila][columna]->setVisible(encima != nullptr);


    bool portalCerrado = celda.tipo == TipoCelda::Vacio && celda.contenido == Contenido::Portal
                         && !celda.enLlamas && !celda.tieneBomba && !m_portalAbierto;
    m_encima[fila][columna]->setOpacity(portalCerrado ? 0.5 : 1.0);
}

void VistaJuego::setPortalAbierto(bool abierto)
{
    if (abierto == m_portalAbierto)
        return;
    m_portalAbierto = abierto;
    for (int f = 0; f < m_filas; ++f)
        for (int c = 0; c < m_columnas; ++c)
            actualizarCelda(f, c);
}


//[cambio] Centra la vista en el jugador. centerOn no se sale de la escena,
//asi que en las orillas del mapa la camara se queda quieta.
void VistaJuego::moverCamara()
{
    if (!m_jugador || (m_filas <= FILAS_VISIBLES && m_columnas <= COLUMNAS_VISIBLES))
        return;
    centerOn(m_jugador->pos() + QPointF(TAM_CELDA / 2.0, TAM_CELDA / 2.0));
}

Direccion VistaJuego::direccionDeTecla(int tecla)
{
    switch (tecla) {
    case Qt::Key_Up:
    case Qt::Key_W:
        return Direccion::Arriba;
    case Qt::Key_Down:  case Qt::Key_S: return Direccion::Abajo;
    case Qt::Key_Left:  case Qt::Key_A: return Direccion::Izquierda;
    case Qt::Key_Right: case Qt::Key_D: return Direccion::Derecha;
    default: return Direccion::Ninguna;
    }
}

void VistaJuego::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space) {
        if (!event->isAutoRepeat())
            emit bombaSolicitada();
        return;
    }
    //[cambio] E usa la manzana de la tienda
    if (event->key() == Qt::Key_E) {
        if (!event->isAutoRepeat())
            emit manzanaSolicitada();
        return;
    }
    Direccion d = direccionDeTecla(event->key());
    if (d == Direccion::Ninguna) {
        QGraphicsView::keyPressEvent(event);
        return;
    }
    if (event->isAutoRepeat())
        return;
    m_teclaActual = d;
    emit intencionCambiada(d);
}

void VistaJuego::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;
    Direccion d = direccionDeTecla(event->key());
    if (d != Direccion::Ninguna && d == m_teclaActual) {
        m_teclaActual = Direccion::Ninguna;
        emit intencionCambiada(Direccion::Ninguna);
    }
    QGraphicsView::keyReleaseEvent(event);
}

void VistaJuego::focusOutEvent(QFocusEvent *event)
{
    m_teclaActual = Direccion::Ninguna;
    emit intencionCambiada(Direccion::Ninguna);
    QGraphicsView::focusOutEvent(event);
}
