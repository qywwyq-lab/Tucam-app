#include "camerainterfacemanager.h"
#include "usbcameramanager.h"
#include "gigecameramanager.h"

#include <cstdio>

char CameraInterfaceManager::configPath[];
CameraInterfaceManager *CameraInterfaceManager::instance = NULL;
vector<CameraInterfaceManager *> CameraInterfaceManager::cameraInterfaceManagerList;
QMutex CameraInterfaceManager::mutex;

bool CameraInterfaceManager::OpenCameraList(char *path)
{
    strcpy(configPath, path);
    TUCAM_Api_Uninit();
    InitAndOpenAllCamera();
    return cameraInterfaceManagerList.size() > 0;
}

void CameraInterfaceManager::InitAndOpenAllCamera()
{
    TUCAM_INIT initConfig;
    initConfig.pstrConfigPath = configPath;
    initConfig.uiCamCount = 0;

    if (TUCAMRET_SUCCESS != TUCAM_Api_Init(&initConfig))
    {
        return;
    }

    if (initConfig.uiCamCount < 1)
    {
        return;
    }

    OpenAllCameraAndInitCameraMainManagerList(initConfig.uiCamCount);
}

void CameraInterfaceManager::OpenAllCameraAndInitCameraMainManagerList(int count)
{
    cameraInterfaceManagerList.clear();

    for (int i = 0; i < count; ++i)
    {
        if (OpenCamera(i))
        {
            cameraInterfaceManagerList.push_back(instance);
        }
    }

    if (cameraInterfaceManagerList.size() < 1)
    {
        return;
    }

    instance = cameraInterfaceManagerList.at(0);
}

bool CameraInterfaceManager::OpenCamera(int index)
{
    TUCAM_OPEN openConfig;
    openConfig.uiIdxOpen = index;
    openConfig.hIdxTUCam = NULL;

    TUCAM_Dev_Open(&openConfig);
    if (openConfig.hIdxTUCam == NULL)
    {
        return false;
    }

    CreateCameraMainManager(openConfig.hIdxTUCam);
    return true;
}

void CameraInterfaceManager::CreateCameraMainManager(HDTUCAM cameraHandle)
{
    if (IsGigECamera(cameraHandle) || IsCXPCamera(cameraHandle) || HasUSBXml((cameraHandle)))
    {
        instance = new GigECameraManager(cameraHandle);
    }
    else
    {
        instance = new USBCameraManager(cameraHandle);
    }
}

int CameraInterfaceManager::GetIntInfo(HDTUCAM cameraHandle, int id, int textSize)
{
    TUCAM_VALUE_INFO info;
    info.nID = id;
    if (textSize >= 0)
    {
        info.nTextSize = textSize;
    }

    int value = 0;
    mutex.lock();
    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(cameraHandle, &info))
    {
        value = info.nValue;
    }
    mutex.unlock();
    return value;
}

CameraInterfaceManager::CameraInterfaceManager(HDTUCAM cameraHandle)
{
    this->cameraHandle = cameraHandle;
}

void CameraInterfaceManager::CloseCameraList()
{
    CloseAllCamera();
    TUCAM_Api_Uninit();
}

void CameraInterfaceManager::CloseAllCamera()
{
    for (int i = 0; i < cameraInterfaceManagerList.size(); ++i)
    {
        delete cameraInterfaceManagerList.at(i);
    }
    instance = NULL;
    cameraInterfaceManagerList.clear();
}

CameraInterfaceManager::~CameraInterfaceManager()
{
    if (cameraHandle != NULL)
    {
        TUCAM_Dev_Close(cameraHandle);
    }
}

void CameraInterfaceManager::SetCurrentCamera(int index)
{
    if (cameraInterfaceManagerList.size() < 1)
    {
        return;
    }
    if (index > cameraInterfaceManagerList.size() - 1 || index < 0)
    {
        index = 0;
    }
    instance = cameraInterfaceManagerList.at(index);
}

