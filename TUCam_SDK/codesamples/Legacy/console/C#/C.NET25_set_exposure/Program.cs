using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TUCAMAPI;
using System.Runtime.InteropServices;
using System.Threading;

namespace C.NET25_set_exposure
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
        static void ShowAverageGray()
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
                        CalculateAverageGray(m_frame);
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
        static void CalculateAverageGray(TUCAM_FRAME frame)
        {
            if (frame.ucChannels == 1)
            {
                CalculateMonoAverageGray(frame);
            }
            else
            {
                CalculateColorAverageGray(frame);
            }
        }


        /* ch:计算黑白图片平均灰度值 | en:Calculate mono image average gray */
        static void CalculateMonoAverageGray(TUCAM_FRAME frame)
        {
            double sum = 0;
            double average = 0;
            double size = frame.usWidth * frame.usWidth;

            for (int i = 0; i < size; i++)
            {
                if (frame.ucElemBytes == 1)
                {
                    uint value = (uint)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i);
                    sum += value;
                }
                else
                {
                    uint value = (uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 2);
                    sum += value;
                }
            }
            average = sum / size;
            Console.WriteLine("Grab the frame average is {0}", average);

        }


        /*计算彩色图片平均灰度值 | Calculate color image average gray */
        static void CalculateColorAverageGray(TUCAM_FRAME frame)
        {
            double sum = 0;
            double average = 0;
            double size = frame.usWidth * frame.usHeight;

            for (int i = 0; i < size; i++)
            {
                if (frame.ucElemBytes == 1)
                {
                    double value = ((uint)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3)) * 0.114
                                    + ((uint)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3 + 1)) * 0.587
                                    + ((uint)Marshal.ReadByte(frame.pBuffer, frame.usHeader + i * 3 + 2)) * 0.299;
                    sum += value;
                }
                else
                {
                    double value = ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6)) * 0.114
                                   + ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6 + 2)) * 0.587
                                   + ((uint)Marshal.ReadInt16(frame.pBuffer, frame.usHeader + i * 6 + 4)) * 0.299;
                    sum += value;
                }
            }
            average = sum / size;
            Console.WriteLine("Grab the frame average is {0}", average);

        }


        /*ch:设置自动曝光 | en:Set auto exposure*/
        static void SetAutoExposure()
        {
            Console.WriteLine("Set auto exposure");

            TUCamAPI.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, 1);
            Thread.Sleep(2000);

            ShowAverageGray();
        }

        /*ch:设置曝光时间 | en:Set exposure time*/
        static void SetExposure(uint millSecond)
        {
            TUCamAPI.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, 0);
            TUCamAPI.TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_EXPOSURETM, millSecond, 0);
            Console.WriteLine("\r\nSet exposure :{0}ms", millSecond);
            ShowAverageGray();
        }

        static void Main(string[] args)
        {
            if (TUCAMRET.TUCAMRET_SUCCESS == InitApi())
            {
                if (TUCAMRET.TUCAMRET_SUCCESS == OpenCamera(0))
                {
                    Console.WriteLine("Open the camera success");

                    Console.WriteLine();
                    SetAutoExposure();

                    //ch:设置10ms曝光时间 |en：Set 10ms exposure time
                    SetExposure(10);

                    //ch:设置20ms曝光时间 |en：Set 20ms exposure time
                    SetExposure(20);

                    //ch:设置30ms曝光时间 |en：Set 30ms exposure time
                    SetExposure(30);
                    Console.WriteLine();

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
