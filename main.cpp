#include <QApplication>

#include "MenuInicio.h"
#include "VentanaJuego.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //la app se cierra desde el menu (Salir o cerrar la ventana del menu),
    //no cuando se cierra la ventana del juego
    app.setQuitOnLastWindowClosed(false);

    MenuInicio menu;
    //por ahora los dos modos abren el mismo juego; el mapa de niveles
    //de cada modo llega en la fase 2
    auto abrirJuego = [&menu]() {
        VentanaJuego *juego = new VentanaJuego;
        juego->setAttribute(Qt::WA_DeleteOnClose);
        //al cerrar el juego se vuelve al menu
        QObject::connect(juego, &QObject::destroyed, &menu, [&menu]() {
            menu.show();
            menu.setFocus();
        });
        menu.hide();
        juego->show();
    };
    QObject::connect(&menu, &MenuInicio::jugarHistoria, abrirJuego);
    QObject::connect(&menu, &MenuInicio::jugarLibre, abrirJuego);
    menu.show();

    return app.exec();
}
