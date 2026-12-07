//Juan Pablo Valle Matheu - 22611187 - Programacion III - 06/12/2026
#include "Archivos.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <QCryptographicHash>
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
static string archivoPerfil(const string &usuario)
{
    return "perfil_" + QString::fromStdString(usuario).toLower().toStdString() + ".txt";
}

bool cargarPerfil(const string &usuario, PerfilJugador &perfil)
{
    perfil = PerfilJugador();
    perfil.usuario = usuario;
    ifstream archivo(rutaDe(archivoPerfil(usuario)));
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
    archivo >> etiqueta >> perfil.mejorHistoria;
    archivo >> etiqueta >> perfil.mejorReto;
    archivo >> etiqueta >> perfil.partidasJugadas;
    archivo.close();

    //si el archivo venia roto o editado, se dejan valores validos
    if (perfil.rupias < 0) perfil.rupias = 0;
    if (perfil.mejorHistoria < 0) perfil.mejorHistoria = 0;
    if (perfil.mejorReto < 0) perfil.mejorReto = 0;
    if (perfil.partidasJugadas < 0) perfil.partidasJugadas = 0;
    if (perfil.nivelSaco < 0 || perfil.nivelSaco > MAXIMO_SACO) perfil.nivelSaco = 0;
    if (perfil.nivelVara < 0 || perfil.nivelVara > MAXIMO_VARA) perfil.nivelVara = 0;
    if (perfil.nivelBotas < 0 || perfil.nivelBotas > MAXIMO_BOTAS) perfil.nivelBotas = 0;
    if (perfil.manzanas < 0 || perfil.manzanas > MAXIMO_MANZANAS) perfil.manzanas = 0;
    return true;
}

bool guardarPerfil(const PerfilJugador &perfil)
{
    if (perfil.usuario.empty()) {
        return false;
    }
    ofstream archivo(rutaDe(archivoPerfil(perfil.usuario)));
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
    archivo << "mejorHistoria " << perfil.mejorHistoria << endl;
    archivo << "mejorReto " << perfil.mejorReto << endl;
    archivo << "partidas " << perfil.partidasJugadas << endl;
    archivo.close();
    return true;
}

static string resumenClave(const string &nombre, const string &clave)
{
    QString texto = QString::fromStdString(nombre).toLower() + "|" + QString::fromStdString(clave);
    QByteArray huella = QCryptographicHash::hash(texto.toUtf8(), QCryptographicHash::Sha256);
    return huella.toHex().toStdString();
}

static bool nombreValido(const string &nombre)
{
    if (static_cast<int>(nombre.size()) < MINIMO_NOMBRE || static_cast<int>(nombre.size()) > LARGO_NOMBRE) {
        return false;
    }
    for (char c : nombre) {
        bool letra = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool numero = (c >= '0' && c <= '9');
        if (!letra && !numero) {
            return false;
        }
    }
    return true;
}

static bool buscarUsuario(const string &nombre, string &nombreGuardado, string &resumenGuardado)
{
    ifstream archivo(rutaDe("usuarios.txt"));
    if (!archivo.is_open()) {
        return false;
    }
    QString buscado = QString::fromStdString(nombre).toLower();
    string usuario;
    string resumen;
    while (archivo >> usuario >> resumen) {
        if (QString::fromStdString(usuario).toLower() == buscado) {
            nombreGuardado = usuario;
            resumenGuardado = resumen;
            archivo.close();
            return true;
        }
    }
    archivo.close();
    return false;
}

ResultadoSesion registrarUsuario(const string &nombre, const string &clave)
{
    if (!nombreValido(nombre)) {
        return ResultadoSesion::NombreInvalido;
    }
    if (static_cast<int>(clave.size()) < MINIMO_CLAVE) {
        return ResultadoSesion::ClaveCorta;
    }
    string guardado;
    string resumen;
    if (buscarUsuario(nombre, guardado, resumen)) {
        return ResultadoSesion::YaExiste;
    }
    ofstream archivo(rutaDe("usuarios.txt"), ios::app);
    if (!archivo.is_open()) {
        cout << "[ERROR]: no se pudo abrir usuarios.txt" << endl;
        return ResultadoSesion::ErrorArchivo;
    }
    archivo << nombre << " " << resumenClave(nombre, clave) << endl;
    archivo.close();

    PerfilJugador nuevo;
    nuevo.usuario = nombre;
    guardarPerfil(nuevo);
    return ResultadoSesion::Correcto;
}

