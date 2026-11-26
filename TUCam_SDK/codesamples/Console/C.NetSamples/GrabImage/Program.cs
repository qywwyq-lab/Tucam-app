using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;
using System.Runtime.InteropServices;
using System.Threading;

namespace GrabImage
{
    class Program
    {
        public static TUCAM_OPEN m_opCam;

        // This is the function registered as callback function and TUCam will call it when new frame arrives
        // Cannot perform time-consuming operations in callback functions
        static void OnCallbackNewFrame(IntPtr contex)
        {

            TUCAM_RAWIMG_HEADER frame = new TUCAM_RAWIMG_HEADER();

            TUCAMRET ret = TUCamera.TUCAM_Buf_GetData(m_opCam.hIdxTUCam, ref frame);
            if (TUCAMRET.TUCAMRET_SUCCESS == ret)
            {
                Console.WriteLine("Frame info in callback: index-{0}, timestamp-{1}, imageSize-{2}, width-{3}, height-{4}.\n", frame.uiIndex, frame.dblTimeStamp, frame.uiImgSize, frame.usWidth, frame.usHeight);
            }
            else
            {
                Console.WriteLine("callback get frame fail, error code:{0:X}", ret);
            }
        }

        static void Main(string[] args)
        {
            TUCAMRET ret = TUCAMRET.TUCAMRET_SUCCESS;
            // 1.Init the sdk api
            TUCAM_INIT itApi;
            itApi.uiCamCount = 0;
            itApi.pstrConfigPath = Marshal.StringToHGlobalAuto(Environment.CurrentDirectory);
            ret = TUCamera.TUCAM_Api_Init(ref itApi);
            Console.WriteLine("Connected {0} camera.", itApi.uiCamCount);
            if (TUCAMRET.TUCAMRET_SUCCESS != ret || 0 == itApi.uiCamCount)
            {
                return;
            }

            // 2.Open the first camera
            TUCAM_OPEN opCam = new TUCAM_OPEN();
            opCam.uiIdxOpen = 0;
            opCam.hIdxTUCam = IntPtr.Zero;
            ret = TUCamera.TUCAM_Dev_Open(ref opCam);


            do
            {

                if (TUCAMRET.TUCAMRET_SUCCESS != ret)
                {
                    Console.WriteLine("Open the camera failure\r\n");
                    break;
                }
                m_opCam = opCam;

                // 3. Read the camera informations
                // 3.1. Read the camera model
                TUCAM_VALUE_INFO infoModel = new TUCAM_VALUE_INFO();
                infoModel.nID = (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL;
                ret = TUCamera.TUCAM_Dev_GetInfo(opCam.hIdxTUCam, ref infoModel);
                if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                {
                    break;
                }
                Console.WriteLine("Open the {0} camera success.\n", Marshal.PtrToStringAnsi(infoModel.pText));

                
                // 3.2. Read the SN
                int snSize = 64;
                IntPtr infoSN = Marshal.AllocHGlobal(snSize);
                TUCAM_REG_RW regRW;
                regRW.nRegType = (int)TUREG_FORMATS.TUREG_SN;
                regRW.pBuf = infoSN;
                regRW.nBufSize = snSize;
                ret = TUCamera.TUCAM_Reg_Read(opCam.hIdxTUCam, regRW);
                if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                {
                    break;
                }
                Console.WriteLine("The SN is: {0}.\n", Marshal.PtrToStringAnsi(regRW.pBuf));

                
                // 3.3. Read the firmware version
                TUCAM_VALUE_INFO infoVersion = new TUCAM_VALUE_INFO();
                infoVersion.nID = (int)TUCAM_IDINFO.TUIDI_VERSION_FRMW;
                ret = TUCamera.TUCAM_Dev_GetInfo(opCam.hIdxTUCam, ref infoVersion);
                if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                {
                    break;
                }

                Console.WriteLine("The firmware version is: {0}.\n", (0 == infoVersion.nValue ? Marshal.PtrToStringAnsi(infoVersion.pText) : String.Format("{0:X}", infoVersion.nValue)));



                // 4. Set the parameters
                // The value can see the camera's Capabilities&Properties document
                {
                    // 4.1. Set the resoltuion
                    TUCamera.TUCAM_Capa_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_RESOLUTION, 0);

                    // 4.2. Set the bining (If supported)
                    // TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_BINNING_SUM, 0);

                    // 4.3. Set the ROI
                    /*
                    TUCAM_ROI_ATTR roi;
                    roi.bEnable = true;
                    roi.nHOffset = 0;
                    roi.nVOffset = 0;
                    roi.nWidth = 100;
                    roi.nHeight = 100;
                    TUCAM_Cap_SetROI(opCam.hIdxTUCam, roi);
                    */

                    // 4.4.1. Set the gain mode (If supported)
                    TUCamera.TUCAM_Capa_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_IMGMODESELECT, 0);

                    // 4.4.2. Set the global gian
                    TUCamera.TUCAM_Prop_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_GLOBALGAIN, 0);

                    // 4.5 Set the exposure time(milliseconds),must take off the auto exposure
                    TUCamera.TUCAM_Capa_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, 0);
                    TUCamera.TUCAM_Prop_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_EXPOSURETM, 100.0);

