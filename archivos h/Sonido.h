#ifndef SONIDO_H
#define SONIDO_H

#include <QAudioOutput>
#include <QMediaPlayer>
#include <QSoundEffect>

enum class Musica { Ninguna, Menu, Nivel1, Nivel2, Nivel3, Reto };   //[cambio] Reto
enum class Efecto { Bomba, Explosion, Golpe, Objeto, GameOver };

//Explicacion: una sola musica a la vez (QMediaPlayer) y los efectos
//cortos con QSoundEffect. No usa memoria dinamica propia.
class Sonido
{
public:
    Sonido();

    Sonido(const Sonido &) = delete;
    Sonido &operator=(const Sonido &) = delete;

    void tocarMusica(Musica musica);
    void tocarNivel(int nivel);
    void tocarEfecto(Efecto efecto);

    //volumen de 0 a 100; si no esta activo no suena
    void ajustarMusica(int volumen, bool activa);
    void ajustarEfectos(int volumen, bool activos);
    int volumenMusica() const { return m_volMusica; }
    int volumenEfectos() const { return m_volEfectos; }
    bool musicaActiva() const { return m_musicaActiva; }
    bool efectosActivos() const { return m_efectosActivos; }

private:
    static const int TOTAL_EFECTOS = 5;

    QAudioOutput m_salida;
    QMediaPlayer m_reproductor;
    QSoundEffect m_efectos[TOTAL_EFECTOS];
    Musica m_actual = Musica::Ninguna;
    int m_volMusica = 40;
    int m_volEfectos = 60;
    bool m_musicaActiva = true;
    bool m_efectosActivos = true;
};

#endif // SONIDO_H