ResultadoSesion iniciarSesion(const string &nombre, const string &clave, string &nombreGuardado)
{
    string resumen;
    if (!buscarUsuario(nombre, nombreGuardado, resumen)) {
        return ResultadoSesion::NoExiste;
    }
    if (resumen != resumenClave(nombre, clave)) {
        return ResultadoSesion::ClaveIncorrecta;
    }
    return ResultadoSesion::Correcto;
}

string textoResultado(ResultadoSesion resultado)
{
    switch (resultado) {
    case ResultadoSesion::Correcto:        return "Listo";
    case ResultadoSesion::NombreInvalido:  return "El usuario lleva de 3 a 10 letras o numeros";
    case ResultadoSesion::ClaveCorta:      return "La clave lleva 4 caracteres o mas";
    case ResultadoSesion::YaExiste:        return "Ese usuario ya existe";
    case ResultadoSesion::NoExiste:        return "Ese usuario no existe, registrate";
    case ResultadoSesion::ClaveIncorrecta: return "Clave incorrecta";
    case ResultadoSesion::ErrorArchivo:    return "No se pudo guardar el usuario";
    }
    return "";
}

PartidaGuardada::~PartidaGuardada()
{
    liberar();
}

bool PartidaGuardada::reservar(int nFilas, int nColumnas, int nEnemigos)
{
    liberar();
    if (nFilas <= 0 || nColumnas <= 0 || nEnemigos < 0) {
        return false;
    }
    try {
        tipos = new int[nFilas * nColumnas];
        contenidos = new int[nFilas * nColumnas];
        resistencias = new int[nFilas * nColumnas];
        enemigos = new EnemigoGuardado[nEnemigos > 0 ? nEnemigos : 1];
    } catch (...) {
        liberar();
        return false;
    }
    filas = nFilas;
    columnas = nColumnas;
    cantEnemigos = nEnemigos;
    return true;
}

void PartidaGuardada::liberar()
{
    delete[] tipos;
    delete[] contenidos;
    delete[] resistencias;
    delete[] enemigos;
    tipos = nullptr;
    contenidos = nullptr;
    resistencias = nullptr;
    enemigos = nullptr;
    filas = 0;
    columnas = 0;
    cantEnemigos = 0;
}

static string archivoPartida(const string &usuario, int nivel)
{
    return "partida_" + QString::fromStdString(usuario).toLower().toStdString()
           + "_" + to_string(nivel) + ".txt";
}

bool guardarPartida(const string &usuario, const PartidaGuardada &partida)
{
    if (usuario.empty() || partida.tipos == nullptr) {
        return false;
    }
    ofstream archivo(rutaDe(archivoPartida(usuario, partida.nivel)));
    if (!archivo.is_open()) {
        cout << "[ERROR]: no se pudo guardar la partida" << endl;
        return false;
    }
    archivo << "nivel " << partida.nivel << endl;
    archivo << "mapa " << partida.filas << " " << partida.columnas << endl;
    for (int i = 0; i < partida.filas * partida.columnas; ++i) {
        archivo << partida.tipos[i] << " " << partida.contenidos[i] << " " << partida.resistencias[i];
        archivo << ((i + 1) % partida.columnas == 0 ? "\n" : "  ");
    }
    const EstadoJugador &e = partida.estadoJugador;
    archivo << "jugador " << partida.jugador.filas << " " << partida.jugador.columnas << endl;
    archivo << "estado " << e.vidas << " " << e.monedas << " " << e.bombaMaximas << " "
            << e.alcanceLlamas << " " << e.velocidad << endl;
    archivo << "puntaje " << partida.puntaje << " " << partida.puntajeInicioNivel << endl;
    archivo << "tiempo " << partida.tiempoRestante << " " << partida.tiempoJugado << " "
            << partida.tiempoOleada << " " << partida.oleada << " " << (partida.tiempoAgotado ? 1 : 0) << endl;
    archivo << "enemigos " << partida.cantEnemigos << endl;
    for (int i = 0; i < partida.cantEnemigos; ++i) {
        const EnemigoGuardado &g = partida.enemigos[i];
        archivo << g.tipo << " " << g.fila << " " << g.columna << " " << (g.elite ? 1 : 0) << endl;
    }
    archivo.close();
    return true;
}

