//Implementacion de VentanaOpciones: controles de volumen.
#include "VentanaOpciones.h"

#include <QCheckBox>
#include <QGridLayout>
#include <QPushButton>
#include <QSlider>
#include <QPainter>

#include "Graficos.h"
#include "Sonido.h"
#include "FuentePixel.h"

VentanaOpciones::VentanaOpciones(Sonido *sonido, QWidget *parent)
    : QDialog(parent),
      m_sonido(sonido),
      m_musica(new QSlider(Qt::Horizontal, this)),
      m_efectos(new QSlider(Qt::Horizontal, this)),
      m_activarMusica(new QCheckBox("", this)),
      m_activarEfectos(new QCheckBox("", this))
{
    setWindowTitle("Opciones");
    setFixedSize(460, 200);
    setStyleSheet("QDialog { background: #0f0a19; }"
                  "QCheckBox { color: white; }"
                  "QPushButton { color: white; background: #eb5a3c; border: none;"
                  " padding: 8px; }");
    setFont(fuentePropia(13, true));

    m_musica->setRange(0, 100);
    m_efectos->setRange(0, 100);
    m_musica->setValue(m_sonido->volumenMusica());
    m_efectos->setValue(m_sonido->volumenEfectos());
    m_activarMusica->setChecked(m_sonido->musicaActiva());
    m_activarEfectos->setChecked(m_sonido->efectosActivos());

    QPushButton *volver = new QPushButton("Volver", this);
    QGridLayout *rejilla = new QGridLayout(this);
    rejilla->addWidget(m_activarMusica, 0, 0);
    rejilla->addWidget(m_musica, 0, 1);
    rejilla->addWidget(m_activarEfectos, 1, 0);
    rejilla->setColumnMinimumWidth(0, 200);
    rejilla->addWidget(m_efectos, 1, 1);
    rejilla->addWidget(volver, 2, 0, 1, 2);

    connect(m_musica, &QSlider::valueChanged, this, &VentanaOpciones::aplicar);
    connect(m_efectos, &QSlider::valueChanged, this, &VentanaOpciones::aplicar);
    connect(m_activarMusica, &QCheckBox::toggled, this, &VentanaOpciones::aplicar);
    connect(m_activarEfectos, &QCheckBox::toggled, this, &VentanaOpciones::aplicar);
    connect(volver, &QPushButton::clicked, this, &QDialog::accept);
    aplicar();
}

void VentanaOpciones::aplicar()
{
    m_musica->setEnabled(m_activarMusica->isChecked());
    m_efectos->setEnabled(m_activarEfectos->isChecked());
    m_sonido->ajustarMusica(m_musica->value(), m_activarMusica->isChecked());
    m_sonido->ajustarEfectos(m_efectos->value(), m_activarEfectos->isChecked());
}

void VentanaOpciones::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    FuentePixel blanco(Qt::white);
    blanco.dibujar(p, m_activarMusica->x() + 26, m_activarMusica->y() - 6, "Musica", 2);
    blanco.dibujar(p, m_activarEfectos->x() + 26, m_activarEfectos->y() - 6, "Efectos", 2);
}
