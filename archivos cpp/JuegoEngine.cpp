#include "JuegoEngine.h"
#include "ColaBombas.h"
//[cambio] las 3 clases hijas de Enemigo
#include "EnemigoBasico.h"
#include "EnemigoPerseguidor.h"
#include "EnemigoEspectral.h"
#include "EnemigoElite.h"
#include <QMutexLocker>
#include <QRandomGenerator>
#include <QThread>
#include "IAEnemigos.h"
#include "Archivos.h"
#include <cstdlib>

namespace {

constexpr double DT_MAXIMO = 0.05;
}

JuegoEngine::JuegoEngine(QObject *parent)
    : QObject(parent),
    m_mapa(),
    m_jugador(),
    m_bombas(nullptr),
    listaEnemigos(),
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
    m_tiempoJugado(0.0),
    m_bombasExtra(0),
    m_alcanceExtra(0),
    m_velocidadExtra(0.0),
    m_tiempoOleada(0.0),
    m_oleada(0),
    m_hiloEnemigos(new QThread(this)),
    m_ia(new IAEnemigos(this)),
    m_pausado(false),
    m_foto(nullptr),
    m_cantFoto(0),
    m_capFoto(0)
{
    m_ia->moveToThread(m_hiloEnemigos);
    connect(m_hiloEnemigos, &QThread::started, m_ia, &IAEnemigos::iniciar);
    connect(m_ia, &IAEnemigos::enemigosMovidos, this, &JuegoEngine::alMoverseEnemigos);
    m_hiloEnemigos->start();
}


JuegoEngine::~JuegoEngine()
{
    QMetaObject::invokeMethod(m_ia, &IAEnemigos::detener, Qt::BlockingQueuedConnection);
    m_hiloEnemigos->quit();
    m_hiloEnemigos->wait();
    delete m_ia;
    m_ia = nullptr;

    QMutexLocker candado(&m_candado);
    delete m_bombas;
    m_bombas = nullptr;
    listaEnemigos.limpiar();
    delete[] m_foto;
    m_foto = nullptr;
    m_cantFoto = 0;
    m_capFoto = 0;
}


bool JuegoEngine::nuevaPartida()
{
    m_esTutorial = false;
    reiniciarJugador();   //[cambio] con las mejoras de la tienda
    m_puntaje = 0;
    m_tiempoJugado = 0.0;
    return cargarNivel(1);
}

//[cambio] Igual que nuevaPartida pero empezando en el nivel elegido en el mapa
bool JuegoEngine::iniciarEnNivel(int numero)
{
    if (numero < 1 || numero > NIVEL_RETO)   //[cambio] incluye el modo reto
        return false;
    m_esTutorial = false;
    reiniciarJugador();   //[cambio] con las mejoras de la tienda
    m_puntaje = 0;
    m_tiempoJugado = 0.0;
    return cargarNivel(numero);
}

bool JuegoEngine::iniciarTutorial()
{
    m_esTutorial = true;
    reiniciarJugador();   //[cambio] con las mejoras de la tienda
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
    if (m_estado != EstadoPartida::GameOver && m_estado != EstadoPartida::Jugando)
        return false;
    reiniciarJugador();   //[cambio] con las mejoras de la tienda
    m_puntaje = m_puntajeInicioNivel;
    return cargarNivel(m_nivel);
}

