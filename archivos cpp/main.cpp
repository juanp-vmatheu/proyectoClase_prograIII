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


    //no cuando se cierra la ventana del juego
    app.setQuitOnLastWindowClosed(false);

    Sonido sonido;
    sonido.tocarMusica(Musica::Menu);

    MenuInicio menu;
    ProgresoNiveles progreso;
    PantallaNiveles mapaNiveles(&progreso);


    auto abrirJuego = [&menu, &sonido, &progreso, &mapaNiveles](int nivel, bool desdeMapa) {
        VentanaJuego *juego = new VentanaJuego(&sonido, nivel);
        juego->setAttribute(Qt::WA_DeleteOnClose);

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



    QObject::connect(&menu, &MenuInicio::jugarHistoria, &menu, [&menu, &mapaNiveles]() {
        menu.hide();
        mapaNiveles.mostrar(false);
    });

    QObject::connect(&menu, &MenuInicio::jugarLibre, &menu, [&menu, &mapaNiveles]() {
        menu.hide();
        mapaNiveles.mostrar(true);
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
