#include "genicammanager.h"
#include "globalsubjectapi.h"
#include "cameramanager.h"
#include <QSettings>
GenicamManager *GenicamManager::instance = NULL;

GenicamManager *GenicamManager::GetInstance()
{
    if (NULL == instance)
    {
        instance = new GenicamManager;
    }
    return instance;
}

GenicamManager::GenicamManager()
{
    Init();
}

void GenicamManager::Init()
{
    visibilityEnable = true;
    visibilityList.clear();
    visibilityList << "Beginner" << "Expert" << "Guru";

    commonNameList.clear();
}

void GenicamManager::SetDefault()
{
    Init();
}

bool GenicamManager::IsSupportTDI()
{
    return false;
}

void GenicamManager::SetVisibilityCheck(bool value)
{
   visibilityEnable = value;
}

QStringList GenicamManager::GetEnumNameList(QString name)
{
    QStringList list;
    list.clear();
    GetEnumList(list, name);
    return list;
}

void GenicamManager::SetCommonNameList(QString name)
{
    commonNameList.push_back(name);
}

void GenicamManager::SetCurrentValue(int value, QString name)
{
    TUCAM_ELEMENT node;
    GetNode(node, name);
    node.nVal = min(max(((0 == node.nStep) ? value : (value / node.nStep) * node.nStep), node.nMin), node.nMax);
    SetNode(node, name);
    UpdateUI();
}

void GenicamManager::SetCurrentdbValue(double value, QString name)
{
    TUCAM_ELEMENT node;
    GetNode(node, name);
    node.dbVal = min(max(value, node.dbMin), node.dbMax);
    SetNode(node, name);
    UpdateUI();
}

bool GenicamManager::GetNodeEnable(QString name)
{
    TUCAM_ELEMENT node;
    GetNode(node, name);
    if(TU_AM_WO == node.Access || TU_AM_RW == node.Access)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int GenicamManager::GetCurrentValue(QString name)
{
    int value = 0;
    TUCAM_ELEMENT node;

    if(!GetNode(node, name))
        return value;

    value = node.nVal;
    return value;
}

double GenicamManager::GetCurrentdbValue(QString name)
{
    double value = 0;
    TUCAM_ELEMENT node;

    if(!GetNode(node, name))
        return value;

    value = node.dbVal;
    return value;
}

void GenicamManager::UpdateUI()
{
    CameraManager::GetInstance()->Notify(MESSAGE_GENICAM_CONTROL, 0);
}

void GenicamManager::ResetUI()
{
    CameraManager::GetInstance()->Notify(MESSAGE_GENICAM_RESET, 0);
}

void GenicamManager::UpdateDepth()
{
    LimitBufferHeight();
    CameraManager::GetInstance()->Notify(MESSAGE_UPDATE_DEPTH, 0);
}

void GenicamManager::UpdateLevelsRange()
{
    CameraManager::GetInstance()->Notify(MESSAGE_UPDATE_LEVELS_RANGE, 0);
}

bool GenicamManager::GetEnumList(QStringList &enumList, QString name)
{
    TUCAM_ELEMENT node;
    if(!GetNode(node, name))
        return false;

    enumList.clear();
    for (int i = 0; i <= node.nMax; ++i)
    {
        enumList.append(*(node.pEntries + i));
    }

    return true;
}

bool GenicamManager::GetNode(TUCAM_ELEMENT &node, QString name, TUXML_DEVICE Xml)
{
    char nodeName[100] = {0};
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name.toLocal8Bit().data());
    return TUCAMRET_SUCCESS == CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node, Xml);
}

void GenicamManager::SetNode(TUCAM_ELEMENT &node, QString name, TUXML_DEVICE Xml)
{
    char nodeName[100] = {0};
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, name.toLocal8Bit().data());
    CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, Xml);
}

void GenicamManager::LimitBufferHeight()
{
    int maxHeight = 1;

    maxHeight = GetMaxHeight();

    TUCAM_ELEMENT node;
    if(GetNode(node, "SegmentsPerBuffer", TU_CAMERALINK_XML))
    {
        qDebug("[LimitBufferHeight] SegmentsPerBuffer maxHeight = %d, height = %d", maxHeight, node.nVal);
        if(node.nVal > maxHeight)
        {
            node.nVal = maxHeight;
            SetNode(node, "SegmentsPerBuffer", TU_CAMERALINK_XML);
            return;
        }
    }

    if(GetNode(node, "BufferHeight", TU_CAMERALINK_XML))
    {
        qDebug("[LimitBufferHeight] SegmentsPerBuffer maxHeight = %d, height = %d", maxHeight, node.nVal);
        if(node.nVal > maxHeight)
        {
            node.nVal = maxHeight;
            SetNode(node, "BufferHeight", TU_CAMERALINK_XML);
            return;
        }
    }
}

void GenicamManager::LimitHeight(TUCAM_ELEMENT &node)
{
    int maxHeight = 1;
    int value     = node.nVal;

    if (0 == strcmp(node.pDisplayName, "SegmentsPerBuffer") || 0 == strcmp(node.pDisplayName, "BufferHeight"))
    {
        maxHeight = GetMaxHeight();
        node.nVal = qMax(qMin(value, maxHeight), 1);
        qDebug("[LimitHeight] maxFrames = %d", maxHeight);
    }
}

int GenicamManager::GetMaxHeight()
{
    return 10000;
}
