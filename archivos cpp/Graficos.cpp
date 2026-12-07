#include "Graficos.h"

#include <QFontDatabase>
#include <QImage>
#include <QPainter>
#include <QtMath>
#include <cmath>

QPixmap cargarHoja(const QString &ruta, const QColor &fondo1, const QColor &fondo2)
{
    QImage img(ruta);
    if (img.isNull()) {
        return QPixmap();
    }
    img = img.convertToFormat(QImage::Format_ARGB32);

    for (int y = 0; y < img.height(); ++y) {
        QRgb *fila = reinterpret_cast<QRgb *>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            QRgb sinAlfa = fila[x] | 0xFF000000;
            bool esFondo = (fondo1.isValid() && sinAlfa == fondo1.rgb())
                           || (fondo2.isValid() && sinAlfa == fondo2.rgb());
            if (esFondo) {
                fila[x] = qRgba(0, 0, 0, 0);
            }
        }
    }
    return QPixmap::fromImage(img);
}

void dibujarSprite(QPainter &p, const QPixmap &hoja, const QRect &origen,
                   int x, int y, int escala)
{
    if (hoja.isNull()) {
        return;
    }
    QRect destino(x, y, origen.width() * escala, origen.height() * escala);
    p.drawPixmap(destino, hoja, origen);
}

//El marco se arma con 9 pedazos de 8x8: 4 esquinas, 4 bordes y el centro negro.
//Las coordenadas son del marco dorado que esta abajo en la hoja de fuentes.
void dibujarMarco(QPainter &p, const QPixmap &hojaFuentes, const QRect &d, int escala)
{
    const int t = 8;          //tamano de cada pedazo en la hoja
    const int T = t * escala; //tamano ya escalado

    p.fillRect(d.adjusted(T / 2, T / 2, -T / 2, -T / 2), Qt::black);
    if (hojaFuentes.isNull()) {
        p.setPen(QPen(QColor(224, 168, 0), escala * 2));
        p.drawRect(d.adjusted(escala, escala, -escala, -escala));
        return;
    }

    const int izq = 1, der = 183, arr = 150, aba = 204;
    const int bordeX = 16, bordeY = 170;

    //bordes de arriba y abajo
    for (int x = d.left() + T; x < d.right() - T + 1; x += T) {
        int ancho = qMin(T, d.right() - T + 1 - x);
        p.drawPixmap(QRect(x, d.top(), ancho, T), hojaFuentes,
                     QRect(bordeX, arr, ancho / escala, t));
        p.drawPixmap(QRect(x, d.bottom() - T + 1, ancho, T), hojaFuentes,
                     QRect(bordeX, aba, ancho / escala, t));
    }
    //bordes de los lados
    for (int y = d.top() + T; y < d.bottom() - T + 1; y += T) {
        int alto = qMin(T, d.bottom() - T + 1 - y);
        p.drawPixmap(QRect(d.left(), y, T, alto), hojaFuentes,
                     QRect(izq, bordeY, t, alto / escala));
        p.drawPixmap(QRect(d.right() - T + 1, y, T, alto), hojaFuentes,
                     QRect(der, bordeY, t, alto / escala));
    }
    //esquinas
    p.drawPixmap(QRect(d.left(), d.top(), T, T), hojaFuentes, QRect(izq, arr, t, t));
    p.drawPixmap(QRect(d.right() - T + 1, d.top(), T, T), hojaFuentes, QRect(der, arr, t, t));
    p.drawPixmap(QRect(d.left(), d.bottom() - T + 1, T, T), hojaFuentes, QRect(izq, aba, t, t));
    p.drawPixmap(QRect(d.right() - T + 1, d.bottom() - T + 1, T, T), hojaFuentes,
                 QRect(der, aba, t, t));
}

