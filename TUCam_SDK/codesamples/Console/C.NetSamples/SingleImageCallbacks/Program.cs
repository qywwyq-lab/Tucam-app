using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;

namespace SingleImageCallbacks
{
    class Program
    {
        public static TUCAM_OPEN m_opCam;
        public static TUCAM_RAWIMG_HEADER m_frameHeader;
        public static TUCAM_FRAME m_frame;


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
                Console.WriteLine("Open the camera failure\r\n");

                goto EXIT_ERROR;
            }

            Console.WriteLine("Open the camera success\r\n");

            // 3.Register the callback function that will be called by tucam when new raw frame arrives
            TUCamera.TUCAM_Buf_DataCallBack(m_opCam.hIdxTUCam, OnCallbackNewFrame, (IntPtr)GCHandle.Alloc(m_opCam));

            // 4.Start capture
            m_frame.pBuffer = IntPtr.Zero;
            m_frame.ucFormatGet = (int)TUFRM_FORMATS.TUFRM_FMT_USUAl;
            m_frame.uiRsdSize = 1;
            StartCapture(m_opCam, ref m_frame);

            // 5.Loop acquiring 10 images
            for (int i = 0; i < 1; i++)
            {
                // If necessary, we can wait here for the frames after image processing to be read out
                TUCamera.TUCAM_Buf_WaitForFrame(m_opCam.hIdxTUCam, ref m_frame);
            }

            // 6.Stop capture
            StopCapture(m_opCam);

            // 7.Colse the camera
            TUCamera.TUCAM_Dev_Close(m_opCam.hIdxTUCam);

            Console.WriteLine("Close the camera success\r\n");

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

        static void StartCapture(TUCAM_OPEN opCam, ref TUCAM_FRAME frame)      {


            // Allocate frame memory assuming
            TUCamera.TUCAM_Buf_Alloc(opCam.hIdxTUCam, ref frame);
            TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE);
        }

        static void StopCapture(TUCAM_OPEN opCam)
        {
                TUCamera.TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
                TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
                TUCamera.TUCAM_Buf_Release(opCam.hIdxTUCam);
        }

        static int s_frameCounter = 0;

        // This is the function registered as callback function and TUCam will call it
        // when new frame arrives
        static void OnCallbackNewFrame(IntPtr contex)
        {
            Console.WriteLine("Frame {0} has been arrived\n", ++s_frameCounter);

            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Buf_GetData(m_opCam.hIdxTUCam, ref m_frameHeader))
            {
                Console.WriteLine("Frame info: index-{0}, imageSize-{1}, width-{2}, height-{3}\n", m_frameHeader.uiIndex, m_frameHeader.uiImgSize, m_frameHeader.usWidth, m_frameHeader.usHeight);

                byte[] image = new byte[m_frameHeader.uiImgSize];
                Marshal.Copy(m_frameHeader.pImgData, image, 0, (int)m_frameHeader.uiImgSize);

            }
        }
    }   
}
