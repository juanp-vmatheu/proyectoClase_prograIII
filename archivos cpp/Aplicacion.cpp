//Implementacion de Aplicacion: conexiones entre pantallas y flujo sesion, menu, juego y records.
#include "Aplicacion.h"

#include "VentanaJuego.h"
#include "VentanaOpciones.h"

Aplicacion::Aplicacion()
    : QObject(nullptr),
    mapaNiveles(&progreso),
    tienda(&perfil)
{
    connect(&sesion, &PantallaSesion::sesionIniciada, this, &Aplicacion::alIniciarSesion);
    connect(&menu, &MenuInicio::cerrarSesion, this, &Aplicacion::alCerrarSesion);

    connect(&menu, &MenuInicio::jugarHistoria, this, [this]() {
        menu.hide();
        mapaNiveles.mostrar();
    });
    connect(&menu, &MenuInicio::jugarReto, this, [this]() {
        abrirJuego(NIVEL_RETO, false);
    });
    connect(&mapaNiveles, &PantallaNiveles::nivelElegido, this, [this](int nivel) {
        abrirJuego(nivel, true);
    });
    connect(&mapaNiveles, &PantallaNiveles::volver, this, &Aplicacion::mostrarMenu);

    connect(&menu, &MenuInicio::abrirTienda, this, [this]() {
        menu.hide();
        tienda.mostrar();
    });
    connect(&tienda, &Tienda::volver, this, &Aplicacion::mostrarMenu);
    connect(&menu, &MenuInicio::abrirRecords, this, [this]() {
        menu.hide();
        pantallaRecords.mostrar();
    });
    connect(&pantallaRecords, &PantallaRecords::volver, this, &Aplicacion::mostrarMenu);
    connect(&menu, &MenuInicio::abrirOpciones, this, [this]() {
        VentanaOpciones opciones(&sonido, &menu);
        opciones.exec();
    });
}

void Aplicacion::iniciar()
{
    sonido.tocarMusica(Musica::Menu);
    sesion.mostrar();
}

void Aplicacion::alIniciarSesion(const QString &usuario)
{
    cargarPerfil(usuario.toStdString(), perfil);
    progreso.reiniciar();
    for (int i = 0; i <= NIVEL_OCULTO; ++i) {
        if (perfil.ganados[i])
            progreso.registrarVictoria(i);
    }
    mapaNiveles.setUsuario(perfil.usuario);
    mapaNiveles.setPerfil(&perfil);
    pantallaRecords.setPerfil(&perfil);
    menu.setJugador(usuario);
    sesion.hide();
    mostrarMenu();
}

void Aplicacion::alCerrarSesion()
{
    guardarPerfil(perfil);
    perfil = PerfilJugador();
    menu.hide();
    sesion.mostrar();
}

void Aplicacion::mostrarMenu()
{
    mapaNiveles.hide();
    tienda.hide();
    pantallaRecords.hide();
    menu.show();
    menu.raise();
    menu.activateWindow();
    menu.setFocus();
}

void Aplicacion::abrirJuego(int nivel, bool desdeMapa)
{
    juegoDesdeMapa = desdeMapa;
    VentanaJuego *juego = new VentanaJuego(&sonido, &perfil, nivel);
    juego->setAttribute(Qt::WA_DeleteOnClose);
    connect(juego, &VentanaJuego::nivelSuperado, this, &Aplicacion::alGanarNivel);
    connect(juego, &VentanaJuego::partidaTerminada, this, &Aplicacion::alTerminarPartida);
    connect(juego, &QObject::destroyed, this, [this]() {
        sonido.tocarMusica(Musica::Menu);
        ModoJuego modo = ModoJuego::Historia;
        int posicion = -1;
        if (hayRecordPendiente) {
            hayRecordPendiente = false;
            registrarRecord(puntajePendiente, nivelPendiente, segundosPendientes, modo, posicion);
        }
        if (posicion >= 0) {
            pantallaRecords.mostrar(modo, posicion);
        } else if (juegoDesdeMapa) {
            mapaNiveles.mostrar();
        } else {
            mostrarMenu();
        }
    });
    menu.hide();
    mapaNiveles.hide();
    juego->show();
}

void Aplicacion::alGanarNivel(int nivel)
{
    progreso.registrarVictoria(nivel);
    if (nivel >= 0 && nivel <= NIVEL_OCULTO) {
        perfil.ganados[nivel] = true;
        guardarPerfil(perfil);
    }
}

void Aplicacion::alTerminarPartida(int puntaje, int nivel, int segundos)
{
    hayRecordPendiente = true;
    puntajePendiente = puntaje;
    nivelPendiente = nivel;
    segundosPendientes = segundos;
}

bool Aplicacion::registrarRecord(int puntaje, int nivel, int segundos, ModoJuego &modo, int &posicion)
{
    modo = (nivel == NIVEL_RETO) ? ModoJuego::Reto : ModoJuego::Historia;
    perfil.partidasJugadas++;
    if (modo == ModoJuego::Reto && puntaje > perfil.mejorReto)
        perfil.mejorReto = puntaje;
    if (modo == ModoJuego::Historia && puntaje > perfil.mejorHistoria)
        perfil.mejorHistoria = puntaje;
    guardarPerfil(perfil);

    TablaRecords tabla;
    cargarRecords(modo, tabla);
    Record nuevo;
    nuevo.nombre = perfil.usuario;
    nuevo.puntaje = puntaje;
    nuevo.segundos = segundos;
    nuevo.nivel = nivel;
    posicion = agregarRecord(tabla, nuevo);
    if (posicion < 0)
        return false;
    guardarRecords(modo, tabla);
    return true;
}
