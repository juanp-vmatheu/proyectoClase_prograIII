//Implementacion de Tienda: dibujo de articulos y compras.
#include "Tienda.h"

#include <QCloseEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>

#include "Graficos.h"

static const int ESCALA = 3;

static const QString NOMBRES[4] = { "Saco de bombas", "Vara de fuego",
                                    "Botas de Pegaso", "Manzana" };
static const QString DESCRIPCIONES[4] = { "Empiezas con una bomba mas",
                                          "Tu llama llega una casilla mas lejos",
                                          "Caminas mas rapido",
                                          "Tecla E en el juego, cura un corazon" };
static const QRect SPRITES[4] = { QRect(96, 97, 16, 15),
                                  QRect(120, 96, 8, 16),
                                  QRect(113, 169, 14, 15),
                                  QRect(218, 226, 11, 13) };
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
    return nivelMejora(*perfil, static_cast<Mejora>(articulo));
}

int Tienda::maximoDe(int articulo) const
{
    return maximoMejora(static_cast<Mejora>(articulo));
}

int Tienda::precioDe(int articulo) const
{
    return precioMejora(*perfil, static_cast<Mejora>(articulo));
}

void Tienda::comprar(int articulo)
{
    const int precio = precioDe(articulo);
    switch (comprarMejora(*perfil, static_cast<Mejora>(articulo))) {
    case ResultadoCompra::Comprado:
        mostrarAviso("Gracias por tu compra!");
        break;
    case ResultadoCompra::AlMaximo:
        mostrarAviso(articulo == Manzana ? "Ya llevas una manzana" : "Ya esta al maximo");
        break;
    case ResultadoCompra::SinRupias:
        mostrarAviso(QString("Te faltan %1 rupias").arg(precio - perfil->rupias));
        break;
    }
}

void Tienda::dibujarArticulo(QPainter &p, int articulo)
{
    const QRect &r = rectArticulo[articulo];
    const bool elegido = (articulo == seleccion);
    const int precio = precioDe(articulo);

    const QRect &sp = SPRITES[articulo];
    int x = r.left() + 40 + (48 - sp.width() * ESCALA) / 2;
    int y = r.top() + 7 + (48 - sp.height() * ESCALA) / 2;
    dibujarSprite(p, hojaItems, sp, x, y, ESCALA);

    if (elegido) {
        dibujarSprite(p, hojaFuentes, QRect(56, 97, 16, 14), r.left() + 6, r.top() + 20 - cuadro * 3, 2);
    }

    const FuentePixel &f = elegido ? fuenteOro : fuente;
    f.dibujar(p, r.left() + 100, r.top() + 6, NOMBRES[articulo], 2);

    QString nivel;
    if (articulo == Manzana) {
        nivel = (perfil->manzanas > 0) ? "La llevas contigo" : "No tienes ninguna";
    } else {
        nivel = QString("Nivel %1 de %2").arg(nivelDe(articulo)).arg(maximoDe(articulo));
    }
    fuenteGris.dibujar(p, r.left() + 100, r.top() + 38, nivel, 1);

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

    QRect cartel(72, 16, ANCHO - 144, 90);
    dibujarBarra(p, hojaNombre, cartel, ESCALA);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 21, "TIENDA", ESCALA);

    if (!hojaVendedor.isNull()) {
        dibujarSprite(p, hojaVendedor, QRect(cuadro * 22, 0, 22, 32), 60, 116, ESCALA);
    }
    dibujarMarco(p, hojaFuentes, QRect(150, 120, 290, 88), 2);
    fuente.dibujar(p, 170, 138, "Bienvenido, que", 2);
    fuente.dibujar(p, 170, 170, "vas a llevar?", 2);

    dibujarSprite(p, hojaItems, SPRITE_RUPIA, 470, 140, ESCALA);
    fuenteOro.dibujar(p, 504, 150, QString::number(perfil->rupias), 2);

    dibujarMarco(p, hojaFuentes, QRect(36, 224, ANCHO - 72, 286), ESCALA);
    for (int i = 0; i < TOTAL_ARTICULOS; ++i) {
        dibujarArticulo(p, i);
    }

    if (aviso.isEmpty()) {
        fuente.dibujarCentrado(p, ANCHO / 2, 522, DESCRIPCIONES[seleccion], 2);
    } else {
        fuenteOro.dibujarCentrado(p, ANCHO / 2, 522, aviso, 2);
    }
    fuenteGris.dibujarCentrado(p, ANCHO / 2, 562, "Enter compra - Esc vuelve al menu", 2);

    dibujarIconoBoton(p, IconoBoton::Volver, rectBotonVolver(), hojaFuentes, fuenteOro);
}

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