void CameraInterfaceManager::GetCameraNameList(vector<const char *> &list)
{
    for (int i = 0; i < cameraInterfaceManagerList.size(); ++i)
    {
        list.push_back(cameraInterfaceManagerList.at(i)->GetCameraName());
    }
}

void CameraInterfaceManager::GetCommunicationInterfaceIDList(vector<int> &list)
{
    for (int i = 0; i < cameraInterfaceManagerList.size(); ++i)
    {
        list.push_back(cameraInterfaceManagerList.at(i)->GetCommunicationInterfaceID());
    }
}

char *CameraInterfaceManager::GetStringInfo(int id)
{
    TUCAM_VALUE_INFO info;
    info.nID = id;
    char *out = new char[50];
    strcpy(out, "");
    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(cameraHandle, &info))
    {
        strcpy(out, info.pText);
    }
    return out;
}

char *CameraInterfaceManager::GetCommunicationInterface()
{
    char *str = new char[20];
    if (IsGigECamera())
    {
        strcpy(str, "GigE");
    }
    else if (IsCXPCamera())
    {
        strcpy(str, "CoaXPress");
    }
    else
    {
        int interfaceType = GetIntInfo(TUIDI_BUS);
        if (0x210 == interfaceType)
        {
            strcpy(str, "USB 2.0");
        }
        else if (0x03 == interfaceType || 0x04 == interfaceType)
        {
            strcpy(str, "CameraLink");
        }
        else
        {
            strcpy(str, "USB 3.0");
        }
    }
    return str;
}

int CameraInterfaceManager::GetCommunicationInterfaceID()
{
    int id = 0;
    if (IsGigECamera())
    {
        id = GIGE_TYPE;
    }
    else if (IsCXPCamera())
    {
        id = CXP_TYPE;
    }
    else
    {
        int interfaceType = GetIntInfo(TUIDI_BUS);

        if (0x03 == interfaceType || 0x04 == interfaceType)
        {
            id = CAMERALINK_TYPE;
        }
        else
        {
            id = USB_TYPE;
        }
    }
    return id;
}

bool CameraInterfaceManager::ReadRegister(int type, char *buf, int bufSize)
{
    TUCAM_REG_RW regist;
    regist.nRegType = type;
    regist.pBuf = buf;
    regist.nBufSize = bufSize;
    return TUCAMRET_SUCCESS == TUCAM_Reg_Read(cameraHandle, regist);
}

void CameraInterfaceManager::GetCapaTextList(vector<char *> &list, int capaID)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = capaID;
    if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(cameraHandle, &attrCapa))
    {
        return;
    }

    TUCAM_VALUE_TEXT valText;
    char szText[64] = { 0 };
    valText.nTextSize = 64;
    valText.pText = &szText[0];

    valText.nID = capaID;
    list.clear();
    for (int i = attrCapa.nValMin; i <= attrCapa.nValMax; ++i)
    {
        valText.dbValue = i;
        TUCAM_Capa_GetValueText(cameraHandle, &valText);
        char *text = new char[64];
        strcpy(text, valText.pText);
        list.push_back(text);
    }
}

char *CameraInterfaceManager::GetResolutionString()
{
    vector<char *> list;
    GetResolutionList(list);
    return list.at(GetResolution());
}

void CameraInterfaceManager::GetBinList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_BINNING_SUM);
}

char *CameraInterfaceManager::GetBinString()
{
    if (!IsSupportBinning())
    {
        return (char *)"";
    }
    vector<char *> list;
    GetBinList(list);
    return list.at(GetBinning());
}

char *CameraInterfaceManager::GetImageModeString()
{
    vector<char *> list;
    GetImageModeList(list);
    if (list.size() < 1)
    {
        return NULL;
    }
    return list.at(GetImageMode());
}

char *CameraInterfaceManager::GetShutterString()
{
    vector<char *> list;
    GetShutterList(list);
    if (list.size() < 1)
    {
        return NULL;
    }
    return list.at(GetShutter());
}


