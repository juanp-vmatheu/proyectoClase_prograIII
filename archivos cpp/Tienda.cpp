//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#include "Tienda.h"

#include <QCloseEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>

#include "Graficos.h"

static const int ESCALA = 3;

//Datos de cada articulo. El orden es el del enum Articulo.
//Precios: el primero es para el nivel 1, el segundo para el nivel 2...
static const QString NOMBRES[4] = { "Saco de bombas", "Vara de fuego",
                                    "Botas de Pegaso", "Manzana" };
static const QString DESCRIPCIONES[4] = { "Empiezas con una bomba mas",
                                          "Tu llama llega una casilla mas lejos",
                                          "Caminas mas rapido",
                                          "Tecla E en el juego, cura un corazon" };
static const int PRECIOS[4][3] = { { 30, 55, 85 },
                                   { 35, 60, 90 },
                                   { 40, 70, 0 },
                                   { 25, 0, 0 } };
//pedazo de la hoja de items (hoja_items.png) de cada articulo
static const QRect SPRITES[4] = { QRect(96, 97, 16, 15),     //saco con lazo
                                  QRect(120, 96, 8, 16),     //vara de fuego
                                  QRect(113, 169, 14, 15),   //botas
                                  QRect(218, 226, 11, 13) }; //manzana
static const QRect SPRITE_RUPIA(36, 249, 8, 14);

Tienda::Tienda(PerfilJugador *perfilJugador, QWidget *parent)
    : QWidget(parent),
    perfil(perfilJugador),
    fuente(Qt::white),
    fuenteOro(QColor(248, 208, 56)),
    fuenteGris(QColor(140, 140, 140)),
    animacion(new QTimer(this))
{
    hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");
    hojaItems = cargarHoja(":/sprites/zelda/items.png", QColor(128, 0, 128));
    hojaVendedor = cargarHoja(":/propios/vendedor.png", QColor(255, 0, 255));

    for (int i = 0; i < TOTAL_ARTICULOS; ++i) {
        rectArticulo[i] = QRect(48, 236 + i * 66, ANCHO - 96, 62);
    }

    setWindowTitle("Bomberman - Tienda");
    setFixedSize(ANCHO, ALTO);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    connect(animacion, &QTimer::timeout, this, [this]() {
        cuadro = (cuadro + 1) % 2;
        update();
    });
    animacion->start(400);
}

void Tienda::mostrar()
{
    aviso.clear();
    show();
    raise();
    activateWindow();
    setFocus();
    update();
}

int Tienda::nivelDe(int articulo) const
{
    switch (articulo) {
    case Saco:    return perfil->nivelSaco;
    case Vara:    return perfil->nivelVara;
    case Botas:   return perfil->nivelBotas;
    case Manzana: return perfil->manzanas;
    }
    return 0;
}

int Tienda::maximoDe(int articulo) const
{
    switch (articulo) {
    case Saco:    return MAXIMO_SACO;
    case Vara:    return MAXIMO_VARA;
    case Botas:   return MAXIMO_BOTAS;
    case Manzana: return MAXIMO_MANZANAS;
    }
    return 0;
}

int Tienda::precioDe(int articulo) const
{
    int nivel = nivelDe(articulo);
    if (nivel >= maximoDe(articulo)) {
        return -1;
    }
    //la manzana siempre cuesta lo mismo (se vuelve a comprar al usarla)
    return PRECIOS[articulo][nivel];
}

void Tienda::comprar(int articulo)
{
    int precio = precioDe(articulo);
    if (precio < 0) {
        mostrarAviso(articulo == Manzana ? "Ya llevas una manzana" : "Ya esta al maximo");
        return;
    }
    if (perfil->rupias < precio) {
        mostrarAviso(QString("Te faltan %1 rupias").arg(precio - perfil->rupias));
        return;
    }
    perfil->rupias -= precio;
    switch (articulo) {
    case Saco:    perfil->nivelSaco++; break;
    case Vara:    perfil->nivelVara++; break;
    case Botas:   perfil->nivelBotas++; break;
    case Manzana: perfil->manzanas++; break;
    }
    guardarPerfil(*perfil);
    mostrarAviso("Gracias por tu compra!");
}

//======================= Dibujo =======================

