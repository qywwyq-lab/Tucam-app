/*
 * This sample application demonstrates acquisition of single frames with 
 * callback notification in a loop which collects many frames.
 */

#include <conio.h>
#include <stdio.h>
#include "../sdk/inc/TUCamApi.h"

#ifdef _WIN64
#pragma comment(lib, "../sdk/lib/x64/TUCam.lib")
#else
#pragma comment(lib, "../sdk/lib/x86/TUCam.lib")
#endif

TUCAMRET InitApi(TUCAM_INIT &itApi)
{
    // Get the current directory
    itApi.uiCamCount = 0;
    itApi.pstrConfigPath = "./";

    TUCAM_Api_Init(&itApi);

    printf("Connected %d camera\r\n", itApi.uiCamCount);

    if (0 == itApi.uiCamCount)
    {
        return TUCAMRET_NO_CAMERA;
    }

    return TUCAMRET_SUCCESS;
}

void StartCapture(const TUCAM_OPEN &opCam, TUCAM_FRAME &frame)
{
    frame.pBuffer = 0;
    frame.ucFormatGet = TUFRM_FMT_USUAl;
    frame.uiRsdSize = 1;

    // Allocate frame memory assuming
    TUCAM_Buf_Alloc(opCam.hIdxTUCam, &frame);
    TUCAM_Cap_Start(opCam.hIdxTUCam, TUCCM_SEQUENCE);
}

void StopCapture(const TUCAM_OPEN &opCam)
{
    TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
    TUCAM_Cap_Stop(opCam.hIdxTUCam);
    TUCAM_Buf_Release(opCam.hIdxTUCam);
}

static int s_frameCounter = 0;

// This is the function registered as callback function and TUCam will call it
// when new frame arrives
static void OnCallbackNewFrame(void *contex)
{
    printf("Frame %d has been arrived\n", ++s_frameCounter);

    TUCAM_OPEN *opCam = (TUCAM_OPEN *)contex;

    TUCAM_RAWIMG_HEADER frame;
    if (TUCAMRET_SUCCESS == TUCAM_Buf_GetData(opCam->hIdxTUCam, &frame))
    {
        printf("Frame info: index-%d, imageSize-%d, width-%d, height-%d\n", frame.uiIndex, frame.uiImgSize, frame.usWidth, frame.usHeight);
    }
}

int main(int argc, char* argv[])
{
    // 1.Init the sdk api
    TUCAM_INIT itApi;
    if (TUCAMRET_SUCCESS != InitApi(itApi))
    {
        goto EXIT_ERROR;
    }

    // 2.Open the first camera
    TUCAM_OPEN opCam;
    opCam.uiIdxOpen = 0; 
    if (TUCAMRET_SUCCESS != TUCAM_Dev_Open(&opCam))
    {
        printf("Open the camera failure\r\n");

        goto EXIT_ERROR;
    }

    printf("Open the camera success\r\n");

    // 3.Register the callback function that will be called by tucam when new raw frame arrives
    TUCAM_Buf_DataCallBack(opCam.hIdxTUCam, OnCallbackNewFrame, &opCam);

    // 4.Start capture
    TUCAM_FRAME frame;
    StartCapture(opCam, frame);

    // 5.Loop acquiring 10 images
    for (size_t i = 0; i < 10; i++)
    {
        // If necessary, we can wait here for the frames after image processing to be read out
        TUCAM_Buf_WaitForFrame(opCam.hIdxTUCam, &frame);
    }

    // 6.Stop capture
    StopCapture(opCam);

    // 7.Colse the camera
    TUCAM_Dev_Close(opCam.hIdxTUCam);

    printf("Close the camera success\r\n");

EXIT_ERROR:

    // 8.Uninit the sdk api
    TUCAM_Api_Uninit();

    printf("Press any key to exit...\r\n");
    _getch();

    return 0;
}