int CameraInterfaceManager::GetCapaValue(int type)
{
    int value = 0;
    mutex.lock();
    TUCAM_Capa_GetValue(cameraHandle, type, &value);
    mutex.unlock();
    return value;
}

int CameraInterfaceManager::GetCapaDefaultValue(int type)
{
    TUCAM_CAPA_ATTR capaAttr;
    capaAttr.idCapa = type;
    TUCAM_Capa_GetAttr(cameraHandle, &capaAttr);
    return capaAttr.nValDft;
}

int CameraInterfaceManager::GetCapaStep(int type)
{
    TUCAM_CAPA_ATTR capaAttr;
    capaAttr.idCapa = type;
    TUCAM_Capa_GetAttr(cameraHandle, &capaAttr);
    return capaAttr.nValStep;
}

void CameraInterfaceManager::SetCapaValue(int type, int value)
{
    //int currentValue = GetCapaValue(type);
    mutex.lock();
    TUCAM_Capa_SetValue(cameraHandle, type, value);
    mutex.unlock();
}

void CameraInterfaceManager::GetGlobalGainList(vector<char *> &list)
{
    GetPropTextList(list, TUIDP_GLOBALGAIN);
}

char *CameraInterfaceManager::GetGlobalGainText()
{
    if (!IsSupportGlobalGain())
    {
        return (char *)"";
    }
    double minValue, maxValue;
    GetGlobalGainRange(minValue, maxValue);

    int gain = GetGlobalGain();
    if (maxValue - minValue > 5)
    {
        char *text = new char[10];
        sprintf(text, "Gain %d", gain);
        return text;
    }
    else if ((maxValue - minValue) < 5)
    {
        vector<char *> list;
        GetPropTextList(list, TUIDP_GLOBALGAIN);
        return list.at(GetGlobalGain());
    }

    if (gain == 0)
    {
        return (char *)"HDR";
    }
    else if (gain == 1)
    {
        return (char *)"High Gain";
    }
    else if (gain == 2)
    {
        return (char *)"Low Gain";
    }
    else if (gain == 3)
    {
        return (char *)"HDR OFF";
    }
    else if (gain == 4)
    {
        return (char *)"High Gain OFF";
    }
    else if (gain == 5)
    {
        return (char *)"Low Gain OFF";
    }

    return (char *)"";
}

void CameraInterfaceManager::GetCapaRange(int type, int &minVal, int &maxVal)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = type;
    TUCAM_Capa_GetAttr(cameraHandle, &attrCapa);

    minVal = attrCapa.nValMin;
    maxVal = attrCapa.nValMax;
}

int CameraInterfaceManager::GetCapaMinValue(int type)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = type;
    TUCAM_Capa_GetAttr(cameraHandle, &attrCapa);
    return attrCapa.nValMin;
}

int CameraInterfaceManager::GetCapaMaxValue(int type)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = type;
    TUCAM_Capa_GetAttr(cameraHandle, &attrCapa);
    return attrCapa.nValMax;
}

double CameraInterfaceManager::GetPropMinValue(int type, int channel)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = channel;
    attrProp.idProp = type;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);
    return attrProp.dbValMin;
}

double CameraInterfaceManager::GetPropMaxValue(int type, int channel)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = channel;
    attrProp.idProp = type;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);
    return attrProp.dbValMax;
}

void CameraInterfaceManager::GetPropRange(int type, double &minVal, double &maxVal, int channel)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = channel;
    attrProp.idProp = type;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);
    minVal = attrProp.dbValMin;
    maxVal = attrProp.dbValMax;
}

double CameraInterfaceManager::GetPropStep(int type, int channel)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = channel;
    attrProp.idProp = type;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);
    return attrProp.dbValStep;
}

bool CameraInterfaceManager::IsSupportProp(int type)
{
    double value = 0;
    return TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(cameraHandle, type, &value);
}

