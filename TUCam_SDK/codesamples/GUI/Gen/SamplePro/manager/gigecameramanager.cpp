#include "gigecameramanager.h"
#include "globalsubjectapi.h"
#include <QStringList>

#define NAME_SIZE        100

GigECameraManager::GigECameraManager(HDTUCAM cameraHandle) : CameraInterfaceManager(cameraHandle)
{    
    nodeName = new char[NAME_SIZE];
}

char *GigECameraManager::GetFirmwareVersion()
{
    char *str = new char[128];
    memset(str, 0, 128);
    GetGigeElementString("DeviceVersion", str);
    return str;
}

char *GigECameraManager::GetSN()
{
    char *sn = new char[TUSN_SIZE];
    memset(sn, 0, TUSN_SIZE);
    GetGigeElementString("DeviceID", sn);
    return sn;
}

void GigECameraManager::GetElementList(vector<char *> &list, const char name[])
{
    GetGenICamElementList(name, list);
}

int GigECameraManager::GetElementValue(const char name[])
{
    return GetGigeElementValue(name);
}

void GigECameraManager::SetElementValue(const char name[], int index)
{
    SetGigeElementValue(name,index);
}

char *GigECameraManager::GetElementString(const char name[])
{
    return GetGenICamElementString(name);
}

void GigECameraManager::SetChannelControl(const char name[], int value)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    node.nVal = value;
    SetGenicamElement(&node);
}

double GigECameraManager::GetElementdBValue(const char name[])
{
    return GetGigeElementDoubleValue(name);
}

void GigECameraManager::SetElementdBValue(const char name[], double index)
{
    SetGenICamElementDoubleValue(name,index);
}

void GigECameraManager::GetResolutionList(vector<char *> &list)
{
    GetGenICamElementList("Binning", list);
}

void GigECameraManager::GetGenICamElementList(const char name[], vector<char *> &list)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    int isSuccess = GetGenicamElementAttr(&node);
    if (TUCAMRET_SUCCESS == isSuccess)
    {
        list.clear();
        for (int i = 0; i <= node.nMax; ++i)
        {
            char *text = new char[64];
            strcpy(text, *(node.pEntries + i));
            list.push_back(text);
        }
    }
}

int GigECameraManager::GetResolution()
{
    return GetGigeElementValue("Binning");
}

void GigECameraManager::SetResolution(int index)
{
    SetGigeElementValue("Binning", index);
}

void GigECameraManager::GetImageModeList(vector<char *> &list)
{
    GetGenICamElementList("ImageSelect", list);
}

int GigECameraManager::GetImageMode()
{
    return GetGigeElementValue("ImageSelect");
}

void GigECameraManager::SetImageMode(int index)
{
    SetGigeElementValue("ImageSelect", index);
}

bool GigECameraManager::IsPRNUOn()
{
    return GetGigeElementValue("PRNU");
}

void GigECameraManager::SetPRNU(bool value)
{
    SetGigeElementValue("PRNU", value);
}

bool GigECameraManager::IsDSNUOn()
{
    return GetGigeElementValue("DSNU");
}

void GigECameraManager::SetDSNU(bool value)
{
    SetGigeElementValue("DSNU", value);
}

void GigECameraManager::DSNUGenerateAll()
{
    SetGigeElementValue("DSNUGenerateAll");
}

void GigECameraManager::DSNUSave()
{
    SetGigeElementValue("DSNUSave");
}

void GigECameraManager::DSNULoad()
{
    SetGigeElementValue("DSNULoad");
}

void GigECameraManager::PRNUGenerate()
{
    SetGigeElementValue("PRNUGenerate");
}

void GigECameraManager::PRNUSave()
{
    SetGigeElementValue("PRNUSave");
}

void GigECameraManager::PRNUFactorySave()
{
    SetGigeElementValue("PRNUFactorySave");
}

void GigECameraManager::PRNULoad()
{
    SetGigeElementValue("PRNULoad");
}

int GigECameraManager::GetPRNUSelector()
{
    return GetGigeElementValue("PRNUSelector");
}

