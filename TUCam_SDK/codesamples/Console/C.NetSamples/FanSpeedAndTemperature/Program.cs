using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using TUCAMERA;

namespace FanSpeedAndTemperature
{

    class Program
    {
        public static TUCAM_OPEN m_opCam;
        public static TUCAM_RAWIMG_HEADER m_frameHeader;
        public static TUCAM_FRAME m_frame;
        static bool m_abortFlag = false;
        static Mutex m_mutex = new Mutex();

        static void Main(string[] args)
        {
            // 1.Init the sdk api
            TUCAM_INIT itApi;
            itApi.uiCamCount = 0;
            itApi.pstrConfigPath = Marshal.StringToHGlobalAuto(Environment.CurrentDirectory);
            if (TUCAMRET.TUCAMRET_SUCCESS != InitApi(ref itApi))
            {
                goto EXIT_ERROR;
            }

            // 2.Open the first camera
            m_opCam.uiIdxOpen = 0;
            m_opCam.hIdxTUCam = IntPtr.Zero;
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Dev_Open(ref m_opCam))
            {
                Console.WriteLine("Open the camera failure\n");

                goto EXIT_ERROR;
            }

            Console.WriteLine("Open the camera success\n");

            {
                

                // 4.Start the thread that shows current temperature                
                Thread tempThread = new Thread(new ThreadStart(TemperatureThread));

                Thread.Sleep(5000);

                // 5.Get the zero value of temperature
                TUCAM_VALUE_INFO valInfo;
                valInfo.nID = (int)TUCAM_IDINFO.TUIDI_ZEROTEMPERATURE_VALUE;
                valInfo.pText = IntPtr.Zero;
                valInfo.nTextSize = 0;
                valInfo.nValue = 0;
                TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo);
                int tempZero = valInfo.nValue;

                // 6.Set new temperature setpoint -10 ℃ 
                TUCAM_PROP_ATTR tempAttr;
                tempAttr.nIdxChn = 0;
                tempAttr.idProp = (int)TUCAM_IDPROP.TUIDP_TEMPERATURE;
                tempAttr.dbValDft = 0;
                tempAttr.dbValMin = 0;
                tempAttr.dbValMax = 0;
                tempAttr.dbValStep = 0;
                if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, ref tempAttr))
                {
                    // If tempAttr.dbValMax value is 100, the accuracy is 1
                    // If tempAttr.dbValMax value is 1000, the accuracy is 0.1
                    if (1000 == tempAttr.dbValMax)
                    {
                        int tempNew = tempZero - 100;
                        TUCamera.TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_TEMPERATURE, tempNew);
                        Console.WriteLine("Temperature setpoint set to {0:2f} ℃\n", (tempNew - tempZero) / 10.0);
                    }
                    else
                    {
                        int tempNew = tempZero - 10;
                        TUCamera.TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_TEMPERATURE, tempNew);
                        Console.WriteLine("Temperature setpoint set to {0} ℃\n", (tempNew - tempZero));
                    }
                }

                // 7.Get the fan speed range and traverse the values
                TUCAM_CAPA_ATTR fanAttr;
                fanAttr.idCapa = (int)TUCAM_IDCAPA.TUIDC_FAN_GEAR;
                fanAttr.nValDft = 0;
                fanAttr.nValMin = 0;
                fanAttr.nValMax = 0;
                fanAttr.nValStep = 0;
                if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref fanAttr))
                {
                    TUCAM_VALUE_TEXT fanText;
                    fanText.nID = (int)TUCAM_IDCAPA.TUIDC_FAN_GEAR;
                    fanText.nTextSize = 64;
                    string strp = "000000000000000000000000000000000000000000000000000000000000";
                    fanText.pText = Marshal.StringToHGlobalAnsi(strp);

                    for (int i = fanAttr.nValMin; i < fanAttr.nValMax; i++)
                    {
                        // Set new fan speed
                        TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_FAN_GEAR, i);
                        fanText.dbValue = i;
                       
                        TUCamera.TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, ref fanText);
                        Console.WriteLine("Fan speed set to:{0}\n", Marshal.PtrToStringAnsi(fanText.pText));

                        Thread.Sleep(5000);
                    }

                    // Set new fan speed
                    TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_FAN_GEAR, fanAttr.nValDft);

                    fanText.dbValue = fanAttr.nValDft;
                    TUCamera.TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, ref fanText);
                    Console.WriteLine("Fan speed set to default: {0}\n", Marshal.PtrToStringAnsi(fanText.pText));
                }

                // 8.Quit the temperature thread
                m_abortFlag = true;
                tempThread.Abort();
            }


            // 9.Colse the camera
            TUCamera.TUCAM_Dev_Close(m_opCam.hIdxTUCam);

            Console.WriteLine("Close the camera success\r\n");
            Console.WriteLine("Press any key to exit...\r\n");
            Console.ReadKey();

        EXIT_ERROR:

            // 8.Uninit the sdk api
            TUCamera.TUCAM_Api_Uninit();
            Console.WriteLine("Press any key to exit...\r\n");
            Console.ReadKey();
        }

        static TUCAMRET InitApi(ref TUCAM_INIT itApi)
        {
            TUCamera.TUCAM_Api_Init(ref itApi);

            Console.WriteLine("Connected {0} camera\r\n", itApi.uiCamCount);

            if (0 == itApi.uiCamCount)
            {
                return TUCAMRET.TUCAMRET_NO_CAMERA;
            }

            return TUCAMRET.TUCAMRET_SUCCESS;
        }

        //// The thread body monitoring sensor temperature.
        //// It takes a reference to main's local variables for aborting thread and a
        //// synchronization lock that will block access to camera and standard output
        //// while interacting with main thread.
        static void TemperatureThread()
        {
            while (!m_abortFlag)
            {
                // The interval time of reading sensor temperature
                Thread.Sleep(1000);

                if (!m_mutex.WaitOne())
                        continue;

                // Get the current temperature value
                double temperature = 0.0;
                if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_TEMPERATURE, ref temperature))
                {
                    Console.WriteLine("Cannot support get sensor temperature\n");
                    break;
                }

                Console.WriteLine("Current sensor temperature is {0:1f} ℃\n", temperature);
                m_mutex.ReleaseMutex();
            }
        }
    }
}
