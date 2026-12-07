cmake_minimum_required(VERSION 3.16)

project(proyectoClase_prograIII VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

add_executable(proyectoClase_prograIII
    "archivos cpp/main.cpp"
    "archivos h/VentanaJuego.h"
    "archivos cpp/VentanaJuego.cpp"
    "archivos h/VistaJuego.h"
    "archivos cpp/VistaJuego.cpp"
    "archivos h/MapaTemporal.h"
    "archivos cpp/MapaTemporal.cpp"
    "archivos h/Tipos.h"
    "archivos h/recursos.qrc"
    "archivos h/Jugador.h"
    "archivos h/ConfigNivel.h"
    "archivos cpp/ConfigNivel.cpp"
    "archivos cpp/JuegoEngine.cpp"
    "archivos h/JuegoEngine.h"
    "archivos cpp/Jugador.cpp"
    "archivos h/ColaBombas.h"
    "archivos cpp/ColaBombas.cpp"
    "archivos h/Graficos.h"
    "archivos cpp/Graficos.cpp"
    "archivos h/FuentePixel.h"
    "archivos cpp/FuentePixel.cpp"
    "archivos h/MenuInicio.h"
    "archivos cpp/MenuInicio.cpp"
    "archivos h/VentanaInstrucciones.h"
    "archivos cpp/VentanaInstrucciones.cpp"
    "archivos h/Movimiento.h"
    "archivos h/PantallaGameOver.h"
    "archivos cpp/PantallaGameOver.cpp"
    "archivos h/Sonido.h"
    "archivos cpp/Sonido.cpp"
    "archivos h/VentanaOpciones.h"
    "archivos cpp/VentanaOpciones.cpp"
    "archivos h/Enemigo.h"
    "archivos cpp/Enemigo.cpp"
    "archivos h/EnemigoBasico.h"
    "archivos cpp/EnemigoBasico.cpp"
    "archivos h/EnemigoPerseguidor.h"
    "archivos cpp/EnemigoPerseguidor.cpp"
    "archivos h/EnemigoEspectral.h"
    "archivos cpp/EnemigoEspectral.cpp"
    "archivos h/EnemigoElite.h"
    "archivos cpp/EnemigoElite.cpp"
    "archivos h/ProgresoNiveles.h"
    "archivos cpp/ProgresoNiveles.cpp"
    "archivos h/PantallaNiveles.h"
    "archivos cpp/PantallaNiveles.cpp"
    "archivos h/ColaEnemigos.h"
    "archivos cpp/ColaEnemigos.cpp"
    "archivos h/PanelInfo.h"
    "archivos cpp/PanelInfo.cpp"
    "archivos h/PilaExplosiones.h"
    "archivos cpp/PilaExplosiones.cpp"
    "archivos h/Archivos.h"
    "archivos cpp/Archivos.cpp"
    "archivos h/Tienda.h"
    "archivos cpp/Tienda.cpp"
    "archivos h/PantallaRecords.h"
    "archivos cpp/PantallaRecords.cpp"
    "archivos h/IAEnemigos.h"
    "archivos cpp/IAEnemigos.cpp"
    "archivos h/PantallaSesion.h"
    "archivos cpp/PantallaSesion.cpp"
    "archivos h/Aplicacion.h"
    "archivos cpp/Aplicacion.cpp"

)

# Los .h estan en "archivos h": asi los #include "X.h" de los .cpp los encuentran
target_include_directories(proyectoClase_prograIII PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/archivos h")

target_link_libraries(proyectoClase_prograIII PRIVATE
    Qt6::Widgets
    Qt6::Multimedia
)

set_target_properties(proyectoClase_prograIII PROPERTIES
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS proyectoClase_prograIII
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
