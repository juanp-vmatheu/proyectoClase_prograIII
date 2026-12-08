//Implementacion de PantallaNiveles: dibujo del mapa de niveles y seleccion.
#include "PantallaNiveles.h"

#include <QCloseEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>

#include "Graficos.h"
#include "ProgresoNiveles.h"
#include "Archivos.h"

const QPointF PantallaNiveles::POSICION[TOTAL_MARCADORES] = {
    QPointF(0.560, 0.235),
    QPointF(0.950, 0.520),
    QPointF(0.468, 0.940),
    QPointF(0.032, 0.172)
};

PantallaNiveles::PantallaNiveles(const ProgresoNiveles *progresoJuego, QWidget *parent)
    : QWidget(parent),
    progreso(progresoJuego),
    fuente(Qt::white),
    fuenteOro(QColor(248, 208, 56)),
    animacion(new QTimer(this))
{
    fondo = QPixmap(":/propios/mapa_niveles.png");
    hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    hojaRupia = cargarHoja(":/propios/moneda_verde.png", QColor(128, 0, 128));

    setWindowTitle("Bomberman - Mapa de niveles");
    setFixedSize(ANCHO, ALTO);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    connect(animacion, &QTimer::timeout, this, [this]() {
        cuadro = (cuadro + 1) % 2;
        update();
    });
    animacion->start(350);
}

void PantallaNiveles::mostrar()
{
    for (int i = 0; i < TOTAL_MARCADORES; ++i)
        guardada[i] = hayPartida(usuario, nivelDe(i));
    aviso.clear();
    setWindowTitle("Bomberman - Modo historia");
    show();
    raise();
    activateWindow();
    setFocus();
    update();
}

int PantallaNiveles::nivelDe(int marcador)
{
    return (marcador == TOTAL_MARCADORES - 1) ? NIVEL_OCULTO : marcador + 1;
}

QPoint PantallaNiveles::centro(int marcador) const
{
    return QPoint(static_cast<int>(POSICION[marcador].x() * ANCHO),
                  static_cast<int>(POSICION[marcador].y() * ALTO));
}

int PantallaNiveles::radio(int marcador)
{
    return (marcador == TOTAL_MARCADORES - 1) ? RADIO_OCULTO : RADIO;
}

bool PantallaNiveles::abierto(int nivel) const
{
    return progreso->desbloqueado(nivel);
}

int PantallaNiveles::marcadorEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_MARCADORES; ++i) {
        QPoint d = punto - centro(i);
        int r = radio(i) + 6;
        if (d.x() * d.x() + d.y() * d.y() <= r * r)
            return i;
    }
    return -1;
}

void PantallaNiveles::dibujarFondo(QPainter &p)
{
    if (!fondo.isNull()) {
        p.drawPixmap(rect(), fondo);
        return;
    }
    p.fillRect(rect(), QColor(40, 90, 160));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(70, 150, 80));
    p.drawRoundedRect(QRect(40, 130, ANCHO - 80, ALTO - 190), 60, 60);
    p.setBrush(QColor(110, 100, 90));
    p.drawEllipse(QPoint(centro(0).x(), centro(0).y() + 20), 90, 60);
    p.setBrush(QColor(30, 60, 40));
    p.drawEllipse(centro(3), 40, 50);
}

void PantallaNiveles::dibujarCamino(QPainter &p)
{
    QPen pen(QColor(250, 240, 200), 4, Qt::DashLine);
    p.setPen(pen);
    for (int i = 0; i < TOTAL_MARCADORES - 1; ++i) {
        bool siguienteVisible = abierto(nivelDe(i + 1));
        if (!siguienteVisible)
            continue;
        p.drawLine(centro(i), centro(i + 1));
    }
}

void PantallaNiveles::dibujarMarcador(QPainter &p, int marcador)
{
    const int nivel = nivelDe(marcador);
    const bool estaAbierto = abierto(nivel);
    const bool ganado = progreso->superado(nivel);
    const bool elegido = (marcador == seleccion);
    QPoint c = centro(marcador);

    QColor relleno = !estaAbierto ? QColor(90, 90, 90) : (ganado ? QColor(60, 170, 70) : QColor(200, 50, 50));
    p.setPen(QPen(elegido ? QColor(248, 208, 56) : Qt::black, elegido ? 5 : 3));
    p.setBrush(relleno);
    const int r = radio(marcador);
    p.drawEllipse(c, r, r);

    QString texto = (nivel == NIVEL_OCULTO) ? QString("?") : QString::number(nivel);
    fuente.dibujarCentrado(p, c.x(), c.y() - fuente.alto(2) / 2, texto, 2);

    if (elegido) {
        int x = c.x() - 16;
        int y = c.y() - r - 34 - cuadro * 3;
        if (y < PANEL_ABAJO + 2) {
            x = c.x() + r + 4 + cuadro * 3;
            y = c.y() - 14;
        }
        dibujarSprite(p, hojaFuentes, QRect(56, 97, 16, 14), x, y, 2);
    }
}

