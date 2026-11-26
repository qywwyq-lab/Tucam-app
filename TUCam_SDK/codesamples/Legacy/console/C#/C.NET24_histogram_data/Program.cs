using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TUCAMAPI;
using System.Runtime.InteropServices;
using System.Threading;

namespace C.NET24_histogram_data
{
    class Program
    {
        public static TUCAM_INIT m_itApi;       // en:SDK API initialized object
        public static TUCAM_OPEN m_opCam;       // Open camera object
        public static TUCAM_FRAME m_frame;       // The frame object

        /* ch: 初始化相机接口 | en:Init the TUCAM API */
        static TUCAMRET InitApi()
        {
            /* Get the current directory */
            IntPtr strPath = Marshal.StringToHGlobalAnsi(System.Environment.CurrentDirectory);

            m_itApi.uiCamCount = 0;
            m_itApi.pstrConfigPath = strPath;

            TUCamAPI.TUCAM_Api_Init(ref m_itApi);

            Console.WriteLine("Connect {0} camera", m_itApi.uiCamCount);

            if (0 == m_itApi.uiCamCount)
            {
                return TUCAMRET.TUCAMRET_NO_CAMERA;
            }

            return TUCAMRET.TUCAMRET_SUCCESS;
        }


        /* ch:反初始化相机接口 | en:UnInit the TUCAM API */
        static TUCAMRET UnInitApi()
        {
            return TUCamAPI.TUCAM_Api_Uninit();
        }


        /*ch:通过索引打开相机 | en:Open the camera by index number */
        static TUCAMRET OpenCamera(uint uiIdx)
        {
            if (uiIdx >= m_itApi.uiCamCount)
            {
                return TUCAMRET.TUCAMRET_OUT_OF_RANGE;
            }

            m_opCam.uiIdxOpen = uiIdx;

            return TUCamAPI.TUCAM_Dev_Open(ref m_opCam);
        }


        /*ch:关闭相机 | en:Close the current camera */
        static TUCAMRET CloseCamera()
        {
            if (null != m_opCam.hIdxTUCam)
            {
                TUCamAPI.TUCAM_Dev_Close(m_opCam.hIdxTUCam);
            }

            Console.WriteLine("Close the camera success");

            return TUCAMRET.TUCAMRET_SUCCESS;
        }

        /* ch:打印平均灰度值 | en:Print frame average gray*/
        static void TestCalculateHistogramData()
        {
            int nTimes = 1;

            m_frame.pBuffer = IntPtr.Zero;
            m_frame.ucFormatGet = (byte)TUFRM_FORMATS.TUFRM_FMT_USUAl;
            m_frame.uiRsdSize = 1;

            TUCamAPI.TUCAM_Buf_Alloc(m_opCam.hIdxTUCam, ref m_frame);

            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamAPI.TUCAM_Cap_Start(m_opCam.hIdxTUCam, (uint)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE))
            {
                for (int i = 0; i < nTimes; ++i)
                {
                    if (TUCAMRET.TUCAMRET_SUCCESS == TUCamAPI.TUCAM_Buf_WaitForFrame(m_opCam.hIdxTUCam, ref m_frame))
                    {
                        Console.WriteLine("Grab the frame success, index number is {0}, width:{1}, height:{2}, channel:{3}, depth:{4}, image size:{5}", i, m_frame.usWidth, m_frame.usHeight, m_frame.ucChannels, (2 == m_frame.ucElemBytes) ? 16 : 8, m_frame.uiImgSize);
                        CalculateHistogramData(m_frame);
                    }
                    else
                    {
                        Console.WriteLine("Grab the frame failure, index number is {0}", i);
                    }
                }

                TUCamAPI.TUCAM_Buf_AbortWait(m_opCam.hIdxTUCam);
                TUCamAPI.TUCAM_Cap_Stop(m_opCam.hIdxTUCam);
            }

            TUCamAPI.TUCAM_Buf_Release(m_opCam.hIdxTUCam);
        }


        /*ch:计算帧平均灰度值 | en:Calculate frame average gray*/
        static void CalculateHistogramData(TUCAM_FRAME frame)
        {
            if (frame.ucChannels == 1)
            {
                CalculateMonoHistogramData(frame);
            }
            else
            {
                CalculateColorHistogramData(frame);
            }
        }


        /* ch:计算黑白图片直方图数据 | en:Calculate mono frame histogram data*/
        static void CalculateMonoHistogramData(TUCAM_FRAME frame)
        {
            double size = frame.usWidth * frame.usWidth;
            int count = 256; //8bit image

            if (frame.ucElemBytes == 2)
                count = 65536;//16bit image
            int[] histogramData = new int[count];

            for (int i = 0; i < size; i++)
            {
                if (frame.ucElemBytes == 1)
                {
                    int value = (int)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i);
                    histogramData.SetValue((int)histogramData.GetValue(value) + 1, value);
                    
                }
                else
                {
                    int value = (int)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 2);
                    histogramData.SetValue((int)histogramData.GetValue(value) + 1, value);
                    
                }
            }

            for (int i = 0; i < count; i++)
            {
                Console.WriteLine("gray:{0}, count:{1}", i, histogramData.GetValue(i));   
            }
        }


        /*计算彩色帧直方图数据 | Calculate color frame histogram data */
        static void CalculateColorHistogramData(TUCAM_FRAME frame)
        {
            double size = frame.usWidth * frame.usHeight;
            int count = 256;
            if (frame.ucElemBytes == 2)
                count = 65536;

            int[] histogram = new int[count];

            for (int i = 0; i < size; i++)
            {
                if (frame.ucElemBytes == 1)
                {
                    double value = ((int)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3)) * 0.114
                                    + ((int)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3 + 1)) * 0.587
                                    + ((int)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3 + 2)) * 0.299;

                    histogram.SetValue( (int)histogram.GetValue((int)value) + 1, (int)value);
                }
                else
                {
                    double value = ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6)) * 0.114
                                   + ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6 + 2)) * 0.587
                                   + ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6 + 4)) * 0.299;

                    histogram.SetValue((int)histogram.GetValue((int)value) + 1, (int)value);

                }
            }

            for (int i = 0; i < count; i++)
            {
                Console.WriteLine("gray :{0}, count:{1}", i, histogram.GetValue(i));
            }

        }



        static void Main(string[] args)
        {
            if (TUCAMRET.TUCAMRET_SUCCESS == InitApi())
            {
                if (TUCAMRET.TUCAMRET_SUCCESS == OpenCamera(0))
                {
                    Console.WriteLine("Open the camera success");

                    TestCalculateHistogramData();
                    CloseCamera();
                }
                else
                {
                    Console.WriteLine("Open the camera failure");
                }

                UnInitApi();
            }

            Console.WriteLine("Press any key to exit...");
            Console.ReadKey();
        }    
    }
}