bool JuegoEngine::cargarNivel(int numero)
{
    QMutexLocker candado(&m_candado);
    ConfigNivel cfg = obtenerConfigNivel(numero);


    delete m_bombas;
    m_bombas = nullptr;
    listaEnemigos.limpiar();   //[cambio] borra (delete) los enemigos del nivel anterior


    if (!m_mapa.generarNivel(cfg.filas, cfg.columnas, cfg.terreno))
        return false;

    //3) Crear lo del nivel nuevo. Lo que hacen las bombas lo coordina engine.
    m_bombas = new ColaBombas(&m_mapa, &m_candado);
    connect(m_bombas, &ColaBombas::celdaCambio, this, &JuegoEngine::celdaCambio);  //se reenvia a la vista
    connect(m_bombas, &ColaBombas::llamaEn, this, &JuegoEngine::alHaberLlama);

    m_config = cfg;
    m_nivel = numero;
    m_tiempoRestante = cfg.tiempoLimite;
    m_tiempoAgotado = false;
    m_tiempoOleada = 0.0;   //[cambio]
    m_oleada = 0;
    m_resumen = ResumenPartida();
    m_puntajeInicioNivel = m_puntaje;

    m_jugador.prepararNivel();
    m_movJugador = Movimiento();
    m_movJugador.celda = m_mapa.posicionAparicion();
    m_intencion = Direccion::Ninguna;

    crearEnemigos(cfg);   //[cambio] despues de generar el mapa (necesita celdas libres)
    m_pausado = false;
    actualizarFoto();

    m_estado = EstadoPartida::Jugando;
    emit jugadorCambio();
    emit estadoCambio(m_estado);
    return true;
}

void JuegoEngine::actualizar(double dt)
{
    QMutexLocker candado(&m_candado);
    if (m_estado != EstadoPartida::Jugando || !(dt > 0.0))
        return;
    if (dt > DT_MAXIMO)
        dt = DT_MAXIMO;

    m_tiempoJugado += dt;
    m_jugador.actualizar(dt);              //descuenta su inmunidad
    actualizarTiempo(dt);
    actualizarOleadas(dt);   //[cambio] solo hace algo en el modo reto
    moverJugador(dt);


    if (m_estado == EstadoPartida::Jugando) {
        Posicion p = celdaJugador();
        if (m_mapa.celda(p.filas, p.columnas).enLlamas)
            herirJugador();
    }
    //[cambio] tocar a un enemigo tambien quita vida
    if (m_estado == EstadoPartida::Jugando && listaEnemigos.hayEnemigoEn(celdaJugador()))
        herirJugador();
}

void JuegoEngine::actualizarTiempo(double dt)
{
    if (m_config.tiempoLimite <= 0 || m_tiempoAgotado)
        return;
    m_tiempoRestante -= dt;
    if (m_tiempoRestante <= 0.0) {
        m_tiempoRestante = 0.0;
        m_tiempoAgotado = true;
        soltarElite(m_config.eliteAlAgotarTiempo);   //[cambio]
    }
}


void JuegoEngine::setIntencion(Direccion d)
{
    m_intencion = d;
}


void JuegoEngine::colocarBomba()
{
    QMutexLocker candado(&m_candado);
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
    QMutexLocker candado(&m_candado);
    if (m_estado != EstadoPartida::Jugando)
        return;
    if (mismaCelda(celdaJugador(), Posicion{ fila, columna }))
        herirJugador();

    //[cambio] la llama mata a los enemigos de esa celda
    int eliminados = 0;
    int puntos = listaEnemigos.eliminarEn(fila, columna, eliminados);
    sumarEnemigosEliminados(puntos, eliminados);
    if (eliminados > 0 && m_config.enemigosSueltanBonus)
        soltarBonus(fila, columna);   //nivel 2: dejan una bonificacion
    if (eliminados > 0)
        actualizarFoto();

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
    m_puntaje += esMoneda(recogido) ? PUNTOS_MONEDA : PUNTOS_POWERUP;   //[cambio]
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
    QMutexLocker candado(&m_candado);
    return listaEnemigos.vulnerables();   //[cambio] antes devolvia 0 (los elite no cuentan)
}

//==================== [cambio] Enemigos ====================
//Aqui se ve el polimorfismo: las variables son Enemigo* (la clase base)
//pero cada "new" crea una clase hija distinta. La lista no sabe que tipo
//es cada uno; al moverlos cada uno usa su propio decidirDireccion().

