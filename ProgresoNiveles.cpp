#include "ProgresoNiveles.h"

ProgresoNiveles::ProgresoNiveles()
{
    for (int i = 0; i < TOTAL; ++i)
        ganados[i] = false;
}

bool ProgresoNiveles::desbloqueado(int nivel) const
{
    if (nivel >= 1 && nivel <= TOTAL_NIVELES)
        return true;
    if (nivel == NIVEL_OCULTO)
        return superado(TOTAL_NIVELES);   //hay que ganar el nivel 3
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

const char *ProgresoNiveles::condicionOculto()
{
    return "Supera el nivel 3 para abrirlo";
}
