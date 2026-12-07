//Implementacion de PantallaGameOver: dibujo y opciones al perder.
#include "PantallaGameOver.h"

#include "Graficos.h"
#include "FuentePixel.h"
#include <QFont>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

PantallaGameOver::PantallaGameOver(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    hide();
}

void PantallaGameOver::mostrar(int puntaje)
{
    m_puntaje = puntaje;
    m_opcion = Reintentar;
    setGeometry(parentWidget()->rect());
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        m_rectOpcion[i] = QRect(width() / 2 - 160, height() / 2 + 10 + i * 58, 320, 46);
    }
    show();
    raise();
    setFocus();
}

void PantallaGameOver::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(15, 10, 25, 215));

    FuentePixel rojo(QColor(235, 90, 60));
    rojo.dibujarCentrado(p, width() / 2, height() / 2 - 140, "FIN DEL JUEGO", 4);

    p.setFont(fuentePropia(16));
    FuentePixel blanco(Qt::white);
    p.drawText(QRect(0, height() / 2 - 70, width(), 40), Qt::AlignCenter,
               QString("Puntaje: %1").arg(m_puntaje));

    const QString textos[TOTAL_OPCIONES] = { "Reintentar", "Volver" };
    p.setFont(fuentePropia(15, true));
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        bool elegida = (i == m_opcion);
        p.setPen(QColor(235, 90, 60));
        p.setBrush(elegida ? QColor(235, 90, 60) : QColor(40, 30, 55));
        p.drawRect(m_rectOpcion[i]);
        p.setPen(Qt::white);
        p.drawText(m_rectOpcion[i], Qt::AlignCenter, textos[i]);
    }
}

void PantallaGameOver::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
    case Qt::Key_Down:
    case Qt::Key_S:
        m_opcion = (m_opcion + 1) % TOTAL_OPCIONES;
        update();
        break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
        if (!event->isAutoRepeat()) {
            activar(m_opcion);
        }
        break;
    default:
        event->accept();
    }
}

int PantallaGameOver::opcionEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_OPCIONES; ++i) {
        if (m_rectOpcion[i].contains(punto)) {
            return i;
        }
    }
    return -1;
}

void PantallaGameOver::mouseMoveEvent(QMouseEvent *event)
{
    int i = opcionEn(event->position().toPoint());
    if (i >= 0 && i != m_opcion) {
        m_opcion = i;
        update();
    }
}

void PantallaGameOver::mousePressEvent(QMouseEvent *event)
{
    int i = opcionEn(event->position().toPoint());
    if (event->button() == Qt::LeftButton && i >= 0) {
        activar(i);
    }
}

void PantallaGameOver::activar(int opcion)
{
    hide();
    if (opcion == Reintentar) {
        emit reintentar();
    } else {
        emit salirAlMenu();
    }
}