bool CameraInterfaceManager::IsSupportVendorProp(int type)
{
    TUCAM_VPROP_ATTR attr;
    attr.idVProp = type;
    attr.nIdxChn = 0;
    return TUCAMRET_SUCCESS == TUCAM_Vendor_Prop_GetAttr(cameraHandle, &attr);
}

void CameraInterfaceManager::GetPropTextList(vector<char *> &list, int id)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = 0;
    attrProp.idProp = id;
    if (TUCAMRET_SUCCESS != TUCAM_Prop_GetAttr(cameraHandle, &attrProp))
    {
        return;
    }

    TUCAM_VALUE_TEXT valText;
    char szText[64] = { 0 };
    valText.nTextSize = 64;
    valText.pText = &szText[0];

    valText.nID = id;
    list.clear();
    for (int i = attrProp.dbValMin; i <= attrProp.dbValMax; ++i)
    {
        valText.dbValue = i;
        TUCAM_Prop_GetValueText(cameraHandle, &valText);
        char *text = new char[64];
        strcpy(text, valText.pText);
        list.push_back(text);
    }
}

double CameraInterfaceManager::GetPropValue(int type, int channel)
{
    double value = 0;
    mutex.lock();
    TUCAM_Prop_GetValue(cameraHandle, type, &value, channel);
    mutex.unlock();
    return value;
}

double CameraInterfaceManager::GetPropDefaultValue(int type, int channel)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = channel;
    attrProp.idProp = type;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);

    return attrProp.dbValDft;
}

bool CameraInterfaceManager::IsSupportCapa(int type)
{
    int value = 0;
    return TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(cameraHandle, type, &value);
}

bool CameraInterfaceManager::GetCapaAttr(TUCAM_CAPA_ATTR *attr) { return TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(cameraHandle, attr); }

bool CameraInterfaceManager::GetPropAttr(TUCAM_PROP_ATTR *attr) { return TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(cameraHandle, attr); }

void CameraInterfaceManager::SetPropValue(int type, double value, int channel)
{
    if (!IsSupportProp(type))
    {
        return;
    }

    mutex.lock();
    TUCAM_Prop_SetValue(cameraHandle, type, value, channel);
    mutex.unlock();
}

void CameraInterfaceManager::SetAutoLeftLevel(bool isAutoLeftLevel)
{
    SetAutoLevel(isAutoLeftLevel, IsAutoRightLevel());
}

void CameraInterfaceManager::SetAutoRightLevel(bool isAutoRightLevel)
{
    SetAutoLevel(IsAutoLeftLevel(), isAutoRightLevel);
}

void CameraInterfaceManager::SetAutoLevel(bool isAutoLeftLevel, bool isAutoRightLevel)
{
    int value = (isAutoRightLevel << 1) | isAutoLeftLevel;
    SetCapaValue(TUIDC_HISTC, value ? 1 : 0);
    SetCapaValue(TUIDC_ATLEVELS, value);
}

bool CameraInterfaceManager::IsAutoLeftLevel()
{
    int value = GetCapaValue(TUIDC_ATLEVELS);
    if (value & 0x01)
    {
        return true;
    }
    return false;
}

bool CameraInterfaceManager::IsAutoRightLevel()
{
    int value = GetCapaValue(TUIDC_ATLEVELS);
    if (value & 0x02)
    {
        return true;
    }
    return false;
}

bool CameraInterfaceManager::IsSupportAutoLevelPercent()
{
     return IsSupportProp(TUIDP_ATLEVEL_PERCENTAGE);
}

void CameraInterfaceManager::GetAutoLevelPercentRange(double &minVal, double &maxVal)
{
    GetPropRange(TUIDP_ATLEVEL_PERCENTAGE, minVal, maxVal);
}

void CameraInterfaceManager::GetCoolingRange(double &minValue, double &maxValue)
{
    GetPropRange(TUIDP_TEMPERATURE, minValue, maxValue);
    int midValue = GetZeroTemperature();
    minValue = minValue - midValue;
    maxValue = maxValue - midValue;

    if (midValue > 100)
    {
        minValue /= 10;
        maxValue /= 10;
    }
}

