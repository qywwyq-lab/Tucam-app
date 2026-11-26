#include "usbcameramanager.h"

#include <cstdio>

USBCameraManager::USBCameraManager(HDTUCAM cameraHandle) : CameraInterfaceManager(cameraHandle)
{

}

char *USBCameraManager::GetFirmwareVersion()
{
    int version = GetIntInfo(TUIDI_VERSION_FRMW);
    if (version != 0)
    {        
        char *str = new char[100];
        sprintf(str, "%08x", version);
        return str;
    }

    return GetStringInfo(TUIDI_VERSION_FRMW);
}

char *USBCameraManager::GetSN()
{
    char *sn = new char[TUSN_SIZE];
    memset(sn, 0, TUSN_SIZE);
    if (ReadRegister(TUREG_SN, sn, TUSN_SIZE))
        return sn;
    else
        return (char *)"";
}

void USBCameraManager::GetResolutionList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_RESOLUTION);
}

int USBCameraManager::GetResolution()
{
    return GetCapaValue(TUIDC_RESOLUTION);
}

void USBCameraManager::SetResolution(int index)
{
    SetCapaValue(TUIDC_RESOLUTION, index);
}

int USBCameraManager::GetWidth(int resolution)
{
    int value = 0;
    if (resolution < 0)
    {
        resolution = GetResolution();
    }

    value = GetImageWidth(resolution);
    if (0 != value)
        return value;

    return GetIntInfo(TUIDI_CURRENT_WIDTH, resolution);
}

int USBCameraManager::GetHeight(int resolution)
{
    int value = 0;
    if (resolution < 0)
    {
        resolution = GetResolution();
    }

    value = GetImageHeight(resolution);
    if (0 != value)
        return value;

    return GetIntInfo(TUIDI_CURRENT_HEIGHT, resolution);
}

int USBCameraManager::GetImageHeight(int resolution)
{
    int width  = 0;
    int height = 0;

    GetImageSize(width, height, resolution);

    return height;
}

int USBCameraManager::GetImageWidth(int resolution)
{
    int width  = 0;
    int height = 0;

    GetImageSize(width, height, resolution);

    return width;
}

void USBCameraManager::GetImageSize(int &width, int &height, int resolution)
{
    vector<char *> list;

    width = 0;
    height= 0;

    GetResolutionList(list);

    char *chr = list[resolution];

    for(int i = 0; i < strlen(chr); i++)
    {
        if (0 == width)
        {
            while (chr[i]>='0' && chr[i]<='9')
            {
                width = width * 10 + chr[i]-'0';
                i++;
            }
        }

        if (0 == height)
        {
            while (chr[i]>='0' && chr[i]<='9')
            {
                height = height * 10 + chr[i]-'0';
                i++;
            }
        }
    }
}

bool USBCameraManager::IsNewDepthEnum()
{
    if (!IsSupportBitOfDepth())
        return false;

    int minv, maxv;
    GetCapaRange(TUIDC_BITOFDEPTH, minv, maxv);
    if (minv < 8)
    {
        return true;
    }
    return false;
}

bool USBCameraManager::IsSupportImageMode()
{
    return IsSupportCapa(TUIDC_IMGMODESELECT);
}

void USBCameraManager::GetImageModeList(vector<char *> &list)
{
    list.clear();
    GetCapaTextList(list, TUIDC_IMGMODESELECT);
}

int USBCameraManager::GetImageMode()
{    
    return GetCapaValue(TUIDC_IMGMODESELECT);
}

void USBCameraManager::SetImageMode(int index)
{
    SetCapaValue(TUIDC_IMGMODESELECT, index);
}

void USBCameraManager::GetShutterList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_SHUTTER);
}

int USBCameraManager::GetBitOfDepthCount()
{
    if (!IsSupportBitOfDepth())
    {
        return 0;
    }

    int minv, maxv, cnt;
    GetCapaRange(TUIDC_BITOFDEPTH, minv, maxv);
    if (IsNewDepthEnum())
    {
        cnt = maxv - minv + 1;
        return cnt;
    }
    return (maxv == minv) ? 1 : 2;
}

