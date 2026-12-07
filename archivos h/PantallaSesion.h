//PantallaSesion: inicio de sesion y registro de jugadores.
//Funciones: dos campos (usuario y clave oculta) y los botones Entrar, Registrarse y Salir;
//muestra el error si algo falla.
//Estructura: QWidget pintado a mano con dos QLineEdit.
//Relacion: usa iniciarSesion/registrarUsuario de Archivos y avisa a Aplicacion con sesionIniciada.
#ifndef PANTALLASESION_H
#define PANTALLASESION_H

#include <QPixmap>
#include <QRect>
#include <QWidget>
#include "FuentePixel.h"

class QLineEdit;

class PantallaSesion : public QWidget
{
    Q_OBJECT

public:
    static const int ANCHO = 624;
    static const int ALTO = 600;

    explicit PantallaSesion(QWidget *parent = nullptr);

    void mostrar();

signals:
    void sesionIniciada(const QString &usuario);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    enum Boton { Entrar, Registrar, Salir, TOTAL_BOTONES };

    void activar(int boton);
    int botonEn(const QPoint &punto) const;
    QLineEdit *crearCampo(int y, bool esClave);

    FuentePixel fuente;
    FuentePixel fuenteOro;
    FuentePixel fuenteRoja;
    QPixmap hojaFuentes;
    QPixmap hojaNombre;
    QPixmap hojaTitulo;

    QLineEdit *campoUsuario;
    QLineEdit *campoClave;
    QRect rectBoton[TOTAL_BOTONES];
    int seleccion = -1;
    QString mensaje;
    bool mensajeEsError = false;
};

#endif