double CameraInterfaceManager::GetCoolingTemperature()
{
    double minValue, maxValue;
    GetPropRange(TUIDP_TEMPERATURE, minValue, maxValue);
    double value = GetPropValue(TUIDP_TEMPERATURE_TARGET) - GetZeroTemperature();
    if (maxValue > 100)
    {
        value /= 10;
    }
    return value;
}

double CameraInterfaceManager::GetDefaultCoolingTemperature()
{
    double minValue, maxValue;
    GetPropRange(TUIDP_TEMPERATURE, minValue, maxValue);
    double value = GetPropDefaultValue(TUIDP_TEMPERATURE) - GetZeroTemperature();
    if (maxValue > 100)
    {
        value /= 10;
    }
    return value;
}

void CameraInterfaceManager::SetCoolingTemperature(double value)
{
    double minValue, maxValue;
    GetPropRange(TUIDP_TEMPERATURE, minValue, maxValue);

    if (maxValue > 100)
    {
        value *= 10;
    }
    value = value + GetZeroTemperature();
    SetPropValue(TUIDP_TEMPERATURE, value);
}

bool CameraInterfaceManager::GetRAWFrame(TUCAM_FRAME &frame)
{
    if (frame.ucFormatGet == TUFRM_FMT_RAW)
    {
        return true;
    }

    frame.ucFormatGet = TUFRM_FMT_RAW;
    if (TUCAMRET_SUCCESS != TUCAM_Buf_CopyFrame(cameraHandle, &frame))
    {
        return false;
    }

    return true;
}

bool CameraInterfaceManager::SaveImage(TUCAM_FRAME &frame, char *path, int format)
{
    TUCAM_FILE_SAVE fileSave;
    fileSave.pFrame = &frame;
    fileSave.pstrSavePath = path;
    fileSave.nSaveFmt = format;
    return TUCAMRET_SUCCESS == TUCAM_File_SaveImage(cameraHandle, fileSave);
}

bool CameraInterfaceManager::GetFrame(PTUCAM_FRAME frame) { return TUCAMRET_SUCCESS == TUCAM_Buf_WaitForFrame(cameraHandle, frame); }
double CameraInterfaceManager::GetVendorPropValue(int id)
{
    double value = 0;
    mutex.lock();
    TUCAM_Vendor_Prop_GetValue(cameraHandle, id, &value);
    mutex.unlock();
    return value;
}

// 读4Bytes数据
bool CameraInterfaceManager::ReadRegister(HDTUCAM cameraHandle, UINT64 address, INT &value)
{
    char buf[4] = { 0 };
    if (TUCAMRET_SUCCESS == TUCAM_GenICam_GetRegisterValue(cameraHandle, (PUCHAR)&buf[0], address, 4))
    {
        value = ((INT)(buf[0] & 0xFF)) << 24 | ((INT)(buf[1] & 0xFF)) << 16 | ((INT)(buf[2] & 0xFF)) << 8 | (buf[3] & 0xFF);
        return true;
    }
    else
    {
        return false;
    }
}

int CameraInterfaceManager::GetGenPID(HDTUCAM cameraHandle)
{
    if (IsGigECamera(cameraHandle) || IsCXPCamera(cameraHandle))
    {
        int value = 0;
        UINT64 VID_PID_ADDRESS = 0x80000;
        ReadRegister(cameraHandle, VID_PID_ADDRESS, value);
        qDebug("VID_PID = %X", value);
        return value & 0xFFFF;
    }
    else if (HasUSBXml((cameraHandle)))
    {
        return GetPID(cameraHandle);
    }

    return 0;
}

int CameraInterfaceManager::GetDPCLevel()
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        return GetPropValue(TUIDP_NOISELEVEL);
    }
    else
    {
         return GetPropValue(TUIDP_DPCLEVEL);
    }
}

