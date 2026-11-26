#include "framecountcalculatemanager.h"
#include "globalsubjectapi.h"

FrameCountCalculateManager *FrameCountCalculateManager::instance = NULL;

FrameCountCalculateManager *FrameCountCalculateManager::GetInstance()
{
    if (NULL == instance)
    {
        instance = new FrameCountCalculateManager;
    }
    return instance;
}

FrameCountCalculateManager::FrameCountCalculateManager()
{
    framecount = 0;
}

void FrameCountCalculateManager::ResetFrameCount()
{
    framecount = 0;
}

void FrameCountCalculateManager::UpdateFrameCount()
{
    ++framecount;
}
