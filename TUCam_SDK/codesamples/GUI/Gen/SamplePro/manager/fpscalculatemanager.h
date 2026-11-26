#ifndef FPSCALCULATEMANAGER_H
#define FPSCALCULATEMANAGER_H

#include <QTime>
#include <QObject>

class FpsCalculateManager : public QObject
{
    Q_OBJECT
public:
    static FpsCalculateManager *GetInstance();
    void UpdateFps();
    float GetFps() { return fps; }

signals:
    void sglUpdateFps(float);

private:
    FpsCalculateManager();
    static FpsCalculateManager *instance;

    QTime time;
    int count;
    float fps;
};

#endif // FPSCALCULATEMANAGER_H
