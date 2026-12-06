#ifndef VENTANAOPCIONES_H
#define VENTANAOPCIONES_H

#include <QDialog>

class QCheckBox;
class QSlider;
class Sonido;

//Explicacion: volumen de la musica y de los efectos por separado.
//Los cambios se oyen al momento.
class VentanaOpciones : public QDialog
{
    Q_OBJECT

public:
    explicit VentanaOpciones(Sonido *sonido, QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    void aplicar();

    Sonido *m_sonido;   //es de main, aqui solo se usa
    QSlider *m_musica;
    QSlider *m_efectos;
    QCheckBox *m_activarMusica;
    QCheckBox *m_activarEfectos;
};

#endif // VENTANAOPCIONES_H
