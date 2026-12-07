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

#endif // IAENEMIGOS_H
