#pragma once
#include <iostream>

class CHelperRam
{
public:
    CHelperRam();
    ~CHelperRam();

    size_t GetTotalRamMB();
    size_t GetAvailRamMB();

    size_t GetFrames(const size_t &totalBytes, const size_t &frameBytes);

    size_t GetNeedRamBytes(const size_t &frameBytes, const int &frames);
    size_t GetToBeSavedFramesMax(const size_t &frameBytes, const size_t &keepRam = 0);
};
