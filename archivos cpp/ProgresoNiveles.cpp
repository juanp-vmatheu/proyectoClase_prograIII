#include "ProgresoNiveles.h"

ProgresoNiveles::ProgresoNiveles()
{
    for (int i = 0; i < TOTAL; ++i)
        ganados[i] = false;
}

bool ProgresoNiveles::desbloqueado(int nivel) const
{
    if (nivel == 1)
        return true;
    if (nivel >= 2 && nivel <= TOTAL_NIVELES)
        return superado(nivel - 1);   //hay que ganar el anterior
    if (nivel == NIVEL_OCULTO)
        return superado(TOTAL_NIVELES);            //hay que ganar el nivel 3
    return false;
}

bool ProgresoNiveles::superado(int nivel) const
{
    if (nivel < 0 || nivel >= TOTAL)
        return false;
    return ganados[nivel];
}

void ProgresoNiveles::registrarVictoria(int nivel)
{
    if (nivel >= 0 && nivel < TOTAL)
        ganados[nivel] = true;
}

QString ProgresoNiveles::condicion(int nivel)
{
    if (nivel == NIVEL_OCULTO)
        return "Supera el nivel 3 para abrirlo";
    return QString("Supera el nivel %1 para abrirlo").arg(nivel - 1);
}

void ProgresoNiveles::reiniciar()
{
    for (int i = 0; i < TOTAL; ++i)
        ganados[i] = false;
}
