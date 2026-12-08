//Implementacion de VentanaInstrucciones: paginas de la ayuda.
#include "VentanaInstrucciones.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>

#include "Graficos.h"

static const int ESCALA = 3;
static const int ALTO_RENGLON = 34;
static const int ALTO_TITULO = 30;
static const int TAM_ICONO = 32;

VentanaInstrucciones::VentanaInstrucciones(QWidget *parent)
    : QDialog(parent),
      m_fuente(Qt::white),
      m_fuenteOro(QColor(248, 208, 56))
{
    m_hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    m_hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");
    m_hojaLink = cargarHoja(":/sprites/zelda/link.png", QColor(0, 128, 128), QColor(0, 64, 64));
    m_hojaBombas = cargarHoja(":/sprites/zelda/bombas.png", QColor(255, 192, 255));
    m_hojaOverworld = cargarHoja(":/sprites/zelda/overworld.png");
    m_hojaCastillo = cargarHoja(":/sprites/zelda/castillos.png");
    m_hojaItems = cargarHoja(":/sprites/zelda/items.png", QColor(128, 0, 128));
    m_hojaRupiaVerde = cargarHoja(":/propios/moneda_verde.png", QColor(128, 0, 128));
    m_hojaRupiaAzul = cargarHoja(":/propios/moneda_azul.png", QColor(128, 0, 128));
    m_hojaRupiaRoja = cargarHoja(":/propios/moneda_roja.png", QColor(128, 0, 128));

    setWindowTitle("Cómo jugar");
    setFixedSize(ANCHO, ALTO);
}

void VentanaInstrucciones::dibujarRenglon(QPainter &p, const Renglon &r, int y) const
{
    const int xIcono = 64;
    const int xTexto = xIcono + TAM_ICONO + 18;

    if (r.esTitulo) {
        m_fuenteOro.dibujar(p, xIcono, y, r.texto, 2);
        return;
    }
    if (r.hoja != nullptr && !r.hoja->isNull()) {
        double escala = qMin(double(TAM_ICONO) / r.icono.width(),
                             double(TAM_ICONO) / r.icono.height());
        int w = int(r.icono.width() * escala);
        int h = int(r.icono.height() * escala);
        QRect destino(xIcono + (TAM_ICONO - w) / 2, y + (TAM_ICONO - h) / 2, w, h);
        p.drawPixmap(destino, *r.hoja, r.icono);
    }
    m_fuente.dibujar(p, xTexto, y, r.texto, 2);
}

