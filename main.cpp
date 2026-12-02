#include <QApplication>

#include "MenuInicio.h"
#include "PantallaNiveles.h"
#include "ProgresoNiveles.h"
#include "Sonido.h"
#include "VentanaJuego.h"
#include "VentanaOpciones.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //la app se cierra desde el menu (Salir o cerrar la ventana del menu),
    //no cuando se cierra la ventana del juego
    app.setQuitOnLastWindowClosed(false);

    Sonido sonido;
    sonido.tocarMusica(Musica::Menu);

    MenuInicio menu;
    ProgresoNiveles progreso;                  //[cambio] que niveles se han ganado
    PantallaNiveles mapaNiveles(&progreso);    //[cambio] mapa para elegir nivel

    //Abre el juego en un nivel. "desdeMapa" dice a que pantalla se vuelve
    //al cerrar el juego (al mapa de niveles o al menu).
    auto abrirJuego = [&menu, &sonido, &progreso, &mapaNiveles](int nivel, bool desdeMapa) {
        VentanaJuego *juego = new VentanaJuego(&sonido, nivel);
        juego->setAttribute(Qt::WA_DeleteOnClose);
        //[cambio] cada nivel ganado queda guardado en el progreso
        QObject::connect(juego, &VentanaJuego::nivelSuperado, &menu, [&progreso](int n) {
            progreso.registrarVictoria(n);
        });
        //al cerrar el juego se vuelve al menu o al mapa
        QObject::connect(juego, &QObject::destroyed, &menu, [&menu, &sonido, &mapaNiveles, desdeMapa]() {
            sonido.tocarMusica(Musica::Menu);
            if (desdeMapa) {
                mapaNiveles.mostrar();
            } else {
                menu.show();
                menu.setFocus();
            }
        });
        menu.hide();
        mapaNiveles.hide();
        juego->show();
    };

    //Modo historia: empieza en el nivel 1 y avanza solo (progresivo)
    QObject::connect(&menu, &MenuInicio::jugarHistoria, &menu, [abrirJuego]() {
        abrirJuego(1, false);
    });
    //[cambio] Modo libre: abre el mapa para seleccionar el nivel
    QObject::connect(&menu, &MenuInicio::jugarLibre, &menu, [&menu, &mapaNiveles]() {
        menu.hide();
        mapaNiveles.mostrar();
    });
    QObject::connect(&mapaNiveles, &PantallaNiveles::nivelElegido, &menu, [abrirJuego](int nivel) {
        abrirJuego(nivel, true);
    });
    QObject::connect(&mapaNiveles, &PantallaNiveles::volver, &menu, [&menu, &mapaNiveles]() {
        mapaNiveles.hide();
        menu.show();
        menu.setFocus();
    });

    QObject::connect(&menu, &MenuInicio::abrirOpciones, &menu, [&menu, &sonido]() {
        VentanaOpciones opciones(&sonido, &menu);
        opciones.exec();
    });
    menu.show();

    return app.exec();
}
