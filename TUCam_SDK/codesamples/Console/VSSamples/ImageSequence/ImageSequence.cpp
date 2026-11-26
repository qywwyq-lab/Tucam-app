/*
* This sample application demonstrates acquisition of image sequence use custom buffers
*/

#include <conio.h>
#include <stdio.h>

#include <vector>
#include <memory>
#include "../sdk/inc/TUCamApi.h"

#ifdef _WIN64
#pragma comment(lib, "../sdk/lib/x64/TUCam.lib")
#else
#pragma comment(lib, "../sdk/lib/x86/TUCam.lib")
#endif

using Buffer = std::unique_ptr<uint8_t[]>;
using Buffers = std::vector<Buffer>;

// Allocate some custom buffers
int AllocCustomBuffers(Buffers &buffers, TUCAM_FRAME &frame, int numBuffers)
{
    buffers.clear();

    // Need to create memory size for single frame data
    int bufferSize = frame.usHeader + frame.uiImgSize + frame.uiHstSize;

    for (int i = 0; i < numBuffers; ++i)
    {
        auto buffer = std::make_unique<uint8_t[]>(bufferSize);

        // init header info
        memcpy(buffer.get(), &frame, sizeof(TUCAM_IMG_HEADER));

        PTUCAM_IMG_HEADER pImg = (PTUCAM_IMG_HEADER)(buffer.get());
        pImg->pImgData = buffer.get() + frame.usHeader;
        pImg->pImgHist = (unsigned int*)(buffer.get() + frame.usHeader + frame.uiImgSize);

        buffers.emplace_back(std::move(buffer));
    }

    return bufferSize;
}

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

int AllocCaptureBuffers(const TUCAM_OPEN &opCam, TUCAM_FRAME &frame, Buffers &buffers, int numBuffers)
{
    frame.pBuffer = 0;
    frame.ucFormatGet = TUFRM_FMT_USUAl;
    frame.uiRsdSize = 1;

    // Allocate frame memory assuming
    TUCAM_Buf_Alloc(opCam.hIdxTUCam, &frame);

    // Allocate some custom buffers
    int bufferSize = AllocCustomBuffers(buffers, frame, numBuffers);

    return bufferSize;
}

void StopCapture(const TUCAM_OPEN &opCam)
{
    TUCAM_Buf_AbortWait(opCam.hIdxTUCam);
    TUCAM_Cap_Stop(opCam.hIdxTUCam);
    TUCAM_Buf_Release(opCam.hIdxTUCam);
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

    int frameNumbers = 10;

    {
        // 3.Allocate capture buffers
        Buffers buffers;
        TUCAM_FRAME frame;
        int bufferSize = AllocCaptureBuffers(opCam, frame, buffers, frameNumbers);

        // 4.Start caputre
        TUCAM_Cap_Start(opCam.hIdxTUCam, TUCCM_SEQUENCE);

        // 5.Loop acquiring 10 images
        frameNumbers = (int)buffers.size();

        int bufferIndex = 0;
        for (size_t i = 0; i < frameNumbers; i++)
        {
            if (bufferIndex < frameNumbers)
            {
                // use custom buffer
                // after called TUCAM_Buf_Alloc
                TUCAM_Buf_Attach(opCam.hIdxTUCam, buffers.at(bufferIndex).get(), bufferSize);
                bufferIndex++;
            }
            else
            {
                // restore internal buffer
                // before called TUCAM_Buf_Release
                TUCAM_Buf_Detach(opCam.hIdxTUCam);
            }

            // Wait here for the frames
            TUCAM_Buf_WaitForFrame(opCam.hIdxTUCam, &frame);
        }

        // 6.Display 10 image info
        for (int i = 0; i < frameNumbers; i++)
        {
            PTUCAM_FRAME info = (PTUCAM_FRAME)buffers.at(i).get();
            printf("Frame info: address-0x%p, index-%d, width-%d, height-%d, image size-%d\n", info, i, info->usWidth, info->usHeight, info->uiImgSize);
        }
        
        // restore internal buffer
        // before called TUCAM_Buf_Release
        TUCAM_Buf_Detach(opCam.hIdxTUCam);

        // 7.Stop capture
        StopCapture(opCam);

        // 8.Destroy custom buffes
        buffers.clear();
    }

    // 9.Colse the camera
    TUCAM_Dev_Close(opCam.hIdxTUCam);

    printf("Close the camera success\r\n");

EXIT_ERROR:

    // 10.Uninit the sdk api
    TUCAM_Api_Uninit();

    printf("Press any key to exit...\r\n");
    _getch();

    return 0;
}