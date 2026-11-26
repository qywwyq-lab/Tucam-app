#include "fpscalculatemanager.h"
#include "globalsubjectapi.h"

FpsCalculateManager *FpsCalculateManager::instance = NULL;

FpsCalculateManager *FpsCalculateManager::GetInstance()
{
    if (NULL == instance)
    {
        instance = new FpsCalculateManager;
    }
    return instance;
}

FpsCalculateManager::FpsCalculateManager()
{
    count = -1;
}

void FpsCalculateManager::UpdateFps()
{
    if (count < 0)
    {
        time.start();
    }

    ++count;

    int intervalTime = time.elapsed();
    if (intervalTime > 1000)
    {
        fps = count * 1000.0 / intervalTime;
        count = 0;
        time.restart();
        emit sglUpdateFps(fps);
    }
}
