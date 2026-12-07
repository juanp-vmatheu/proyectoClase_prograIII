//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#include "PantallaRecords.h"

#include <QCloseEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

#include "Graficos.h"

static const int ESCALA = 3;

PantallaRecords::PantallaRecords(QWidget *parent)
    : QWidget(parent),
    fuente(Qt::white),
    fuenteOro(QColor(248, 208, 56)),
    fuenteGris(QColor(140, 140, 140))
{
    hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");

    setWindowTitle("Bomberman - Records");
    setFixedSize(ANCHO, ALTO);
    setFocusPolicy(Qt::StrongFocus);
}

void PantallaRecords::mostrar(ModoJuego modoNuevo, int posicionNueva)
{
    cargarRecords(ModoJuego::Historia, historia);
    cargarRecords(ModoJuego::Reto, reto);
    modoResaltado = modoNuevo;
    renglonResaltado = posicionNueva;
    show();
    raise();
    activateWindow();
    setFocus();
    update();
}

//La fuente no tiene ":" asi que el tiempo se escribe "2m 05s"
QString PantallaRecords::textoTiempo(int segundos)
{
    return QString("%1m %2s").arg(segundos / 60).arg(segundos % 60, 2, 10, QChar('0'));
}

QString PantallaRecords::textoNivel(int nivel)
{
    if (nivel == NIVEL_OCULTO) return "Oculto";
    if (nivel == NIVEL_RETO) return "Reto";
    return QString("Nivel %1").arg(nivel);
}

void PantallaRecords::dibujarTabla(QPainter &p, int y, const QString &titulo,
                                   const TablaRecords &tabla, bool resaltar)
{
    dibujarMarco(p, hojaFuentes, QRect(36, y, ANCHO - 72, 200), 2);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, y + 14, titulo, 2);

    //encabezados de las columnas
    const int colNombre = 64, colPuntos = 270, colTiempo = 380, colNivel = 476;
    fuenteGris.dibujar(p, colNombre, y + 46, "Nombre", 1);
    fuenteGris.dibujar(p, colPuntos, y + 46, "Puntos", 1);
    fuenteGris.dibujar(p, colTiempo, y + 46, "Tiempo", 1);
    fuenteGris.dibujar(p, colNivel, y + 46, "Llego a", 1);

    if (tabla.cantidad == 0) {
        fuente.dibujarCentrado(p, ANCHO / 2, y + 100, "Todavia no hay records", 2);
        return;
    }
    for (int i = 0; i < tabla.cantidad; ++i) {
        const Record &r = tabla.lista[i];
        const FuentePixel &f = (resaltar && i == renglonResaltado) ? fuenteOro : fuente;
        int fila = y + 66 + i * 24;
        f.dibujar(p, colNombre - 14, fila, QString::number(i + 1), 1);
        f.dibujar(p, colNombre, fila, QString::fromStdString(r.nombre), 1);
        f.dibujar(p, colPuntos, fila, QString::number(r.puntaje), 1);
        f.dibujar(p, colTiempo, fila, textoTiempo(r.segundos), 1);
        f.dibujar(p, colNivel, fila, textoNivel(r.nivel), 1);
    }
}

void PantallaRecords::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    p.fillRect(rect(), QColor(16, 16, 32));

    QRect cartel(72, 12, ANCHO - 144, 90);
    dibujarBarra(p, hojaNombre, cartel, ESCALA);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 21, "RECORDS", ESCALA);

    dibujarTabla(p, 112, "Modo historia", historia, modoResaltado == ModoJuego::Historia);
    dibujarTabla(p, 324, "Modo reto", reto, modoResaltado == ModoJuego::Reto);

    if (perfil != nullptr) {
        QString tuyos = QString("Tus mejores, historia %1 - reto %2 - partidas %3")
                            .arg(perfil->mejorHistoria).arg(perfil->mejorReto).arg(perfil->partidasJugadas);
        fuenteOro.dibujarCentrado(p, ANCHO / 2, 534, tuyos, 1);
    }
    fuenteGris.dibujarCentrado(p, ANCHO / 2, 560, "Esc o Enter para volver", 2);
    dibujarIconoBoton(p, IconoBoton::Volver, rectBotonVolver(), hojaFuentes, fuenteOro);   //[cambio]
}

void PantallaRecords::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Escape:
    case Qt::Key_Return:
    case Qt::Key_Enter:
        emit volver();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void PantallaRecords::mousePressEvent(QMouseEvent *event)
{
    //[cambio] solo el boton volver regresa (antes cualquier clic)
    if (event->button() == Qt::LeftButton && rectBotonVolver().contains(event->position().toPoint())) {
        emit volver();
    }
}

void PantallaRecords::closeEvent(QCloseEvent *event)
{
    event->ignore();
    emit volver();
}

void PantallaRecords::setPerfil(const PerfilJugador *perfilJugador)
{
    perfil = perfilJugador;
}
