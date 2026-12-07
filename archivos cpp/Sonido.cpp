#include "Sonido.h"

#include <QString>
#include <QUrl>

Sonido::Sonido()
{
    m_reproductor.setAudioOutput(&m_salida);
    m_reproductor.setLoops(QMediaPlayer::Infinite);

    const QString nombres[TOTAL_EFECTOS] = { "bomba", "explosion", "golpe", "objeto", "gameover" };
    for (int i = 0; i < TOTAL_EFECTOS; ++i) {
        m_efectos[i].setSource(QUrl("qrc:/sonidos/" + nombres[i] + ".wav"));
    }
    ajustarMusica(m_volMusica, true);
    ajustarEfectos(m_volEfectos, true);
}

void Sonido::tocarMusica(Musica musica)
{
    if (musica == m_actual)
        return;
    m_actual = musica;
    m_reproductor.stop();

    QString nombre;
    switch (musica) {
    case Musica::Menu:    nombre = "menu"; break;
    case Musica::Nivel1:  nombre = "nivel1"; break;
    case Musica::Nivel2:  nombre = "nivel2"; break;
    case Musica::Nivel3:  nombre = "nivel3"; break;
    case Musica::Reto:    nombre = "reto"; break;     //[cambio]
    case Musica::Ninguna: return;
    }
    m_reproductor.setSource(QUrl("qrc:/musica/" + nombre));
    m_reproductor.play();
}

void Sonido::tocarNivel(int nivel)
{
    switch (nivel) {
    case 2:  tocarMusica(Musica::Nivel2); break;
    case 3:  tocarMusica(Musica::Nivel3); break;
    case 4:  tocarMusica(Musica::Nivel3); break;   //nivel oculto: misma musica que el 3
    case 5:  tocarMusica(Musica::Reto); break;     //[cambio] modo reto
    default: tocarMusica(Musica::Nivel1); break;
    }
}

void Sonido::tocarEfecto(Efecto efecto)
{
    if (m_efectosActivos)
        m_efectos[static_cast<int>(efecto)].play();
}

void Sonido::ajustarMusica(int volumen, bool activa)
{
    m_volMusica = volumen;
    m_musicaActiva = activa;
    m_salida.setVolume(volumen / 100.0f);
    m_salida.setMuted(!activa);
}

void Sonido::ajustarEfectos(int volumen, bool activos)
{
    m_volEfectos = volumen;
    m_efectosActivos = activos;
    for (int i = 0; i < TOTAL_EFECTOS; ++i) {
        m_efectos[i].setVolume(volumen / 100.0f);
        m_efectos[i].setMuted(!activos);
    }
}