void VentanaInstrucciones::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);

    rellenarTextura(p, m_hojaNombre, QRect(180, 24, 64, 24), rect(), ESCALA);

    QRect cartel(150, 10, ANCHO - 300, 90);
    dibujarBarra(p, m_hojaNombre, cartel, ESCALA);
    m_fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 29, "Cómo jugar", 2);

    dibujarMarco(p, m_hojaFuentes, QRect(28, 104, ANCHO - 56, 520), ESCALA);

    const Renglon pagina1[] = {
        { nullptr, QRect(), "Controles", true },
        { &m_hojaLink, QRect(1, 3, 16, 24), "Flechas o WASD mueven a Link", false },
        { &m_hojaBombas, QRect(2, 34, 16, 16), "Espacio pone una bomba", false },
        { &m_hojaBombas, QRect(177, 24, 32, 32), "Explota en 3 s y la llama sale en cruz", false },
        { &m_hojaItems, QRect(218, 226, 11, 13), "E come la manzana si la llevas", false },
        { nullptr, QRect(), "F1 o el boton ? abren esta ayuda", false },
        { nullptr, QRect(), "El mapa", true },
        { &m_hojaOverworld, QRect(304, 57, 16, 16), "Los arbustos se rompen de un golpe", false },
        { &m_hojaOverworld, QRect(320, 74, 16, 16), "Las rocas aguantan dos golpes", false },
        { &m_hojaCastillo, QRect(211, 240, 16, 16), "Los muros de piedra no se rompen", false },
        { &m_hojaFuentes, QRect(56, 97, 16, 14), "Tienes 3 vidas y la llama quita una", false },
        { &m_hojaItems, QRect(159, 193, 10, 14), "El cristal es la salida del nivel", false },
        { nullptr, QRect(), "Esta escondido bajo un bloque", false },
        { nullptr, QRect(), "Se abre al vencer a todos los enemigos", false },
    };
    const Renglon pagina2[] = {
        { nullptr, QRect(), "Objetos del nivel", true },
        { &m_hojaItems, QRect(217, 56, 14, 16), "Fuego, la llama llega mas lejos", false },
        { &m_hojaItems, QRect(72, 56, 16, 16), "Bombas, puedes poner una mas", false },
        { &m_hojaItems, QRect(185, 168, 15, 16), "Rapidez, caminas mas rapido", false },
        { nullptr, QRect(), "Salen al romper arbustos y rocas", false },
        { nullptr, QRect(), "No se pierden al perder una vida", false },
        { nullptr, QRect(), "Rupias", true },
        { &m_hojaRupiaVerde, m_hojaRupiaVerde.rect(), "Rupia verde vale 1", false },
        { &m_hojaRupiaAzul, m_hojaRupiaAzul.rect(), "Rupia azul vale 5", false },
        { &m_hojaRupiaRoja, m_hojaRupiaRoja.rect(), "Rupia roja vale 20 y es muy rara", false },
        { nullptr, QRect(), "Pasan a tu bolsa al ganar el nivel", false },
        { nullptr, QRect(), "En historia, si pierdes, las pierdes", false },
        { nullptr, QRect(), "El panel cuenta las del nivel", false },
        { nullptr, QRect(), "Tu bolsa sale en el mapa y la tienda", false },
    };
    const Renglon pagina3[] = {
        { nullptr, QRect(), "Modos de juego", true },
        { nullptr, QRect(), "Historia, niveles 1 al 3 en orden", false },
        { nullptr, QRect(), "Gana el 3 para abrir el nivel oculto", false },
        { nullptr, QRect(), "Libre, aguanta oleadas sin fin", false },
        { nullptr, QRect(), "En libre guardas tus rupias al morir", false },
        { nullptr, QRect(), "Tienda (mejoras para siempre)", true },
        { &m_hojaRupiaVerde, m_hojaRupiaVerde.rect(), "Se paga con las rupias de tu bolsa", false },
        { &m_hojaItems, QRect(120, 96, 8, 16), "Vara de fuego, llama mas larga", false },
        { &m_hojaItems, QRect(96, 97, 16, 15), "Saco de bombas, una bomba mas", false },
        { &m_hojaItems, QRect(113, 169, 14, 15), "Botas de Pegaso, mas velocidad", false },
        { &m_hojaItems, QRect(218, 226, 11, 13), "Manzana, cura un corazon", false },
    };

    const Renglon *renglones = pagina1;
    int cantidad = sizeof(pagina1) / sizeof(Renglon);
    if (m_pagina == 1) {
        renglones = pagina2;
        cantidad = sizeof(pagina2) / sizeof(Renglon);
    } else if (m_pagina == 2) {
        renglones = pagina3;
        cantidad = sizeof(pagina3) / sizeof(Renglon);
    }

    int y = 126;
    for (int i = 0; i < cantidad; ++i) {
        const Renglon &r = renglones[i];
        if (r.esTitulo && y > 126) {
            y += 4;
        }
        dibujarRenglon(p, r, y);
        y += r.esTitulo ? ALTO_TITULO : ALTO_RENGLON;
    }

    QString pie = "Pagina " + QString::number(m_pagina + 1) + " de "
                  + QString::number(TOTAL_PAGINAS) + " - Flechas cambian - Esc sale";
    m_fuente.dibujarCentrado(p, ANCHO / 2, ALTO - 44, pie, 2);

    dibujarIconoBoton(p, IconoBoton::Volver, rectBotonVolver(), m_hojaFuentes, m_fuenteOro);
}

void VentanaInstrucciones::cambiarPagina(int paso)
{
    int nueva = m_pagina + paso;
    if (nueva < 0 || nueva >= TOTAL_PAGINAS) {
        return;
    }
    m_pagina = nueva;
    update();
}

void VentanaInstrucciones::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Right || event->key() == Qt::Key_D) {
        cambiarPagina(1);
        return;
    }
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_A) {
        cambiarPagina(-1);
        return;
    }
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter
        || event->key() == Qt::Key_Space) {
        accept();
        return;
    }
    QDialog::keyPressEvent(event);
}

void VentanaInstrucciones::mousePressEvent(QMouseEvent *event)
{
    if (rectBotonVolver().contains(event->position().toPoint())) {
        accept();
        return;
    }
    if (event->position().x() < ANCHO / 2 && m_pagina > 0) {
        cambiarPagina(-1);
        return;
    }
    if (m_pagina == TOTAL_PAGINAS - 1) {
        accept();
        return;
    }
    cambiarPagina(1);
}
