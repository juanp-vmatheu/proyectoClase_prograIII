//Implementacion de PanelInfo: dibujo del panel de estado y sus botones.
#include "PanelInfo.h"

#include <QIcon>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include "Jugador.h"
#include "ConfigNivel.h"
#include "JuegoEngine.h"

namespace{
const int MARGEN=24;
const int TAM_BOTON=44;
const int ESPACIO_SECCION=10;
const int SEPARACION_BOTONES = 8;
const int ALTO_FILA=34;
const double DURACION_PARPADEO=1.0;
}

const QRect SPRITE_CORAZON(56, 97, 16, 14);
const QRect SPRITE_BOMBA(72, 56, 16, 16);
const QRect SPRITE_FLAMA(217, 56, 14, 16);
const QRect SPRITE_VELOCIDAD(185, 168, 15, 16);
const QRect SPRITE_MANZANA(218, 226, 11, 13);

PanelInfo::PanelInfo(const JuegoEngine *engine, QWidget *parent):
    QWidget(parent),
    m_engine(engine),
    m_blanca(Qt::white),
    m_oro(QColor(248,208,56)),
    m_roja(QColor(235,90,60))
{
    m_hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    m_hojaItems = cargarHoja(":/sprites/zelda/items.png", QColor(128, 0, 128));
    m_hojaRupia = cargarHoja(":/propios/moneda_verde.png", QColor(128, 0, 128));

    setFixedWidth(ANCHO);
    setMinimumHeight(ALTO_MINIMO);
    setFocusPolicy(Qt::NoFocus);
    m_botonVolver = crearBotones(IconoBoton::Volver, "Volver al mapa");
    m_botonReiniciar = crearBotones(IconoBoton::Reiniciar, "Reiniciar nivel");
    m_botonSalir = crearBotones(IconoBoton::Salir, "Salir del juego");

    connect(m_botonVolver, &QPushButton::clicked, this, &PanelInfo::volverPresionado);
    connect(m_botonReiniciar, &QPushButton::clicked, this, &PanelInfo::reiniciarPresionado);
    connect(m_botonSalir, &QPushButton::clicked, this, &PanelInfo::salirPresionado);

    alCargarNivel();
}

QPushButton *PanelInfo::crearBotones(IconoBoton icono, const QString &ayuda)
{
    QPushButton *boton = new QPushButton(this);
    const QPixmap imagen = iconoBoton(icono, TAM_BOTON);
    boton->setIcon(QIcon(imagen));
    boton->setIconSize(imagen.size());
    boton->setFixedSize(TAM_BOTON, TAM_BOTON);
    boton->setStyleSheet("border: none; background: transparent;");
    boton->setFocusPolicy(Qt::NoFocus);
    boton->setCursor(Qt::PointingHandCursor);
    boton->setToolTip(ayuda);
    return boton;
}

void PanelInfo::alCargarNivel()
{
    m_vidasAntes = m_engine->jugador().vidas();
    m_parpadeo = 0.0;
    m_indiceParpadeo = -1;
    m_aviso.clear();
    m_puntaje = m_segJugados = m_segRestantes = -1;
    m_bombas = m_alcance = m_velocidad = -1;
    update();
}

void PanelInfo::actualizar(double dt)
{
    const Jugador &j = m_engine->jugador();
    bool cambio = false;

    if (j.vidas() != m_vidasAntes) {
        const bool gano = j.vidas() > m_vidasAntes;
        m_indiceParpadeo = gano ? j.vidas() - 1 : j.vidas();
        m_parpadeo = DURACION_PARPADEO;
        m_vidasAntes = j.vidas();
        cambio = true;
    }
    if (m_parpadeo > 0.0) {
        m_parpadeo -= dt;
        if (m_parpadeo < 0.0)
            m_parpadeo = 0.0;
        cambio = true;
    }

    const int puntaje = m_engine->puntaje();
    const int segJugados = static_cast<int>(m_engine->tiempoJugado());
    const int segRestantes = m_engine->tiempoRestante();
    if (puntaje != m_puntaje || segJugados != m_segJugados
        || segRestantes != m_segRestantes || j.bombasMaximas() != m_bombas
        || j.alcanceLlama() != m_alcance || j.nivelVelocidad() != m_velocidad) {
        m_puntaje = puntaje;
        m_segJugados = segJugados;
        m_segRestantes = segRestantes;
        m_bombas = j.bombasMaximas();
        m_alcance = j.alcanceLlama();
        m_velocidad = j.nivelVelocidad();
        cambio = true;
    }

    if (cambio)
        update();
}

