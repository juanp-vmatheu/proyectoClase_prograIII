#include "VentanaJuego.h"
#include "VistaJuego.h"

#include "FuentePixel.h"
#include "Graficos.h"
#include "PantallaGameOver.h"
#include "Sonido.h"
#include "VentanaInstrucciones.h"

#include <QIcon>
#include <QPainter>
#include <QPushButton>
#include <QShortcut>
#include <QString>
#include <QTimer>

VentanaJuego::VentanaJuego(Sonido *sonido, int nivelInicial, QWidget *parent)
    : QMainWindow(parent),
    m_engine(),
    m_vista(new VistaJuego(this)),
    m_bucle(new QTimer(this)),
    m_botonAyuda(new QPushButton(m_vista)),
    m_gameOver(new PantallaGameOver(m_vista)),
    m_sonido(sonido)
{

    connect(m_vista, &VistaJuego::intencionCambiada, &m_engine, &JuegoEngine::setIntencion);
    connect(m_vista, &VistaJuego::bombaSolicitada, &m_engine, &JuegoEngine::colocarBomba);


    connect(&m_engine, &JuegoEngine::celdaCambio, m_vista, &VistaJuego::actualizarCelda);
    connect(&m_engine, &JuegoEngine::jugadorCambio, this, &VentanaJuego::actualizarTitulo);
    connect(&m_engine, &JuegoEngine::estadoCambio, this, &VentanaJuego::alCambiarEstado);
    connect(&m_engine, &JuegoEngine::portalCerrado, this, [this]() {
        mostrarAviso("Elimina a todos los enemigos para usar el portal");
    });

    connect(&m_engine, &JuegoEngine::celdaCambio, this, &VentanaJuego::sonarCelda);
    connect(&m_engine, &JuegoEngine::jugadorCambio, this, &VentanaJuego::sonarJugador);
    connect(m_gameOver, &PantallaGameOver::reintentar, this, &VentanaJuego::reintentar);
    connect(m_gameOver, &PantallaGameOver::salirAlMenu, this, &VentanaJuego::close);

    connect(m_bucle, &QTimer::timeout, this, &VentanaJuego::tick);


    QPixmap imagen(TAM_BOTON_AYUDA, TAM_BOTON_AYUDA);
    imagen.fill(Qt::transparent);
    QPainter pintor(&imagen);
    FuentePixel fuenteOro(QColor(248, 208, 56));
    dibujarBotonAyuda(pintor, cargarHoja(":/sprites/zelda/fuentes.png"), fuenteOro,
                      QRect(0, 0, TAM_BOTON_AYUDA, TAM_BOTON_AYUDA));
    pintor.end();
    m_botonAyuda->setIcon(QIcon(imagen));
    m_botonAyuda->setIconSize(imagen.size());
    m_botonAyuda->setStyleSheet("border: none; background: transparent;");
    m_botonAyuda->setFocusPolicy(Qt::NoFocus);
    m_botonAyuda->setCursor(Qt::PointingHandCursor);
    connect(m_botonAyuda, &QPushButton::clicked, this, &VentanaJuego::abrirAyuda);

    QShortcut *teclaAyuda = new QShortcut(QKeySequence(Qt::Key_F1), this);
    connect(teclaAyuda, &QShortcut::activated, this, &VentanaJuego::abrirAyuda);

    setCentralWidget(m_vista);


    m_engine.iniciarEnNivel(nivelInicial);   //[cambio] antes: nuevaPartida() (nivel 1)
    mostrarNivel();

    m_reloj.start();
    m_bucle->start(MS_POR_TICK);
}


VentanaJuego::~VentanaJuego()
{
    m_bucle->stop();
}

void VentanaJuego::mostrarNivel()
{
    m_vista->cargar(&m_engine);
    m_vidasAntes = m_engine.jugador().vidas();
    m_puntajeAntes = m_engine.puntaje();
    m_sonido->tocarNivel(m_engine.nivel());
    m_botonAyuda->setGeometry(rectBotonAyuda(m_vista->width()));
    m_botonAyuda->raise();
    adjustSize();
    setFixedSize(sizeHint());
    m_vista->setFocus();
    m_reloj.restart();
    actualizarTitulo();
}


void VentanaJuego::tick()
{
    const double dt = static_cast<double>(m_reloj.restart()) / 1000.0;
    m_engine.actualizar(dt);   //1) la logica avanza
    m_vista->sincronizar(dt);  //2) la vista copia lo que ve
    actualizarTitulo();        //solo cambia el titulo si el texto cambio
}

