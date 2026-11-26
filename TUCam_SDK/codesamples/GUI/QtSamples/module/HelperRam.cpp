#include "HelperRam.h"


#include <windows.h>
//#include <algorithm>
#include <QtGlobal>
#include <sysinfoapi.h>

CHelperRam::CHelperRam()
{
}

CHelperRam::~CHelperRam()
{
    
}

size_t CHelperRam::GetTotalRamMB()
{
    MEMORYSTATUSEX status;
    status.dwLength = sizeof(status);
    GlobalMemoryStatusEx(&status);

    // Right shift by 20 bytes converts bytes to megabytes
    return (size_t)(status.ullTotalPhys >> 20);
}

size_t CHelperRam::GetAvailRamMB()
{
    MEMORYSTATUSEX status;
    status.dwLength = sizeof(status);
    GlobalMemoryStatusEx(&status);

#ifndef _WIN64
    UINT64 uiMemFree = (UINT64)(status.ullAvailPhys * 0.7f);
    uiMemFree = min(uiMemFree, 1073741824);

    // Right shift by 20 bytes converts bytes to megabytes
    return (size_t)(uiMemFree >> 20);
#else
    // Right shift by 20 bytes converts bytes to megabytes
    return (size_t)(status.ullAvailPhys >> 20);
#endif
}

size_t CHelperRam::GetFrames(const size_t &totalBytes, const size_t &frameBytes)
{
    const size_t frameCount = (0 == frameBytes) ? 0 : totalBytes / frameBytes;

    return frameCount;
}

size_t CHelperRam::GetNeedRamBytes(const size_t &frameBytes, const int &frames)
{
    return (frameBytes * frames);
}

size_t CHelperRam::GetToBeSavedFramesMax(const size_t &frameBytes, const size_t &keepRam /*= 0*/)
{
    static const size_t totalRamMB = GetTotalRamMB();
    const size_t availRamMB = GetAvailRamMB();

    /* We allow allocation of memory up to bigger value from these:
    - 80% of total RAM
    - whole available RAM reduced by 2048MB (former 1GB limit seemed to
    activate Windows swapping and caused huge performance glitches) */

#ifndef _WIN64
    const size_t dontTouchRamMB = 128;
#else
    const size_t dontTouchRamMB = qMin(size_t(totalRamMB * (100 - 80) / 100), size_t(2048));
#endif

    const size_t maxFreeRamMB = (availRamMB >= dontTouchRamMB) ? availRamMB - dontTouchRamMB : 0;
    
    // Left shift by 20 bits "converts" megabytes to bytes
    const size_t maxFreeRamBytes = (maxFreeRamMB << 20) - keepRam;
    const size_t maxNewFrameCount = (0 == frameBytes) ? 0 : maxFreeRamBytes / frameBytes;

    return maxNewFrameCount;
}
