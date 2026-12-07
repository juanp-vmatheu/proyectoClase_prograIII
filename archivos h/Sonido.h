//Sonido: musica de fondo y efectos del juego (Qt Multimedia).
//Funciones: tocarMusica, tocarNivel, tocarEfecto y ajustar volumen de musica y efectos.
//Estructura: un QMediaPlayer con QAudioOutput y un arreglo de QSoundEffect.
//Relacion: Aplicacion es dueno de uno solo y lo pasa a VentanaJuego y VentanaOpciones.
#ifndef SONIDO_H
#define SONIDO_H

#include <QAudioOutput>
#include <QMediaPlayer>
#include <QSoundEffect>

enum class Musica { Ninguna, Menu, Nivel1, Nivel2, Nivel3, Reto };
enum class Efecto { Bomba, Explosion, Golpe, Objeto, GameOver };

class Sonido
{
public:
    Sonido();

    Sonido(const Sonido &) = delete;
    Sonido &operator=(const Sonido &) = delete;

    void tocarMusica(Musica musica);
    void tocarNivel(int nivel);
    void tocarEfecto(Efecto efecto);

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

#endif
