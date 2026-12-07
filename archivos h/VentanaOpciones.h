//VentanaOpciones: ajustes de volumen de musica y efectos.
//Funciones: sliders y casillas que se aplican al momento.
//Estructura: QDialog con controles de Qt.
//Relacion: cambia el objeto Sonido de Aplicacion.
#ifndef VENTANAOPCIONES_H
#define VENTANAOPCIONES_H

#include <QDialog>

class QCheckBox;
class QSlider;
class Sonido;

class VentanaOpciones : public QDialog
{
    Q_OBJECT

public:
    explicit VentanaOpciones(Sonido *sonido, QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    void aplicar();

    Sonido *m_sonido;
    QSlider *m_musica;
    QSlider *m_efectos;
    QCheckBox *m_activarMusica;
    QCheckBox *m_activarEfectos;
};

#endif
