#include "stdafx.h"
#include "HelperFps.h"

CHelperFps::CHelperFps()
    : m_fps(0.0)
    , m_grabNums(0)
    , m_lastTime(std::chrono::high_resolution_clock::now())
{
}

CHelperFps::~CHelperFps()
{
    
}

void CHelperFps::Reset()
{
    m_fps = 0.0;
    m_grabNums = 0;
    m_lastTime = std::chrono::high_resolution_clock::now();
}

void CHelperFps::UpdateFrameRate(bool isFrameValid /*= true*/)
{
    m_grabNums = (isFrameValid ? ++m_grabNums : m_grabNums);

    auto nowTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(nowTime - m_lastTime);

    if (duration.count() > 1000)
    {
        m_fps = m_grabNums * 1000000.0 / duration.count();

        m_grabNums = 0;
        m_lastTime = std::chrono::high_resolution_clock::now();
    }
}