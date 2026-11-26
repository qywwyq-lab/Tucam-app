#ifndef CAMERAINTERFACEMANAGER_H
#define CAMERAINTERFACEMANAGER_H

#include "TUCamApi.h"
#include <QMutex>
#include <vector>
using namespace std;

class CameraInterfaceManager
{
public:
    static bool OpenCameraList(char *configPath);
    static void CloseCameraList();

    static void SetCurrentCamera(int index);
    static CameraInterfaceManager *GetInstance() { return instance; }
    HDTUCAM GetCameraHandle() { return cameraHandle; }

    static int GetCameraCount() { return cameraInterfaceManagerList.size(); }
    static void GetCameraNameList(vector<const char *> &list);
    static void GetCommunicationInterfaceIDList(vector<int> &list);
    char *GetCameraName() { return GetStringInfo(TUIDI_CAMERA_MODEL); }
    char *GetCameraName(int index) { return cameraInterfaceManagerList.at(index)->GetStringInfo(TUIDI_CAMERA_MODEL); }

    bool IsGigECamera() { return IsGigECamera(cameraHandle); }
    bool IsCXPCamera() { return IsCXPCamera(cameraHandle); }
    virtual bool IsColorCamera() { return GetPID() & 0x0800; }

    virtual int GetPID() { return GetIntInfo(TUIDI_PRODUCT); }
    int GetPID(int index) { return cameraInterfaceManagerList.at(index)->GetPID(); }
    int GetVID() { return GetIntInfo(TUIDI_VENDOR); }
    int GetVID(int index) { return cameraInterfaceManagerList.at(index)->GetVID(); }
    virtual int GetBCD() { return GetIntInfo(TUIDI_BCDDEVICE); }
    int GetBCD(int index) { return cameraInterfaceManagerList.at(index)->GetBCD(); }
    int GetUSBPortID() { return GetIntInfo(TUIDI_USB_PORT_ID); }
    int GetUSBPortID(int index) { return cameraInterfaceManagerList.at(index)->GetUSBPortID(); }

    int GetConnectStatus() { return GetIntInfo(TUIDI_CONNECTSTATUS); }
    int GetFirmwareVersionNumber() { return GetIntInfo(TUIDI_VERSION_FRMW); }
    char *GetSDKVersion() { return GetStringInfo(TUIDI_VERSION_API); }
    char *GetCommunicationInterface();
    int  GetCommunicationInterfaceID();
    virtual char *GetFirmwareVersion() = 0;
    virtual char *GetSN() = 0;
    char* GetSN(int index) { return cameraInterfaceManagerList.at(index)->GetSN(); }

    bool ReadRegister(int type, char *buf, int bufSize);

