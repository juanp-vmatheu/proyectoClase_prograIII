#include "VentanaJuego.h"
#include "VistaJuego.h"

#include "FuentePixel.h"
#include "Graficos.h"
#include "PantallaGameOver.h"
#include "Sonido.h"
#include "VentanaInstrucciones.h"

#include <QApplication>
#include <QCloseEvent>
#include <QIcon>
#include <QPainter>
#include <QPushButton>
#include <QShortcut>
#include <QString>
#include <QTimer>
#include <QHBoxLayout>

VentanaJuego::VentanaJuego(Sonido *sonido, PerfilJugador *perfil, int nivelInicial, QWidget *parent)
    : QMainWindow(parent),
    m_engine(),
    m_panel(new PanelInfo(&m_engine, this)),
    m_vista(new VistaJuego(this)),
    m_bucle(new QTimer(this)),
    m_botonAyuda(new QPushButton(m_vista)),
    m_gameOver(new PantallaGameOver(m_vista)),
    m_sonido(sonido),
    m_perfil(perfil)
{

    connect(m_vista, &VistaJuego::intencionCambiada, &m_engine, &JuegoEngine::setIntencion);
    connect(m_vista, &VistaJuego::bombaSolicitada, &m_engine, &JuegoEngine::colocarBomba);
    connect(m_vista, &VistaJuego::manzanaSolicitada, this, &VentanaJuego::usarManzana);   //[cambio]
    connect(&m_engine, &JuegoEngine::oleadaLlego, this, [this](int numero) {
        mostrarAviso(QString("¡Llega la oleada %1!").arg(numero));   //[cambio] modo reto
    });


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

    //[cambio] botones del panel: volver (al mapa o al menu), reiniciar el
    //nivel y salir del juego
    connect(m_panel, &PanelInfo::volverPresionado, this, &VentanaJuego::close);
    connect(m_panel, &PanelInfo::reiniciarPresionado, this, &VentanaJuego::reiniciarNivel);
    connect(m_panel, &PanelInfo::salirPresionado, this, &VentanaJuego::salirDelJuego);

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

    QWidget *contenedor = new QWidget(this);
    QHBoxLayout *capa = new QHBoxLayout(contenedor);
    capa->setContentsMargins(0, 0, 0, 0);
    capa->setSpacing(0);
    capa->addWidget(m_panel);
    capa->addWidget(m_vista);
    setCentralWidget(contenedor);


    //[cambio] las mejoras de la tienda se aplican al empezar (y al reintentar)
    m_engine.setMejoras(m_perfil->nivelSaco, m_perfil->nivelVara, m_perfil->nivelBotas * 1.0);
    bool continua = false;
    PartidaGuardada guardada;
    if (cargarPartida(m_perfil->usuario, nivelInicial, guardada))
        continua = m_engine.continuarPartida(guardada);
    if (!continua)
        m_engine.iniciarEnNivel(nivelInicial);
    mostrarNivel();
    if (continua) {
        m_monedasInicioNivel = 0;
        mostrarAviso("Partida guardada cargada");
    }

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
    m_panel->alCargarNivel();
    m_panel->setReiniciarActivo(true);
    m_aviso.clear();
    m_vidasAntes = m_engine.jugador().vidas();
    m_puntajeAntes = m_engine.puntaje();
    m_monedasInicioNivel = m_engine.jugador().monedas();   //[cambio]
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
    m_panel->actualizar(dt);
    actualizarTitulo();        //solo cambia el titulo si el texto cambio
}