                    // 4.6 Set the frame rate (If supported)
                    // TUCamera.TUCAM_Prop_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_FRAME_RATE, 10.0);
                }


                // 5. Set the trigger mode
                TUCAM_TRIGGER_ATTR triggerAttr = new TUCAM_TRIGGER_ATTR();
                {
                    TUCamera.TUCAM_Cap_GetTrigger(opCam.hIdxTUCam, ref triggerAttr);
                    triggerAttr.nTgrMode =  (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE;  // This value is free running mode, if you want to set standard trigger mode, you can set TUCCM_TRIGGER_STANDARD
                    triggerAttr.nFrames = 1;                                          // One trigger signal outputs multiple frames of data, default is one (If support, you can set other value)
                    triggerAttr.nDelayTm = 0;                                         // How long is the delay in outputting after receiving the trigger signal(milliseconds)
                    triggerAttr.nExpMode = (int)TUCAM_TRIGGER_EXP.TUCTE_EXPTM;        // Trigger exposure mode(exposure or width)
                    triggerAttr.nEdgeMode = (int)TUCAM_TRIGGER_EDGE.TUCTD_RISING;     // Trigger signal to activate edge(rising or failing)
                    triggerAttr.nBufFrames = 4;                                       // The frames of the underlying data buffer
                    TUCamera.TUCAM_Cap_SetTrigger(opCam.hIdxTUCam, triggerAttr);
                }



                // 6. Grab image - Shared frame memory allocation
                // Allocate frame memory once for both methods
                TUCAM_FRAME frame = new TUCAM_FRAME();
                frame.pBuffer = IntPtr.Zero;
                frame.ucFormatGet = (int)TUFRM_FORMATS.TUFRM_FMT_USUAl;
                frame.uiRsdSize = 1;
                TUCamera.TUCAM_Buf_Alloc(opCam.hIdxTUCam, ref frame);

                // 6.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
                // This method uses active call, can use threads, contains post-processing of some images
                {
                    Console.WriteLine("\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===");
                    
                    // 6.1.1 Start acquire the images
                    TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (uint)triggerAttr.nTgrMode);

                    // 6.1.2 Loop acquiring 10 images using WaitForFrame
                    for (int i = 0; i < 10; i++)
                    {
                        // Wait here for the frames after image processing to be read out
                        // You can change the parameter time value, avoid timeout exit caused by long exposure time
                        ret = TUCamera.TUCAM_Buf_WaitForFrame(opCam.hIdxTUCam, ref frame/*, 0xFFFFFF*/);
                        if (ret == TUCAMRET.TUCAMRET_SUCCESS)
                        {
                            Console.WriteLine("Frame {0} info in WaitForFrame: imageSize-{1}, width-{2}, height-{3}.\n", 
                                           i + 1, frame.uiImgSize, frame.usWidth, frame.usHeight);
                        }
                        else
                        {
                            Console.WriteLine("Called WaitForFrame failure:{0:X}.\n", ret);
                        }
                    }

                    // 6.1.3 Stop acquire the images
                    TUCamera.TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
                    TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
                }

                // 6.2 Grab image - Method 2: Using Callback function (Passive call)
                // This method uses passive call, the data is closer to the underlying Raw data, 
                // generally used for high-speed data acquisition (Currently only supports monochrome cameras)
                {
                    Console.WriteLine("\n=== Method 2: Callback function (Passive call) ===");
                    
                    // 6.2.1 Register the callback function that will be called by tucam when new raw frame arrives
                    TUCamera.TUCAM_Buf_DataCallBack(opCam.hIdxTUCam, OnCallbackNewFrame, (IntPtr)GCHandle.Alloc(opCam));

                    // 6.2.2 Start acquire the images
                    TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (uint)triggerAttr.nTgrMode);

                    // 6.2.3 Wait for callback images to be acquired
                    // In callback mode, we just need to wait enough time for the callback function to be called
                    // The callback function will be automatically triggered when new frames arrive
                    Thread.Sleep(500); // Wait 500ms for frames to be acquired via callback

                    // 6.2.4 Stop acquire the images
                    TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
                }

                // 6.3 Release the shared frame memory
                TUCamera.TUCAM_Buf_Release(opCam.hIdxTUCam);

                Console.WriteLine("press any key to exit!");
                Console.ReadLine();


            } while (false);

        }
    }
}