void PanelInfo::setAviso(const QString &texto){
    m_aviso = texto;
    update();
}
void PanelInfo::setReiniciarActivo(bool activo){
    m_botonReiniciar->setEnabled(activo);
}
void PanelInfo::setRupias(int rupiasNivel){
    if(rupiasNivel==m_rupiasNivel){
        return;
    }
    m_rupiasNivel=rupiasNivel;
    update();
}
void PanelInfo::setManzana(bool tiene){
    if(tiene==m_tieneManzana){
        return;
    }
    m_tieneManzana=tiene;
    update();
}
void PanelInfo::paintEvent(QPaintEvent *){
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    dibujarMarco(p, m_hojaFuentes, rect(), 2);

    int y = MARGEN;
    y = dibujarTitulo(p, y);
    y = dibujarVidas(p, y);
    y = dibujarPowerUps(p, y);
    y = dibujarTiempo(p, y);
    y = dibujarPuntaje(p, y);
    dibujarAviso(p, y);
}

QString PanelInfo::textoNivel() const{
    if (m_engine->esTutorial())
        return "TUTORIAL";
    if (m_engine->nivel() == NIVEL_OCULTO)
        return "OCULTO";
    if (m_engine->nivel() == NIVEL_RETO)
        return "MODO LIBRE";
    return QString("NIVEL %1").arg(m_engine->nivel());
}

int PanelInfo::dibujarTitulo(QPainter &p, int y) const{
    m_oro.dibujarCentrado(p, width() / 2, y, textoNivel(), 2);
    return y + m_oro.alto(2) + ESPACIO_SECCION;
}

int PanelInfo::dibujarVidas(QPainter &p, int y) const
{
    const Jugador &j = m_engine->jugador();
    const int maximas = j.vidasMaximas();
    const int vidas = j.vidas();
    const int escala = 2;
    const int ancho = SPRITE_CORAZON.width() * escala;
    const int hueco = 6;

    m_blanca.dibujarCentrado(p, width() / 2, y, "VIDAS", 1);
    y += m_blanca.alto(1) + 4;

    int x = (width() - (maximas * ancho + (maximas - 1) * hueco)) / 2;
    for (int i = 0; i < maximas; ++i) {
        bool lleno = (i < vidas);

        if (m_parpadeo > 0.0 && i == m_indiceParpadeo
            && static_cast<int>(m_parpadeo * 8) % 2 == 0)
            lleno = !lleno;
        p.setOpacity(lleno ? 1.0 : 0.25);
        dibujarSprite(p, m_hojaFuentes, SPRITE_CORAZON, x, y, escala);
        x += ancho + hueco;
    }
    p.setOpacity(1.0);
    return y + SPRITE_CORAZON.height() * escala + ESPACIO_SECCION;
}

int PanelInfo::dibujarPowerUps(QPainter &p, int y) const
{
    const Jugador &j = m_engine->jugador();
    struct Fila {
        QRect sprite;
        int valor;
    };
    const Fila filas[3] = {
        { SPRITE_BOMBA, j.bombasMaximas() },
        { SPRITE_FLAMA, j.alcanceLlama() },
        { SPRITE_VELOCIDAD, j.nivelVelocidad() }
    };

    const int xIcono = MARGEN + 8;
    for (int i = 0; i < 3; ++i) {

        p.setOpacity(filas[i].valor > 1 ? 1.0 : 0.4);
        dibujarSprite(p, m_hojaItems, filas[i].sprite, xIcono, y, 2);
        p.setOpacity(1.0);
        m_blanca.dibujar(p, xIcono + 46, y + (32 - m_blanca.alto(2)) / 2,
                         QString("x%1").arg(filas[i].valor), 2);
        y += ALTO_FILA;
    }
    if (!m_hojaRupia.isNull())
        dibujarSprite(p, m_hojaRupia, m_hojaRupia.rect(), xIcono + 4, y, 2);
    m_oro.dibujar(p, xIcono + 46, y + (32 - m_oro.alto(2)) / 2,
                  QString("x%1").arg(m_rupiasNivel), 2);
    p.setOpacity(m_tieneManzana ? 1.0 : 0.25);
    dibujarSprite(p, m_hojaItems, SPRITE_MANZANA, width() - MARGEN - 8 - SPRITE_MANZANA.width() * 2,
                  y + (32 - SPRITE_MANZANA.height() * 2) / 2, 2);
    p.setOpacity(1.0);
    y += ALTO_FILA;
    return y + ESPACIO_SECCION;
}

