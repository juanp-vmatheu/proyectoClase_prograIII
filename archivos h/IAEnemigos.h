//IAEnemigos: trabajador del hilo secundario (QThread) que mueve y hace pensar a los enemigos.
//Funciones: iniciar() arranca un QTimer de 16 ms dentro del hilo; pensar() pide a JuegoEngine que
//mueva a los enemigos y emite enemigosMovidos(); detener() para el reloj antes de cerrar el hilo.
//Estructura: QObject movido al hilo con moveToThread; no dibuja nada.
//Relacion: JuegoEngine lo crea, lo mueve al hilo y recibe la senal en el hilo principal
//(conexion en cola), donde se actualiza lo visual.
#ifndef IAENEMIGOS_H
#define IAENEMIGOS_H

#include <QElapsedTimer>
#include <QObject>

class JuegoEngine;
class QTimer;

class IAEnemigos : public QObject
{
    Q_OBJECT

public:
    static const int MS_POR_PASO = 16;

    explicit IAEnemigos(JuegoEngine *motor);

public slots:
    void iniciar();
    void detener();

signals:
    void enemigosMovidos();

private slots:
    void pensar();

private:
    JuegoEngine *engine;
    QTimer *reloj;
    QElapsedTimer cronometro;
};

#endif
