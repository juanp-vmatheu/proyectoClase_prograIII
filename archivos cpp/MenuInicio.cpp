#include "MenuInicio.h"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QTimer>

#include "Graficos.h"
#include "VentanaInstrucciones.h"

static const int ESCALA = 3;//los sprites se ven 3 veces mas grandes

MenuInicio::MenuInicio(QWidget *parent)
    : QWidget(parent),
      m_fuente(Qt::white),
      m_fuenteOro(QColor(248, 208, 56)),
      m_animacion(new QTimer(this))
{
    m_hojaTitulo = cargarHoja(":/sprites/zelda/titulo.png");
    m_hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    m_hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");
    m_hojaLink = cargarHoja(":/sprites/zelda/link.png", QColor(0, 128, 128), QColor(0, 64, 64));
    m_hojaBombas = cargarHoja(":/sprites/zelda/bombas.png", QColor(255, 192, 255));

    //zona de cada opcion (sirve para dibujar y para el mouse)
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        m_rectOpcion[i] = QRect(186, 206 + i * 40, 252, 38);
    }
    m_rectAyuda = rectBotonAyuda(ANCHO);

    setWindowTitle("Bomberman - Programacion III");
    setFixedSize(ANCHO, ALTO);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    connect(m_animacion, &QTimer::timeout, this, [this]() {
        m_cuadro = (m_cuadro + 1) % 2;
        update();
    });
    m_animacion->start(350);
}

void MenuInicio::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);

    //fondo: el lago con el castillo de la pantalla de titulo
    if (!m_hojaTitulo.isNull()) {
        p.drawPixmap(rect(), m_hojaTitulo, QRect(59, 400, 170, 144));
    } else {
        p.fillRect(rect(), QColor(96, 128, 200));
    }


    QRect cartel(72, 28, ANCHO - 144, 90);
    dibujarBarra(p, m_hojaNombre, cartel, ESCALA);
    m_fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 21, "BOMBERMAN", ESCALA);
    m_fuente.dibujarCentrado(p, ANCHO / 2, 132, "Programación III", 2);
    if (!m_jugador.isEmpty())
        m_fuenteOro.dibujarCentrado(p, ANCHO / 2, 160, "Hola, " + m_jugador, 2);

    //Link y una bomba a los lados del menu
    dibujarSprite(p, m_hojaLink, QRect(1, 3, 16, 24), 72, 300, ESCALA);
    dibujarSprite(p, m_hojaBombas, QRect(2, 34, 16, 16), ANCHO - 72 - 48, 324, ESCALA);

    //cuadro con las opciones
    dibujarMarco(p, m_hojaFuentes, QRect(162, 188, 300, 312), ESCALA);

    const QString textos[TOTAL_OPCIONES] = { "Modo historia", "Modo reto", "Tienda",
                                             "Récords", "Opciones", "Cerrar sesion", "Salir" };
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        const QRect &r = m_rectOpcion[i];
        const FuentePixel &f = (i == m_opcion) ? m_fuenteOro : m_fuente;
        f.dibujar(p, r.left() + 52, r.top() + 6, textos[i], 2);
        if (i == m_opcion) {
            //corazon que sube y baja al lado de la opcion elegida
            dibujarSprite(p, m_hojaFuentes, QRect(56, 97, 16, 14),
                          r.left() + 6, r.top() + 8 - m_cuadro * 3, 2);
        }
    }

    dibujarBotonAyuda(p, m_hojaFuentes, m_fuenteOro, m_rectAyuda);

    if (m_aviso.isEmpty()) {
        m_fuente.dibujarCentrado(p, ANCHO / 2, 520, "Flechas y Enter para elegir", 2);
    } else {
        m_fuenteOro.dibujarCentrado(p, ANCHO / 2, 520, m_aviso, 2);
    }
}

void MenuInicio::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        m_opcion = (m_opcion + TOTAL_OPCIONES - 1) % TOTAL_OPCIONES;
        update();
        break;
    case Qt::Key_Down:
    case Qt::Key_S:
        m_opcion = (m_opcion + 1) % TOTAL_OPCIONES;
        update();
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Space:
        activar(m_opcion);
        break;
    case Qt::Key_F1:
        abrirAyuda();
        break;
    case Qt::Key_Escape:
        close();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

int MenuInicio::opcionEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        if (m_rectOpcion[i].contains(punto)) {
            return i;
        }
    }
    return -1;
}

void MenuInicio::mouseMoveEvent(QMouseEvent *event)
{
    int i = opcionEn(event->position().toPoint());
    if (i >= 0 && i != m_opcion) {
        m_opcion = i;
        update();
    }
}

void MenuInicio::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        return;
    }
    if (m_rectAyuda.contains(event->position().toPoint())) {
        abrirAyuda();
        return;
    }
    int i = opcionEn(event->position().toPoint());
    if (i >= 0) {
        activar(i);
    }
}

void MenuInicio::activar(int opcion)
{
    switch (opcion) {
    case Historia:
        emit jugarHistoria();
        break;
    case Reto:
        emit jugarReto();
        break;
    case Tienda:
        emit abrirTienda();
        break;
    case Records:
        emit abrirRecords();
        break;
    case Opciones:
        emit abrirOpciones();
        break;
    case Sesion:
        emit cerrarSesion();
        break;
    case Salir:
        close();
        break;
    }
}

//Cerrar el menu cierra todo el programa
void MenuInicio::closeEvent(QCloseEvent *event)
{
    event->accept();
    QCoreApplication::quit();
}

void MenuInicio::abrirAyuda()
{
    VentanaInstrucciones ayuda(this);
    ayuda.exec();
}

//El aviso se borra solo a los 2 segundos
void MenuInicio::mostrarAviso(const QString &texto)
{
    m_aviso = texto;
    update();
    QTimer::singleShot(2000, this, [this]() {
        m_aviso.clear();
        update();
    });
}

void MenuInicio::setJugador(const QString &nombre)
{
    m_jugador = nombre;
    m_opcion = Historia;
    update();
}
