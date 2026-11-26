#ifndef GENICAMERAMAINMANAGER_H
#define GENICAMERAMAINMANAGER_H

#include "camerainterfacemanager.h"

class GigECameraManager : public CameraInterfaceManager
{
public:
    GigECameraManager(HDTUCAM cameraHandle);

    virtual bool IsColorCamera() { return GetGenPID(cameraHandle) & 0x0800; }

    virtual char *GetFirmwareVersion();
    virtual char *GetSN();

    virtual void GetElementList(vector<char *> &list,const char name[] );
    virtual int GetElementValue(const char name[]) ;
    virtual void SetElementValue(const char name[],int index) ;
    virtual char *GetElementString(const char name[]);

    virtual void SetChannelControl(const char name[],int value);

    virtual double GetElementdBValue(const char name[]);
    virtual void SetElementdBValue(const char name[],double index);

    virtual void GetResolutionList(vector<char *> &list);
    virtual int GetResolution();
    virtual void SetResolution(int index);

    virtual bool IsSupportImageMode() { return true; }
    virtual void GetImageModeList(vector<char *> &list);
    virtual int GetImageMode();
    virtual void SetImageMode(int index);

    virtual int GetBitOfDepth() { return GetIntInfo(TUIDI_VALID_FRAMEBIT); }
    //virtual void GetBitOfDepthList(vector<char *> &list);

    virtual bool IsPRNUOn();
    virtual void SetPRNU(bool value);
    virtual bool IsDSNUOn();
    virtual void SetDSNU(bool value);
    virtual void DSNUGenerateAll();
    virtual void DSNUSave();
    virtual void DSNULoad();

    virtual void PRNUGenerate();
    virtual void PRNUSave();
    virtual void PRNUFactorySave();
    virtual void PRNULoad();
    virtual int GetPRNUSelector();
     virtual void SetPRNUSelector(int value);

    virtual double GetGain();

    virtual double GetExposureTime();
    virtual void SetExposureTime(double value);    

    virtual double GetTemperature();

    virtual char *GetSensorModeString();
    virtual int GetSensorMode();
    virtual void SetSensorMode(int value);
    virtual char *GetImageSelectString();
    virtual int GetImageSelect();
    virtual void SetImageSelect(int value);
    virtual int GetGainMode();
    virtual void SetGainMode(int value);
    virtual char *GetPGAHighString();
    virtual int GetPGAHigh();
    virtual void SetPGAHigh(int value);
    virtual char *GetPGALowString();
    virtual int GetPGALow();
    virtual void SetPGALow(int value);

    virtual int GetSensorWidth();
    virtual int GetSensorHeight();

    virtual void GetGigeElementString(const char name[], char *value);

    virtual bool IsSupportGenicamCamera();
    virtual bool IsSupportGenicamCameralink();

    virtual int GetBinning();
    virtual char *GetBinString();
    virtual void SetBinning(int value);

    virtual char *GetBinningTypeString();
    virtual void SetBinningType(int gain);
    virtual int GetBinningType();

    virtual bool IsSupportCallBackRawImage();
    virtual void SetCallBackRawImageEnable(int value);
    virtual bool GetCallBackRawImageEnable();

    virtual int GetGenicamElementAttr(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML);
    virtual int GetGenicamElementNext(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML);
    virtual int GetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML);
    virtual int SetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML);
    virtual char *GetGenICamElementString(const char name[]);

    bool IsSupport(const char name[]);

protected:
    void GetGenICamElementList(const char name[], vector<char *> &list);
    qint64 GetGigeElementValue(const char name[], TUXML_DEVICE xml = TU_CAMERA_XML);
    void SetGigeElementValue(const char name[], qint64 value, TUELEM_TYPE type);
    void SetGigeElementValue(const char name[], qint64 value, TUXML_DEVICE xml = TU_CAMERA_XML);
    void SetGigeElementValue(const char name[]);
    double GetGigeElementDoubleValue(const char name[]);
    void SetGenICamElementDoubleValue(const char name[], double value);
    char *nodeName;

private:
    QMutex qMutex;
};

#endif // GENICAMERAMAINMANAGER_H