void USBCameraManager::GetBitOfDepthList(vector<char *> &list)
{
    list.clear();

    if (!IsSupportBitOfDepth())
        return;

    if (IsNewDepthEnum())
    {
        GetCapaTextList(list, TUIDC_BITOFDEPTH);
        return;
    }

    int minv, maxv;
    GetCapaRange(TUIDC_BITOFDEPTH, minv, maxv);

    list.clear();
    char *text = new char[10];
    sprintf(text, "%dbit", minv);
    list.push_back(text);
    if (minv != maxv)
    {
        text = new char[10];
        sprintf(text, "%dbit", maxv);
        list.push_back(text);
    }
}

void USBCameraManager::SetBitOfDepth(int value)
{
    if (IsNewDepthEnum())
    {
        SetCapaValue(TUIDC_BITOFDEPTH, value);
        return;
    }

    if (value < 8)
    {
        value = (value == 0) ? 8 : 16;
    }
    SetCapaValue(TUIDC_BITOFDEPTH, value);
}

int USBCameraManager::GetBitOfDepth()
{
    return GetIntInfo(TUIDI_VALID_FRAMEBIT);
}

int USBCameraManager::GetBitOfDepthIndex()
{
    if (IsNewDepthEnum())
    {
        return GetCapaValue(TUIDC_BITOFDEPTH);
    }

    if (GetBitOfDepthCount() == 1)
    {
        return 0;
    }    
    return GetCapaValue(TUIDC_BITOFDEPTH) != 8;
}

void USBCameraManager::GetGainRange(double &minVal, double &maxVal)
{
    GetPropRange(TUIDP_GLOBALGAIN, minVal, maxVal);
}

double USBCameraManager::GetGain()
{
    return GetPropValue(TUIDP_GLOBALGAIN);
}

int USBCameraManager::GetGlobalGainCount()
{
    double minValue, maxValue;
    GetGlobalGainRange(minValue, maxValue);
    return maxValue - minValue + 1;
}

void USBCameraManager::SetGain(double value)
{
    SetPropValue(TUIDP_GLOBALGAIN, value);
}

double USBCameraManager::GetExposureTime()
{
    return GetPropValue(TUIDP_EXPOSURETM);
}

void USBCameraManager::SetExposureTime(double value)
{
    SetPropValue(TUIDP_EXPOSURETM, value);
}

double USBCameraManager::GetTemperature()
{
    return GetPropValue(TUIDP_TEMPERATURE);
}

bool USBCameraManager::GetDPC()
{
    return GetCapaValue(TUIDC_ENABLEDENOISE);
}

void USBCameraManager::SetDPC(bool value)
{
    SetCapaValue(TUIDC_ENABLEDENOISE, value);
}

bool USBCameraManager::IsPRNUOn()
{
    return 0x0E == GetCapaValue(TUIDC_IMGPROENBALE);
}

void USBCameraManager::SetPRNU(bool value)
{
    if (value)
    {
        SetCapaValue(TUIDC_IMGPROENBALE, 0x0E);
    }
    else
    {
        SetCapaValue(TUIDC_IMGPROENBALE, 0x0A);
    }
}

void USBCameraManager::SetDSNU(bool value)
{
    if (GetGlobalGainCount() != 6)
    {
        return;
    }
    int globalGain = GetGlobalGain();
    if (value && globalGain > 2)
    {
        SetGlobalGain(globalGain - 3);
    }
    else if (!value && globalGain < 3)
    {
        SetGlobalGain(globalGain + 3);
    }
}

void USBCameraManager::SetTriggerMode(int mode)
{
    TUCAM_TRIGGER_ATTR trigger;

    trigger.nTgrMode = mode;
    trigger.nExpMode = TUCTE_EXPTM;
    trigger.nEdgeMode = TUCTD_RISING;
    trigger.nFrames = 1;
    trigger.nDelayTm = 0;
    trigger.nBufFrames = 2;
    SetTrigger(trigger);
}