//La barra mide 30 px de alto en la hoja: tapa izquierda, centro que se repite
//y tapa derecha.
void dibujarBarra(QPainter &p, const QPixmap &hojaNombre, const QRect &d, int escala)
{
    if (hojaNombre.isNull()) {
        p.fillRect(d, QColor(200, 150, 90));
        p.fillRect(d.adjusted(14 * escala, 6 * escala, -14 * escala, -6 * escala), Qt::black);
        return;
    }
    const int y = 55, alto = 30;
    const QRect tapaIzq(195, y, 14, alto);
    const QRect centro(220, y, 16, alto);
    const QRect tapaDer(386, y, 15, alto);

    int H = alto * escala;
    int yDest = d.top() + (d.height() - H) / 2;
    int xIni = d.left() + tapaIzq.width() * escala;
    int xFin = d.right() + 1 - tapaDer.width() * escala;

    for (int x = xIni; x < xFin; x += centro.width() * escala) {
        int ancho = qMin(centro.width() * escala, xFin - x);
        p.drawPixmap(QRect(x, yDest, ancho, H), hojaNombre,
                     QRect(centro.x(), y, ancho / escala, alto));
    }
    p.drawPixmap(QRect(d.left(), yDest, tapaIzq.width() * escala, H), hojaNombre, tapaIzq);
    p.drawPixmap(QRect(xFin, yDest, tapaDer.width() * escala, H), hojaNombre, tapaDer);
}

void rellenarTextura(QPainter &p, const QPixmap &hoja, const QRect &origen,
                     const QRect &destino, int escala)
{
    if (hoja.isNull()) {
        p.fillRect(destino, QColor(56, 88, 64));
        return;
    }
    QPixmap pedazo = hoja.copy(origen).scaled(origen.width() * escala,
                                              origen.height() * escala,
                                              Qt::IgnoreAspectRatio,
                                              Qt::FastTransformation);
    p.drawTiledPixmap(destino, pedazo);
}

QRect rectBotonAyuda(int anchoVentana)
{
    return QRect(anchoVentana - TAM_BOTON_AYUDA - 12, 12, TAM_BOTON_AYUDA, TAM_BOTON_AYUDA);
}

//[cambio]
QRect rectBotonVolver()
{
    return QRect(12, 12, TAM_BOTON_VOLVER, TAM_BOTON_VOLVER);
}

void dibujarBotonAyuda(QPainter &p, const QPixmap &hojaFuentes, const FuentePixel &fuente,
                       const QRect &d)
{
    dibujarMarco(p, hojaFuentes, d, 2);
    int y = d.top() + (d.height() - fuente.alto(2)) / 2;
    fuente.dibujarCentrado(p, d.center().x() + 1, y, "?", 2);
}

QPixmap cargarPropio(const QString &nombre, int tam, const QColor &marcador)
{
    QPixmap celda(tam, tam);
    celda.fill(Qt::transparent);
    QPainter p(&celda);

    QImage original(":/propios/" + nombre + ".png");
    if (original.isNull()) {
        p.fillRect(tam / 8, tam / 8, tam * 3 / 4, tam * 3 / 4, marcador);
        return celda;
    }
    //el color de la esquina de arriba a la izquierda se toma como fondo
    //y se vuelve transparente (si la imagen ya tiene fondo transparente no cambia nada)
    QColor fondo = original.pixelColor(0, 0);
    QPixmap imagen = (fondo.alpha() == 255) ? cargarHoja(":/propios/" + nombre + ".png", fondo)
                                            : QPixmap::fromImage(original);
    imagen = imagen.scaled(tam, tam, Qt::KeepAspectRatio, Qt::FastTransformation);
    p.drawPixmap((tam - imagen.width()) / 2, (tam - imagen.height()) / 2, imagen);
    return celda;
}

QPixmap cargarHojaPropia(const QString &nombre)
{
    QImage original(":/propios/" + nombre + ".png");
    if (original.isNull()) {
        return QPixmap();
    }
    QColor fondo = original.pixelColor(0, 0);
    if (fondo.alpha() < 255) {
        return QPixmap::fromImage(original);   //ya trae fondo transparente
    }

    bool fondoMagenta = fondo.red() > 200 && fondo.blue() > 200 && fondo.green() < 60;
    QImage img = original.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        QRgb *fila = reinterpret_cast<QRgb *>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            int r = qRed(fila[x]);
            int g = qGreen(fila[x]);
            int b = qBlue(fila[x]);
            bool esFondo = (fila[x] | 0xFF000000) == fondo.rgb();
            bool pareceMagenta = fondoMagenta && r >= 128 && qAbs(r - b) <= 12 && g * 3 < r;
            if (esFondo || pareceMagenta) {
                fila[x] = qRgba(0, 0, 0, 0);
            }
        }
    }
    return QPixmap::fromImage(img);
}

