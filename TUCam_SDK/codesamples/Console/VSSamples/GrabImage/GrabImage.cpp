/*
* Note:Before getting started, Tucsen recommends reading the  "Programmer's Guide" topic
* in the TUCam C++ API documentation delivered with tucam.
* This sample application demonstrates grab image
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
            // 3.1. Read the camera model
            TUCAM_VALUE_INFO infoModel;
            infoModel.nID = static_cast<INT32>(TUIDI_CAMERA_MODEL);
            ret = TUCAM_Dev_GetInfo(opCam.hIdxTUCam, &infoModel);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }
            printf("Open the %s camera success.\n", infoModel.pText);

            // 3.2. Read the SN
            char infoSN[TUSN_SIZE] = { 0 };
            TUCAM_REG_RW regRW;
            regRW.nRegType = TUREG_SN;
            regRW.pBuf = &infoSN[0];
            regRW.nBufSize = TUSN_SIZE;
            ret = TUCAM_Reg_Read(opCam.hIdxTUCam, regRW);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }
            printf("The SN is: %s.\n", regRW.pBuf);

            // 3.3. Read the firmware version
            TUCAM_VALUE_INFO infoVersion;
            infoVersion.nID = static_cast<INT32>(TUIDI_VERSION_FRMW);
            ret = TUCAM_Dev_GetInfo(opCam.hIdxTUCam, &infoVersion);
            if (ret != TUCAMRET_SUCCESS)
            {
                break;
            }

            char version[64] = { 0 };
            sprintf_s(version, 64, "%x", infoVersion.nValue);
            printf("The firmware version is: %s.\n", (0 == infoVersion.nValue ? infoVersion.pText : version));
        }

        // 4. Set the parameters
        // The value can see the camera's Capabilities&Properties document
        {
            // 4.1. Set the resoltuion
            TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_RESOLUTION, 0);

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
            TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_IMGMODESELECT, 0);

            // 4.4.2. Set the global gian
            TUCAM_Prop_SetValue(opCam.hIdxTUCam, TUIDP_GLOBALGAIN, 0);

            // 4.5 Set the exposure time(milliseconds),must take off the auto exposure
            TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_ATEXPOSURE, 0);
            TUCAM_Prop_SetValue(opCam.hIdxTUCam, TUIDP_EXPOSURETM, 100.0);

            // 4.6 Set the frame rate (If supported)
            // TUCAM_Prop_SetValue(opCam.hIdxTUCam, TUIDP_FRAME_RATE, 10.0);
        }

        // 5. Set the trigger mode
        TUCAM_TRIGGER_ATTR triggerAttr;
        {
            TUCAM_Cap_GetTrigger(opCam.hIdxTUCam, &triggerAttr);
            triggerAttr.nTgrMode = static_cast<INT32>(TUCCM_SEQUENCE);  // This value is free running mode, if you want to set standard trigger mode, you can set TUCCM_TRIGGER_STANDARD
            triggerAttr.nFrames = 1;                                    // One trigger signal outputs multiple frames of data, default is one (If support, you can set other value)
            triggerAttr.nDelayTm = 0;                                   // How long is the delay in outputting after receiving the trigger signal(milliseconds)
            triggerAttr.nExpMode = static_cast<INT32>(TUCTE_EXPTM);     // Trigger exposure mode(exposure or width)
            triggerAttr.nEdgeMode = static_cast<INT32>(TUCTD_RISING);   // Trigger signal to activate edge(rising or failing)
            triggerAttr.nBufFrames = 4;                                 // The frames of the underlying data buffer
            TUCAM_Cap_SetTrigger(opCam.hIdxTUCam, triggerAttr);
        }

        // 6. Grab image - Shared frame memory allocation
        // Allocate frame memory once for both methods
        TUCAM_FRAME frame;
        frame.pBuffer = NULL;
        frame.ucFormatGet = TUFRM_FMT_USUAl;
        frame.uiRsdSize = 1;
        TUCAM_Buf_Alloc(opCam.hIdxTUCam, &frame);

        // 6.1 Grab image - Method 1: Using TUCAM_Buf_WaitForFrame (Active call)
        // This method uses active call, can use threads, contains post-processing of some images
        {
            printf("\n=== Method 1: TUCAM_Buf_WaitForFrame (Active call) ===\n");
            
            // 6.1.1 Start acquire the images
            TUCAM_Cap_Start(opCam.hIdxTUCam, triggerAttr.nTgrMode);

            // 6.1.2 Loop acquiring 10 images using WaitForFrame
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

            // 6.1.3 Stop acquire the images
            TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
            TUCAM_Cap_Stop(opCam.hIdxTUCam);
        }

        // 6.2 Grab image - Method 2: Using Callback function (Passive call)
        // This method uses passive call, the data is closer to the underlying Raw data, 
        // generally used for high-speed data acquisition (Currently only supports monochrome cameras)
        {
            printf("\n=== Method 2: Callback function (Passive call) ===\n");
            
            // 6.2.1 Register the callback function that will be called by tucam when new raw frame arrives
            TUCAM_Buf_DataCallBack(opCam.hIdxTUCam, OnCallbackNewFrame, &opCam);

            // 6.2.2 Start acquire the images
            TUCAM_Cap_Start(opCam.hIdxTUCam, triggerAttr.nTgrMode);

            // 6.2.3 Wait for callback images to be acquired
            // In callback mode, we just need to wait enough time for the callback function to be called
            // The callback function will be automatically triggered when new frames arrive
    
            Sleep(500); // Wait 500ms for frames to be acquired via callback

            // 6.2.4 Stop acquire the images
            TUCAM_Cap_Stop(opCam.hIdxTUCam);
        }

        // 6.3 Release the shared frame memory
        TUCAM_Buf_Release(opCam.hIdxTUCam);
    } while (0);

    // 7. Close the camera
    TUCAM_Dev_Close(opCam.hIdxTUCam);

    // 8 .Uninit the sdk api
    TUCAM_Api_Uninit();

    printf("Press any key to exit...\n");
    _getch();

    return 0;
}

