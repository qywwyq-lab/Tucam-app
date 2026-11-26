//#include "stdafx.h"
#include "HelperFps.h"

CHelperFps::CHelperFps()
    : m_fps(0.0)
    , m_grabNums(0)
{
    m_tmfps.start();
}

CHelperFps::~CHelperFps()
{
    
}

void CHelperFps::Reset()
{
    m_fps = 0.0;
    m_grabNums = 0;
    m_tmfps.restart();
}

void CHelperFps::UpdateFrameRate(bool isFrameValid /*= true*/)
{
    m_grabNums = (isFrameValid ? ++m_grabNums : m_grabNums);

    m_mlInterval = m_tmfps.elapsed();
    if (m_mlInterval >= 1)
    {
        m_fps = m_grabNums * 1000.0 / m_mlInterval;
        m_tmfps.restart();
        m_grabNums = 0;
    }
}