void VentanaJuego::alCambiarEstado(EstadoPartida estado)
{
    //[cambio] se avisa que nivel se gano (lo usa el mapa de niveles)
    if ((estado == EstadoPartida::NivelCompletado || estado == EstadoPartida::JuegoTerminado)
        && !m_engine.esTutorial()) {
        guardarRupias();   //[cambio] las rupias solo se guardan al ganar el nivel
        borrarPartida(m_perfil->usuario, m_engine.nivel());
        emit nivelSuperado(m_engine.nivel());
    }

    switch (estado) {
    case EstadoPartida::NivelCompletado:
        m_panel->setReiniciarActivo(false);
        mostrarAviso("¡Nivel completado!");
        QTimer::singleShot(2000, this, [this]() {
            if (m_engine.avanzarNivel())
                mostrarNivel();
        });
        break;
    case EstadoPartida::JuegoTerminado:

        m_panel->setReiniciarActivo(false);
        if (m_engine.nivel() == NIVEL_RETO)
            mostrarAviso("¡Superaste el reto! Vuelve al menu para guardar tu record");
        else
            mostrarAviso(m_engine.esTutorial() ? "¡Tutorial completado!" : "¡Ganaste el juego!");
        break;
    case EstadoPartida::GameOver:
        m_panel->setReiniciarActivo(false);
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
    m_panel->setAviso(texto);
    actualizarTitulo();
    if (m_engine.estado() == EstadoPartida::Jugando) {
        //los avisos durante el juego se borran solos
        QTimer::singleShot(2000, this, [this, texto]() {
            if (m_aviso == texto) {
                m_aviso.clear();
                m_panel->setAviso("");
                actualizarTitulo();
            }
        });
    }
}

void VentanaJuego::actualizarTitulo()
{
    //el panel de la izquierda ya muestra vidas, tiempo y puntaje;
    //el titulo solo dice el nivel y lo que el panel no tiene
    const Jugador &j = m_engine.jugador();
    //[cambio] el nivel 4 se muestra como "Nivel oculto" y el 5 como "Modo reto"
    QString nombreNivel = QString("Nivel %1").arg(m_engine.nivel());
    if (m_engine.nivel() == NIVEL_OCULTO)
        nombreNivel = "Nivel oculto";
    else if (m_engine.nivel() == NIVEL_RETO)
        nombreNivel = QString("Modo reto (oleada %1)").arg(m_engine.oleada());
    QString titulo = QString("Bomberman  |  %1").arg(nombreNivel);
    titulo += QString("  |  Rupias: %1").arg(j.monedas() - m_monedasInicioNivel);   //[cambio]
    if (m_perfil->manzanas > 0)
        titulo += "  |  Manzana (E)";
    if (m_engine.puntaje() > m_puntajeMaximo)
        m_puntajeMaximo = m_engine.puntaje();   //[cambio] para los records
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
    m_engine.setPausa(true);
    m_engine.setIntencion(Direccion::Ninguna);
    VentanaInstrucciones ayuda(this);
    ayuda.exec();
    m_engine.setPausa(false);
    m_reloj.restart();
    m_bucle->start(MS_POR_TICK);
    m_vista->setFocus();
}

QGraphicsScene *VentanaJuego::escena() const
{
    return m_vista->scene();
}

//[cambio] Manzana de la tienda: cura un corazon y se gasta
void VentanaJuego::usarManzana()
{
    if (m_perfil->manzanas <= 0) {
        mostrarAviso("No tienes manzanas, compralas en la tienda");
        return;
    }
    if (!m_engine.curarJugador()) {
        mostrarAviso("Ya tienes todos tus corazones");
        return;
    }
    m_perfil->manzanas--;
    guardarPerfil(*m_perfil);
    m_vidasAntes = m_engine.jugador().vidas();
    m_sonido->tocarEfecto(Efecto::Objeto);
    mostrarAviso("¡Te comiste la manzana!");
}

//[cambio] Pasa a la bolsa las rupias que se recogieron en este nivel
void VentanaJuego::guardarRupias()
{
    int ganadas = m_engine.jugador().monedas() - m_monedasInicioNivel;
    if (ganadas <= 0)
        return;
    m_perfil->rupias += ganadas;
    m_monedasInicioNivel = m_engine.jugador().monedas();
    guardarPerfil(*m_perfil);
}

//[cambio] Al cerrar (con la X o desde game over) se avisa una sola vez
//el mejor puntaje de esta partida para los records
void VentanaJuego::closeEvent(QCloseEvent *event)
{
    m_bucle->stop();
    m_engine.setPausa(true);
    if (!m_avisoCierre && !m_engine.esTutorial()) {
        m_avisoCierre = true;
        PartidaGuardada partida;
        if (m_engine.guardarEstado(partida)) {
            partida.estadoJugador.monedas = m_engine.jugador().monedas() - m_monedasInicioNivel;
            guardarPartida(m_perfil->usuario, partida);
        } else {
            borrarPartida(m_perfil->usuario, m_engine.nivel());
            if (m_engine.puntaje() > m_puntajeMaximo)
                m_puntajeMaximo = m_engine.puntaje();
            emit partidaTerminada(m_puntajeMaximo, m_engine.nivel(), m_engine.tiempoJugado());
        }
    }
    event->accept();
}

//[cambio] Boton "reiniciar" del panel: el nivel empieza de nuevo
//(el engine deja reintentar mientras se juega o en game over)
void VentanaJuego::reiniciarNivel()
{
    if (!m_engine.reintentarNivel())
        return;
    m_gameOver->hide();
    m_aviso.clear();
    m_botonAyuda->show();
    mostrarNivel();
}

//[cambio] Boton "salir" del panel: cierra la partida (se guarda el record
//si entra) y despues cierra todo el programa
void VentanaJuego::salirDelJuego()
{
    close();
    //exit y no quit: quit le pide a cada ventana abierta que se cierre y el
    //mapa de niveles lo rechaza (su closeEvent vuelve al menu)
    QTimer::singleShot(0, qApp, []() { QCoreApplication::exit(0); });
}
