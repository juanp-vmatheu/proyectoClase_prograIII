//Implementacion de PantallaSesion: campos, botones y validacion de la sesion.
#include "PantallaSesion.h"

#include <QCloseEvent>
#include <QCoreApplication>
#include <QKeyEvent>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>

#include "Archivos.h"
#include "Graficos.h"

static const int ESCALA = 3;

PantallaSesion::PantallaSesion(QWidget *parent)
    : QWidget(parent),
    fuente(Qt::white),
    fuenteOro(QColor(248, 208, 56)),
    fuenteRoja(QColor(235, 90, 60))
{
    hojaFuentes = cargarHoja(":/sprites/zelda/fuentes.png");
    hojaNombre = cargarHoja(":/sprites/zelda/nombre.png");
    hojaTitulo = cargarHoja(":/sprites/zelda/titulo.png");

    campoUsuario = crearCampo(236, false);
    campoClave = crearCampo(326, true);
    campoUsuario->setMaxLength(LARGO_NOMBRE);
    campoUsuario->setPlaceholderText("de 3 a 10 letras o numeros");
    campoClave->setPlaceholderText("4 caracteres o mas");
    connect(campoUsuario, &QLineEdit::returnPressed, campoClave, qOverload<>(&QWidget::setFocus));
    connect(campoClave, &QLineEdit::returnPressed, this, [this]() { activar(Entrar); });

    const int anchoBoton = 160;
    const int separacion = 20;
    int x = (ANCHO - (3 * anchoBoton + 2 * separacion)) / 2;
    for (int i = 0; i < TOTAL_BOTONES; ++i) {
        rectBoton[i] = QRect(x, 420, anchoBoton, 56);
        x += anchoBoton + separacion;
    }

    setWindowTitle("Bomberman - Iniciar sesion");
    setFixedSize(ANCHO, ALTO);
    setMouseTracking(true);
}

QLineEdit *PantallaSesion::crearCampo(int y, bool esClave)
{
    QLineEdit *campo = new QLineEdit(this);
    campo->setGeometry(150, y, ANCHO - 300, 40);
    campo->setFont(fuentePropia(16, true));
    campo->setStyleSheet("QLineEdit { background: black; color: white; border: 3px solid #f8d038;"
                         " padding: 2px 8px; selection-background-color: #f8d038; }");
    if (esClave) {
        campo->setEchoMode(QLineEdit::Password);
    }
    return campo;
}

void PantallaSesion::mostrar()
{
    campoClave->clear();
    mensaje.clear();
    show();
    raise();
    activateWindow();
    campoUsuario->setFocus();
    update();
}

void PantallaSesion::activar(int boton)
{
    if (boton == Salir) {
        QCoreApplication::exit(0);
        return;
    }
    const string nombre = campoUsuario->text().trimmed().toStdString();
    const string clave = campoClave->text().toStdString();

    ResultadoSesion resultado;
    string nombreGuardado = nombre;
    if (boton == Registrar) {
        resultado = registrarUsuario(nombre, clave);
    } else {
        resultado = iniciarSesion(nombre, clave, nombreGuardado);
    }

    if (resultado != ResultadoSesion::Correcto) {
        mensaje = QString::fromStdString(textoResultado(resultado));
        mensajeEsError = true;
        update();
        return;
    }
    mensaje.clear();
    campoClave->clear();
    emit sesionIniciada(QString::fromStdString(nombreGuardado));
}

void PantallaSesion::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    if (!hojaTitulo.isNull()) {
        p.drawPixmap(rect(), hojaTitulo, QRect(59, 400, 170, 144));
    } else {
        p.fillRect(rect(), QColor(96, 128, 200));
    }

    QRect cartel(72, 20, ANCHO - 144, 90);
    dibujarBarra(p, hojaNombre, cartel, ESCALA);
    fuenteOro.dibujarCentrado(p, ANCHO / 2, cartel.top() + 21, "BOMBERMAN", ESCALA);

    dibujarMarco(p, hojaFuentes, QRect(110, 130, ANCHO - 220, 268), ESCALA);
    fuente.dibujarCentrado(p, ANCHO / 2, 150, "Inicia sesion o registrate", 2);
    fuenteOro.dibujar(p, 150, 204, "Usuario", 2);
    fuenteOro.dibujar(p, 150, 294, "Clave", 2);

    const QString textos[TOTAL_BOTONES] = { "Entrar", "Registrarse", "Salir" };
    for (int i = 0; i < TOTAL_BOTONES; ++i) {
        dibujarMarco(p, hojaFuentes, rectBoton[i], 2);
        const FuentePixel &f = (i == seleccion) ? fuenteOro : fuente;
        f.dibujarCentrado(p, rectBoton[i].center().x(), rectBoton[i].top() + 12, textos[i], 2);
    }

    if (!mensaje.isEmpty()) {
        const FuentePixel &f = mensajeEsError ? fuenteRoja : fuenteOro;
        int escala = (f.ancho(mensaje, 2) <= ANCHO - 40) ? 2 : 1;
        f.dibujarCentrado(p, ANCHO / 2, 500, mensaje, escala);
    }
    fuente.dibujarCentrado(p, ANCHO / 2, 556, "Enter entra - Tab cambia de campo", 2);
}

void PantallaSesion::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        activar(Salir);
        return;
    }
    QWidget::keyPressEvent(event);
}

int PantallaSesion::botonEn(const QPoint &punto) const
{
    for (int i = 0; i < TOTAL_BOTONES; ++i) {
        if (rectBoton[i].contains(punto)) {
            return i;
        }
    }
    return -1;
}

void PantallaSesion::mouseMoveEvent(QMouseEvent *event)
{
    int i = botonEn(event->position().toPoint());
    if (i != seleccion) {
        seleccion = i;
        update();
    }
}

void PantallaSesion::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        return;
    }
    int i = botonEn(event->position().toPoint());
    if (i >= 0) {
        activar(i);
    }
}

void PantallaSesion::closeEvent(QCloseEvent *event)
{
    event->accept();
    QCoreApplication::exit(0);
}