void GigECameraManager::SetPRNUSelector(int value)
{
    SetGigeElementValue("PRNUSelector", value);
}

double GigECameraManager::GetGain()
{
    return GetGigeElementValue("GainMode");
}

double GigECameraManager::GetExposureTime()
{
    return GetGigeElementValue("ExposureTime(us)") / 1000.0;
}

qint64 GigECameraManager::GetGigeElementValue(const char name[], TUXML_DEVICE xml)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if (TUCAMRET_SUCCESS != GetGenicamElementAttr(&node, xml))
    {
        return 0;
    }
    GetGenicamElement(&node, xml);
    int value = node.nVal;
    return value;
}

void GigECameraManager::SetExposureTime(double value)
{
    SetGigeElementValue("ExposureTime(us)", value * 1000);
}

void GigECameraManager::SetGigeElementValue(const char name[], qint64 value, TUELEM_TYPE type)
{
    TUCAM_ELEMENT node;
    if (type >= 0)
    {
        node.Type = type;
    }
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if (TUCAMRET_SUCCESS != GetGenicamElementAttr(&node))
    {
        return;
    }
    if (node.nVal == value)
    {
        return;
    }

    node.nVal = value;
    SetGenicamElement(&node);
}

void GigECameraManager::SetGigeElementValue(const char name[], qint64 value, TUXML_DEVICE xml)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if (TUCAMRET_SUCCESS != GetGenicamElementAttr(&node, xml))
    {
        return;
    }
    if (node.nVal == value)
    {
        return;
    }

    node.nVal = value;
    SetGenicamElement(&node, xml);
}

void GigECameraManager::SetGigeElementValue(const char name[])
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if (TUCAMRET_SUCCESS != GetGenicamElementAttr(&node))
    {
        return;
    }
    SetGenicamElement(&node);
}

void GigECameraManager::GetGigeElementString(const char name[], char *value)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    GetGenicamElementAttr(&node);
    node.pTransfer = value;
    GetGenicamElement(&node);
}

bool GigECameraManager::IsSupportGenicamCamera()
{
    TUCAM_ELEMENT node;
    node.pName = (char *)"Root";
    return TUCAMRET_SUCCESS == GetGenicamElementNext(&node, TU_CAMERA_XML);
}

bool GigECameraManager::IsSupportGenicamCameralink()
{
    TUCAM_ELEMENT node;
    node.pName = (char *)"Root";
    return TUCAMRET_SUCCESS == GetGenicamElementNext(&node, TU_CAMERALINK_XML);
}

int GigECameraManager::GetBinning()
{
    return GetGigeElementValue("Binning");
}

char *GigECameraManager::GetBinString()
{
    return GetGenICamElementString("Binning");
}

void GigECameraManager::SetBinning(int value)
{
    SetGigeElementValue("Binning",value);
}

char *GigECameraManager::GetBinningTypeString()
{
    return GetGenICamElementString("BinningType");
}

void GigECameraManager::SetBinningType(int gain)
{
    SetGigeElementValue("BinningType",gain);
}

int GigECameraManager::GetBinningType()
{
     return GetGigeElementValue("BinningType");
}

bool GigECameraManager::IsSupportCallBackRawImage()
{
    TUCAM_ELEMENT node;
    node.pName = nodeName;
    strcpy(node.pName, "CallBackRawImage");
    return TUCAMRET_SUCCESS == GetGenicamElement(&node);
}

void GigECameraManager::SetCallBackRawImageEnable(int value)
{
    TUCAM_ELEMENT node;
    node.pName = nodeName;
    strcpy(node.pName, "CallBackRawImage");
    node.nVal = value;
    SetGenicamElement(&node);
}

bool GigECameraManager::GetCallBackRawImageEnable()
{
    TUCAM_ELEMENT node;
    node.pName = nodeName;
    strcpy(node.pName, "CallBackRawImage");
    if(TUCAMRET_SUCCESS != GetGenicamElement(&node))
    {
        return false;
    }
    return (bool)node.nVal;
}

