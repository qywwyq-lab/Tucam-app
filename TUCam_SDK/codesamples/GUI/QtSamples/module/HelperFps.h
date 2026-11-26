#pragma once

#include <QTime>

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

    unsigned long   m_mlInterval;
    QTime           m_tmfps;
};