int PanelInfo::dibujarTiempo(QPainter &p, int y) const
{
    const int centro = width() / 2;
    m_blanca.dibujarCentrado(p, centro, y, "TIEMPO", 1);
    y += m_blanca.alto(1) + 2;

    dibujarReloj(p, centro, y, static_cast<int>(m_engine->tiempoJugado()),
                 m_oro, QColor(248, 208, 56), 2);
    y += m_oro.alto(2) + 2;

    const int restante = m_engine->tiempoRestante();
    if (restante > 0) {
        const bool urgente = (restante <= 10);
        m_blanca.dibujarCentrado(p, centro, y, "QUEDAN", 1);
        y += m_blanca.alto(1);
        dibujarReloj(p, centro, y, restante, urgente ? m_roja : m_blanca,
                     urgente ? QColor(235, 90, 60) : QColor(Qt::white), 1);
        y += m_blanca.alto(1);
    }
    return y + ESPACIO_SECCION;
}
int PanelInfo::dibujarPuntaje(QPainter &p, int y) const
{
    m_blanca.dibujarCentrado(p, width() / 2, y, "PUNTAJE", 1);
    y += m_blanca.alto(1) + 2;
    m_oro.dibujarCentrado(p, width() / 2, y, QString::number(m_engine->puntaje()), 2);
    return y + m_oro.alto(2) + ESPACIO_SECCION;
}
void PanelInfo::dibujarAviso(QPainter &p, int y) const
{
    if (m_aviso.isEmpty())
        return;
    const int anchoMaximo = width() - 2 * MARGEN;
    QString linea;
    int inicio = 0;
    while (inicio < m_aviso.size()) {
        int fin = m_aviso.indexOf(' ', inicio);
        if (fin < 0)
            fin = m_aviso.size();
        const QString palabra = m_aviso.mid(inicio, fin - inicio);
        const QString prueba = linea.isEmpty() ? palabra : linea + " " + palabra;
        if (!linea.isEmpty() && m_oro.ancho(prueba, 1) > anchoMaximo) {
            m_oro.dibujarCentrado(p, width() / 2, y, linea, 1);
            y += m_oro.alto(1) + 2;
            linea = palabra;
        } else {
            linea = prueba;
        }
        inicio = fin + 1;
    }
    if (!linea.isEmpty())
        m_oro.dibujarCentrado(p, width() / 2, y, linea, 1);
}

void PanelInfo::dibujarReloj(QPainter &p, int centroX, int y, int segundos,
                             const FuentePixel &fuente, const QColor &color, int escala) const
{
    const QString minutos = QString("%1").arg(segundos / 60, 2, 10, QChar('0'));
    const QString resto = QString("%1").arg(segundos % 60, 2, 10, QChar('0'));
    const int anchoMin = fuente.ancho(minutos, escala);
    const int anchoSeg = fuente.ancho(resto, escala);
    const int hueco = 6 * escala;
    int x = centroX - (anchoMin + hueco + anchoSeg) / 2;

    fuente.dibujar(p, x, y, minutos, escala);

    const int lado = qMax(2, 2 * escala);
    const int xPuntos = x + anchoMin + (hueco - lado) / 2;
    const int alto = fuente.alto(escala);
    p.fillRect(xPuntos, y + alto * 30 / 100, lado, lado, color);
    p.fillRect(xPuntos, y + alto * 65 / 100, lado, lado, color);
    fuente.dibujar(p, x + anchoMin + hueco, y, resto, escala);
}

void PanelInfo::resizeEvent(QResizeEvent *){
    const int total = 3 * TAM_BOTON + 2 * SEPARACION_BOTONES;
    int x = (width() - total) / 2;
    const int y = height() - MARGEN - TAM_BOTON;
    QPushButton *botones[3] = { m_botonVolver, m_botonReiniciar, m_botonSalir };
    for (int i = 0; i < 3; ++i) {
        botones[i]->move(x, y);
        x += TAM_BOTON + SEPARACION_BOTONES;
    }
}
