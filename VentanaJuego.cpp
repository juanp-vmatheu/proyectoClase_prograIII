#include "VentanaJuego.h"
#include "VistaJuego.h"
#include "ColaBombas.h"

#include "FuentePixel.h"
#include "Graficos.h"
#include "VentanaInstrucciones.h"

#include <QDebug>
#include <QPainter>
#include <QPushButton>
#include <QShortcut>
#include <QString>
#include <QTimer>

VentanaJuego::VentanaJuego(QWidget *parent)
    : QMainWindow(parent),
    m_mapa(FILAS, COLUMNAS),
    m_vista(new VistaJuego(this)),
    m_bombas(nullptr),
    m_reloj(new QTimer(this)),
    m_botonAyuda(new QPushButton(m_vista))
{
    ParametrosTerreno p = { 30, 10, 2, 2, 2, 5 };
    m_mapa.generarNivel(p);
    m_mapa.imprimir();

    m_vista->cargarMapa(&m_mapa, INICIO_JUGADOR.filas, INICIO_JUGADOR.columnas);
    m_vista->setVelocidad(m_jugador.velocidad());

    //las bombas modifican el mapa y avisan a la vista que celda redibujar
    m_bombas = new ColaBombas(&m_mapa);
    connect(m_bombas, &ColaBombas::celdaCambio, m_vista, &VistaJuego::actualizarCelda);
    connect(m_bombas, &ColaBombas::llamaEn, this, [this](int f, int c) {
        if (f == m_vista->filaJugador() && c == m_vista->columnaJugador()) {
            revisarGolpe(f, c);
        }
    });
    connect(m_vista, &VistaJuego::pedirBomba, this, [this](int f, int c) {
        ponerBomba(f, c);
    });
    connect(m_vista, &VistaJuego::jugadorLlegoA, this, [this](int f, int c) {
        revisarGolpe(f, c);
    });

    //cada 100 ms se descuenta el tiempo de inmunidad del jugador
    connect(m_reloj, &QTimer::timeout, this, [this]() {
        m_jugador.actualizar(MS_RELOJ / 1000.0);
    });
    m_reloj->start(MS_RELOJ);

    setCentralWidget(m_vista);
    actualizarTitulo();
    adjustSize();
    setFixedSize(sizeHint());

    //boton "?" encima del mapa, en la esquina de arriba a la derecha.
    //Se dibuja igual que en el menu (marco dorado de la hoja de fuentes)
    QPixmap imagen(TAM_BOTON_AYUDA, TAM_BOTON_AYUDA);
    imagen.fill(Qt::transparent);
    QPainter pintor(&imagen);
    FuentePixel fuenteOro(QColor(248, 208, 56));
    dibujarBotonAyuda(pintor, cargarHoja(":/sprites/zelda/fuentes.png"), fuenteOro,
                      QRect(0, 0, TAM_BOTON_AYUDA, TAM_BOTON_AYUDA));
    pintor.end();
    m_botonAyuda->setIcon(QIcon(imagen));
    m_botonAyuda->setIconSize(imagen.size());
    m_botonAyuda->setGeometry(rectBotonAyuda(m_vista->width()));
    m_botonAyuda->setStyleSheet("border: none; background: transparent;");
    m_botonAyuda->setFocusPolicy(Qt::NoFocus);//el teclado sigue en el mapa
    m_botonAyuda->setCursor(Qt::PointingHandCursor);
    connect(m_botonAyuda, &QPushButton::clicked, this, &VentanaJuego::abrirAyuda);

    QShortcut *teclaAyuda = new QShortcut(QKeySequence(Qt::Key_F1), this);
    connect(teclaAyuda, &QShortcut::activated, this, &VentanaJuego::abrirAyuda);

    m_vista->setFocus();
}

//las bombas se borran antes que el mapa porque al limpiarse lo usan
VentanaJuego::~VentanaJuego()
{
    delete m_bombas;
    m_bombas = nullptr;
}

void VentanaJuego::ponerBomba(int f, int c)
{
    if (!m_jugador.puedeColocarBomba(m_bombas->bombasActivas())) {
        return;
    }
    m_bombas->colocar(f, c, m_jugador.alcanceLlama());
}

void VentanaJuego::revisarGolpe(int f, int c)
{
    if (!m_mapa.enLimites(f, c) || !m_mapa.celda(f, c).enLlamas) {
        return;
    }
    if (m_jugador.perderVidas()) {
        qDebug() << "[JUGADOR]: perdio una vida, quedan" << m_jugador.vidas();
        actualizarTitulo();
    }
}

void VentanaJuego::actualizarTitulo()
{
    QString titulo = "Bomberman - Programacion III  |  Vidas: " + QString::number(m_jugador.vidas());
    if (!m_jugador.estaVivo()) {
        titulo += "  |  GAME OVER";
    }
    setWindowTitle(titulo);
}

//Mientras se lee la ayuda se detiene el reloj del jugador.
//Falta acordar con la pareja como pausar las mechas de las bombas.
void VentanaJuego::abrirAyuda()
{
    m_reloj->stop();
    VentanaInstrucciones ayuda(this);
    ayuda.exec();
    m_reloj->start(MS_RELOJ);
    m_vista->setFocus();
}

QGraphicsScene *VentanaJuego::escena() const
{
    return m_vista->scene();
}
