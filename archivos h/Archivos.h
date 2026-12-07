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
    int rupias = 0;
    int nivelSaco = 0;    //bombas extra
    int nivelVara = 0;    //alcance extra
    int nivelBotas = 0;   //velocidad extra
    int manzanas = 0;     //0 o 1
    bool ganados[NIVEL_OCULTO + 1] = {};   //niveles de historia superados
};

bool cargarRecords(ModoJuego modo, TablaRecords &tabla);
bool guardarRecords(ModoJuego modo, const TablaRecords &tabla);
int posicionEnRecords(const TablaRecords &tabla, int puntaje);   //-1 si no entra
int agregarRecord(TablaRecords &tabla, const Record &nuevo);     //posicion o -1

bool cargarPerfil(PerfilJugador &perfil);
bool guardarPerfil(const PerfilJugador &perfil);

#endif // ARCHIVOS_H
