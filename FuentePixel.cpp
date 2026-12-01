#include "FuentePixel.h"

#include <QImage>
#include <QPainter>

FuentePixel::FuentePixel(const QColor &relleno)
{
    QImage img(":/sprites/zelda/fuentes.png");
    if (img.isNull()) {
        return;
    }
    img = img.convertToFormat(QImage::Format_ARGB32);

    //las letras son blancas (#F8F8F8) con borde azul; se pinta el blanco del color pedido
    if (relleno != Qt::white) {
        for (int y = 0; y < img.height(); ++y) {
            QRgb *fila = reinterpret_cast<QRgb *>(img.scanLine(y));
            for (int x = 0; x < img.width(); ++x) {
                if (qAlpha(fila[x]) > 0 && (fila[x] | 0xFF000000) == 0xFFF8F8F8) {
                    fila[x] = relleno.rgb();
                }
            }
        }
    }

    //cada fila de la hoja tiene 16 caracteres; '\1' es una celda que no se usa
    //las filas empiezan 1 px abajo porque las colas de g, j, q, y
    //bajan un pixel dentro de la fila siguiente
    const int filasY[5] = { 17, 33, 49, 65, 81 };
    const char *filasTexto[5] = {
        "ABCDEFGHIJKLMNOP",
        "QRSTUVWXYZabcdef",
        "ghijklmnopqrstuv",
        "wxyz0123456789!?",
        "-.,\1>()"
    };

    for (int f = 0; f < 5; ++f) {
        const char *texto = filasTexto[f];
        for (int i = 0; texto[i] != '\0'; ++i) {
            unsigned char ch = static_cast<unsigned char>(texto[i]);
            if (ch < 32) {
                continue;
            }
            int x0 = i * ANCHO_CELDA;
            int ultima = -1;
            for (int x = x0; x < x0 + ANCHO_CELDA; ++x) {
                for (int y = filasY[f]; y < filasY[f] + ALTO_LETRA; ++y) {
                    if (qAlpha(img.pixel(x, y)) > 0) {
                        ultima = x;
                        break;
                    }
                }
            }
            if (ultima >= 0) {
                m_letra[ch] = QRect(x0, filasY[f], ultima - x0 + 1, ALTO_LETRA);
            }
        }
    }
    m_hoja = QPixmap::fromImage(img);
}

//Quita tildes: "á" se separa en "a" + tilde y la tilde se descarta
QString FuentePixel::limpiar(const QString &texto)
{
    QString separado = texto.normalized(QString::NormalizationForm_D);
    QString resultado;
    for (QChar c : separado) {
        if (c.unicode() < 128) {
            resultado += c;
        }
    }
    return resultado;
}

int FuentePixel::ancho(const QString &texto, int escala) const
{
    int total = 0;
    for (QChar c : limpiar(texto)) {
        int ch = c.unicode();
        if (c == ' ') {
            total += ESPACIO * escala;
        } else if (m_letra[ch].isValid()) {
            total += (m_letra[ch].width() + 1) * escala;
        }
    }
    return total;
}

void FuentePixel::dibujar(QPainter &p, int x, int y, const QString &texto, int escala) const
{
    if (m_hoja.isNull()) {
        //respaldo: fuente normal de Qt
        p.setPen(Qt::white);
        p.drawText(x, y + alto(escala) - 4, limpiar(texto));
        return;
    }
    int cursor = x;
    for (QChar c : limpiar(texto)) {
        int ch = c.unicode();
        if (c == ' ') {
            cursor += ESPACIO * escala;
            continue;
        }
        const QRect &r = m_letra[ch];
        if (!r.isValid()) {
            continue;
        }
        p.drawPixmap(QRect(cursor, y, r.width() * escala, r.height() * escala), m_hoja, r);
        cursor += (r.width() + 1) * escala;
    }
}

void FuentePixel::dibujarCentrado(QPainter &p, int centroX, int y, const QString &texto,
                                  int escala) const
{
    dibujar(p, centroX - ancho(texto, escala) / 2, y, texto, escala);
}