bool cargarPartida(const string &usuario, int nivel, PartidaGuardada &partida)
{
    partida.liberar();
    ifstream archivo(rutaDe(archivoPartida(usuario, nivel)));
    if (!archivo.is_open()) {
        return false;
    }
    string etiqueta;
    int nFilas = 0;
    int nColumnas = 0;
    archivo >> etiqueta >> partida.nivel;
    archivo >> etiqueta >> nFilas >> nColumnas;
    if (!archivo || partida.nivel != nivel || nFilas < DIMENSION_MINIMA || nFilas > FILAS_MAXIMAS
        || nColumnas < DIMENSION_MINIMA || nColumnas > COLUMNAS_MAXIMAS) {
        return false;
    }
    const int celdas = nFilas * nColumnas;
    int *tipos = new int[celdas];
    int *contenidos = new int[celdas];
    int *resistencias = new int[celdas];
    for (int i = 0; i < celdas; ++i) {
        archivo >> tipos[i] >> contenidos[i] >> resistencias[i];
    }
    EstadoJugador &e = partida.estadoJugador;
    archivo >> etiqueta >> partida.jugador.filas >> partida.jugador.columnas;
    archivo >> etiqueta >> e.vidas >> e.monedas >> e.bombaMaximas >> e.alcanceLlamas >> e.velocidad;
    archivo >> etiqueta >> partida.puntaje >> partida.puntajeInicioNivel;
    int agotado = 0;
    archivo >> etiqueta >> partida.tiempoRestante >> partida.tiempoJugado >> partida.tiempoOleada
            >> partida.oleada >> agotado;
    partida.tiempoAgotado = (agotado == 1);
    int nEnemigos = 0;
    archivo >> etiqueta >> nEnemigos;

    bool correcto = archivo && nEnemigos >= 0 && nEnemigos < 500
                    && partida.reservar(nFilas, nColumnas, nEnemigos);
    if (correcto) {
        for (int i = 0; i < celdas; ++i) {
            partida.tipos[i] = tipos[i];
            partida.contenidos[i] = contenidos[i];
            partida.resistencias[i] = resistencias[i];
        }
        for (int i = 0; i < nEnemigos; ++i) {
            int elite = 0;
            EnemigoGuardado &g = partida.enemigos[i];
            archivo >> g.tipo >> g.fila >> g.columna >> elite;
            g.elite = (elite == 1);
        }
        correcto = !archivo.fail();
    }
    delete[] tipos;
    delete[] contenidos;
    delete[] resistencias;
    archivo.close();
    if (!correcto) {
        partida.liberar();
    }
    return correcto;
}

bool hayPartida(const string &usuario, int nivel)
{
    ifstream archivo(rutaDe(archivoPartida(usuario, nivel)));
    return archivo.is_open();
}

void borrarPartida(const string &usuario, int nivel)
{
    error_code error;
    filesystem::remove(rutaDe(archivoPartida(usuario, nivel)), error);
}

static const int PRECIOS_MEJORA[4][3] = { { 30, 55, 85 },
                                          { 35, 60, 90 },
                                          { 40, 70, 0 },
                                          { 25, 0, 0 } };

int nivelMejora(const PerfilJugador &perfil, Mejora mejora)
{
    switch (mejora) {
    case Mejora::Saco:    return perfil.nivelSaco;
    case Mejora::Vara:    return perfil.nivelVara;
    case Mejora::Botas:   return perfil.nivelBotas;
    case Mejora::Manzana: return perfil.manzanas;
    case Mejora::TOTAL:   break;
    }
    return 0;
}

int maximoMejora(Mejora mejora)
{
    switch (mejora) {
    case Mejora::Saco:    return MAXIMO_SACO;
    case Mejora::Vara:    return MAXIMO_VARA;
    case Mejora::Botas:   return MAXIMO_BOTAS;
    case Mejora::Manzana: return MAXIMO_MANZANAS;
    case Mejora::TOTAL:   break;
    }
    return 0;
}

int precioMejora(const PerfilJugador &perfil, Mejora mejora)
{
    int nivel = nivelMejora(perfil, mejora);
    if (nivel >= maximoMejora(mejora)) {
        return -1;
    }
    return PRECIOS_MEJORA[static_cast<int>(mejora)][nivel];
}

ResultadoCompra comprarMejora(PerfilJugador &perfil, Mejora mejora)
{
    int precio = precioMejora(perfil, mejora);
    if (precio < 0) {
        return ResultadoCompra::AlMaximo;
    }
    if (perfil.rupias < precio) {
        return ResultadoCompra::SinRupias;
    }
    perfil.rupias -= precio;
    switch (mejora) {
    case Mejora::Saco:    perfil.nivelSaco++; break;
    case Mejora::Vara:    perfil.nivelVara++; break;
    case Mejora::Botas:   perfil.nivelBotas++; break;
    case Mejora::Manzana: perfil.manzanas++; break;
    case Mejora::TOTAL:   break;
    }
    guardarPerfil(perfil);
    return ResultadoCompra::Comprado;
}
