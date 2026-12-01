#include "JuegoEngine.h"
#include "ColaBombas.h"

namespace {

constexpr double DT_MAXIMO = 0.05;
}

JuegoEngine::JuegoEngine(QObject *parent)
    : QObject(parent),
    m_mapa(),
    m_jugador(),
    m_bombas(nullptr),
    m_movJugador(),
    m_intencion(Direccion::Ninguna),
    m_config(),
    m_resumen(),
    m_estado(EstadoPartida::SinIniciar),
    m_nivel(0),
    m_esTutorial(false),
    m_puntaje(0),
    m_puntajeInicioNivel(0),
    m_tiempoRestante(0.0),
    m_tiempoAgotado(false),
    m_tiempoJugado(0.0)
{
}


JuegoEngine::~JuegoEngine()
{
    delete m_bombas;
    m_bombas = nullptr;
}


bool JuegoEngine::nuevaPartida()
{
    m_esTutorial = false;
    m_jugador.reiniciar();
    m_puntaje = 0;
    m_tiempoJugado = 0.0;
    return cargarNivel(1);
}

bool JuegoEngine::iniciarTutorial()
{
    m_esTutorial = true;
    m_jugador.reiniciar();
    m_puntaje = 0;
    m_tiempoJugado = 0.0;
    return cargarNivel(NIVEL_TUTORIAL);
}

bool JuegoEngine::avanzarNivel()
{
    if (m_estado != EstadoPartida::NivelCompletado)
        return false;
    return cargarNivel(m_nivel + 1);
}

bool JuegoEngine::reintentarNivel()
{
    if (m_estado != EstadoPartida::GameOver)
        return false;
    m_jugador.reiniciar();
    m_puntaje = m_puntajeInicioNivel;
    return cargarNivel(m_nivel);
}

bool JuegoEngine::cargarNivel(int numero)
{
    ConfigNivel cfg = obtenerConfigNivel(numero);


    delete m_bombas;
    m_bombas = nullptr;
    //   aqui tambien ira: vaciar la lista de enemigos


    if (!m_mapa.generarNivel(cfg.filas, cfg.columnas, cfg.terreno))
        return false;

    //3) Crear lo del nivel nuevo. Lo que hacen las bombas lo coordina engine.
    m_bombas = new ColaBombas(&m_mapa);
    connect(m_bombas, &ColaBombas::celdaCambio, this, &JuegoEngine::celdaCambio);  //se reenvia a la vista
    connect(m_bombas, &ColaBombas::llamaEn, this, &JuegoEngine::alHaberLlama);

    m_config = cfg;
    m_nivel = numero;
    m_tiempoRestante = cfg.tiempoLimite;
    m_tiempoAgotado = false;
    m_resumen = ResumenPartida();
    m_puntajeInicioNivel = m_puntaje;

    m_jugador.prepararNivel();
    m_movJugador = Movimiento();
    m_movJugador.celda = m_mapa.posicionAparicion();
    m_intencion = Direccion::Ninguna;

    m_estado = EstadoPartida::Jugando;
    emit jugadorCambio();
    emit estadoCambio(m_estado);
    return true;
}

void JuegoEngine::actualizar(double dt)
{
    if (m_estado != EstadoPartida::Jugando || !(dt > 0.0))
        return;
    if (dt > DT_MAXIMO)
        dt = DT_MAXIMO;

    m_tiempoJugado += dt;
    m_jugador.actualizar(dt);              //descuenta su inmunidad
    actualizarTiempo(dt);
    moverJugador(dt);


    if (m_estado == EstadoPartida::Jugando) {
        Posicion p = celdaJugador();
        if (m_mapa.celda(p.filas, p.columnas).enLlamas)
            herirJugador();
    }
}

void JuegoEngine::actualizarTiempo(double dt)
{
    if (m_config.tiempoLimite <= 0 || m_tiempoAgotado)
        return;
    m_tiempoRestante -= dt;
    if (m_tiempoRestante <= 0.0) {
        m_tiempoRestante = 0.0;
        m_tiempoAgotado = true;
        //Aqui ira: soltar m_config.eliteAlAgotarTiempo enemigos elite
    }
}


void JuegoEngine::setIntencion(Direccion d)
{
    m_intencion = d;
}


void JuegoEngine::colocarBomba()
{
    if (m_estado != EstadoPartida::Jugando || m_bombas == nullptr)
        return;
    if (!m_jugador.puedeColocarBomba(m_bombas->bombasActivas()))
        return;

    Posicion p = celdaJugador();
    if (m_mapa.celda(p.filas, p.columnas).tieneBomba)
        return;

    m_bombas->colocar(p.filas, p.columnas, m_jugador.alcanceLlama());
    if (m_mapa.celda(p.filas, p.columnas).tieneBomba)
        ++m_resumen.bombasColocadas;
}


void JuegoEngine::alHaberLlama(int fila, int columna)
{
    if (m_estado != EstadoPartida::Jugando)
        return;
    if (mismaCelda(celdaJugador(), Posicion{ fila, columna }))
        herirJugador();

}

