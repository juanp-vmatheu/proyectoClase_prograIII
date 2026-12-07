//Aplicacion: controlador general; decide que pantalla se ve.
//Funciones: sesion, menu, mapa, tienda, records y abrir partidas; registra records y actualiza
//el perfil al ganar o perder.
//Estructura: QObject dueno de Sonido, PerfilJugador, ProgresoNiveles y de todas las pantallas.
//Relacion: main() la crea; une PantallaSesion, MenuInicio, PantallaNiveles, Tienda,
//PantallaRecords y cada VentanaJuego mediante senales y slots.
#ifndef APLICACION_H
#define APLICACION_H

#include <QObject>
#include "Archivos.h"
#include "MenuInicio.h"
#include "PantallaNiveles.h"
#include "PantallaRecords.h"
#include "PantallaSesion.h"
#include "ProgresoNiveles.h"
#include "Sonido.h"
#include "Tienda.h"

class Aplicacion : public QObject
{
    Q_OBJECT

public:
    Aplicacion();
    void iniciar();

private slots:
    void alIniciarSesion(const QString &usuario);
    void alCerrarSesion();
    void abrirJuego(int nivel, bool desdeMapa);
    void alGanarNivel(int nivel);
    void alTerminarPartida(int puntaje, int nivel, int segundos);
    void mostrarMenu();

private:
    bool registrarRecord(int puntaje, int nivel, int segundos, ModoJuego &modo, int &posicion);

    Sonido sonido;
    PerfilJugador perfil;
    ProgresoNiveles progreso;
    PantallaSesion sesion;
    MenuInicio menu;
    PantallaNiveles mapaNiveles;
    Tienda tienda;
    PantallaRecords pantallaRecords;

    bool juegoDesdeMapa = false;
    bool hayRecordPendiente = false;
    int puntajePendiente = 0;
    int nivelPendiente = 0;
    int segundosPendientes = 0;
};

#endif
