/*
* Note:Before getting started, Tucsen recommends reading the  "Programmer's Guide" topic
* in the TUCam C++ API documentation delivered with tucam.
* This sample application demonstrates GenICam grab image
*/

#include <conio.h>
#include <stdio.h>
#include "../sdk/inc/TUCamApi.h"

#ifdef _WIN64
#pragma comment(lib, "../sdk/lib/x64/TUCam.lib")
#else
#pragma comment(lib, "../sdk/lib/x86/TUCam.lib")
#endif

// This is the function registered as callback function and TUCam will call it when new frame arrives
// Cannot perform time-consuming operations in callback functions
static void OnCallbackNewFrame(void *contex)
{
    TUCAM_OPEN *opCam = (TUCAM_OPEN *)contex;

    TUCAM_RAWIMG_HEADER frame;
    if (TUCAMRET_SUCCESS == TUCAM_Buf_GetData(opCam->hIdxTUCam, &frame))
    {
        printf("Frame info in callback: index-%d, timestamp-%.3f, imageSize-%d, width-%d, height-%d.\n", frame.uiIndex, frame.dblTimeStamp, frame.uiImgSize, frame.usWidth, frame.usHeight);
    }
}

int main()
{
    TUCAMRET ret = TUCAMRET_SUCCESS;

    // 1. Init the sdk api
    TUCAM_INIT itApi;
    itApi.uiCamCount = 0;            
    itApi.pstrConfigPath = "./";    // Configure the save file path of camera parameters
    ret = TUCAM_Api_Init(&itApi);
    printf("Connected %d camera.\n", itApi.uiCamCount);
    if (ret != TUCAMRET_SUCCESS || 0 == itApi.uiCamCount)
    {
        return 0;
    }

    // 2. Open the first camera 
    TUCAM_OPEN opCam;
    opCam.uiIdxOpen = 0;
    opCam.hIdxTUCam = NULL;
    ret = TUCAM_Dev_Open(&opCam);

    do
    {
        if (ret != TUCAMRET_SUCCESS)
        {
            printf("Open the first camera failure\r\n");
            break;
        }

        // 3. Read the camera informations
        {
            char text[128] = { 0 };

            // 3.1. Read the camera model
            TUCAM_ELEMENT nodeModel;
            nodeModel.pName = "DeviceModelName";
            nodeModel.pTransfer = (PCHAR)&text;
            ret = TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeModel);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }
            printf("Open the %s camera success.\n", nodeModel.pTransfer);

            // 3.2. Read the SN
            TUCAM_ELEMENT nodeSN;
            nodeSN.pName = "DeviceSerialNumber";
            nodeSN.pTransfer = (PCHAR)&text;
            ret = TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeSN);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }
            printf("The SN is: %s.\n", nodeSN.pTransfer);

            // 3.3. Read the firmware version
            TUCAM_ELEMENT nodeVersion;
            nodeVersion.pName = "DeviceVersion";
            nodeVersion.pTransfer = (PCHAR)&text;
            ret = TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeVersion);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }
            printf("The firmware version is: %s.\n", nodeVersion.pTransfer);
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
            TUCAM_ELEMENT nodeOffsetX;
            nodeOffsetX.pName = "OffsetX";
            nodeOffsetX.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeOffsetX);

            TUCAM_ELEMENT nodeOffsetY;
            nodeOffsetY.pName = "OffsetY";
            nodeOffsetY.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeOffsetY);

            TUCAM_ELEMENT nodeWidth;
            nodeWidth.pName = "Width";
            nodeWidth.nVal = 100;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeWidth);

            TUCAM_ELEMENT nodeHeight;
            nodeHeight.pName = "Height";
            nodeHeight.nVal = 100;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeHeight);          

            // 4.3. Set the gain mode (If supported)
            /*
            TUCAM_ELEMENT nodeGainMode;
            nodeGainMode.pName = "GainMode";
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeGainMode);
            nodeGainMode.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeGainMode);
            */

            // 4.4 Set the exposure time(milliseconds)
            TUCAM_ELEMENT nodeExposureTime;
            nodeExposureTime.pName = "ExposureTime";
            nodeExposureTime.nVal = 1000;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeExposureTime);

            // 4.5 Set the frame rate (If supported)
            TUCAM_ELEMENT nodeFrameRate;
            nodeFrameRate.pName = "AcquisitionFrameRate";
            nodeFrameRate.dbVal = 10.0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeFrameRate);
        }

        // 5. Set trigger mode
        // The value can see the camera's features document
        TUCAM_ELEMENT nodeTriggerMode;
        {
            // Specifie the activation mode of the trigger
            nodeTriggerMode.pName = "TriggerMode";
            nodeTriggerMode.nVal = 0;       // Free running
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeTriggerMode);

            // The number of images output by a single trigger signal
            TUCAM_ELEMENT nodeTriggerMultipleImages;
            nodeTriggerMultipleImages.pName = "TriggerMultipleImages";
            nodeTriggerMultipleImages.nVal = 1; 
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeTriggerMultipleImages);

            // Specifies the delay in us to apply after the trigger reception before activating it
            TUCAM_ELEMENT nodeTriggerInputDelay;
            nodeTriggerInputDelay.pName = "TriggerInputDelay";
            nodeTriggerInputDelay.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeTriggerInputDelay);
            
            // Specifies the activation polarity of the trigger
            TUCAM_ELEMENT nodeTriggerInputEdge;
            nodeTriggerInputEdge.pName = "TriggerInputEdge";
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeTriggerInputEdge);
            nodeTriggerInputEdge.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeTriggerInputEdge);

            // Set the operation mode of the Exposure
            TUCAM_ELEMENT nodeTriggerExposureType;
            nodeTriggerExposureType.pName = "TriggerExposureType";
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &nodeTriggerExposureType);
            nodeTriggerExposureType.nVal = 0;
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &nodeTriggerExposureType);
        }

        // 6. Set the frames of the underlying data buffer
        TUCAM_TRIGGER_ATTR triggerAttr;
        triggerAttr.nBufFrames = 4;
        TUCAM_Cap_SetTrigger(opCam.hIdxTUCam, triggerAttr);

        // 7. Grab image - Shared frame memory allocation
        // Allocate frame memory once for both methods
        TUCAM_FRAME frame;
        frame.pBuffer = NULL;
        frame.ucFormatGet = TUFRM_FMT_USUAl;
        frame.uiRsdSize = 1;
        TUCAM_Buf_Alloc(opCam.hIdxTUCam, &frame);

        // 7.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
        // This method uses active call, can use threads, contains post-processing of some images
        {
            printf("\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===\n");
            
            // 7.1.1 Start acquire the images
            TUCAM_Cap_Start(opCam.hIdxTUCam, static_cast<UINT32>(nodeTriggerMode.nVal));

            // 7.1.2 Loop acquiring 10 images using WaitForFrame
            for (size_t i = 0; i < 10; i++)
            {
                // Wait here for the frames after image processing to be read out
                // You can change the parameter time value, avoid timeout exit caused by long exposure time
                ret = TUCAM_Buf_WaitForFrame(opCam.hIdxTUCam, &frame/*, 0xFFFFFF*/);
                if (ret == TUCAMRET_SUCCESS)
                {
                    printf("Frame %zu info in WaitForFrame: imageSize-%d, width-%d, height-%d.\n", 
                           i + 1, frame.uiImgSize, frame.usWidth, frame.usHeight);
                }
                else
                {
                    printf("Called WaitForFrame failure:%X.\n", ret);
                }
            }

            // 7.1.3 Stop acquire the images
            TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
            TUCAM_Cap_Stop(opCam.hIdxTUCam);
        }

        // 7.2 Grab image - Method 2: Using Callback function (Passive call)
        // This method uses passive call, the data is closer to the underlying Raw data, 
        // generally used for high-speed data acquisition (Currently only supports monochrome cameras)
        {
            printf("\n=== Method 2: Callback function (Passive call) ===\n");
            
            // 7.2.1 Register the callback function that will be called by tucam when new raw frame arrives
            TUCAM_Buf_DataCallBack(opCam.hIdxTUCam, OnCallbackNewFrame, &opCam);

            // 7.2.2 Start acquire the images
            TUCAM_Cap_Start(opCam.hIdxTUCam, static_cast<UINT32>(nodeTriggerMode.nVal));

            // 7.2.3 Wait for callback images to be acquired
            // In callback mode, we just need to wait enough time for the callback function to be called
            // The callback function will be automatically triggered when new frames arrive
            Sleep(500); // Wait 500ms for frames to be acquired via callback

            // 7.2.4 Stop acquire the images
            TUCAM_Cap_Stop(opCam.hIdxTUCam);
        }

        // 7.3 Release the shared frame memory
        TUCAM_Buf_Release(opCam.hIdxTUCam);
    } while (0);

    // 8. Close the camera
    TUCAM_Dev_Close(opCam.hIdxTUCam);

    // 9 .Uninit the sdk api
    TUCAM_Api_Uninit();

    printf("Press any key to exit...\n");
    _getch();

    return 0;
}