void JuegoEngine::herirJugador()
{
    if (!m_jugador.perderVidas())
        return;
    emit jugadorCambio();
    if (!m_jugador.estaVivo()) {
        m_estado = EstadoPartida::GameOver;
        m_intencion = Direccion::Ninguna;
        emit estadoCambio(m_estado);
    }
}


bool JuegoEngine::puedeEntrar(Posicion p) const
{
    return m_mapa.esTransitable(p.filas, p.columnas);
}

bool JuegoEngine::intentarPaso(Direccion d)
{
    if (d == Direccion::Ninguna || !puedeEntrar(vecina(m_movJugador.celda, d)))
        return false;
    m_movJugador.paso = d;
    m_movJugador.orientacion = d;

    return true;
}

void JuegoEngine::moverJugador(double dt)
{
    if (!m_jugador.estaVivo())
        return;
    Movimiento &m = m_movJugador;


    if (!enMovimiento(m) && m_intencion != Direccion::Ninguna)
        m.orientacion = m_intencion;


    if (enMovimiento(m) && m_intencion == opuesta(m.paso) && puedeEntrar(m.celda)) {
        m.celda = destino(m);
        m.paso = opuesta(m.paso);
        m.orientacion = m.paso;
        m.progreso = 1.0 - m.progreso;
    }

    if (!enMovimiento(m) && !intentarPaso(m_intencion))
        return;

    m.progreso += m_jugador.velocidad() * dt;
    if (m.progreso < 1.0)
        return;

    //Llego a la celda siguiente
    m.celda = destino(m);
    m.progreso -= 1.0;
    if (m.progreso >= 1.0)
        m.progreso = 0.0;
    m.paso = Direccion::Ninguna;
    ++m_resumen.celdasRecorridas;

    procesarLlegada(m.celda.filas, m.celda.columnas);
    if (m_estado != EstadoPartida::Jugando) {
        m.progreso = 0.0;
        return;
    }
    if (!intentarPaso(m_intencion))
        m.progreso = 0.0;
}

Posicion JuegoEngine::celdaJugador() const
{
    return celdaOcupada(m_movJugador);
}

void JuegoEngine::procesarLlegada(int fila, int columna)
{
    switch (jugadorLlegoA(fila, columna)) {
    case EventoCelda::ObjetoRecogido:
        emit celdaCambio(fila, columna);
        emit jugadorCambio();
        break;
    case EventoCelda::PortalCerrado:
        emit portalCerrado();
        break;
    case EventoCelda::NivelCompletado:
    case EventoCelda::JuegoTerminado:
        emit estadoCambio(m_estado);
        break;
    case EventoCelda::Nada:
        break;
    }
}

EventoCelda JuegoEngine::jugadorLlegoA(int fila, int columna)
{
    if (m_estado != EstadoPartida::Jugando || !m_mapa.enLimites(fila, columna))
        return EventoCelda::Nada;

    const CeldaMapa &celda = m_mapa.celda(fila, columna);
    if (celda.tipo != TipoCelda::Vacio)
        return EventoCelda::Nada;


    if (celda.contenido == Contenido::Portal) {
        if (!portalAbierto())
            return EventoCelda::PortalCerrado;
        m_resumen.portalAlcanzado = true;
        completarNivel();
        return m_estado == EstadoPartida::NivelCompletado ? EventoCelda::NivelCompletado
                                                          : EventoCelda::JuegoTerminado;
    }

    const Contenido recogido = m_mapa.recogerContenido(fila, columna);
    if (recogido == Contenido::Nada)
        return EventoCelda::Nada;

    m_jugador.recogerObjeto(recogido);
    m_puntaje += (recogido == Contenido::Moneda) ? PUNTOS_MONEDA : PUNTOS_POWERUP;
    ++m_resumen.objetosRecogidos;
    return EventoCelda::ObjetoRecogido;
}

void JuegoEngine::completarNivel()
{
    m_puntaje += PUNTOS_NIVEL_COMPLETADO
                 + static_cast<int>(m_tiempoRestante) * PUNTOS_POR_SEGUNDO_RESTANTE;
    m_estado = hayNivelSiguiente() ? EstadoPartida::NivelCompletado
                                   : EstadoPartida::JuegoTerminado;
    m_intencion = Direccion::Ninguna;
    //Pendiente : metodo de ColaBombas para detener sus mechas.
    //Mientras tanto, el engine ignora sus avisos porque ya no esta Jugando.
}

bool JuegoEngine::portalAbierto() const
{
    return enemigosVivos() == 0;
}

bool JuegoEngine::hayNivelSiguiente() const
{
    return !m_esTutorial && m_nivel < TOTAL_NIVELES;
}

int JuegoEngine::tiempoRestante() const
{
    return static_cast<int>(m_tiempoRestante);
}


int JuegoEngine::enemigosVivos() const
{
    return 0;
}