int GigECameraManager::GetGenicamElementAttr(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml)
{
    qMutex.lock();
    int ret = TUCAM_GenICam_ElementAttr(cameraHandle, pNote, pNote->pDisplayName, Xml);
    qMutex.unlock();
    return ret;
}

int GigECameraManager::GetGenicamElementNext(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml)
{
    qMutex.lock();
    int ret = TUCAM_GenICam_ElementAttrNext(cameraHandle, pNote, pNote->pName, Xml);
    qMutex.unlock();
    return ret;
}

int GigECameraManager::GetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml)
{
    qMutex.lock();
    int ret = TUCAM_GenICam_GetElementValue(cameraHandle, pNote, Xml);
    qMutex.unlock();
    return ret;
}

int GigECameraManager::SetGenicamElement(PTUCAM_ELEMENT pNote, TUXML_DEVICE Xml)
{
    qMutex.lock();
    int ret = TUCAM_GenICam_SetElementValue(cameraHandle, pNote, Xml);
    qMutex.unlock();
    return ret;
}

double GigECameraManager::GetTemperature()
{
    return GetGigeElementDoubleValue("DeviceTemperature");
}

char *GigECameraManager::GetSensorModeString()
{
    return GetGenICamElementString("SensorMode");
}

int GigECameraManager::GetSensorMode()
{
    return GetGigeElementValue("SensorMode");
}

void GigECameraManager::SetSensorMode(int value)
{
    SetGigeElementValue("SensorMode", value);
}

char *GigECameraManager::GetImageSelectString()
{
    return GetGenICamElementString("ImageSelect");
}

int GigECameraManager::GetImageSelect()
{
    return GetGigeElementValue("ImageSelect");
}

void GigECameraManager::SetImageSelect(int value)
{
    SetGigeElementValue("ImageSelect", value);
}

int GigECameraManager::GetGainMode()
{
    return GetGigeElementValue("GainMode");
}

void GigECameraManager::SetGainMode(int value)
{
    SetGigeElementValue("GainMode", value);
}

char *GigECameraManager::GetPGAHighString()
{
    return GetGenICamElementString("PGAHigh");
}

int GigECameraManager::GetPGAHigh()
{
    return GetGigeElementValue("PGAHigh");
}

void GigECameraManager::SetPGAHigh(int value)
{
    SetGigeElementValue("PGAHigh", value);
}

char *GigECameraManager::GetPGALowString()
{
    return GetGenICamElementString("PGALow");
}

int GigECameraManager::GetPGALow()
{
    return GetGigeElementValue("PGALow");
}

void GigECameraManager::SetPGALow(int value)
{
    SetGigeElementValue("PGALow", value);
}

double GigECameraManager::GetGigeElementDoubleValue(const char name[])
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    GetGenicamElementAttr(&node);
    GetGenicamElement(&node);

    return node.dbVal;
}

void GigECameraManager::SetGenICamElementDoubleValue(const char name[], double value)
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if (TUCAMRET_SUCCESS != GetGenicamElementAttr(&node))
    {
        return;
    }
    node.dbVal = value;
    SetGenicamElement(&node);
}

char *GigECameraManager::GetGenICamElementString(const char name[])
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    if(TUCAMRET_SUCCESS != TUCAM_GenICam_ElementAttr(cameraHandle, &node, node.pDisplayName))
    {
        return (char *)"";
    }

    char *str = new char[100];
    strcpy(str, *(node.pEntries + node.nVal));
    return str;
}

bool GigECameraManager::IsSupport(const char name[])
{
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name);
    return TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttr(cameraHandle, &node, node.pDisplayName);
}

int GigECameraManager::GetSensorWidth()
{
    qint64 width = GetGigeElementValue("SensorWidth");

    if (0 == width)
    {
        return GetGigeElementValue("WidthMax");
    }

    return width;
}

int GigECameraManager::GetSensorHeight()
{
    qint64 height = GetGigeElementValue("SensorHeight");

    if (0 == height)
    {
        return GetGigeElementValue("HeightMax");
    }

    return height;
}
