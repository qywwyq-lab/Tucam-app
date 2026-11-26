#ifndef USBCAMERAMAINMANAGER_H
#define USBCAMERAMAINMANAGER_H

#include "camerainterfacemanager.h"

class USBCameraManager : public CameraInterfaceManager
{
public:
    USBCameraManager(HDTUCAM cameraHandle);

    virtual char *GetFirmwareVersion();
    virtual char *GetSN();

    virtual void GetResolutionList(vector<char *> &list);
    virtual int GetResolution();
    virtual void SetResolution(int index);
    virtual int GetWidth(int resolution = -1);
    virtual int GetHeight(int resolution = -1);

    virtual bool IsSupportImageMode();
    virtual void GetImageModeList(vector<char *> &list);
    virtual int GetImageMode();
    virtual void SetImageMode(int index);

    bool IsSupportShutter() { return IsSupportCapa(TUIDC_SHUTTER); }
    virtual void GetShutterList(vector<char *> &list);
    virtual int GetShutter() { return GetCapaValue(TUIDC_SHUTTER); }
    virtual void SetShutter(int index) { SetCapaValue(TUIDC_SHUTTER, index); }

    virtual bool IsSupportBitOfDepth() { return IsSupportCapa(TUIDC_BITOFDEPTH); }
    virtual int GetBitOfDepthCount();
    virtual void GetBitOfDepthList(vector<char *> &list);
    virtual void GetBitOfDepthRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_BITOFDEPTH, minVal, maxVal); }
    virtual int GetBitOfDepth();
    virtual int GetBitOfDepthIndex();
    virtual void SetBitOfDepth(int value);
    virtual void SetDefaultBitOfDepth() { SetBitOfDepth(GetCapaDefaultValue(TUIDC_BITOFDEPTH)); }

    virtual void GetGainRange(double &minVal, double &maxVal);
    virtual double GetGain();
    virtual void SetGain(double value);
    virtual int GetGlobalGainCount();
    virtual double GetExposureTime();
    virtual void SetExposureTime(double value);

    virtual double GetTemperature();

    virtual bool IsSupportDSNU() { return IsSupportCapa(TUIDC_IMGPROENBALE); }
    virtual bool IsSupportDPC() { return IsSupportCapa(TUIDC_ENABLEDENOISE); }
    virtual bool GetDPC();
    virtual void SetDPC(bool value);
    virtual bool IsSupportPRNU() { return IsSupportCapa(TUIDC_IMGPROENBALE); }
    virtual bool IsPRNUOn();
    virtual void SetPRNU(bool value);
    virtual void SetDSNU(bool value);
    virtual void SetImageProcessOff() { SetCapaValue(TUIDC_IMGPROENBALE, 0x00); }
    virtual void SetImageProcessDSNU() { SetCapaValue(TUIDC_IMGPROENBALE, 0x0A); }
    virtual void SetImageProcessPRNU() { SetCapaValue(TUIDC_IMGPROENBALE, 0x0E); }

    virtual void SetTriggerMode(int mode);

private:

    int GetImageHeight(int resolution = -1);
    int GetImageWidth(int resolution = -1);
    void GetImageSize(int &width, int &height, int resolution);
    bool IsNewDepthEnum();

};

#endif // USBCAMERAMAINMANAGER_H
