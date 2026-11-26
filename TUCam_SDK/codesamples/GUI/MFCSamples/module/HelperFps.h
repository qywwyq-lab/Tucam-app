#pragma once

#include <chrono>
using TimeClock = std::chrono::time_point<std::chrono::steady_clock>;

class CHelperFps
{
public:
    CHelperFps();
    ~CHelperFps();

    void Reset();
    void UpdateFrameRate(bool isFrameValid = true);

    inline double GetFps() { return m_fps; }

protected:

    int m_grabNums;         // the count of grab frame numbers
    double m_fps;           // the fps of frame grabing
    
    TimeClock m_lastTime;   // the last clock time
};
