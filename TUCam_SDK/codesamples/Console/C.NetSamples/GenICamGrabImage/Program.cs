using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;
using System.Runtime.InteropServices;
using System.Threading;

namespace GenICamGrabImage
{
    class Program
    {
        static TUCAM_OPEN m_opCam;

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

            // 1. Init the sdk api
            TUCAM_INIT itApi;
            itApi.uiCamCount = 0;            
            itApi.pstrConfigPath = Marshal.StringToHGlobalAnsi(System.Environment.CurrentDirectory);    // Configure the save file path of camera parameters
            ret = TUCamera.TUCAM_Api_Init(ref itApi);

            Console.WriteLine("Connected {0} camera.\n", itApi.uiCamCount);
            if (ret != TUCAMRET.TUCAMRET_SUCCESS || 0 == itApi.uiCamCount)
            {
                return;
            }

            // 2. Open the first camera 
            TUCAM_OPEN opCam;
            opCam.uiIdxOpen = 0;
            opCam.hIdxTUCam = IntPtr.Zero;
            ret = TUCamera.TUCAM_Dev_Open(ref opCam);

            do
            {
                if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                {
                    Console.WriteLine("Open the first camera failure\r\n");
                    break;
                }
                m_opCam = opCam;
                // 3. Read the camera informations
                {
                    int size = 128;
                    IntPtr text = Marshal.AllocHGlobal(size);

                    // 3.1. Read the camera model
                    TUCAM_ELEMENT nodeModel = new TUCAM_ELEMENT();
                    nodeModel.pName = Marshal.StringToHGlobalAnsi("DeviceModelName");
                    nodeModel.pTransfer = text;
                    ret = TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeModel);
                    if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                    {
                        break;
                    }
                    Console.WriteLine("Open the {0} camera success.\n", nodeModel.pTransfer);

                    // 3.2. Read the SN
                    TUCAM_ELEMENT nodeSN = new TUCAM_ELEMENT();
                    nodeSN.pName = Marshal.StringToHGlobalAnsi("DeviceSerialNumber");
                    nodeSN.pTransfer = text;
                    ret = TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeSN);
                    if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                    {
                        break;
                    }
                    Console.WriteLine("The SN is: {0}.\n", nodeSN.pTransfer);

