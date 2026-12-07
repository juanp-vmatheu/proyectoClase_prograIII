#include <QApplication>
#include <QInputDialog>
#include <QTimer>

#include "Archivos.h"
#include "MenuInicio.h"
#include "PantallaNiveles.h"
#include "PantallaRecords.h"
#include "ProgresoNiveles.h"
#include "Sonido.h"
#include "Tienda.h"
#include "VentanaJuego.h"
#include "VentanaOpciones.h"

//[cambio] Deja el nombre con letras, numeros y espacios (lo que trae la
//fuente pixel), maximo LARGO_NOMBRE letras. Vacio = "Link".
static string limpiarNombre(const QString &texto)
{
    QString nombre;
    for (QChar c : texto.trimmed()) {
        if (nombre.length() >= LARGO_NOMBRE)
            break;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ')
            nombre += c;
    }
    nombre = nombre.trimmed();
    if (nombre.isEmpty())
        nombre = "Link";
    return nombre.toStdString();
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);


    //no cuando se cierra la ventana del juego
    //[cambio] en false: al cerrar la ventana del juego hay que volver al
    //menu o al mapa; con true el programa se cerraba entero
    app.setQuitOnLastWindowClosed(false);

    Sonido sonido;
    sonido.tocarMusica(Musica::Menu);

    //[cambio] perfil.txt: rupias, compras y niveles ganados de antes
    PerfilJugador perfil;
    cargarPerfil(perfil);

    MenuInicio menu;
    ProgresoNiveles progreso;
    for (int i = 0; i <= NIVEL_OCULTO; ++i) {
        if (perfil.ganados[i])
            progreso.registrarVictoria(i);
    }
    PantallaNiveles mapaNiveles(&progreso);
    Tienda tienda(&perfil);
    PantallaRecords pantallaRecords;

    //[cambio] Si el puntaje entra en los 5 mejores se pide el nombre,
    //se guarda en el archivo y se muestra la tabla
    auto revisarRecord = [&menu, &mapaNiveles, &pantallaRecords](int puntaje, int nivel, int segundos) {
        ModoJuego modo = (nivel == NIVEL_RETO) ? ModoJuego::Reto : ModoJuego::Historia;
        TablaRecords tabla;
        cargarRecords(modo, tabla);
        if (posicionEnRecords(tabla, puntaje) < 0)
            return;
        bool aceptado = false;
        QString texto = QInputDialog::getText(nullptr, "Nuevo record",
                                              QString("Hiciste %1 puntos. Escribe tu nombre").arg(puntaje),
                                              QLineEdit::Normal, "", &aceptado);
        Record nuevo;
        nuevo.nombre = limpiarNombre(aceptado ? texto : QString());
        nuevo.puntaje = puntaje;
        nuevo.segundos = segundos;
        nuevo.nivel = nivel;
        int posicion = agregarRecord(tabla, nuevo);
        guardarRecords(modo, tabla);
        menu.hide();
        mapaNiveles.hide();
        pantallaRecords.mostrar(modo, posicion);
    };

    //[cambio] lo que mando la ventana del juego al cerrarse; se revisa
    //cuando ya se destruyo, despues de volver al menu o al mapa
    struct RecordPendiente {
        bool hay = false;
        int puntaje = 0;
        int nivel = 0;
        int segundos = 0;
    };
    RecordPendiente pendiente;

    auto abrirJuego = [&menu, &sonido, &progreso, &mapaNiveles, &perfil, &pendiente, revisarRecord](int nivel, bool desdeMapa) {
        VentanaJuego *juego = new VentanaJuego(&sonido, &perfil, nivel);
        juego->setAttribute(Qt::WA_DeleteOnClose);

        QObject::connect(juego, &VentanaJuego::nivelSuperado, &menu, [&progreso, &perfil](int n) {
            progreso.registrarVictoria(n);
            //[cambio] el nivel ganado tambien se guarda en el archivo
            if (n >= 0 && n <= NIVEL_OCULTO) {
                perfil.ganados[n] = true;
                guardarPerfil(perfil);
            }
        });
        //[cambio] records: se anota y se revisa al destruirse la ventana
        QObject::connect(juego, &VentanaJuego::partidaTerminada, &menu,
                         [&pendiente](int puntaje, int n, int segundos) {
            pendiente.hay = true;
            pendiente.puntaje = puntaje;
            pendiente.nivel = n;
            pendiente.segundos = segundos;
        });
        //al cerrar el juego se vuelve al menu o al mapa
        QObject::connect(juego, &QObject::destroyed, &menu,
                         [&menu, &sonido, &mapaNiveles, &pendiente, revisarRecord, desdeMapa]() {
            sonido.tocarMusica(Musica::Menu);
            if (desdeMapa) {
                mapaNiveles.mostrar();
            } else {
                menu.show();
                menu.setFocus();
            }
            //el cuadro para el nombre se abre un instante despues, cuando la
            //ventana ya termino de borrarse (no dentro de su destructor)
            if (pendiente.hay) {
                pendiente.hay = false;
                RecordPendiente copia = pendiente;
                QTimer::singleShot(0, &menu, [revisarRecord, copia]() {
                    revisarRecord(copia.puntaje, copia.nivel, copia.segundos);
                });
            }
        });
        menu.hide();
        mapaNiveles.hide();
        juego->show();
    };



    QObject::connect(&menu, &MenuInicio::jugarHistoria, &menu, [&menu, &mapaNiveles]() {
        menu.hide();
        mapaNiveles.mostrar();
    });

    //[cambio] el modo reto va directo al nivel grande, sin mapa
    QObject::connect(&menu, &MenuInicio::jugarReto, &menu, [abrirJuego]() {
        abrirJuego(NIVEL_RETO, false);
    });
    QObject::connect(&mapaNiveles, &PantallaNiveles::nivelElegido, &menu, [abrirJuego](int nivel) {
        abrirJuego(nivel, true);
    });
    QObject::connect(&mapaNiveles, &PantallaNiveles::volver, &menu, [&menu, &mapaNiveles]() {
        mapaNiveles.hide();
        menu.show();
        menu.setFocus();
    });

    //[cambio] tienda y records: se esconde el menu y se vuelve con Esc
    QObject::connect(&menu, &MenuInicio::abrirTienda, &menu, [&menu, &tienda]() {
        menu.hide();
        tienda.mostrar();
    });
    QObject::connect(&tienda, &Tienda::volver, &menu, [&menu, &tienda]() {
        tienda.hide();
        menu.show();
        menu.setFocus();
    });
    QObject::connect(&menu, &MenuInicio::abrirRecords, &menu, [&menu, &pantallaRecords]() {
        menu.hide();
        pantallaRecords.mostrar();
    });
    QObject::connect(&pantallaRecords, &PantallaRecords::volver, &menu, [&menu, &pantallaRecords]() {
        pantallaRecords.hide();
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
