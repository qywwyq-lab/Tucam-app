using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Runtime.InteropServices;
using System.IO;
using TUCAMAPI;

namespace C.NET09_read_write_profiles
{
    class Program
    {
        public static TUCAM_INIT m_itApi;       // SDK API initialized object
        public static TUCAM_OPEN m_opCam;       // Open camera object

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

        /* Read/Write profiles */
        static void ReadWriteProfiles()
        {
            string strParam = string.Format("Parameter_A");
            IntPtr pParam = Marshal.StringToHGlobalAnsi(strParam);       /* Parameter name */

            //ch:保存相机的配置文件 | en:Save camera profiles
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamAPI.TUCAM_File_SaveProfiles(m_opCam.hIdxTUCam, pParam))
            {
                Console.WriteLine("Save {0} profile success", strParam);
            }
            else
            {
                Console.WriteLine("Save {0} profile failure", strParam);
            }

            // ch:加载相机的配置文件 | en:Load camera profiles
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamAPI.TUCAM_File_LoadProfiles(m_opCam.hIdxTUCam, pParam))
            {
                Console.WriteLine("Load {0} profile success", strParam);
            }
            else
            {
                Console.WriteLine("Load {0} profile failure", strParam);
            }
        }

        static void Main(string[] args)
        {
            if (TUCAMRET.TUCAMRET_SUCCESS == InitApi())
            {
                if (TUCAMRET.TUCAMRET_SUCCESS == OpenCamera(0))
                {
                    Console.WriteLine("Open the camera success");

                    Console.WriteLine();
                    ReadWriteProfiles();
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