QPixmap cuadroEnCelda(const QPixmap &hoja, const QRect &origen, int tam, bool espejo,
                      const QColor &marcador)
{
    QPixmap celda(tam, tam);
    celda.fill(Qt::transparent);
    QPainter p(&celda);
    if (hoja.isNull()) {
        p.fillRect(tam / 8, tam / 8, tam * 3 / 4, tam * 3 / 4, marcador);
        return celda;
    }
    QImage cuadro = hoja.copy(origen).toImage();
    if (espejo) {
        cuadro = cuadro.flipped(Qt::Horizontal);   //mismo dibujo viendo al otro lado
    }
    //se escala por el alto para que todos los cuadros queden del mismo tamano
    int alto = tam;
    int ancho = origen.width() * tam / origen.height();
    if (ancho > tam) {
        ancho = tam;
        alto = origen.height() * tam / origen.width();
    }
    QImage escalado = cuadro.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    //centrado a lo ancho y con los pies abajo de la celda
    p.drawImage((tam - ancho) / 2, tam - alto, escalado);
    return celda;
}

QFont fuentePropia(int puntos, bool negrita)
{
    static QString familia;
    if (familia.isEmpty()) {
        int id = QFontDatabase::addApplicationFont(":/propios/fuente.ttf");
        if (id >= 0 && !QFontDatabase::applicationFontFamilies(id).isEmpty()) {
            familia = QFontDatabase::applicationFontFamilies(id).at(0);
        } else {
            familia = "Consolas";
        }
    }
    QFont fuente(familia, puntos);
    fuente.setBold(negrita);
    return fuente;
}
void dibujarIconoBoton(QPainter &p, IconoBoton tipo, const QRect &destino,
                       const QPixmap &hojaFuentes, const FuentePixel &fuente)
{
    if (tipo == IconoBoton::Ayuda) {
        dibujarBotonAyuda(p, hojaFuentes, fuente, destino);
        return;
    }
    dibujarMarco(p, hojaFuentes, destino, 2);

    const QColor oro(248, 208, 56);
    const QRectF area = QRectF(destino).adjusted(10, 10, -10, -10);
    const QPointF c = area.center();

    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(oro, 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);

    if (tipo == IconoBoton::Volver) {
        p.drawLine(QPointF(area.right(), c.y()), QPointF(area.left(), c.y()));
        p.drawLine(QPointF(area.left(), c.y()), QPointF(c.x(), area.top()));
        p.drawLine(QPointF(area.left(), c.y()), QPointF(c.x(), area.bottom()));
    } else if (tipo == IconoBoton::Salir) {
        p.drawLine(area.topLeft(), area.bottomRight());
        p.drawLine(area.topRight(), area.bottomLeft());
    } else {
        p.drawArc(area, 60 * 16, 270 * 16);
        const double a = area.width() / 2.0, b = area.height() / 2.0;
        const double rad = qDegreesToRadians(330.0);
        const QPointF fin(c.x() + a * std::cos(rad), c.y() - b * std::sin(rad));
        const QPointF tg(-a * std::sin(rad), -b * std::cos(rad));
        const double largo = std::hypot(tg.x(), tg.y());
        const QPointF atras(-tg.x() / largo, -tg.y() / largo);
        auto girar = [](const QPointF &v, double grados) {
            const double r = qDegreesToRadians(grados);
            return QPointF(v.x() * std::cos(r) - v.y() * std::sin(r),
                           v.x() * std::sin(r) + v.y() * std::cos(r));
        };
        p.drawLine(fin, fin + girar(atras, 40) * 7);
        p.drawLine(fin, fin + girar(atras, -40) * 7);
    }
    p.restore();
}

QPixmap iconoBoton(IconoBoton tipo, int tam){
    QPixmap imagen(tam, tam);
    imagen.fill(Qt::transparent);
    QPainter p(&imagen);
    FuentePixel oro(QColor(248, 208, 56));
    dibujarIconoBoton(p, tipo, QRect(0, 0, tam, tam),
                      cargarHoja(":/sprites/zelda/fuentes.png"), oro);
    return imagen;
}