//Busca una celda libre que no tenga ya otro enemigo y que tenga al menos
//una salida (para que no nazca encerrado entre bloques). Pocos intentos.
Posicion JuegoEngine::celdaParaEnemigo() const
{
    Posicion p = m_mapa.celdaLibreAleatoria();
    for (int intento = 0; intento < 30; ++intento) {
        bool tieneSalida = m_mapa.esTransitable(p.filas - 1, p.columnas)
                           || m_mapa.esTransitable(p.filas + 1, p.columnas)
                           || m_mapa.esTransitable(p.filas, p.columnas - 1)
                           || m_mapa.esTransitable(p.filas, p.columnas + 1);
        //[cambio] lejos del jugador (4 pasos o mas), para que las oleadas no
        //aparezcan encima de el
        Posicion j = celdaJugador();
        int distancia = abs(p.filas - j.filas) + abs(p.columnas - j.columnas);
        if (tieneSalida && !listaEnemigos.hayEnemigoEn(p) && distancia >= 4)
            break;
        p = m_mapa.celdaLibreAleatoria();
    }
    return p;
}

void JuegoEngine::crearEnemigos(const ConfigNivel &cfg)
{
    const double rapidez = VELOCIDAD_ENEMIGO * cfg.factorVelocidadEnemigos;

    for (int i = 0; i < cfg.enemigosBasicos; ++i) {
        Posicion p = celdaParaEnemigo();
        if (p.filas < 0) return;   //el mapa ya no tiene celdas libres
        Enemigo *e = new EnemigoBasico(p, rapidez);
        listaEnemigos.agregar(e);
    }
    for (int i = 0; i < cfg.enemigosPerseguidores; ++i) {
        Posicion p = celdaParaEnemigo();
        if (p.filas < 0) return;
        Enemigo *e = new EnemigoPerseguidor(p, rapidez);
        listaEnemigos.agregar(e);
    }
    for (int i = 0; i < cfg.enemigosEspectrales; ++i) {
        Posicion p = celdaParaEnemigo();
        if (p.filas < 0) return;
        Enemigo *e = new EnemigoEspectral(p, rapidez);
        listaEnemigos.agregar(e);
    }
}

//Al acabarse el tiempo salen enemigos elite (invulnerables y rapidos)
void JuegoEngine::soltarElite(int cantidad)
{
    const double rapidez = VELOCIDAD_ENEMIGO * m_config.factorVelocidadEnemigos;
    for (int i = 0; i < cantidad; ++i) {
        Posicion p = celdaParaEnemigo();
        if (p.filas < 0) return;
        listaEnemigos.agregar(new EnemigoElite(p, rapidez));
    }
    actualizarFoto();
}

//Deja un power-up o moneda al azar donde murio el enemigo
void JuegoEngine::soltarBonus(int fila, int columna)
{
    const Contenido opciones[4] = { Contenido::PowerUpFlama, Contenido::PowerUpBomba,
                                    Contenido::PowerUpVelocidad, Contenido::MonedaVerde };
    Contenido c = opciones[QRandomGenerator::global()->bounded(4)];
    //[cambio] si salio moneda, el color se sortea: verde 60%, azul 30%, roja 10%
    if (c == Contenido::MonedaVerde) {
        int suerte = QRandomGenerator::global()->bounded(100);
        if (suerte >= 90)
            c = Contenido::MonedaRoja;
        else if (suerte >= 60)
            c = Contenido::MonedaAzul;
    }
    if (m_mapa.soltarContenido(fila, columna, c))
        emit celdaCambio(fila, columna);
}

void JuegoEngine::sumarEnemigosEliminados(int puntos, int eliminados)
{
    if (eliminados == 0)
        return;
    m_puntaje += puntos;
    m_resumen.enemigosEliminados += eliminados;
    emit jugadorCambio();   //el titulo muestra el puntaje nuevo
}

//==================== [cambio] Tienda ====================

//Reinicia la ficha del jugador y le suma lo que compro en la tienda.
//Se usa restaurar() de Jugador, que ya respeta los topes.
void JuegoEngine::reiniciarJugador()
{
    m_jugador.reiniciar();
    EstadoJugador e = m_jugador.estado();
    e.bombaMaximas += m_bombasExtra;
    e.alcanceLlamas += m_alcanceExtra;
    e.velocidad += m_velocidadExtra;
    m_jugador.restaurar(e);
}