                    // 3.3. Read the firmware version
                    TUCAM_ELEMENT nodeVersion = new TUCAM_ELEMENT();
                    nodeVersion.pName = Marshal.StringToHGlobalAnsi("DeviceVersion");
                    nodeVersion.pTransfer = text;
                    ret = TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeVersion);
                    if (ret != TUCAMRET.TUCAMRET_SUCCESS)
                    {
                        break;
                    }
                    Console.WriteLine("The firmware version is: {0}.\n", nodeVersion.pTransfer);
                }

                // 4. Set the parameters
                // The value can see the camera's features document
                {
                    // 4.1. Set the bining (If supported)
                    /*
                    TUCAM_ELEMENT nodeBinning;
                    nodeBinning.pName = "BinningSelector";
                    TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeBinning);
                    nodeBinning.nVal = 0;
                    TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeBinning);
                    */

                    // 4.2. Set the ROI
                    TUCAM_ELEMENT nodeOffsetX = new TUCAM_ELEMENT();
                    nodeOffsetX.pName = Marshal.StringToHGlobalAnsi("OffsetX");
                    nodeOffsetX.uValue.t1.nVal = 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeOffsetX);

                    TUCAM_ELEMENT nodeOffsetY = new TUCAM_ELEMENT();
                    nodeOffsetY.pName = Marshal.StringToHGlobalAnsi("OffsetY");
                    nodeOffsetY.uValue.t1.nVal = 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeOffsetY);

                    TUCAM_ELEMENT nodeWidth = new TUCAM_ELEMENT();
                    nodeWidth.pName = Marshal.StringToHGlobalAnsi("Width");
                    nodeWidth.uValue.t1.nVal = 100;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeWidth);

                    TUCAM_ELEMENT nodeHeight = new TUCAM_ELEMENT();
                    nodeHeight.pName = Marshal.StringToHGlobalAnsi("Height");
                    nodeHeight.uValue.t1.nVal = 100;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeHeight);          

                    // 4.3. Set the gain mode (If supported)
                    /*
                    TUCAM_ELEMENT nodeGainMode;
                    nodeGainMode.pName = "GainMode";
                    TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeGainMode);
                    nodeGainMode.nVal = 0;
                    TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeGainMode);
                    */

                    // 4.4 Set the exposure time(milliseconds)
                    TUCAM_ELEMENT nodeExposureTime = new TUCAM_ELEMENT();
                    nodeExposureTime.pName = Marshal.StringToHGlobalAnsi("ExposureTime");
                    nodeExposureTime.uValue.t1.nVal = 1000;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeExposureTime);

                    // 4.5 Set the frame rate (If supported)
                    TUCAM_ELEMENT nodeFrameRate = new TUCAM_ELEMENT();
                    nodeFrameRate.pName = Marshal.StringToHGlobalAnsi("AcquisitionFrameRate");
                    nodeFrameRate.uValue.t2.dbVal = 10.0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeFrameRate);
                }

                // 5. Set trigger mode
                // The value can see the camera's features document
                TUCAM_ELEMENT nodeTriggerMode = new TUCAM_ELEMENT();
                {
                    // Specifie the activation mode of the trigger
                    nodeTriggerMode.pName = Marshal.StringToHGlobalAnsi("TriggerMode");
                    nodeTriggerMode.uValue.t1.nVal = 0;       // Free running
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeTriggerMode);

                    // The number of images output by a single trigger signal
                    TUCAM_ELEMENT nodeTriggerMultipleImages = new TUCAM_ELEMENT();
                    nodeTriggerMultipleImages.pName = Marshal.StringToHGlobalAnsi("TriggerMultipleImages");
                    nodeTriggerMultipleImages.uValue.t1.nVal = 1;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeTriggerMultipleImages);

                    // Specifies the delay in us to apply after the trigger reception before activating it
                    TUCAM_ELEMENT nodeTriggerInputDelay = new TUCAM_ELEMENT();
                    nodeTriggerInputDelay.pName = Marshal.StringToHGlobalAnsi("TriggerInputDelay");
                    TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeTriggerInputDelay);
                    nodeTriggerInputDelay.uValue.t1.nVal = 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeTriggerInputDelay);
            
                    // Specifies the activation polarity of the trigger
                    TUCAM_ELEMENT nodeTriggerInputEdge = new TUCAM_ELEMENT();
                    nodeTriggerInputEdge.pName = Marshal.StringToHGlobalAnsi("TriggerInputEdge");
                    TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeTriggerInputEdge);
                    nodeTriggerInputEdge.uValue.t1.nVal = 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeTriggerInputEdge);

                    // Set the operation mode of the Exposure
                    TUCAM_ELEMENT nodeTriggerExposureType = new TUCAM_ELEMENT();
                    nodeTriggerExposureType.pName = Marshal.StringToHGlobalAnsi("TriggerExposureType");
                    TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref nodeTriggerExposureType);
                    nodeTriggerExposureType.uValue.t1.nVal = 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref nodeTriggerExposureType);
                }

                // 6. Set the frames of the underlying data buffer
                TUCAM_TRIGGER_ATTR triggerAttr = new TUCAM_TRIGGER_ATTR();
                triggerAttr.nBufFrames = 4;
                TUCamera.TUCAM_Cap_SetTrigger(opCam.hIdxTUCam, triggerAttr);

                // 7. Grab image - Shared frame memory allocation
                // Allocate frame memory once for both methods
                TUCAM_FRAME frame = new TUCAM_FRAME();
                frame.pBuffer = IntPtr.Zero;
                frame.ucFormatGet = (byte)TUFRM_FORMATS.TUFRM_FMT_USUAl;
                frame.uiRsdSize = 1;
                TUCamera.TUCAM_Buf_Alloc(opCam.hIdxTUCam, ref frame);

                // 7.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
                // This method uses active call, can use threads, contains post-processing of some images
                {
                    Console.WriteLine("\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===");
                    
                    // 7.1.1 Start acquire the images
                    TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (uint)nodeTriggerMode.uValue.t1.nVal);

                    // 7.1.2 Loop acquiring 10 images using WaitForFrame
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

                    // 7.1.3 Stop acquire the images
                    TUCamera.TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
                    TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
                }

                // 7.2 Grab image - Method 2: Using Callback function (Passive call)
                // This method uses passive call, the data is closer to the underlying Raw data, 
                // generally used for high-speed data acquisition (Currently only supports monochrome cameras)
                {
                    Console.WriteLine("\n=== Method 2: Callback function (Passive call) ===");
                    
                    // 7.2.1 Register the callback function that will be called by tucam when new raw frame arrives
                    TUCamera.TUCAM_Buf_DataCallBack(opCam.hIdxTUCam, OnCallbackNewFrame, (IntPtr)GCHandle.Alloc(opCam));

                    // 7.2.2 Start acquire the images
                    TUCamera.TUCAM_Cap_Start(opCam.hIdxTUCam, (uint)nodeTriggerMode.uValue.t1.nVal);

                    // 7.2.3 Wait for callback images to be acquired
                    // In callback mode, we just need to wait enough time for the callback function to be called
                    // The callback function will be automatically triggered when new frames arrive
                    Thread.Sleep(500); // Wait 500ms for frames to be acquired via callback

                    // 7.2.4 Stop acquire the images
                    TUCamera.TUCAM_Cap_Stop(opCam.hIdxTUCam);
                }

                // 7.3 Release the shared frame memory
                TUCamera.TUCAM_Buf_Release(opCam.hIdxTUCam);
            } while (false);

            // 8. Close the camera
            TUCamera.TUCAM_Dev_Close(opCam.hIdxTUCam);

            // 9 .Uninit the sdk api
            TUCamera.TUCAM_Api_Uninit();

            Console.WriteLine("Press any key to exit...\n");
            Console.ReadKey();
        }
    }
}
