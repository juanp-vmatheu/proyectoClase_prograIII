//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <string>
#include "ConfigNivel.h"

using namespace std;

//Explicacion: todo lo que se guarda en archivos de texto (fstream).
//Los archivos quedan en la carpeta de datos del usuario
//(en Windows: C:\Users\<usuario>\AppData\Roaming\proyectoClase_prograIII):
// - records_historia.txt y records_reto.txt: los 5 mejores puntajes
// - perfil.txt: rupias, compras de la tienda y niveles ganados

enum class ModoJuego { Historia, Reto };

static const int TOTAL_RECORDS = 5;
static const int LARGO_NOMBRE = 10;

//Niveles maximos de cada mejora de la tienda
static const int MAXIMO_SACO = 3;
static const int MAXIMO_VARA = 3;
static const int MAXIMO_BOTAS = 2;
static const int MAXIMO_MANZANAS = 1;

struct Record {
    string nombre;
    int puntaje = 0;
    int segundos = 0;   //tiempo jugado
    int nivel = 0;      //nivel al que llego
};

//Los records van ordenados de mayor a menor puntaje
struct TablaRecords {
    Record lista[TOTAL_RECORDS];
    int cantidad = 0;
};

struct PerfilJugador {
    string usuario;
    int rupias = 0;
    int nivelSaco = 0;    //bombas extra
    int nivelVara = 0;    //alcance extra
    int nivelBotas = 0;   //velocidad extra
    int manzanas = 0;     //0 o 1
    bool ganados[NIVEL_OCULTO + 1] = {};   //niveles de historia superados
    int mejorHistoria = 0;
    int mejorReto = 0;
    int partidasJugadas = 0;
};

enum class Mejora { Saco, Vara, Botas, Manzana, TOTAL };

enum class ResultadoCompra { Comprado, AlMaximo, SinRupias };

int nivelMejora(const PerfilJugador &perfil, Mejora mejora);
int maximoMejora(Mejora mejora);
int precioMejora(const PerfilJugador &perfil, Mejora mejora);
ResultadoCompra comprarMejora(PerfilJugador &perfil, Mejora mejora);

enum class ResultadoSesion {
    Correcto,
    NombreInvalido,
    ClaveCorta,
    YaExiste,
    NoExiste,
    ClaveIncorrecta,
    ErrorArchivo
};

static const int MINIMO_NOMBRE = 3;
static const int MINIMO_CLAVE = 4;

struct EnemigoGuardado {
    int tipo = 1;
    int fila = 0;
    int columna = 0;
    bool elite = false;
};

struct PartidaGuardada {
    int nivel = 0;
    int filas = 0;
    int columnas = 0;
    int *tipos = nullptr;
    int *contenidos = nullptr;
    int *resistencias = nullptr;
    int cantEnemigos = 0;
    EnemigoGuardado *enemigos = nullptr;
    Posicion jugador = { 1, 1 };
    EstadoJugador estadoJugador = { 0, 0, 0, 0, 0.0 };
    int puntaje = 0;
    int puntajeInicioNivel = 0;
    double tiempoRestante = 0.0;
    double tiempoJugado = 0.0;
    double tiempoOleada = 0.0;
    int oleada = 0;
    bool tiempoAgotado = false;

    PartidaGuardada() = default;
    ~PartidaGuardada();
    PartidaGuardada(const PartidaGuardada &) = delete;
    PartidaGuardada &operator=(const PartidaGuardada &) = delete;

    bool reservar(int nFilas, int nColumnas, int nEnemigos);
    void liberar();
};

bool guardarPartida(const string &usuario, const PartidaGuardada &partida);
bool cargarPartida(const string &usuario, int nivel, PartidaGuardada &partida);
bool hayPartida(const string &usuario, int nivel);
void borrarPartida(const string &usuario, int nivel);

bool cargarRecords(ModoJuego modo, TablaRecords &tabla);
bool guardarRecords(ModoJuego modo, const TablaRecords &tabla);
int posicionEnRecords(const TablaRecords &tabla, int puntaje);   //-1 si no entra
int agregarRecord(TablaRecords &tabla, const Record &nuevo);     //posicion o -1

bool cargarPerfil(const string &usuario, PerfilJugador &perfil);
bool guardarPerfil(const PerfilJugador &perfil);

ResultadoSesion registrarUsuario(const string &nombre, const string &clave);
ResultadoSesion iniciarSesion(const string &nombre, const string &clave, string &nombreGuardado);
string textoResultado(ResultadoSesion resultado);

#endif // ARCHIVOS_H
