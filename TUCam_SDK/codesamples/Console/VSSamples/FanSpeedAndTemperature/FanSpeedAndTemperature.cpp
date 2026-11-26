/*
 * This sample application demonstrates sensor temperature scanning and changing 
 * of fan speed and temperature set point
 */

#include <mutex>
#include <atomic>
#include <chrono>
#include <thread>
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

    printf("Connected %d camera\n", itApi.uiCamCount);

    if (0 == itApi.uiCamCount)
    {
        return TUCAMRET_NO_CAMERA;
    }

    return TUCAMRET_SUCCESS;
}

// The thread body monitoring sensor temperature.
// It takes a reference to main's local variables for aborting thread and a
// synchronization lock that will block access to camera and standard output
// while interacting with main thread.
void TemperatureThread(const TUCAM_OPEN &opCam, std::atomic<bool> &abortFlag, std::mutex &lock)
{
    while (!abortFlag)
    {
        // The interval time of reading sensor temperature
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        if (!lock.try_lock())
            continue;

        // Get the current temperature value
        double temperature = 0.0;
        if (TUCAMRET_SUCCESS != TUCAM_Prop_GetValue(opCam.hIdxTUCam, TUIDP_TEMPERATURE, &temperature))
        {
            printf("Cannot support get sensor temperature\n");
            break;
        }

        printf("Current sensor temperature is %.1f ¡æ\n", temperature);

        lock.unlock();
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
        printf("Open the camera failure\n");

        goto EXIT_ERROR;
    }

    printf("Open the camera success\n");

    {
        std::atomic<bool> abortFlag(false);
        std::mutex lock;

        // 4.Start the thread that shows current temperature
        std::thread tempThread(TemperatureThread, std::ref(opCam), std::ref(abortFlag), std::ref(lock));

        std::this_thread::sleep_for(std::chrono::milliseconds(5000));

        // 5.Get the zero value of temperature
        TUCAM_VALUE_INFO valInfo;
        valInfo.nID = TUIDI_ZEROTEMPERATURE_VALUE;
        TUCAM_Dev_GetInfo(opCam.hIdxTUCam, &valInfo);
        int tempZero = valInfo.nValue;

        // 6.Set new temperature setpoint -10 ¡æ 
        TUCAM_PROP_ATTR tempAttr;
        tempAttr.nIdxChn = 0;
        tempAttr.idProp = TUIDP_TEMPERATURE;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(opCam.hIdxTUCam, &tempAttr))
        {
            // If tempAttr.dbValMax value is 100, the accuracy is 1
            // If tempAttr.dbValMax value is 1000, the accuracy is 0.1
            if (1000 == tempAttr.dbValMax)
            {
                int tempNew = tempZero - 100;
                TUCAM_Prop_SetValue(opCam.hIdxTUCam, TUIDP_TEMPERATURE, tempNew);

                printf("Temperature setpoint set to %.2f ¡æ\n", (tempNew - tempZero) / 10.0);
            }
            else
            {
                int tempNew = tempZero - 10;
                TUCAM_Prop_SetValue(opCam.hIdxTUCam, TUIDP_TEMPERATURE, tempNew);

                printf("Temperature setpoint set to %d ¡æ\n", (tempNew - tempZero));
            }
        }

        // 7.Get the fan speed range and traverse the values
        TUCAM_CAPA_ATTR fanAttr;
        fanAttr.idCapa = TUIDC_FAN_GEAR;
        if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(opCam.hIdxTUCam, &fanAttr))
        {
            char text[64] = { 0 };
            TUCAM_VALUE_TEXT fanText;
            fanText.nID = TUIDC_FAN_GEAR;
            fanText.nTextSize = 64;
            fanText.pText = &text[0];

            for (int i = fanAttr.nValMin; i < fanAttr.nValMax; i++)
            {
                // Set new fan speed
                TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_FAN_GEAR, i);
                fanText.dbValue = i;
                TUCAM_Capa_GetValueText(opCam.hIdxTUCam, &fanText);
                printf("Fan speed set to: %s\n", fanText.pText);

                std::this_thread::sleep_for(std::chrono::milliseconds(5000));
            }

            // Set new fan speed
            TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_FAN_GEAR, fanAttr.nValDft);

            fanText.dbValue = fanAttr.nValDft;
            TUCAM_Capa_GetValueText(opCam.hIdxTUCam, &fanText);
            printf("Fan speed set to default: %s\n", fanText.pText);
        }

        // 8.Quit the temperature thread
        abortFlag = true;
        tempThread.join();
    }


    // 9.Colse the camera
    TUCAM_Dev_Close(opCam.hIdxTUCam);

    printf("Close the camera success\r\n");

EXIT_ERROR:

    // 8.Uninit the sdk api
    TUCAM_Api_Uninit();

    printf("Press any key to exit...\r\n");
    _getch();

    return 0;
}