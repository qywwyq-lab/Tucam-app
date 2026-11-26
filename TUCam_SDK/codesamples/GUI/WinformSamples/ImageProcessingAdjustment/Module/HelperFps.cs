using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ImageProcessingAdjustment.Module
{
    class HelperFps
    {
        int m_grabNums;         // the count of grab frame numbers
        double m_fps;           // the fps of frame grabing
        DateTime m_lastTime;    // the last clock time

        public double GetFps() { return m_fps; }

        public void Reset() 
        {
            m_fps = 0;
            m_grabNums = 0;
            m_lastTime = DateTime.Now;
        }

        public void UpdateFrameRate(bool isFrameValid = true)
        {
            m_grabNums = (isFrameValid ? ++m_grabNums : m_grabNums);
            DateTime now = DateTime.Now;
            TimeSpan span = now.Subtract(m_lastTime);

            if (span.Ticks > TimeSpan.TicksPerSecond)
            {
                m_fps = m_grabNums * 10000000.0 / span.Ticks;

                m_grabNums = 0;
                m_lastTime = DateTime.Now;
            }
        }
    }
}