void JuegoEngine::setMejoras(int bombasExtra, int alcanceExtra, double velocidadExtra)
{
    m_bombasExtra = bombasExtra;
    m_alcanceExtra = alcanceExtra;
    m_velocidadExtra = velocidadExtra;
}

//Manzana: una vida mas. restaurar() no deja pasar de las vidas maximas,
//asi que si las vidas no subieron es porque ya estaban completas.
bool JuegoEngine::curarJugador()
{
    if (m_estado != EstadoPartida::Jugando || !m_jugador.estaVivo())
        return false;
    const int antes = m_jugador.vidas();
    EstadoJugador e = m_jugador.estado();
    e.vidas++;
    m_jugador.restaurar(e);
    if (m_jugador.vidas() == antes)
        return false;
    emit jugadorCambio();
    return true;
}

//==================== [cambio] Oleadas del modo reto ====================

void JuegoEngine::actualizarOleadas(double dt)
{
    if (m_config.segundosOleada <= 0)
        return;
    m_tiempoOleada += dt;
    if (m_tiempoOleada < m_config.segundosOleada)
        return;
    m_tiempoOleada = 0.0;
    m_oleada++;
    //cada oleada trae un enemigo mas que la anterior
    soltarOleada(m_config.enemigosPorOleada + m_oleada - 1);
    emit oleadaLlego(m_oleada);
}

//Mezcla los 3 tipos: basico, perseguidor, espectral, basico...
void JuegoEngine::soltarOleada(int cantidad)
{
    const double rapidez = VELOCIDAD_ENEMIGO * m_config.factorVelocidadEnemigos;
    for (int i = 0; i < cantidad; ++i) {
        Posicion p = celdaParaEnemigo();
        if (p.filas < 0) return;
        Enemigo *e = nullptr;
        if (i % 3 == 0)
            e = new EnemigoBasico(p, rapidez);
        else if (i % 3 == 1)
            e = new EnemigoPerseguidor(p, rapidez);
        else
            e = new EnemigoEspectral(p, rapidez);
        listaEnemigos.agregar(e);
    }
    actualizarFoto();
}

bool JuegoEngine::moverEnemigosEnHilo(double dt)
{
    QMutexLocker candado(&m_candado);
    if (m_estado != EstadoPartida::Jugando || m_pausado || listaEnemigos.cantidad() == 0)
        return false;
    if (dt > DT_MAXIMO)
        dt = DT_MAXIMO;
    listaEnemigos.actualizarTodos(dt, m_mapa, celdaJugador());
    return true;
}

void JuegoEngine::alMoverseEnemigos()
{
    QMutexLocker candado(&m_candado);
    if (m_estado != EstadoPartida::Jugando)
        return;
    int eliminados = 0;
    int puntos = listaEnemigos.eliminarEnLlamas(m_mapa, eliminados);
    sumarEnemigosEliminados(puntos, eliminados);
    actualizarFoto();
    if (listaEnemigos.hayEnemigoEn(celdaJugador()))
        herirJugador();
}

void JuegoEngine::actualizarFoto()
{
    const int total = listaEnemigos.cantidad();
    if (total > m_capFoto) {
        int nuevaCapacidad = total + 8;
        FotoEnemigo *nueva = new FotoEnemigo[nuevaCapacidad];
        delete[] m_foto;
        m_foto = nueva;
        m_capFoto = nuevaCapacidad;
    }
    m_cantFoto = listaEnemigos.copiarFoto(m_foto, m_capFoto);
    emit enemigosCambiaron();
}

void JuegoEngine::setPausa(bool pausa)
{
    QMutexLocker candado(&m_candado);
    m_pausado = pausa;
}