void PantallaNiveles::dibujarPanel(QPainter &p)
{
    QPainterPath forma;
    forma.moveTo(0, 0);
    forma.lineTo(PANEL_DERECHA, 0);
    forma.lineTo(PANEL_DERECHA, PANEL_ABAJO);
    forma.lineTo(ARBOLEDA_ANCHO, PANEL_ABAJO);
    forma.lineTo(ARBOLEDA_ANCHO, ARBOLEDA_ARRIBA);
    forma.lineTo(0, ARBOLEDA_ARRIBA);
    forma.closeSubpath();

    p.setRenderHint(QPainter::Antialiasing, false);
    p.fillPath(forma, QColor(34, 24, 16));
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Qt::black, 6));
    p.drawPath(forma);
    p.setPen(QPen(QColor(248, 208, 56), 2));
    p.drawPath(forma);

    const int centroX = (ARBOLEDA_ANCHO + PANEL_DERECHA) / 2;
    fuenteOro.dibujarCentrado(p, centroX, 8, "MODO HISTORIA", 2);
    if (perfil != nullptr) {
        dibujarSprite(p, hojaRupia, hojaRupia.rect(), PANEL_DERECHA - 96, 6, 2);
        fuente.dibujar(p, PANEL_DERECHA - 68, 8, QString::number(perfil->rupias), 2);
    }

    const int nivel = nivelDe(seleccion);
    QString linea1;
    QString linea2;
    if (!abierto(nivel)) {
        linea1 = (nivel == NIVEL_OCULTO) ? QString("Nivel oculto (cerrado)")
                                         : QString("Nivel %1 (cerrado)").arg(nivel);
        linea2 = ProgresoNiveles::condicion(nivel);
    } else {
        ConfigNivel cfg = obtenerConfigNivel(nivel);
        linea1 = (nivel == NIVEL_OCULTO) ? QString("Oculto - ") + QString::fromStdString(cfg.nombre)
                                         : QString("Nivel %1 - ").arg(nivel) + QString::fromStdString(cfg.nombre);
        QString ayuda = guardada[seleccion] ? QString("Enter continua tu partida guardada")
                                                   : QString("Enter para jugar - Esc para volver");
        linea2 = aviso.isEmpty() ? ayuda : aviso;
    }
    const int anchoUtil = PANEL_DERECHA - ARBOLEDA_ANCHO - 16;
    int escala = (fuente.ancho(linea1, 2) <= anchoUtil) ? 2 : 1;
    fuente.dibujarCentrado(p, centroX, 46 + (escala == 1 ? 8 : 0), linea1, escala);
    escala = (fuenteOro.ancho(linea2, 2) <= anchoUtil) ? 2 : 1;
    fuenteOro.dibujarCentrado(p, centroX, 84 + (escala == 1 ? 8 : 0), linea2, escala);
}

void PantallaNiveles::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    dibujarFondo(p);
    dibujarCamino(p);
    dibujarPanel(p);
    p.setRenderHint(QPainter::Antialiasing, true);
    for (int i = 0; i < TOTAL_MARCADORES; ++i)
        dibujarMarcador(p, i);
    dibujarIconoBoton(p, IconoBoton::Volver, rectVolver(), hojaFuentes, fuenteOro);
}

void PantallaNiveles::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
    case Qt::Key_Down:
    case Qt::Key_S:
        seleccion = (seleccion + TOTAL_MARCADORES - 1) % TOTAL_MARCADORES;
        aviso.clear();
        update();
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
    case Qt::Key_Up:
    case Qt::Key_W:
        seleccion = (seleccion + 1) % TOTAL_MARCADORES;
        aviso.clear();
        update();
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Space:
        elegir(seleccion);
        break;
    case Qt::Key_Escape:
        emit volver();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void PantallaNiveles::mouseMoveEvent(QMouseEvent *event)
{
    int i = marcadorEn(event->position().toPoint());
    if (i >= 0 && i != seleccion) {
        seleccion = i;
        aviso.clear();
        update();
    }
}

void PantallaNiveles::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;
    if (rectVolver().contains(event->position().toPoint())) {
        emit volver();
        return;
    }
    int i = marcadorEn(event->position().toPoint());
    if (i >= 0)
        elegir(i);
}

void PantallaNiveles::elegir(int marcador)
{
    seleccion = marcador;
    int nivel = nivelDe(marcador);
    if (!abierto(nivel)) {
        mostrarAviso(ProgresoNiveles::condicion(nivel));
        return;
    }
    emit nivelElegido(nivel);
}

void PantallaNiveles::closeEvent(QCloseEvent *event)
{
    event->ignore();
    emit volver();
}

void PantallaNiveles::mostrarAviso(const QString &texto)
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

QRect PantallaNiveles::rectVolver()
{
    return QRect(6, 6, 38, 38);
}

void PantallaNiveles::setUsuario(const string &nombre)
{
    usuario = nombre;
}

void PantallaNiveles::setPerfil(const PerfilJugador *perfilJugador)
{
    perfil = perfilJugador;
}