void CameraInterfaceManager::GetDPCLevelRange(double &minVal, double &maxVal)
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        GetPropRange(TUIDP_NOISELEVEL, minVal, maxVal);
    }
    else
    {
        GetPropRange(TUIDP_DPCLEVEL, minVal, maxVal);
    }
}

int CameraInterfaceManager::GetDPCLevelStep()
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        return GetPropStep(TUIDP_NOISELEVEL);
    }
    return GetPropStep(TUIDP_DPCLEVEL);
}

double CameraInterfaceManager::GetDPCLevelDefault()
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        return GetPropDefaultValue(TUIDP_NOISELEVEL);
    }
    return GetPropDefaultValue(TUIDP_DPCLEVEL);
}

void CameraInterfaceManager::SetDPCLevel(int value)
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        SetPropValue(TUIDP_NOISELEVEL, value);
    }
    else
    {
        SetPropValue(TUIDP_DPCLEVEL, value);
    }
}

void CameraInterfaceManager::SetDefaultDPCLevel()
{
    if (IsSupportProp(TUIDP_NOISELEVEL))
    {
        SetDPCLevel(GetPropDefaultValue(TUIDP_NOISELEVEL));
    }
    else
    {
        SetDPCLevel(GetPropDefaultValue(TUIDP_DPCLEVEL));
    }
}

bool CameraInterfaceManager::IsDSNUOn()
{
    double minValue, maxValue;
    GetGlobalGainRange(minValue, maxValue);
    if (maxValue - minValue == 5)
    {
        return GetGlobalGain() < 3;
    }
    return true;
}

bool CameraInterfaceManager::IsFrameDataActualBits()
{
    int bit = GetBitOfDepth();

    return bit != 8 && bit != 16;
}

int CameraInterfaceManager::GetFrameDataActualBits()
{
    return GetBitOfDepth();
}

char *CameraInterfaceManager::GetPGAGainString()
{
    vector<char *> list;
    GetPGAGainList(list);
    if (GetPGAGain() < list.size())
    {
        return list.at(GetPGAGain());
    }
    return NULL;
}

void CameraInterfaceManager::SetAutoWhiteBalance(bool checked)
{
    SetCapaValue(TUIDC_ATWBALANCE, checked ? 2 : 0);
    if (!checked)
    {
        SetRedGain(GetRedGain());
        SetGreenGain(GetGreenGain());
        SetBlueGain(GetBlueGain());
    }
}

bool CameraInterfaceManager::IsGreenGainEnable()
{
    if (!IsSupportProp(TUIDP_CHNLGAIN))
    {
        return false;
    }
    double minVal, maxVal;
    GetGreenGainRange(minVal, maxVal);
    if ((int)maxVal == 0)
    {
        return false;
    }

    return true;
}

int CameraInterfaceManager::GetColorTemperatureIndex()
{
    int red = GetRedGain();
    int green = GetGreenGain();
    int blue = GetBlueGain();
    uint value = 0;
    TUCAM_Index_GetColorTemperature(cameraHandle, red, green, blue, &value);
    return value;
}

char *CameraInterfaceManager::GetColorTemperatureText()
{
    TUCAM_VALUE_TEXT valText;
    valText.nID = TUIDP_CLRTEMPERATURE;
    valText.dbValue = GetColorTemperatureIndex();
    valText.nTextSize = 32;
    valText.pText = new char[32];
    TUCAM_Prop_GetValueText(cameraHandle, &valText);
    return valText.pText;
}

int CameraInterfaceManager::GetZeroTemperature()
{
    return GetIntInfo(TUIDI_ZEROTEMPERATURE_VALUE, 0);
}

bool CameraInterfaceManager::SetAppendRecordMode(int mode) { return TUCAMRET_SUCCESS == TUCAM_Rec_SetAppendMode(cameraHandle, mode); }

bool CameraInterfaceManager::StartRecord(double fps, int codec, char *path)
{
    TUCAM_REC_SAVE recordSave;
    recordSave.fFps = fps;
    recordSave.nCodec = codec;
    recordSave.pstrSavePath = path;
    return TUCAMRET_SUCCESS == TUCAM_Rec_Start(cameraHandle, recordSave);
}

