using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;

namespace ImageSequence
{
    class Program
    {
        static TUCAM_FRAME m_frame;
        static TUCAM_FRAME s_frame;

        static void Main(string[] args)
        {
            //1.Init the sdk api
            TUCAM_INIT itApi;
            itApi.uiCamCount = 0;
            itApi.pstrConfigPath = Marshal.StringToHGlobalAuto(Environment.CurrentDirectory);
            if (TUCAMRET.TUCAMRET_SUCCESS != InitApi(ref itApi))
            {
                goto EXIT_ERROR;
            }

            // 2.Open the first camera
            TUCAM_OPEN opCam;
            opCam.uiIdxOpen = 0;
            opCam.hIdxTUCam = IntPtr.Zero;
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Dev_Open(ref opCam))
            {
                Console.WriteLine("Open the camera failure\r\n");
                goto EXIT_ERROR;
            }
            Console.WriteLine("Open the camera success\r\n");

            int frameNumbers = 10;
            // 3.Allocate capture buffers
            List<IntPtr> buffers = new List<IntPtr>();
            m_frame.pBuffer = IntPtr.Zero;
            m_frame.ucFormatGet = (int)TUFRM_FORMATS.TUFRM_FMT_USUAl;
            m_frame.uiRsdSize = 1;

            int bufferSize = AllocCaptureBuffers(opCam, ref m_frame, ref buffers, frameNumbers);

            // 4.Start caputre
            TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE);

            // 5.Loop acquiring 10 images
            frameNumbers = (int)buffers.Count();

            int bufferIndex = 0;
            for (int i = 0; i < frameNumbers; i++)
            {
                if (bufferIndex < frameNumbers)
                {
                    // use custom buffer
                    // after called TUCAM_Buf_Alloc
                    TUCAMRET ret = TUCamera.TUCAM_Buf_Attach(opCam.hIdxTUCam, buffers[bufferIndex], (uint)bufferSize);
                    Console.WriteLine("buffer attach ret {0:X}", ret);
                    bufferIndex++;
                }
                else
                {
                    // restore internal buffer
                    // before called TUCAM_Buf_Release
                    TUCamera.TUCAM_Buf_Detach(opCam.hIdxTUCam);
                }

                // Wait here for the frames
                TUCamera.TUCAM_Buf_WaitForFrame(opCam.hIdxTUCam, ref m_frame);
            }

            // 6.Display 10 image info
            for (int i = 0; i < frameNumbers; i++)
            {
                try
                {
                    var temp = Marshal.PtrToStructure(buffers[i], typeof(TUCAM_FRAME));
                    TUCAM_FRAME frame = (TUCAM_FRAME)temp;
                    Console.WriteLine("Frame info: address-{0:p}, index-{1:d}, width-{2:d}, height-{3:d}, image size-{4:d}\n", frame, i, frame.usWidth, frame.usHeight, frame.uiImgSize);
                }
                catch (Exception)
                {

                    throw;
                }
            }

            // restore internal buffer
            // before called TUCAM_Buf_Release
            TUCamera.TUCAM_Buf_Detach(opCam.hIdxTUCam);

            // 7.Stop capture
            StopCapture(opCam);


            // 8.Destroy custom buffes
            buffers.Clear();


            // 9.Colse the camera
            TUCamera.TUCAM_Dev_Close(opCam.hIdxTUCam);
            Console.WriteLine("Close the camera success\r\n");

        EXIT_ERROR:
            TUCamera.TUCAM_Api_Uninit();
            Console.WriteLine("Press any key to exit...\r\n");
            Console.ReadKey();
        }

        static TUCAMRET InitApi(ref TUCAM_INIT itApi)
        {
            // Get the current directory
            TUCamera.TUCAM_Api_Init(ref itApi);
            Console.WriteLine("Connected {0:d} camera\r\n", itApi.uiCamCount);

            if (0 == itApi.uiCamCount)
            {
                return TUCAMRET.TUCAMRET_NO_CAMERA;
            }

            return TUCAMRET.TUCAMRET_SUCCESS;
        }

        static void StopCapture(TUCAM_OPEN opCam)
        {
            TUCamera.TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
            TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
            TUCamera.TUCAM_Buf_Release(opCam.hIdxTUCam);
        }

        static int AllocCaptureBuffers(TUCAM_OPEN opCam, ref TUCAM_FRAME frame, ref List<IntPtr> buffers, int numBuffers)
        {
            // Allocate frame memory assuming
            TUCamera.TUCAM_Buf_Alloc(opCam.hIdxTUCam, ref frame);

            // Allocate some custom buffers
            int bufferSize = AllocCustomBuffers(ref buffers, frame, numBuffers);

            return bufferSize;
        }

        // Allocate some custom buffers
        static int AllocCustomBuffers(ref List<IntPtr> buffers, TUCAM_FRAME frame, int numBuffers)
        {
            buffers.Clear();

            // Need to create memory size for single frame data
            int bufferSize = (int)(frame.usHeader + frame.uiImgSize + frame.uiHstSize);
            for (int i = 0; i < numBuffers; ++i)
            {
                byte[] dest = new byte[bufferSize];
                IntPtr buffer = Marshal.AllocHGlobal(bufferSize);

                // init header info
                Marshal.Copy(frame.pBuffer, dest, 0, frame.usHeader);
                Marshal.Copy(dest, 0, buffer, frame.usHeader);                
                
                try
                {
                    TUCAM_IMG_HEADER pImg = (TUCAM_IMG_HEADER)Marshal.PtrToStructure(buffer, typeof(TUCAM_IMG_HEADER));
                    pImg.pImgData = buffer + frame.usHeader;
                    pImg.pImgHist = buffer + (int)frame.usHeader + (int)frame.uiImgSize;

                    Marshal.StructureToPtr(pImg, buffer, false);
                    buffers.Add(buffer);
                }
                catch (Exception)
                {

                    throw;
                }
            }

            return bufferSize;
        }

}
}