    virtual bool IsSupportResolution() { return IsSupportCapa(TUIDC_RESOLUTION); }
    virtual void GetResolutionList(vector<char *> &list) = 0;
    virtual void GetResolutionRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_RESOLUTION, minVal, maxVal); }
    virtual int GetResolution() { return GetCapaValue(TUIDC_RESOLUTION); }
    int GetMaxResolution() { return GetCapaMaxValue(TUIDC_RESOLUTION); }
    virtual char *GetResolutionString();
    virtual void SetResolution(int index) { SetCapaValue(TUIDC_RESOLUTION, index); }
    void SetDefaultResolution() { SetResolution(GetCapaDefaultValue(TUIDC_RESOLUTION)); }

    bool IsSupportBinning() { return IsSupportCapa(TUIDC_BINNING_SUM); }
    virtual void GetBinList(vector<char *> &list);
    virtual int GetBinning() { return GetCapaValue(TUIDC_BINNING_SUM); }
    virtual char *GetBinString();
    int GetMaxBinning() { return GetCapaMaxValue(TUIDC_BINNING_SUM); }
    virtual void SetBinning(int value) { SetCapaValue(TUIDC_BINNING_SUM, value); }
    void SetDefaultBinning() { SetBinning(GetCapaDefaultValue(TUIDC_BINNING_SUM)); }

    virtual bool IsSupportRollingScan() { return false; }
    virtual void GetRollingScanModeList(vector<char *> &list) {}
    virtual int GetRollingScanMode() { return 0; }
    virtual void SetRollingScanMode(int mode) {}
    virtual void UpdateLineTimeDelayRange() {}
    virtual void GetLineTimeDelayRange(int *minValue, int *maxValue) {}
    virtual int GetMinLineTimeDelay() { return 0; }
    virtual int GetMaxLineTimeDelay() { return 0; }
    virtual int GetStepLineTimeDelay() { return 0; }
    virtual int GetLineTimeDelay() { return 0; }
    virtual void SetLineTimeDelay(int value) {}
    virtual void UpdateSlitHeightRange() {}
    virtual int GetMinSlitHeight() { return 0; }
    virtual int GetMaxSlitHeight() { return 0; }
    virtual int GetStepSlitHeight() { return 0; }
    virtual int GetSlitHeight() { return 0; }
    virtual void SetSlitHeight(int value) {}
    virtual double GetLineIntervalTime() { return 0; }
    virtual void GetReadoutDirectionList(vector<char *> &list) {}
    virtual int GetReadoutDirection() { return 0; }
    virtual void SetReadoutDirection(int dir) {}
    virtual void GetReadoutDirectionResetList(vector<char *> &list) {}
    virtual int GetReadoutDirectionReset() { return 0; }
    virtual void SetReadoutDirectionReset(int value) {}
    virtual void SetDefaultRollingScanParameter() {}
    virtual int GetSlitHeightSingleStep(){ return 0; }

    virtual bool IsSupportImageMode() { return false; }
    virtual void GetImageModeList(vector<char *> &list) {}
    void GetImageModeRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_IMGMODESELECT, minVal, maxVal); }
    virtual int GetImageMode() { return 0; }
    virtual char *GetImageModeString();
    virtual void SetImageMode(int index) {}
    virtual void SetDefaultImageMode() { SetCapaValue(TUIDC_IMGMODESELECT, GetCapaDefaultValue(TUIDC_IMGMODESELECT)); }

    virtual bool IsSupportShutter() { return false; }
    virtual void GetShutterList(vector<char *> &list) {}
    virtual int GetShutter() { return 0; }
    virtual char *GetShutterString();
    virtual void SetShutter(int index) {}
    virtual void SetDefaultShutter() {SetCapaValue(TUIDC_SHUTTER, GetCapaDefaultValue(TUIDC_SHUTTER));}

    virtual bool IsSupportPixelFormat() { return false; }

    virtual void GetElementList(vector<char *> &list,const char name[] ) {}
    virtual int GetElementValue(const char name[]) { return 0; }
    virtual void SetElementValue(const char name[],int index) {}
    virtual char *GetElementString(const char name[]) { return (char *)""; }

    virtual void SetChannelControl(const char name[],int value){}

    virtual double GetElementdBValue(const char name[]) { return 0; }
    virtual void SetElementdBValue(const char name[],double index) {}

    virtual void GetPixelFormatList(vector<char *> &list) {}
    virtual int GetPixelFormat() { return 0; }
    virtual char *GetPixelFormatString() { return (char *)""; }
    virtual void SetPixelFormat(int index) {}

    virtual bool IsSupportBitOfDepth() { return false; }
    virtual int GetBitOfDepthCount() { return 0; }
    virtual void GetBitOfDepthList(vector<char *> &list) {}
    virtual void GetBitOfDepthRange(int &minVal, int &maxVal) {}
    virtual int GetBitOfDepth() { return GetIntInfo(TUIDI_VALID_FRAMEBIT); }
    virtual int GetBitOfDepthIndex() { return 0; }
    virtual void SetBitOfDepth(int value) {}
    virtual void SetDefaultBitOfDepth() {}

    virtual bool IsSupportGlobalGain() { return IsSupportProp(TUIDP_GLOBALGAIN); }
    virtual void GetGlobalGainList(vector<char *> &list);
    virtual void GetGlobalGainRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_GLOBALGAIN, minVal, maxVal); }
    virtual int GetGlobalGainCount() { return 0; }
    virtual double GetGlobalGain() { return GetPropValue(TUIDP_GLOBALGAIN); }
    virtual char *GetGlobalGainText();
    virtual void SetGlobalGain(double value) { SetPropValue(TUIDP_GLOBALGAIN, value); }
    virtual void SetDefaultGlobalGain() { SetGlobalGain(GetPropDefaultValue(TUIDP_GLOBALGAIN)); }

    bool IsSupportShift() { return IsSupportCapa(TUIDC_SHIFT); }
    virtual void GetShiftRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_SHIFT, minVal, maxVal); }
    virtual int GetShift() { return GetCapaValue(TUIDC_SHIFT); }
    virtual void SetShift(int value) { SetCapaValue(TUIDC_SHIFT, value); }
    virtual void SetDefaultShift() { SetShift(GetCapaDefaultValue(TUIDC_SHIFT)); }

    bool IsSupportAutoExposure() { return IsSupportCapa(TUIDC_ATEXPOSURE); }
    int  GetAutoExposure() { return GetCapaValue(TUIDC_ATEXPOSURE); }
    void SetAutoExposure(int autoExposure) { SetCapaValue(TUIDC_ATEXPOSURE, autoExposure); }
    void SetDefaultAutoExposure() { SetAutoExposure(GetCapaDefaultValue(TUIDC_ATEXPOSURE)); }

    virtual bool GetExposureAttr(double &dbMin, double &dbMax, double &dbStep) {return false;}
    void SetAutoExposureMode(int value) { SetCapaValue(TUIDC_ATEXPOSURE_MODE, value); }

    virtual bool IsSupportExposureTime() { return IsSupportProp(TUIDP_EXPOSURETM); }
    virtual void GetExposureTimeRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_EXPOSURETM, minVal, maxVal); }
    virtual double GetMinExposureTime() { return GetPropMinValue(TUIDP_EXPOSURETM); }
    virtual double GetMaxExposureTime() { return GetPropMaxValue(TUIDP_EXPOSURETM); }
    virtual double GetExposureTime() = 0;
    virtual void SetExposureTime(double value) = 0;
    void SetDefaultExposureTime() { SetExposureTime(GetPropDefaultValue(TUIDP_EXPOSURETM)); }

    virtual bool IsSupportLEDEnable() { return IsSupportCapa(TUIDC_ENABLELED); }
    virtual bool GetLEDEnable() { return GetCapaValue(TUIDC_ENABLELED); }
    virtual void SetLEDEnable(bool enable) { SetCapaValue(TUIDC_ENABLELED, enable); }
    void SetDefaultLEDEnable() { SetLEDEnable(GetCapaDefaultValue(TUIDC_ENABLELED)); }

    virtual bool IsSupportPIEnable() { return IsSupportCapa(TUIDC_ENABLEPI); }
    virtual bool GetPIEnable() { return GetCapaValue(TUIDC_ENABLEPI); }
    virtual void SetPIEnable(bool enable) { SetCapaValue(TUIDC_ENABLEPI, enable); }
    void SetDefaultPIEnable() { SetPIEnable(GetCapaDefaultValue(TUIDC_ENABLEPI)); }

    virtual bool IsSupportTestImage() { return IsSupportCapa(TUIDC_TESTIMGMODE); }
    virtual void GetTestImageList(vector<char *> &list) { GetCapaTextList(list, TUIDC_TESTIMGMODE); }
    virtual int  GetTestImage() { return GetCapaValue(TUIDC_TESTIMGMODE); }
    virtual void GetTestImageRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_TESTIMGMODE, minVal, maxVal); }
    virtual void SetTestImage(int value) { SetCapaValue(TUIDC_TESTIMGMODE, value); }
    virtual char* GetTestImageString() { return (char *)""; }
    void SetDefaultTestImage() { SetTestImage(GetCapaDefaultValue(TUIDC_TESTIMGMODE)); }

    virtual bool IsSupportFrameRate() { return IsSupportProp(TUIDP_FRAME_RATE); }
    virtual double GetFrameRate() { return GetPropValue(TUIDP_FRAME_RATE); }
    virtual void SetFrameRate(double value) { SetPropValue(TUIDP_FRAME_RATE, value); }
    void SetDefaultFrameRate() { SetFrameRate(GetPropDefaultValue(TUIDP_FRAME_RATE)); }

    virtual bool GetHorizontalMirror() { return GetCapaValue(TUIDC_HORIZONTAL); }
    virtual void SetHorizontalMirror(bool mirror) { SetCapaValue(TUIDC_HORIZONTAL, mirror); }
    void SetDefaultHorizontalMirror() { SetHorizontalMirror(GetCapaDefaultValue(TUIDC_HORIZONTAL)); }

    virtual bool IsSupportVerticalMirror() { return IsSupportCapa(TUIDC_VERTICAL); }
    virtual bool GetVerticalMirror() { return GetCapaValue(TUIDC_VERTICAL); }
    virtual void SetVerticalMirror(bool mirror) { SetCapaValue(TUIDC_VERTICAL, mirror); }
    void SetDefaultVerticalMirror() { SetVerticalMirror(GetCapaDefaultValue(TUIDC_VERTICAL)); }

    bool IsSupportRotate() { return IsSupportCapa(TUIDC_ROTATE_L90); }
    bool IsRotate90Degree();
    int GetRotate();
    int GetRotateDegree();
    void SetRightRotate();

    bool GetLeftRotate90Degree() { return GetCapaValue(TUIDC_ROTATE_L90); }
    void SetLeftRotate90Degree(bool value) { SetCapaValue(TUIDC_ROTATE_L90, value); }
    void SetDefaultLeftRotate90Degree() { SetLeftRotate90Degree(GetCapaDefaultValue(TUIDC_ROTATE_L90)); }

    bool GetRightRotate90Degree() { return GetCapaValue(TUIDC_ROTATE_R90); }
    void SetRightRotate90Degree(bool value) { SetCapaValue(TUIDC_ROTATE_R90, value); }
    void SetDefaultRightRotate90Degree() { SetRightRotate90Degree(GetCapaDefaultValue(TUIDC_ROTATE_R90)); }

    virtual bool IsSupportAutoLevel() { return IsSupportCapa(TUIDC_ATLEVELS); }
    int GetAutoLevel() { return GetCapaValue(TUIDC_ATLEVELS); }
    void SetAutoLevel(int value) { SetCapaValue(TUIDC_ATLEVELS, value); }
    void SetDefaultAutoLevel() { SetAutoLevel(GetCapaDefaultValue(TUIDC_ATLEVELS)); }
    void SetAutoLeftLevel(bool isAutoLeftLevel);
    void SetAutoRightLevel(bool isAutoRightLevel);
    virtual void SetAutoLevel(bool isAutoLeftLevel, bool isAutoRightLevel);
    virtual bool IsAutoLeftLevel();

    bool IsSupportLeftLevel() { return IsSupportProp(TUIDP_LFTLEVELS); }
    void GetLeftLevelRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_LFTLEVELS, minVal, maxVal); }
    double GetLeftLevel() { return GetPropValue(TUIDP_LFTLEVELS); }
    double GetLeftLevel(int channel) { return GetPropValue(TUIDP_LFTLEVELS, channel); }
    void SetLeftLevel(int value, int channel = 0) { SetPropValue(TUIDP_LFTLEVELS, value, channel); }
    void SetDefaultLeftLevel(int channel = 0) { SetLeftLevel(GetPropDefaultValue(TUIDP_LFTLEVELS, 0), channel); }

    virtual bool IsAutoRightLevel();
    bool IsSupportRightLevel() { return IsSupportProp(TUIDP_RGTLEVELS); }
    void GetRightLevelRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_RGTLEVELS, minVal, maxVal); }
    double GetRightLevel() { return GetPropValue(TUIDP_RGTLEVELS); }
    double GetRightLevel(int channel) { return GetPropValue(TUIDP_RGTLEVELS, channel); }
    void SetRightLevel(int value, int channel = 0) { SetPropValue(TUIDP_RGTLEVELS, value, channel); }
    void SetDefaultRightLevel(int channel = 0) { SetRightLevel(GetPropDefaultValue(TUIDP_RGTLEVELS, 0), channel); }

    bool IsSupportAutoLevelPercent();
    void GetAutoLevelPercentRange(double &minVal, double &maxVal);
    double GetAutoLevelPercent(){ return GetPropValue(TUIDP_ATLEVEL_PERCENTAGE); }
    void SetAutoLevelPercent(double value, int channel = 0) { SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, value, channel);}
    void SetDefaultAutoLevelPercent(int channel = 0) { SetAutoLevelPercent(GetPropDefaultValue(TUIDP_ATLEVEL_PERCENTAGE, 0), channel); }

    bool IsSupportFanGear() { return IsSupportCapa(TUIDC_FAN_GEAR); }
    virtual bool IsOnlySupportFanOnOff() { return false; };
    virtual bool IsSupportFanSpeedSwitch() { return IsSupportFanGear(); }
    int GetFanGear() { return GetCapaValue(TUIDC_FAN_GEAR); }
    void GetFanGearRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_FAN_GEAR, minVal, maxVal); }
    void GetFanGearTextList(vector<char *> &list) { GetCapaTextList(list, TUIDC_FAN_GEAR); }
    int GetDefaultFanGear() { return GetCapaDefaultValue(TUIDC_FAN_GEAR); }
    void SetFanGear(int value) { SetCapaValue(TUIDC_FAN_GEAR, value); }
    void SetDefaultFanGear() { SetFanGear(GetCapaDefaultValue(TUIDC_FAN_GEAR)); }

    bool IsSupportTecGear() { return IsSupportCapa(TUIDC_ENABLETEC); }
    int GetTecGear() { return GetCapaValue(TUIDC_ENABLETEC); }
    void GetTecGearRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_ENABLETEC, minVal, maxVal); }
    int GetDefaultTecGear() { return GetCapaDefaultValue(TUIDC_ENABLETEC); }
    void SetTecGear(int value) { SetCapaValue(TUIDC_ENABLETEC, value); }
    void SetDefaultTecGear() { SetTecGear(GetCapaDefaultValue(TUIDC_ENABLETEC)); }

    bool IsSupportVisibility() { return IsSupportCapa(TUIDC_VISIBILITY); }
    int GetVisibility() { return GetCapaValue(TUIDC_VISIBILITY); }
    void SetVisibility(int value) { SetCapaValue(TUIDC_VISIBILITY, value); }
    void SetDefaultVisibility() { SetVisibility(GetCapaDefaultValue(TUIDC_VISIBILITY)); }

    bool IsSupportSignalFilter() { return IsSupportCapa(TUIDC_SIGNALFILTER); }
    int GetSignalFilter() { return GetCapaValue(TUIDC_SIGNALFILTER); }
    void GetSignalFilterRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_SIGNALFILTER, minVal, maxVal); }
    int GetDefaultSignalFilter() { return GetCapaDefaultValue(TUIDC_SIGNALFILTER); }
    void SetSignalFilter(int value) { SetCapaValue(TUIDC_SIGNALFILTER, value); }
    void SetDefaultSignalFilter() { SetSignalFilter(GetCapaDefaultValue(TUIDC_SIGNALFILTER)); }

    virtual bool IsSupportCooling() { return (IsSupportProp(TUIDP_TEMPERATURE)); }
    virtual void GetCoolingRange(double &minVal, double &maxVal);
    virtual double GetCoolingTemperature();
    virtual double GetDefaultCoolingTemperature();
    virtual void SetCoolingTemperature(double value);
    void SetDefaultCoolingTemperature() { SetCoolingTemperature(GetDefaultCoolingTemperature());}
    bool IsHighTemperatureAlarm() { return 1 == GetIntInfo(TUIDI_TEMPALARMFLAG); }

    virtual double GetTemperature() = 0;
    virtual double GetSensorBoardTemperature() { return 0; }

    virtual char *GetSensorModeString() { return NULL; }
    virtual int GetSensorMode() { return 0; }
    virtual void SetSensorMode(int value) {}
    virtual char *GetImageSelectString() { return NULL; }
    virtual int GetImageSelect() { return 0; }
    virtual void SetImageSelect(int value) {}

    virtual int GetGainMode() { return 0; }
    virtual void SetGainMode(int value) {}
    virtual char *GetPGAHighString() { return NULL; }
    virtual int GetPGAHigh() { return 0; }
    virtual void SetPGAHigh(int value) {}
    virtual char *GetPGALowString() { return NULL; }
    virtual int GetPGALow() { return 0; }
    virtual void SetPGALow(int value) {}
    virtual bool IsSupportDPC() { return false; }
    virtual bool GetDPC() { return false; }
    virtual void SetDPC(bool value) {}


    bool IsSupportDPCLevel() { return IsSupportProp(TUIDP_NOISELEVEL) || IsSupportProp(TUIDP_DPCLEVEL); }
    virtual void GetDPCLevelList(vector<char *> &list) {}
    virtual int GetDPCLevel();
    void GetDPCLevelRange(double &minVal, double &maxVal);
    int GetDPCLevelStep();
    double GetDPCLevelDefault();
    virtual void SetDPCLevel(int value);
    void SetDefaultDPCLevel();

    virtual double GetLineRate() { return 0; }
    virtual void SetLineRate(double value) {}
    virtual void SetBufferHeight(int value) {}

    virtual char* GetTDIStagesP1String() { return (char *)""; }
    virtual void SetTDIStagesP1(int value) {}
    virtual int  GetTDIStagesP1() {return 0;}
    virtual char *GetOperationModeString() { return (char *)""; }
    virtual void SetOperationMode(int value) {}

    virtual char* GetScanDirectionString() { return (char *)""; }
    virtual void SetScanDirection(int value) {}
    virtual int  GetScanDirection() { return 0;}
    virtual bool IsSupportPRNU() { return true; }
    virtual bool IsPRNUOn() { return false; }
    virtual void SetPRNU(bool value) {}
    virtual bool IsSupportDSNU() { return true; }
    virtual bool IsDSNUOn(); // { return false; }
    virtual void SetDSNU(bool value) {}
    virtual void SetImageProcessOff() {}
    virtual void SetImageProcessDSNU() {}
    virtual void SetImageProcessPRNU() {}

    virtual void DSNUGenerateAll() {}
    virtual void DSNUSave() {}
    virtual void DSNULoad() {}

    virtual void PRNUGenerate() {}
    virtual void PRNUSave() {}
    virtual void PRNUFactorySave() {}
    virtual void PRNULoad() {}
    virtual int  GetPRNUSelectorCount() {return 0;}

    virtual int GetPRNUSelector() { return 0; }
    virtual void SetPRNUSelector(int value) {}

    virtual void GetAnalogGainList(vector<char *> &list) {}
    virtual char *GetAnalogGainString() { return (char *)""; }
    virtual void SetAnalogGain(int gain) {}
    virtual void SetAnalogGain(const char* gain) {}
    virtual int GetAnalogGain() { return 0; }

    virtual bool IsSupportSensorBinning() { return false; }
    virtual int GetSensorBinning() { return 0; }
    virtual char *GetSensorBinningString() { return (char *)""; }
    virtual void SetSensorBinning(int gain) {}

    virtual int GetBinningHorizontal() { return 0; }
    virtual void SetBinningHorizontal(int value) {}

    virtual char *GetBinningString() { return (char *)""; }
    virtual char *GetBinningTypeString() { return (char *)""; }
    virtual void SetBinningType(int gain) {}
    virtual int GetBinningType() {return 0;}

    virtual char *GetDigitalGainString() { return (char *)""; }
    virtual void SetDigitalGain(int gain) {}

    virtual bool IsSupportCallBackRawImage() { return false; }
    virtual void SetCallBackRawImageEnable(int value) {}
    virtual bool GetCallBackRawImageEnable() {return 0;}

    virtual int GetSensorWidth() { return 6144; }
    virtual int GetSensorHeight() { return 6144; }

    virtual void SetLUTEnable(int value) {}
    virtual void SetTestPattern(int value) {}
    virtual void SetScanLength(int value) {}
    virtual void SetSegmentsPerBuffer(int value) {}

    virtual bool IsFrameDataActualBits();
    virtual int GetFrameDataActualBits();
    virtual int GetMove() { return 1; }

    bool GetRAWFrame(TUCAM_FRAME &frame);
    bool SaveImage(TUCAM_FRAME &frame, char *path, int format);

    virtual void SetFanSpeed(int speed) {}

    void SetDataFormat(int value) { SetCapaValue(TUIDC_DATAFORMAT, value); }
    bool GetFrame(PTUCAM_FRAME frame);
    virtual void SetVerticalCorrect(bool value) { SetCapaValue(TUIDC_VERCORRECTION, value); }
    virtual bool GetFilter() { return GetCapaValue(TUIDC_ENABLEFILTER); }
    virtual void SetFilter(int value) { SetCapaValue(TUIDC_ENABLEFILTER, value); }
    virtual void GetDynamicRangeCorrectList(vector<char *> &list) {}
    virtual int GetDynamicRangeCorrect() { return GetCapaValue(TUIDC_DRCORRECTION); }
    virtual void SetDynamicRangeCorrect(int value) { SetCapaValue(TUIDC_DRCORRECTION, value); }

    bool IsSupportGamma() { return IsSupportProp(TUIDP_GAMMA); }
    virtual void GetGammaList(vector<char *> &list) {}
    virtual int GetGamma() { return GetPropValue(TUIDP_GAMMA); }
    virtual int GetDefaultGamma() { return GetPropDefaultValue(TUIDP_GAMMA); }
    void GetGammaRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_GAMMA, minVal, maxVal); }
    virtual void SetGamma(int value) { SetPropValue(TUIDP_GAMMA, value); }
    void SetDefaultGamma() { SetGamma(GetDefaultGamma()); }

    virtual bool GetEnhance() { return GetCapaValue(TUIDC_ENHANCE); }
    virtual void SetEnhance(int value) { SetCapaValue(TUIDC_ENHANCE, value); }

    virtual void GetPGAGainList(vector<char *> &list) {}
    virtual char *GetPGAGainString();
    virtual int GetPGAGain() { return 0; }
    virtual void SetPGAGain(int value) {}

    void SetAutoLevelGear(int value) { SetCapaValue(TUIDC_ATLEVELGEAR, value);}

    virtual void GetGigeElementString(const char name[], char *value) {}

    virtual bool IsSupportGenicamCamera() { return false;}
    virtual bool IsSupportGenicamCameralink() { return false;}
    virtual int GetGenicamElementAttr(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML) {return 0;}
    virtual int GetGenicamElementNext(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML) {return 0;}
    virtual int GetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML) {return 0;}
    virtual int SetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml = TU_CAMERA_XML) {return 0;}

    bool IsSupportAutoWhiteBalance() { return IsSupportCapa(TUIDC_ATWBALANCE); }
    bool GetAutoWhiteBalance() { return GetCapaValue(TUIDC_ATWBALANCE) != 0; }
    bool GetDefaultAutoWhiteBalance() { return GetCapaDefaultValue(TUIDC_ATWBALANCE); }
    void SetAutoWhiteBalance(bool checked);
    void SetDefaultAutoWhiteBalance() { SetAutoWhiteBalance(GetCapaDefaultValue(TUIDC_ATWBALANCE)); }

    bool IsSupportMono() { return IsSupportCapa(TUIDC_MONOCHROME); }
    bool GetMono() { return GetCapaValue(TUIDC_MONOCHROME); }
    void SetMono(bool checked) { SetCapaValue(TUIDC_MONOCHROME, checked); }
    void SetDefaultMono() { SetMono(GetCapaDefaultValue(TUIDC_MONOCHROME)); }

    bool IsSupportRedGain() { return IsSupportProp(TUIDP_CHNLGAIN); }
    void SetDefalutChannelGain() { SetPropValue(TUIDP_CHNLGAIN, GetPropDefaultValue(TUIDP_CHNLGAIN)); }
    void GetRedGainRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_CHNLGAIN, minVal, maxVal, 1); }
    double GetRedGain() { return GetPropValue(TUIDP_CHNLGAIN, 1); }
    void SetRedGain(double value) { SetPropValue(TUIDP_CHNLGAIN, value, 1); }
    void SetDefaultRedGain() { SetRedGain(GetPropDefaultValue(TUIDP_CHNLGAIN, 1)); }

    bool IsSupportGreenGain() { return IsSupportProp(TUIDP_CHNLGAIN); }
    bool IsGreenGainEnable();
    void GetGreenGainRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_CHNLGAIN, minVal, maxVal, 2); }
    double GetGreenGain() { return GetPropValue(TUIDP_CHNLGAIN, 2); }
    void SetGreenGain(double value) { SetPropValue(TUIDP_CHNLGAIN, value, 2); }
    void SetDefaultGreenGain() { SetGreenGain(GetPropDefaultValue(TUIDP_CHNLGAIN, 2)); }

    bool IsSupportBlueGain() { return IsSupportProp(TUIDP_CHNLGAIN); }
    void GetBlueGainRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_CHNLGAIN, minVal, maxVal, 3); }
    double GetBlueGain() { return GetPropValue(TUIDP_CHNLGAIN, 3); }
    void SetBlueGain(double value) { SetPropValue(TUIDP_CHNLGAIN, value, 3); }
    void SetDefaultBlueGain() { SetBlueGain(GetPropDefaultValue(TUIDP_CHNLGAIN, 3)); }

    bool IsSupportColorTemperature() { return IsSupportProp(TUIDP_CLRTEMPERATURE); }
    void GetColorTemperatureRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_CLRTEMPERATURE, minVal, maxVal); }
    int GetColorTemperatureIndex();
    char *GetColorTemperatureText();
    void SetColorTemperature(double value) { SetPropValue(TUIDP_CLRTEMPERATURE, value); }
    void SetDefaultColorTemperature() { SetColorTemperature(GetPropDefaultValue(TUIDP_CLRTEMPERATURE)); }
    int GetZeroTemperature();

    bool SetAppendRecordMode(int mode);
    bool StartRecord(double fps, int codec, char *path);
    bool AppendRecordFrame(TUCAM_FRAME *frame);
    bool StopRecord();

    bool AllocBuffer(TUCAM_FRAME *frame);
    bool ReleaseBuffer();
    bool WaitAbort();
    bool WaitForFrame(TUCAM_FRAME *frame, int timeout = 1000);
    bool CopyFrame(TUCAM_FRAME *frame);

    bool AttachBuffer(uchar *buffer, int size);
    bool DetachBuffer();

    bool StartCapture(int mode);
    bool StopCapture();

    virtual bool IsSupportTrigger();
    virtual void SetTriggerBufFrames(int bufferFrames = 16);
    virtual int GetTriggerBufFrames();
    virtual void SetTriggerMode(int mode) {}
    virtual void SetTriggerMode(int mode, int edgeMode, int exposureMode = 0, int delayTime = 0) {}
    virtual bool SetTrigger(const TUCAM_TRIGGER_ATTR &attr);
    virtual bool GetTrigger(TUCAM_TRIGGER_ATTR *attr);
    virtual bool SoftwareTriggerSnap();

    virtual bool IsSupportTriggerOut();
    virtual bool SetTriggerOut(const TUCAM_TRGOUT_ATTR &attr);
    virtual bool SetTriggerOut(int port, int mode, int edge, int delayTime = 0, int width = 0);
    virtual bool GetTriggerOut(TUCAM_TRGOUT_ATTR *attr);

    bool IsSupportTriggerOutEnable() { return IsSupportCapa(TUIDC_ENABLETRIOUT); }
    bool GetTriggerOutEnable() { return GetCapaValue(TUIDC_ENABLETRIOUT); }
    void SetTriggerOutEnable(bool checked) { SetCapaValue(TUIDC_ENABLETRIOUT, checked); }
    void SetDefaultTriggerOutEnable() { SetTriggerOutEnable(GetCapaDefaultValue(TUIDC_ENABLETRIOUT)); }

    virtual void SetStreamMode() { SetTriggerMode(TUCCM_SEQUENCE); }
    virtual void SetSoftwareTriggerMode() { SetTriggerMode(TUCCM_TRIGGER_SOFTWARE); }

    virtual bool IsSupportROI();
    virtual bool GetROI(TUCAM_ROI_ATTR *attr);
    virtual void SetROI(int offsetX, int offsetY, int width, int height) {}
    virtual bool SetROI(TUCAM_ROI_ATTR &attr);
    virtual bool SetROI(bool enabled);

    int GetChannels() { return GetIntInfo(TUIDI_CAMERA_CHANNELS); }
    int GetCurrentChannel() { return GetCapaValue(TUIDC_CHANNELS); }
    void SetCurrentChannel(int channel) { SetCapaValue(TUIDC_CHANNELS, channel); }
    void SetDefaultCurrentChannel() { SetCurrentChannel(GetCapaDefaultValue(TUIDC_CHANNELS)); }

    bool IsSupportAutoFocus() { return IsSupportCapa(TUIDC_ATFOCUS); }
    int GetAutoFocus() { return GetCapaValue(TUIDC_ATFOCUS); }
    void SetAutoFocus(int value) { SetCapaValue(TUIDC_ATFOCUS, value); }

    bool IsSupportAutoFocusStatus() { return IsSupportCapa(TUIDC_ATFOCUS_STATUS); }
    int GetAutoFocusStatus() { return GetCapaValue(TUIDC_ATFOCUS_STATUS); }

    bool IsSupportFocusPosition() { return IsSupportProp(TUIDP_FOCUS_POSITION); }
    int GetFocusPosition() { return GetPropValue(TUIDP_FOCUS_POSITION); }
    void GetFocusPositionRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_FOCUS_POSITION, minVal, maxVal); }
    void SetFocusPosition(int value) { SetPropValue(TUIDP_FOCUS_POSITION, value); }

    bool IsSupportFocusCMount() { return IsSupportCapa(TUIDC_FOCUS_C_MOUNT); }
    bool GetFocusCMount() { return GetCapaValue(TUIDC_FOCUS_C_MOUNT); }
    void SetFocusCMount(bool value) { SetCapaValue(TUIDC_FOCUS_C_MOUNT, value); }

    bool IsHistogramStatisticsOn() { return GetCapaValue(TUIDC_HISTC); }
    void SetHistogramStatisticsOn(bool checked) { SetCapaValue(TUIDC_HISTC, checked); }

    bool IsSupportFlatFieldCorrect() { return IsSupportCapa(TUIDC_FLTCORRECTION); }
    int GetFlatFieldCorrect() { return GetCapaValue(TUIDC_FLTCORRECTION); }
    void SetFlatFieldCorrect(int value) { SetCapaValue(TUIDC_FLTCORRECTION, value); }
    void SetDefaultFlatFieldCorrect() { SetFlatFieldCorrect(GetCapaDefaultValue(TUIDC_FLTCORRECTION)); }

    bool IsSupportHDR() { return IsSupportCapa(TUIDC_HDR); }
    bool GetHDR() { return GetCapaValue(TUIDC_HDR); }
    void SetHDR(bool value) { SetCapaValue(TUIDC_HDR, value); }
    void SetDefaultHDR() { SetHDR(GetCapaDefaultValue(TUIDC_HDR)); }

    bool IsSupportNegative() { return IsSupportCapa(TUIDC_NEGATIVE); }
    bool GetNegative() { return GetCapaValue(TUIDC_NEGATIVE); }
    void SetNegative(bool value) { SetCapaValue(TUIDC_NEGATIVE, value); }
    void SetDefaultNegative() { SetNegative(GetCapaDefaultValue(TUIDC_NEGATIVE)); }

    bool IsSupportCapa(int type);
    bool GetCapaAttr(TUCAM_CAPA_ATTR *attr);
    int GetCapaValue(int type);
    void SetCapaValue(int type, int value);

    bool IsSupportProp(int id);
    bool GetPropAttr(TUCAM_PROP_ATTR *attr);
    double GetPropValue(int type, int channel = 0);
    void SetPropValue(int type, double value, int channel = 0);

    bool IsSupportBright() { return IsSupportProp(TUIDP_BRIGHTNESS); }
    double GetBright() { return GetPropValue(TUIDP_BRIGHTNESS); }
    double GetDefaultBright() { return GetPropDefaultValue(TUIDP_BRIGHTNESS); }
    void GetBrightRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_BRIGHTNESS, minVal, maxVal); }
    void SetBright(double value) { SetPropValue(TUIDP_BRIGHTNESS, value); }
    void SetDefaultBright() { SetBright(GetDefaultBright()); }

    bool IsSupportPixelRatio() { return IsSupportProp(TUIDP_PIXELRATIO); }
    double GetPixelRatio() { return GetPropValue(TUIDP_PIXELRATIO); }
    void GetPixelRatioRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_PIXELRATIO, minVal, maxVal); }
    void SetPixelRatio(double value) { SetPropValue(TUIDP_PIXELRATIO, value); }
    void SetDefaultPixelRatio() { SetPixelRatio(GetPropDefaultValue(TUIDP_PIXELRATIO)); }

    bool IsSupportHue() { return IsSupportProp(TUIDP_HUE); }
    double GetHue() { return GetPropValue(TUIDP_HUE); }
    double GetDefaultHue() { return GetPropDefaultValue(TUIDP_HUE); }
    void GetHueRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_HUE, minVal, maxVal); }
    void SetHue(double value) { SetPropValue(TUIDP_HUE, value); }
    void SetDefaultHue() { SetHue(GetDefaultHue()); }

    bool IsSupportSaturation() { return IsSupportProp(TUIDP_SATURATION); }
    double GetSaturation() { return GetPropValue(TUIDP_SATURATION); }
    double GetDefaultSaturation() { return GetPropDefaultValue(TUIDP_SATURATION); }
    void GetSaturationRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_SATURATION, minVal, maxVal); }
    void SetSaturation(double value) { SetPropValue(TUIDP_SATURATION, value); }
    void SetDefaultSaturation() { SetSaturation(GetDefaultSaturation()); }

    bool IsSupportLight() { return IsSupportProp(TUIDP_LIGHT); }
    double GetLight() { return GetPropValue(TUIDP_LIGHT); }
    double GetDefaultLight() { return GetPropDefaultValue(TUIDP_LIGHT); }
    void GetLightRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_LIGHT, minVal, maxVal); }
    void SetLight(double value) { SetPropValue(TUIDP_LIGHT, value); }
    void SetDefaultLight() { SetLight(GetDefaultLight()); }

    bool IsSupportContrast() { return IsSupportProp(TUIDP_CONTRAST); }
    double GetContrast() { return GetPropValue(TUIDP_CONTRAST); }
    double GetDefaultContrast() {return GetPropDefaultValue(TUIDP_CONTRAST);}
    void GetContrastRange(double &minVal, double &maxVal)  { GetPropRange(TUIDP_CONTRAST, minVal, maxVal); }
    void SetContrast(double value) { SetPropValue(TUIDP_CONTRAST, value); }
    void SetDefaultContrast() { SetContrast(GetDefaultContrast()); }

    bool IsSupportSharpness() { return IsSupportProp(TUIDP_SHARPNESS); }
    double GetSharpness() { return GetPropValue(TUIDP_SHARPNESS); }
    double GetDefaultSharpness() { return GetPropDefaultValue(TUIDP_SHARPNESS); }
    void GetSharpnessRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_SHARPNESS, minVal, maxVal); }
    void SetSharpness(double value) { SetPropValue(TUIDP_SHARPNESS, value); }
    void SetDefaultSharpness() { SetSharpness(GetDefaultSharpness()); }

    bool IsSupportStrength() { return IsSupportProp(TUIDP_ENHANCE_STRENGTH); }
    double GetStrength() { return GetPropValue(TUIDP_ENHANCE_STRENGTH); }
    double GetDefaultStrength() { return GetPropDefaultValue(TUIDP_ENHANCE_STRENGTH); }
    void GetStrengthRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_ENHANCE_STRENGTH, minVal, maxVal); }
    void SetStrength(double value) { SetPropValue(TUIDP_ENHANCE_STRENGTH, value); }
    void SetDefaultStrength() { SetStrength(GetDefaultStrength()); }

    bool IsSupport3DDenoise() { return IsSupportProp(TUIDP_NOISELEVEL_3D); }
    double Get3DDenoise() { return GetPropValue(TUIDP_NOISELEVEL_3D); }
    double GetDefault3DDenoise() { return GetPropDefaultValue(TUIDP_NOISELEVEL_3D); }
    void Get3DDenoiseRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_NOISELEVEL_3D, minVal, maxVal); }
    int Get3DDenoiseStep() { return GetPropStep(TUIDP_BLACKLEVEL); }
    void Set3DDenoise(double value) { SetPropValue(TUIDP_NOISELEVEL_3D, value); }
    void SetDefault3DDenoise() { Set3DDenoise(GetDefault3DDenoise()); }

    bool IsSupportBlackLevel() { return IsSupportProp(TUIDP_BLACKLEVEL); }
    double GetBlackLevel() { return GetPropValue(TUIDP_BLACKLEVEL); }
    double GetDefaultBlackLevel() { return GetPropDefaultValue(TUIDP_BLACKLEVEL); }
    void GetBlackLevelRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_BLACKLEVEL, minVal, maxVal); }
    int GetBlackLevelStep() { return GetPropStep(TUIDP_BLACKLEVEL); }
    void SetBlackLevel(double value) { SetPropValue(TUIDP_BLACKLEVEL, value); }
    void SetDefaultBlackLevel() { SetBlackLevel(GetDefaultBlackLevel()); }

    bool IsSupportPowerFrequencyEnable() { return IsSupportCapa(TUIDC_ENABLEPOWEEFREQUENCY); }
    int GetPowerFrequencyEnable() { return GetCapaValue(TUIDC_ENABLEPOWEEFREQUENCY); }
    void SetPowerFrequencyEnable(int value) { SetCapaValue(TUIDC_ENABLEPOWEEFREQUENCY, value); }
    void SetDefaultPowerFrequencyEnable() { SetPowerFrequencyEnable(GetCapaDefaultValue(TUIDC_ENABLEPOWEEFREQUENCY)); }

    bool IsSupportPowerFrequency() { return IsSupportProp(TUIDP_POWEEFREQUENCY); }
    int GetPowerFrequency() { return GetPropValue(TUIDP_POWEEFREQUENCY); }
    int GetPowerFrequencyStep() { return GetPropStep(TUIDP_POWEEFREQUENCY); }
    int GetMinPowerFrequency() { return GetPropMinValue(TUIDP_POWEEFREQUENCY); }
    int GetMaxPowerFrequency() { return GetPropMaxValue(TUIDP_POWEEFREQUENCY); }
    void SetPowerFrequency(int value) { return SetPropValue(TUIDP_POWEEFREQUENCY, value); }
    void SetDefalutPowerFrequency() { SetPropValue(TUIDP_POWEEFREQUENCY, GetPropDefaultValue(TUIDP_POWEEFREQUENCY)); }

    bool SetGetDataCallBack(void (*callBackFunction)(void*), void *userContext);
    bool GetRAWData(PTUCAM_RAWIMG_HEADER frame);

    bool IsSupportTimeStamp() { return IsSupportCapa(TUIDC_TIMESTAMPENBALE); }
    int GetTimeStampEnable() { return GetCapaValue(TUIDC_TIMESTAMPENBALE); }
    void SetTimeStampEnable(bool value) { SetCapaValue(TUIDC_TIMESTAMPENBALE, value); }

    bool IsSupportSensorReset() { return IsSupportCapa(TUIDC_SENSORRESET); }

    virtual char *GetGenICamElementString(const char name[]) { return NULL; }

    bool IsSupportAutoExposureAjustType() { return IsSupportCapa(TUIDC_ATEXPOSURE_TYPE); }
    int GetAutoExposureAjustType() { return GetCapaValue(TUIDC_ATEXPOSURE_TYPE); }
    void SetAutoExposureAjustType(int value) { SetCapaValue(TUIDC_ATEXPOSURE_TYPE, value); }
    void SetDefaultAutoExposureAjustType() { SetAutoExposureAjustType(GetCapaDefaultValue(TUIDC_ATEXPOSURE_TYPE)); }

    int GetExposureAdjustUpperLimit() { return GetPropValue(TUIDP_EXPOSUREMAX); }
    void SetExposureAdjustUpperLimit(int value) { SetPropValue(TUIDP_EXPOSUREMAX, value); }
    void SetDefaultExposureAdjustUpperLimit() { SetExposureAdjustUpperLimit(GetPropDefaultValue(TUIDP_EXPOSUREMAX)); }

    bool IsSupportGainAdjust() { return IsSupportProp(TUIDP_GAINMAX); }
    void GetGainAdjustRange(double &minVal, double &maxVal) { GetPropRange(TUIDP_GAINMAX, minVal, maxVal); }
    int GetGainAdjustUpperLimit() { return GetPropValue(TUIDP_GAINMAX); }
    void SetGainAdjustUpperLimit(int value) { SetPropValue(TUIDP_GAINMAX, value); }
    void SetDefaultGainAdjustUpperLimit() { SetGainAdjustUpperLimit(GetPropDefaultValue(TUIDP_GAINMAX)); }

    bool IsSupportWhiteBalanceType() { return IsSupportCapa(TUIDC_ATWBALANCE_TYPE); }
    void GetWhiteBalanceTypeRange(int &minVal, int &maxVal) { GetCapaRange(TUIDC_ATWBALANCE_TYPE, minVal, maxVal); }
    int GetWhiteBalanceType() { return GetCapaValue(TUIDC_ATWBALANCE_TYPE); }
    void SetWhiteBalanceType(int value) { SetCapaValue(TUIDC_ATWBALANCE_TYPE, value); }
    void SetDefaultWhiteBalanceType() { SetWhiteBalanceType(GetCapaDefaultValue(TUIDC_ATWBALANCE_TYPE)); }

    enum INTERFACE_TYPE
    {
        USB_TYPE = 0,
        GIGE_TYPE = 1,
        CAMERALINK_TYPE = 2,
        CXP_TYPE = 3,
        END_TYPE = 4,
    };