bool CameraInterfaceManager::AppendRecordFrame(TUCAM_FRAME *frame) { return TUCAMRET_SUCCESS == TUCAM_Rec_AppendFrame(cameraHandle, frame); }
bool CameraInterfaceManager::StopRecord() { return TUCAMRET_SUCCESS == TUCAM_Rec_Stop(cameraHandle); }

bool CameraInterfaceManager::AllocBuffer(TUCAM_FRAME *frame) { return TUCAMRET_SUCCESS == TUCAM_Buf_Alloc(cameraHandle, frame); }
bool CameraInterfaceManager::ReleaseBuffer() { return TUCAMRET_SUCCESS == TUCAM_Buf_Release(cameraHandle); }
bool CameraInterfaceManager::WaitAbort() { return TUCAMRET_SUCCESS == TUCAM_Buf_AbortWait(cameraHandle); }
bool CameraInterfaceManager::WaitForFrame(TUCAM_FRAME *frame, int timeout) { return TUCAMRET_SUCCESS == TUCAM_Buf_WaitForFrame(cameraHandle, frame, timeout); }

bool CameraInterfaceManager::CopyFrame(TUCAM_FRAME *frame)
{
    return TUCAMRET_SUCCESS == TUCAM_Buf_CopyFrame(cameraHandle, frame);
}

bool CameraInterfaceManager::AttachBuffer(uchar *buffer, int size) { return TUCAMRET_SUCCESS == TUCAM_Buf_Attach(cameraHandle, buffer, size); }
bool CameraInterfaceManager::DetachBuffer() { return TUCAMRET_SUCCESS == TUCAM_Buf_Detach(cameraHandle); }

bool CameraInterfaceManager::StartCapture(int mode) { return TUCAMRET_SUCCESS == TUCAM_Cap_Start(cameraHandle, mode); }
bool CameraInterfaceManager::StopCapture() { return TUCAMRET_SUCCESS == TUCAM_Cap_Stop(cameraHandle); }

bool CameraInterfaceManager::IsSupportTrigger()
{
    TUCAM_TRIGGER_ATTR trigger;
    return TUCAMRET_SUCCESS == TUCAM_Cap_GetTrigger(cameraHandle, &trigger);
}

void CameraInterfaceManager::SetTriggerBufFrames(int bufferFrames)
{
    TUCAM_TRIGGER_ATTR attr;
    GetTrigger(&attr);
    attr.nBufFrames = min(max(bufferFrames, 1), 1000000);
    SetTrigger(attr);
}

int CameraInterfaceManager::GetTriggerBufFrames()
{
    TUCAM_TRIGGER_ATTR attr;
    GetTrigger(&attr);
    return attr.nBufFrames;
}

bool CameraInterfaceManager::SoftwareTriggerSnap() { return TUCAMRET_SUCCESS == TUCAM_Cap_DoSoftwareTrigger(cameraHandle); }
bool CameraInterfaceManager::SetTrigger(const TUCAM_TRIGGER_ATTR &attr)
{
    return TUCAMRET_SUCCESS == TUCAM_Cap_SetTrigger(cameraHandle, attr);
}
bool CameraInterfaceManager::GetTrigger(TUCAM_TRIGGER_ATTR *attr)
{
    return TUCAMRET_SUCCESS == TUCAM_Cap_GetTrigger(cameraHandle, attr);
}
bool CameraInterfaceManager::IsSupportTriggerOut()
{
    TUCAM_TRGOUT_ATTR triggerout;
    return (TUCAMRET_SUCCESS == TUCAM_Cap_GetTriggerOut(cameraHandle, &triggerout));
}

bool CameraInterfaceManager::SetTriggerOut(const TUCAM_TRGOUT_ATTR &attr)
{
    return TUCAMRET_SUCCESS == TUCAM_Cap_SetTriggerOut(cameraHandle, attr);
}