bool JuegoEngine::guardarEstado(PartidaGuardada &partida) const
{
    QMutexLocker candado(&m_candado);
    if (m_estado != EstadoPartida::Jugando || m_esTutorial)
        return false;
    const int filas = m_mapa.getFilas();
    const int columnas = m_mapa.getColumnas();
    if (!partida.reservar(filas, columnas, listaEnemigos.cantidad()))
        return false;

    for (int f = 0; f < filas; ++f) {
        for (int c = 0; c < columnas; ++c) {
            const CeldaMapa &celda = m_mapa.celda(f, c);
            const int i = f * columnas + c;
            partida.tipos[i] = static_cast<int>(celda.tipo);
            partida.contenidos[i] = static_cast<int>(celda.contenido);
            partida.resistencias[i] = celda.resistencia;
        }
    }
    int i = 0;
    for (const NodoEnemigo *aux = listaEnemigos.primero(); aux != nullptr; aux = aux->siguiente) {
        Posicion p = aux->dato->movimiento().celda;
        partida.enemigos[i].tipo = static_cast<int>(aux->dato->tipo());
        partida.enemigos[i].fila = p.filas;
        partida.enemigos[i].columna = p.columnas;
        partida.enemigos[i].elite = aux->dato->esInvulnerable();
        ++i;
    }
    partida.nivel = m_nivel;
    partida.jugador = m_movJugador.celda;
    partida.estadoJugador = m_jugador.estado();
    partida.puntaje = m_puntaje;
    partida.puntajeInicioNivel = m_puntajeInicioNivel;
    partida.tiempoRestante = m_tiempoRestante;
    partida.tiempoJugado = m_tiempoJugado;
    partida.tiempoOleada = m_tiempoOleada;
    partida.oleada = m_oleada;
    partida.tiempoAgotado = m_tiempoAgotado;
    return true;
}

bool JuegoEngine::continuarPartida(const PartidaGuardada &partida)
{
    QMutexLocker candado(&m_candado);
    ConfigNivel cfg = obtenerConfigNivel(partida.nivel);
    if (partida.tipos == nullptr || partida.filas != cfg.filas || partida.columnas != cfg.columnas)
        return false;
    m_esTutorial = false;
    if (!cargarNivel(partida.nivel))
        return false;

    for (int f = 0; f < partida.filas; ++f) {
        for (int c = 0; c < partida.columnas; ++c) {
            const int i = f * partida.columnas + c;
            m_mapa.restaurarCelda(f, c, static_cast<TipoCelda>(partida.tipos[i]),
                                  static_cast<Contenido>(partida.contenidos[i]), partida.resistencias[i]);
        }
    }
    listaEnemigos.limpiar();
    const double rapidez = VELOCIDAD_ENEMIGO * cfg.factorVelocidadEnemigos;
    for (int i = 0; i < partida.cantEnemigos; ++i) {
        const EnemigoGuardado &g = partida.enemigos[i];
        Posicion p = { g.fila, g.columna };
        if (!m_mapa.enLimites(p.filas, p.columnas))
            continue;
        Enemigo *e = nullptr;
        if (g.elite)
            e = new EnemigoElite(p, rapidez);
        else if (g.tipo == static_cast<int>(TipoEnemigo::Perseguidor))
            e = new EnemigoPerseguidor(p, rapidez);
        else if (g.tipo == static_cast<int>(TipoEnemigo::Espectral))
            e = new EnemigoEspectral(p, rapidez);
        else
            e = new EnemigoBasico(p, rapidez);
        listaEnemigos.agregar(e);
    }

    m_jugador.restaurar(partida.estadoJugador);
    m_movJugador = Movimiento();
    if (m_mapa.esTransitable(partida.jugador.filas, partida.jugador.columnas))
        m_movJugador.celda = partida.jugador;
    m_puntaje = partida.puntaje;
    m_puntajeInicioNivel = partida.puntajeInicioNivel;
    m_tiempoRestante = partida.tiempoRestante;
    m_tiempoJugado = partida.tiempoJugado;
    m_tiempoOleada = partida.tiempoOleada;
    m_oleada = partida.oleada;
    m_tiempoAgotado = partida.tiempoAgotado;

    actualizarFoto();
    emit jugadorCambio();
    return true;
}
