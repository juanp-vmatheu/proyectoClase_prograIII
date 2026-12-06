//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#include "Archivos.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <QDir>
#include <QStandardPaths>
#include <QString>

//Ruta completa de un archivo dentro de la carpeta de datos del juego.
//Se usa la carpeta de datos del usuario y no la del .exe porque si el
//juego se instala en "Archivos de programa" ahi no se puede escribir.
//filesystem::path con el texto "ancho" deja usar rutas con tildes en Windows.
static filesystem::path rutaDe(const string &nombre)
{
    QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
    QString ruta = carpeta + "/" + QString::fromStdString(nombre);
    return filesystem::path(ruta.toStdWString());
}

static string nombreArchivoRecords(ModoJuego modo)
{
    return (modo == ModoJuego::Reto) ? "records_reto.txt" : "records_historia.txt";
}

//======================= Records =======================

//Formato: una linea por record -> puntaje segundos nivel nombre
//El nombre va al final porque puede tener espacios (se lee con getline).
bool cargarRecords(ModoJuego modo, TablaRecords &tabla)
{
    tabla.cantidad = 0;
    ifstream archivo(rutaDe(nombreArchivoRecords(modo)));
    if (!archivo.is_open()) {
        return false;   //la primera vez no existe: tabla vacia
    }
    Record r;
    while (tabla.cantidad < TOTAL_RECORDS && archivo >> r.puntaje >> r.segundos >> r.nivel) {
        getline(archivo, r.nombre);
        if (!r.nombre.empty() && r.nombre[0] == ' ') {
            r.nombre.erase(0, 1);
        }
        if (r.nombre.empty()) {
            r.nombre = "Link";
        }
        agregarRecord(tabla, r);   //asi queda ordenada aunque alguien edite el archivo
    }
    archivo.close();
    return true;
}

bool guardarRecords(ModoJuego modo, const TablaRecords &tabla)
{
    ofstream archivo(rutaDe(nombreArchivoRecords(modo)));
    if (!archivo.is_open()) {
        cout << "[ERROR]: no se pudo guardar los records" << endl;
        return false;
    }
    for (int i = 0; i < tabla.cantidad; ++i) {
        const Record &r = tabla.lista[i];
        archivo << r.puntaje << " " << r.segundos << " " << r.nivel << " " << r.nombre << endl;
    }
    archivo.close();
    return true;
}

//Donde quedaria un puntaje nuevo (0 = primer lugar). -1 si no entra.
//Con el mismo puntaje gana el que llego primero.
int posicionEnRecords(const TablaRecords &tabla, int puntaje)
{
    if (puntaje <= 0) {
        return -1;
    }
    for (int i = 0; i < tabla.cantidad; ++i) {
        if (puntaje > tabla.lista[i].puntaje) {
            return i;
        }
    }
    return (tabla.cantidad < TOTAL_RECORDS) ? tabla.cantidad : -1;
}

//Insercion ordenada: se corren hacia abajo los que tienen menos puntos
//y el ultimo se pierde si la tabla ya estaba llena.
int agregarRecord(TablaRecords &tabla, const Record &nuevo)
{
    int pos = posicionEnRecords(tabla, nuevo.puntaje);
    if (pos < 0) {
        return -1;
    }
    int ultimo = (tabla.cantidad < TOTAL_RECORDS) ? tabla.cantidad : TOTAL_RECORDS - 1;
    for (int i = ultimo; i > pos; --i) {
        tabla.lista[i] = tabla.lista[i - 1];
    }
    tabla.lista[pos] = nuevo;
    if (tabla.cantidad < TOTAL_RECORDS) {
        tabla.cantidad++;
    }
    return pos;
}

//======================= Perfil =======================

//Formato: una etiqueta y su valor por linea, por ejemplo "rupias 120".
//Las etiquetas solo sirven para que el archivo se entienda al abrirlo.
bool cargarPerfil(PerfilJugador &perfil)
{
    perfil = PerfilJugador();
    ifstream archivo(rutaDe("perfil.txt"));
    if (!archivo.is_open()) {
        return false;
    }
    string etiqueta;
    archivo >> etiqueta >> perfil.rupias;
    archivo >> etiqueta >> perfil.nivelSaco;
    archivo >> etiqueta >> perfil.nivelVara;
    archivo >> etiqueta >> perfil.nivelBotas;
    archivo >> etiqueta >> perfil.manzanas;
    archivo >> etiqueta;
    for (int i = 0; i <= NIVEL_OCULTO; ++i) {
        int valor = 0;
        archivo >> valor;
        perfil.ganados[i] = (valor == 1);
    }
    archivo.close();

    //si el archivo venia roto o editado, se dejan valores validos
    if (perfil.rupias < 0) perfil.rupias = 0;
    if (perfil.nivelSaco < 0 || perfil.nivelSaco > MAXIMO_SACO) perfil.nivelSaco = 0;
    if (perfil.nivelVara < 0 || perfil.nivelVara > MAXIMO_VARA) perfil.nivelVara = 0;
    if (perfil.nivelBotas < 0 || perfil.nivelBotas > MAXIMO_BOTAS) perfil.nivelBotas = 0;
    if (perfil.manzanas < 0 || perfil.manzanas > MAXIMO_MANZANAS) perfil.manzanas = 0;
    return true;
}

bool guardarPerfil(const PerfilJugador &perfil)
{
    ofstream archivo(rutaDe("perfil.txt"));
    if (!archivo.is_open()) {
        cout << "[ERROR]: no se pudo guardar el perfil" << endl;
        return false;
    }
    archivo << "rupias " << perfil.rupias << endl;
    archivo << "saco " << perfil.nivelSaco << endl;
    archivo << "vara " << perfil.nivelVara << endl;
    archivo << "botas " << perfil.nivelBotas << endl;
    archivo << "manzanas " << perfil.manzanas << endl;
    archivo << "ganados";
    for (int i = 0; i <= NIVEL_OCULTO; ++i) {
        archivo << " " << (perfil.ganados[i] ? 1 : 0);
    }
    archivo << endl;
    archivo.close();
    return true;
}