void Tienda::dibujarArticulo(QPainter &p, int articulo)
{
    const QRect &r = rectArticulo[articulo];
    const bool elegido = (articulo == seleccion);
    const int precio = precioDe(articulo);

    //el sprite centrado en un cuadro de 48 x 48
    const QRect &sp = SPRITES[articulo];
    int x = r.left() + 40 + (48 - sp.width() * ESCALA) / 2;
    int y = r.top() + 7 + (48 - sp.height() * ESCALA) / 2;
    dibujarSprite(p, hojaItems, sp, x, y, ESCALA);

    if (elegido) {
        dibujarSprite(p, hojaFuentes, QRect(56, 97, 16, 14), r.left() + 6, r.top() + 20 - cuadro * 3, 2);
    }

    const FuentePixel &f = elegido ? fuenteOro : fuente;
    f.dibujar(p, r.left() + 100, r.top() + 6, NOMBRES[articulo], 2);

    //cuantos tiene (se escribe "de" porque la fuente no trae "/")
    QString nivel;
    if (articulo == Manzana) {
        nivel = (perfil->manzanas > 0) ? "La llevas contigo" : "No tienes ninguna";
    } else {
        nivel = QString("Nivel %1 de %2").arg(nivelDe(articulo)).arg(maximoDe(articulo));
    }
    fuenteGris.dibujar(p, r.left() + 100, r.top() + 38, nivel, 1);

    //precio a la derecha con una rupia
    if (precio < 0) {
        fuenteGris.dibujar(p, r.right() - 120, r.top() + 18, articulo == Manzana ? "Lleno" : "Maximo", 2);
    } else {
        const FuentePixel &fp = (perfil->rupias >= precio) ? fuente : fuenteGris;
        dibujarSprite(p, hojaItems, SPRITE_RUPIA, r.right() - 120, r.top() + 14, 2);
        fp.dibujar(p, r.right() - 96, r.top() + 18, QString::number(precio), 2);
    }
}

void Tienda::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    p.fillRect(rect(), QColor(24, 16, 10));

    //cartel de arriba
    QRect cartel(72, 16, ANCHO - 144, 90);
    dibujarBarra(p, hojaNombre, cartel, ESCALA);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 21, "TIENDA", ESCALA);

    //vendedor (2 cuadros que se alternan) y lo que dice
    if (!hojaVendedor.isNull()) {
        dibujarSprite(p, hojaVendedor, QRect(cuadro * 22, 0, 22, 32), 60, 116, ESCALA);
    }
    dibujarMarco(p, hojaFuentes, QRect(150, 120, 290, 88), 2);
    fuente.dibujar(p, 170, 138, "Bienvenido, que", 2);
    fuente.dibujar(p, 170, 170, "vas a llevar?", 2);

    //rupias del jugador
    dibujarSprite(p, hojaItems, SPRITE_RUPIA, 470, 140, ESCALA);
    fuenteOro.dibujar(p, 504, 150, QString::number(perfil->rupias), 2);

    //lista de articulos
    dibujarMarco(p, hojaFuentes, QRect(36, 224, ANCHO - 72, 286), ESCALA);
    for (int i = 0; i < TOTAL_ARTICULOS; ++i) {
        dibujarArticulo(p, i);
    }

    //abajo: aviso o descripcion del elegido y los controles
    if (aviso.isEmpty()) {
        fuente.dibujarCentrado(p, ANCHO / 2, 522, DESCRIPCIONES[seleccion], 2);
    } else {
        fuenteOro.dibujarCentrado(p, ANCHO / 2, 522, aviso, 2);
    }
    fuenteGris.dibujarCentrado(p, ANCHO / 2, 562, "Enter compra - Esc vuelve al menu", 2);

    //[cambio] boton volver
    dibujarIconoBoton(p, IconoBoton::Volver, rectBotonVolver(), hojaFuentes, fuenteOro);
}

//======================= Controles =======================

void Tienda::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        seleccion = (seleccion + TOTAL_ARTICULOS - 1) % TOTAL_ARTICULOS;
        aviso.clear();
        update();
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        seleccion = (seleccion + 1) % TOTAL_ARTICULOS;
        aviso.clear();
        update();
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Space:
        if (!event->isAutoRepeat()) {
            comprar(seleccion);
        }
        break;
    case Qt::Key_Escape:
        emit volver();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

int Tienda::articuloEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_ARTICULOS; ++i) {
        if (rectArticulo[i].contains(punto)) {
            return i;
        }
    }
    return -1;
}

void Tienda::mouseMoveEvent(QMouseEvent *event)
{
    int i = articuloEn(event->position().toPoint());
    if (i >= 0 && i != seleccion) {
        seleccion = i;
        aviso.clear();
        update();
    }
}

void Tienda::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        return;
    }
    if (rectBotonVolver().contains(event->position().toPoint())) {
        emit volver();
        return;
    }
    int i = articuloEn(event->position().toPoint());
    if (i >= 0) {
        seleccion = i;
        comprar(i);
    }
}

//Cerrar con la X no cierra el programa: vuelve al menu
void Tienda::closeEvent(QCloseEvent *event)
{
    event->ignore();
    emit volver();
}

void Tienda::mostrarAviso(const QString &texto)
{
    aviso = texto;
    update();
    QTimer::singleShot(2000, this, [this, texto]() {
        if (aviso == texto) {
            aviso.clear();
            update();
        }
    });
}
