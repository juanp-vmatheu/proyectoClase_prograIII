//main: crea la QApplication y la Aplicacion, que muestra la pantalla de sesion.
#include <QApplication>
#include "Aplicacion.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    Aplicacion aplicacion;
    aplicacion.iniciar();
    return app.exec();
}