protected:
    static char configPath[260];
    static vector<CameraInterfaceManager *> cameraInterfaceManagerList;
    static CameraInterfaceManager *instance;
    HDTUCAM cameraHandle;
    static QMutex mutex;

    static void InitAndOpenAllCamera();
    static void OpenAllCameraAndInitCameraMainManagerList(int count);
    static bool OpenCamera(int index);
    static void CreateCameraMainManager(HDTUCAM cameraHandle);
    static bool IsGigECamera(HDTUCAM cameraHandle) { return GetPID(cameraHandle) == 0x05; }
    static int  GetPID(HDTUCAM cameraHandle) { return GetIntInfo(cameraHandle, TUIDI_PRODUCT); }
    static int  GetIntInfo(HDTUCAM cameraHandle, int id, int textSize = -1);
    static bool IsCXPCamera(HDTUCAM cameraHandle) { return GetPID(cameraHandle) == 0x06; }
    static bool HasUSBXml(HDTUCAM cameraHandle) {return GetIntInfo(cameraHandle, TUIDI_USB_HAS_XML) == 0x01; }

    CameraInterfaceManager(HDTUCAM cameraHandle);
    ~CameraInterfaceManager();
    static void CloseAllCamera();

    char *GetStringInfo(int id);
    int GetIntInfo(int id, int textSize = -1) { return GetIntInfo(cameraHandle, id, textSize); }

    void GetCapaTextList(vector<char *> &list, int capaID);
    void GetCapaRange(int type, int &minVal, int &maxVal);

    int GetCapaMinValue(int type);
    int GetCapaMaxValue(int type);
    int GetCapaDefaultValue(int type);
    int GetCapaStep(int type);

    double GetPropMinValue(int type, int channel = 0);
    double GetPropMaxValue(int type, int channel = 0);
    void GetPropTextList(vector<char *> &list, int id);
    void GetPropRange(int type, double &minVal, double &maxVal, int channel = 0);
    double GetPropStep(int type, int channel = 0);
    double GetPropDefaultValue(int type, int channel = 0);

    bool IsSupportVendorProp(int id);
    double GetVendorPropValue(int id);
    void SetVendorPropValue(int id, double value) { TUCAM_Vendor_Prop_SetValue(cameraHandle, id, value); }

    static bool ReadRegister(HDTUCAM cameraHandle, UINT64 address, INT &value);

    static int GetGenPID(HDTUCAM cameraHandle);
};

#endif // CAMERAINTERFACEMANAGER_H
