//Implementacion de IAEnemigos: reloj del hilo secundario que mueve a los enemigos.
#include "IAEnemigos.h"

#include <QTimer>
#include "JuegoEngine.h"

IAEnemigos::IAEnemigos(JuegoEngine *motor)
    : QObject(nullptr),
    engine(motor),
    reloj(nullptr)
{
}

void IAEnemigos::iniciar()
{
    if (reloj != nullptr)
        return;
    reloj = new QTimer(this);
    connect(reloj, &QTimer::timeout, this, &IAEnemigos::pensar);
    cronometro.start();
    reloj->start(MS_POR_PASO);
}

void IAEnemigos::detener()
{
    if (reloj == nullptr)
        return;
    reloj->stop();
    delete reloj;
    reloj = nullptr;
}

void IAEnemigos::pensar()
{
    const double dt = static_cast<double>(cronometro.restart()) / 1000.0;
    if (engine->moverEnemigosEnHilo(dt))
        emit enemigosMovidos();
}