bool CameraInterfaceManager::SetTriggerOut(int port, int mode, int edge, int delayTime, int width)
{
    TUCAM_TRGOUT_ATTR attr;
    attr.nTgrOutPort = port;
    attr.nTgrOutMode = mode;
    attr.nEdgeMode = edge;
    attr.nDelayTm = delayTime;
    attr.nWidth = width;
    return SetTriggerOut(attr);
}

bool CameraInterfaceManager::GetTriggerOut(TUCAM_TRGOUT_ATTR *attr)
{
    return TUCAMRET_SUCCESS == TUCAM_Cap_GetTriggerOut(cameraHandle, attr);
}

bool CameraInterfaceManager::IsSupportROI()
{
    TUCAM_ROI_ATTR attr;
    return TUCAMRET_SUCCESS == TUCAM_Cap_GetROI(cameraHandle, &attr);
}

bool CameraInterfaceManager::GetROI(TUCAM_ROI_ATTR *attr) { return TUCAMRET_SUCCESS == TUCAM_Cap_GetROI(cameraHandle, attr); }
bool CameraInterfaceManager::SetROI(TUCAM_ROI_ATTR &attr)
{
    attr.nHOffset = attr.nHOffset >> 2 << 2;
    attr.nVOffset = attr.nVOffset >> 2 << 2;
    attr.nWidth = attr.nWidth >> 2 << 2;
    attr.nHeight = attr.nHeight >> 2 << 2;
    mutex.lock();
    bool succeedFlag = TUCAMRET_SUCCESS == TUCAM_Cap_SetROI(cameraHandle, attr);
    mutex.unlock();
    return succeedFlag;
}

bool CameraInterfaceManager::SetROI(bool enabled)
{
    TUCAM_ROI_ATTR roi;
    GetROI(&roi);
    roi.bEnable = enabled;
    return SetROI(roi);
}

bool CameraInterfaceManager::IsRotate90Degree()
{
    int rotate = GetRotate();
    if (1 == rotate || 2 == rotate)
    {
        return true;
    }
    return false;
}

int CameraInterfaceManager::GetRotate()
{
    int rotateR = GetRightRotate90Degree();
    int rotateL = GetLeftRotate90Degree();
    int rotate = rotateR | (rotateL ? 2 : 0);
    return rotate;
}

int CameraInterfaceManager::GetRotateDegree()
{
    int rotate = GetRotate();
    if (rotate == 0)
    {
        return 0;
    }
    else if (rotate == 1)
    {
        return 90;
    }
    else if (rotate == 2)
    {
        return 270;
    }
    return 180;
}

void CameraInterfaceManager::SetRightRotate()
{
    int rotate = GetRotate();
    if (rotate == 0)
    {
        SetRightRotate90Degree(true);
    }
    else if (rotate == 1)
    {
        SetHorizontalMirror(!CameraInterfaceManager::GetInstance()->GetHorizontalMirror());
        SetVerticalMirror(!CameraInterfaceManager::GetInstance()->GetVerticalMirror());

        SetLeftRotate90Degree(true);
    }
    else if (rotate == 2)
    {
        SetLeftRotate90Degree(false);
    }
    else
    {
        SetHorizontalMirror(!CameraInterfaceManager::GetInstance()->GetHorizontalMirror());
        SetVerticalMirror(!CameraInterfaceManager::GetInstance()->GetVerticalMirror());

        SetRightRotate90Degree(false);
    }
}

bool CameraInterfaceManager::SetGetDataCallBack(void (*callBackFunction)(void*), void *userContext)
{
    return TUCAMRET_SUCCESS == TUCAM_Buf_DataCallBack(cameraHandle, (BUFFER_CALLBACK)callBackFunction, userContext);
}

bool CameraInterfaceManager::GetRAWData(PTUCAM_RAWIMG_HEADER frame)
{
    return TUCAMRET_SUCCESS == TUCAM_Buf_GetData(cameraHandle, frame);
}
