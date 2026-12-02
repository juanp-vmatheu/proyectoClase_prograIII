#include "PantallaNiveles.h"

#include <QCloseEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>

#include "Graficos.h"
#include "ProgresoNiveles.h"

//Posiciones de los marcadores (fraccion de la ventana): 1, 2, 3 y oculto.
//Si tu mapa tiene los lugares en otro sitio, cambia solo estos numeros.
const QPointF PantallaNiveles::POSICION[TOTAL_MARCADORES] = {
    QPointF(0.20, 0.78),   //nivel 1
    QPointF(0.42, 0.52),   //nivel 2
    QPointF(0.72, 0.40),   //nivel 3
    QPointF(0.84, 0.74)    //nivel oculto
};

PantallaNiveles::PantallaNiveles(const ProgresoNiveles *progresoJuego, QWidget *parent)
    : QWidget(parent),
    progreso(progresoJuego),
    fuente(Qt::white),
    fuenteOro(QColor(248, 208, 56)),
    animacion(new QTimer(this))
{
    //si el archivo es el marcador de posicion o no existe, se ve igual (ver dibujarFondo)
    fondo = QPixmap(":/propios/mapa_niveles.png");
    hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");
    hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");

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
    aviso.clear();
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

int PantallaNiveles::marcadorEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_MARCADORES; ++i) {
        QPoint d = punto - centro(i);
        if (d.x() * d.x() + d.y() * d.y() <= (RADIO + 6) * (RADIO + 6))
            return i;
    }
    return -1;
}

//======================= Dibujo =======================

//Si no hay imagen de mapa se dibuja un fondo simple (agua, isla y bordes),
//asi la pantalla funciona aunque todavia no se haya puesto la imagen.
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
    p.drawEllipse(QPoint(centro(2).x(), centro(2).y() - 10), 90, 60);   //montana del nivel 3
    p.setBrush(QColor(30, 60, 40));
    p.drawEllipse(centro(3), 70, 50);                                   //bosque oscuro del oculto
}

//Linea punteada que une los niveles en orden
void PantallaNiveles::dibujarCamino(QPainter &p)
{
    QPen pen(QColor(250, 240, 200), 4, Qt::DashLine);
    p.setPen(pen);
    for (int i = 0; i < TOTAL_MARCADORES - 1; ++i) {
        bool siguienteVisible = progreso->desbloqueado(nivelDe(i + 1));
        if (!siguienteVisible)
            continue;   //el camino al oculto aparece al desbloquearlo
        p.drawLine(centro(i), centro(i + 1));
    }
}

void PantallaNiveles::dibujarMarcador(QPainter &p, int marcador)
{
    const int nivel = nivelDe(marcador);
    const bool abierto = progreso->desbloqueado(nivel);
    const bool ganado = progreso->superado(nivel);
    const bool elegido = (marcador == seleccion);
    QPoint c = centro(marcador);

    //circulo: gris si esta cerrado, verde si ya se gano, rojo si no
    QColor relleno = !abierto ? QColor(90, 90, 90) : (ganado ? QColor(60, 170, 70) : QColor(200, 50, 50));
    p.setPen(QPen(elegido ? QColor(248, 208, 56) : Qt::black, elegido ? 5 : 3));
    p.setBrush(relleno);
    p.drawEllipse(c, RADIO, RADIO);

    //numero o signo dentro del circulo
    QString texto = (nivel == NIVEL_OCULTO) ? QString("?") : QString::number(nivel);
    fuente.dibujarCentrado(p, c.x(), c.y() - fuente.alto(2) / 2, texto, 2);

    //corazon que sube y baja encima del elegido
    if (elegido)
        dibujarSprite(p, hojaFuentes, QRect(56, 97, 16, 14), c.x() - 16, c.y() - RADIO - 34 - cuadro * 3, 2);
}

void PantallaNiveles::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    dibujarFondo(p);
    dibujarCamino(p);
    for (int i = 0; i < TOTAL_MARCADORES; ++i)
        dibujarMarcador(p, i);

    p.setRenderHint(QPainter::Antialiasing, false);

    //titulo
    QRect cartel(72, 20, ANCHO - 144, 80);
    dibujarBarra(p, hojaNombre, cartel, 3);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 18, "MAPA DE NIVELES", 2);

    //abajo: nombre del nivel elegido (o como desbloquearlo)
    const int nivel = nivelDe(seleccion);
    QString linea1;
    QString linea2;
    if (!progreso->desbloqueado(nivel)) {
        linea1 = "Nivel oculto (cerrado)";
        linea2 = ProgresoNiveles::condicionOculto();
    } else {
        ConfigNivel cfg = obtenerConfigNivel(nivel);
        linea1 = (nivel == NIVEL_OCULTO) ? QString("Nivel oculto: ") + QString::fromStdString(cfg.nombre)
                                         : QString("Nivel %1: ").arg(nivel) + QString::fromStdString(cfg.nombre);
        linea2 = aviso.isEmpty() ? QString("Enter para jugar   Esc para volver") : aviso;
    }
    p.fillRect(QRect(0, ALTO - 80, ANCHO, 80), QColor(0, 0, 0, 170));
    fuenteOro.dibujarCentrado(p, ANCHO / 2, ALTO - 72, linea1, 2);
    fuente.dibujarCentrado(p, ANCHO / 2, ALTO - 40, linea2, 2);
}

//======================= Controles =======================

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
    int i = marcadorEn(event->position().toPoint());
    if (i >= 0)
        elegir(i);
}

void PantallaNiveles::elegir(int marcador)
{
    seleccion = marcador;
    int nivel = nivelDe(marcador);
    if (!progreso->desbloqueado(nivel)) {
        mostrarAviso(ProgresoNiveles::condicionOculto());
        return;
    }
    emit nivelElegido(nivel);
}

//Cerrar con la X no cierra el programa: vuelve al menu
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