void VentanaJuego::alCambiarEstado(EstadoPartida estado)
{
    //[cambio] se avisa que nivel se gano (lo usa el mapa de niveles)
    if ((estado == EstadoPartida::NivelCompletado || estado == EstadoPartida::JuegoTerminado)
        && !m_engine.esTutorial())
        emit nivelSuperado(m_engine.nivel());

    switch (estado) {
    case EstadoPartida::NivelCompletado:
        //Provisional hasta tener la pantalla de resumen: pasa solo en 2 s
        mostrarAviso("¡Nivel completado!");
        QTimer::singleShot(2000, this, [this]() {
            if (m_engine.avanzarNivel())
                mostrarNivel();
        });
        break;
    case EstadoPartida::JuegoTerminado:
        mostrarAviso(m_engine.esTutorial() ? "¡Tutorial completado!" : "¡Ganaste el juego!");
        break;
    case EstadoPartida::GameOver:
        m_sonido->tocarMusica(Musica::Ninguna);
        m_sonido->tocarEfecto(Efecto::GameOver);
        m_botonAyuda->hide();
        m_gameOver->mostrar(m_engine.puntaje());
        break;
    case EstadoPartida::SinIniciar:
    case EstadoPartida::Jugando:
        break;
    }
}


void VentanaJuego::reintentar()
{
    if (!m_engine.reintentarNivel())
        return;
    m_aviso.clear();
    m_botonAyuda->show();
    mostrarNivel();
}

//Los sonidos se sacan de los avisos que ya manda el engine
void VentanaJuego::sonarCelda(int fila, int columna)
{
    if (m_engine.estado() != EstadoPartida::Jugando)
        return;
    const CeldaMapa &celda = m_engine.mapa().celda(fila, columna);
    if (celda.enLlamas)
        m_sonido->tocarEfecto(Efecto::Explosion);
    else if (celda.tieneBomba)
        m_sonido->tocarEfecto(Efecto::Bomba);
}

void VentanaJuego::sonarJugador()
{
    const int vidas = m_engine.jugador().vidas();
    const int puntaje = m_engine.puntaje();
    if (vidas < m_vidasAntes)
        m_sonido->tocarEfecto(Efecto::Golpe);
    else if (puntaje > m_puntajeAntes)
        m_sonido->tocarEfecto(Efecto::Objeto);
    m_vidasAntes = vidas;
    m_puntajeAntes = puntaje;
}

void VentanaJuego::mostrarAviso(const QString &texto)
{
    m_aviso = texto;
    actualizarTitulo();
    if (m_engine.estado() == EstadoPartida::Jugando) {
        //los avisos durante el juego se borran solos
        QTimer::singleShot(2000, this, [this, texto]() {
            if (m_aviso == texto) {
                m_aviso.clear();
                actualizarTitulo();
            }
        });
    }
}

void VentanaJuego::actualizarTitulo()
{
    const Jugador &j = m_engine.jugador();
    //[cambio] el nivel 4 se muestra como "Nivel oculto"
    QString nombreNivel = (m_engine.nivel() == NIVEL_OCULTO) ? QString("Nivel oculto")
                                                              : QString("Nivel %1").arg(m_engine.nivel());
    QString titulo = QString("Bomberman  |  %1  |  Vidas: %2  |  Puntaje: %3")
                         .arg(nombreNivel).arg(j.vidas()).arg(m_engine.puntaje());
    if (m_engine.tiempoRestante() > 0)
        titulo += QString("  |  Tiempo: %1").arg(m_engine.tiempoRestante());
    if (!m_aviso.isEmpty())
        titulo += "  |  " + m_aviso;

    if (titulo != m_titulo) {
        m_titulo = titulo;
        setWindowTitle(m_titulo);
    }
}


void VentanaJuego::abrirAyuda()
{
    if (m_gameOver->isVisible())
        return;
    m_bucle->stop();
    m_engine.setIntencion(Direccion::Ninguna);
    VentanaInstrucciones ayuda(this);
    ayuda.exec();
    m_reloj.restart();
    m_bucle->start(MS_POR_TICK);
    m_vista->setFocus();
}

QGraphicsScene *VentanaJuego::escena() const
{
    return m_vista->scene();
}
