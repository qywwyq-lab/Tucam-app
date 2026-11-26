#include "PanelAttributeDevice.h"
#include <QFile>
#include <QTextStream>
#include "tucommondef.h"

#define PRINTF_TEMPERATURE_LOG
#ifdef PRINTF_TEMPERATURE_LOG
const int TEMPERATURE_TIME = 30;
static int g_times = TEMPERATURE_TIME;
static int g_times2 = TEMPERATURE_TIME;
#endif

const double MAX_WARNING_TEMPERATURE = 80.00;  //warn when it's over 80 degrees
const double CLOSE_WARNING_TEMPERATURE = 75.00;  //turn off the pop-up when it's below 75 degrees
const double DOUBLE_ZERO = 0.000001;

CPanelAttributeDevice::CPanelAttributeDevice(TUCAM_OPEN &opCam, QWidget *parent) :
    QWidget(parent)
{
    setGeometry(0, 0, 296, 480);

    m_pTPBGrp    = NULL;
    m_pVEFGrp    = NULL;
    m_pVPMGrp    = NULL;
    m_pCommdFactory = NULL;
    m_pCommdManager = NULL;

    m_bIsChanged = true;

    m_tmptoi.clear();
    m_tmitop.clear();
    m_timeMap.clear();
    m_refreshMap.clear();

    m_opCam = opCam;
    m_nTmID = 0;
    m_dbTemp = 0;
    m_bTime = false;
    m_mutex = new QMutex();
    m_itemEnable = true;
    m_visbility = TU_VS_Guru;
    m_bTrigger = false;
    m_bRam = false;
    m_isSlaveDev = false;

    DEB_PRINT("GraphicsPropertyUI initialized");
}

CPanelAttributeDevice::~CPanelAttributeDevice()
{
    if (NULL != m_mutex)
    {
        delete m_mutex;
        m_mutex = NULL;
    }
    UnInitGraphicsPropertyUI();
}

void CPanelAttributeDevice::SetParent(void *pParam)
{
    InitGraphicsPropertyUI();
}

void CPanelAttributeDevice::SetopCam(TUCAM_OPEN &opCam)
{
    m_opCam = opCam;
}

HDTUCAM CPanelAttributeDevice::getCamHandle()
{
    return m_opCam.hIdxTUCam;
}

void CPanelAttributeDevice::RefreshValue()
{
    OnRefreshMap("Root");
}

void CPanelAttributeDevice::InitGraphicsPropertyUI()
{
    TUCAM_DELOBJ(m_pTPBGrp);
    TUCAM_DELOBJ(m_pVEFGrp);
    TUCAM_DELOBJ(m_pVPMGrp);

    TUCAM_DELOBJ(m_pCommdFactory);
    TUCAM_DELOBJ(m_pCommdManager);

    if(NULL != m_opCam.hIdxTUCam)
    {
        QtProperty *groupItem = NULL;
        QtProperty *group[MAX_GROUP] = {NULL};

        QtVariantProperty *Item = NULL;
        QStringList lstContent;
        QString str;

        //	ParseFeatures
        char *pData = NULL;
        TUCAM_ELEMENT node;
        INT   Level = 0;

        m_pTPBGrp = new QtTreePropertyBrowser(this);
        m_pVEFGrp = new QtVariantEditorFactory(this);
        m_pVPMGrp = new QtVariantPropertyManager(this);
        m_pCommdFactory = new TUStringFactory(this);
        m_pCommdManager = new TUStringPropertyManager(this);

        char name[] = "Root";
        node.pName = name;
        while(TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttrNext(m_opCam.hIdxTUCam, &node, node.pName))
        {
            if (node.pName != NULL)
            {
                switch (node.Type)
                {
                case TU_ElemCategory:
                {
                    Level = TUMAX(node.Level, 0);
                    group[Level] = m_pVPMGrp->addProperty(QtVariantPropertyManager::groupTypeId(), node.pName);

                    if (0 == Level)
                    {
                        groupItem  = group[Level];
                        m_pTPBGrp->addProperty(groupItem);
                        m_pTPBGrp->setExpanded(m_pTPBGrp->currentItem(), false);
                    }
                    else
                    {
                        group[Level-1]->addSubProperty(group[Level]);
                        groupItem = group[Level];
                    }
                    m_pTPBGrp->setFactoryForManager(m_pVPMGrp, m_pVEFGrp);
                    continue;
                }

                case TU_ElemBoolean:
                    Item = m_pVPMGrp->addProperty(QVariant::Bool, node.pName);
                    Item->setValue(node.nVal);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemInteger:

                    if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                    {
                        Item = m_pVPMGrp->addProperty(QVariant::String, node.pName);
                        str = IPV4IntegerToString(node.nVal);
                        Item->setValue(str);
                    }
                    else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                    {
                        Item = m_pVPMGrp->addProperty(QVariant::String, node.pName);
                        str = MACIntegerToString(node.nVal);
                        Item->setValue(str);
                    }
                    else if (TU_REPRESENTATION_TIMESTAMP == node.Representation)
                    {
                        Item = m_pVPMGrp->addProperty(QVariant::String, node.pName);
                        str = StampIntegerToString(node.nVal);
                        Item->setValue(str);
                    }
                    else
                    {
                        Item = m_pVPMGrp->addProperty(QVariant::Double, node.pName);
                        Item->setAttribute(QLatin1String("minimum"), node.nMin);
                        Item->setAttribute(QLatin1String("maximum"), node.nMax);
                        Item->setAttribute(QLatin1String("singleStep"), node.nStep);
                        Item->setAttribute(QLatin1String("decimals"), 0);
                        Item->setValue(node.nVal);
                    }
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemFloat:
                    Item = m_pVPMGrp->addProperty(QVariant::Double, node.pName);
                    Item->setAttribute(QLatin1String("decimals"), 5);
                    Item->setValue(node.dbVal);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemString:

                    pData = new char[node.nMax + 1];
                    memset(pData, 0, node.nMax + 1);
                    node.pTransfer = pData;
                    TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
                    Item = m_pVPMGrp->addProperty(QVariant::String, node.pName);
                    Item->setValue(node.pTransfer);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    TUCAM_DELBUF(pData);
                    break;

                case TU_ElemEnumeration:
                    lstContent.clear();
                    Item = m_pVPMGrp->addProperty(QtVariantPropertyManager::enumTypeId(), node.pName);
                    for (int j = 0; j <= node.nMax; ++j)
                    {
                        pData = *(node.pEntries + j);
                        lstContent.append(pData);
                    }
                    pData = *(node.pEntries + node.nVal);
                    Item->setAttribute(QLatin1String("enumNames"), lstContent);
                    Item->setValue(node.nVal);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemCommand:
                    Item = (QtVariantProperty *)m_pCommdManager->addProperty(node.pName);
                    m_pCommdManager->setValue(Item, "{Command}");

                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    m_pTPBGrp->setFactoryForManager(m_pCommdManager, m_pCommdFactory);

                    break;

                case TU_ElemRegister:
                default: break;
                }

                if (node.Visibility > m_visbility && node.Type != TU_ElemCategory)
                {
                    if (0 == m_pTPBGrp->items(Item).size())
                        continue;
                    QtBrowserItem *pBrwItem = m_pTPBGrp->items(Item).at(0);
                    if (pBrwItem->property() == Item)
                    {
                        m_pTPBGrp->setItemVisible(pBrwItem, false);
                    }
                }

                OnTimeStamp(&node);
                OnTrigger(&node);
            }
        }

        startTime();

        m_pTPBGrp->adjustSize();                                        // 调整尺寸
        m_pTPBGrp->setGeometry(0, 0, 320, 580);
        m_pTPBGrp->setResizeMode(QtTreePropertyBrowser::Interactive);
        m_pTPBGrp->setSplitterPosition(160);

        QList<QtBrowserItem *> list = m_pTPBGrp->topLevelItems();
        QListIterator<QtBrowserItem *> it(list);
        while (it.hasNext()) {
            QtBrowserItem *item = it.next();
            m_pTPBGrp->setExpanded(item, false);
        }

        connect(m_pCommdFactory, SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
        connect(m_pVPMGrp, SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
    }
}

void CPanelAttributeDevice::valueChanged(QtProperty *property, const QVariant &value)
{
    if (!m_tmptoi.contains(property))
        return;

    if (!m_bIsChanged)
        return;

    if(NULL == m_opCam.hIdxTUCam)
        return;

    QString id = m_tmptoi[property];

    if (m_timeMap.contains(id))
        return;

    TUCAM_ELEMENT node;
    QByteArray byte = id.toLocal8Bit();
    node.pName = byte.data();
    TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = TUIDI_CAMERA_LOG;

    if (0 == strcmp(node.pName, "AnalogGain"))
    {
        DEB_PRINT("");
    }

    switch (node.Type)
    {
    case TU_ElemBoolean:
        node.nVal = value.toInt();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);
        break;

    case TU_ElemInteger:
        if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
        {
            node.nVal = IPV4StringToInteger(value.toString());
        }
        else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
        {
            node.nVal = MACStringToInteger(value.toString());
        }
        else
        {
            node.nVal = value.toULongLong();
        }

        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);

        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);

        if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
        {
             m_tmitop[id]->setValue(value.toString());

        }
        else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
        {
             m_tmitop[id]->setValue(value.toString());
        }
        else
        {
             m_tmitop[id]->setValue(node.nVal);
        }
        break;

    case TU_ElemFloat:
        node.dbVal = value.toDouble();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);
        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
        m_tmitop[id]->setValue(node.dbVal);
        break;

    case TU_ElemRegister:
    case TU_ElemString:
    {
        QByteArray byte = value.toString().toLocal8Bit();
        node.pTransfer = byte.data();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);
        break;
    }
    case TU_ElemEnumeration:
        node.nVal = value.toInt();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);
        break;

    case TU_ElemCommand:
        node.nVal = node.nDefault;
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node);
        break;

    default: break;
    }

    if (0 == strcmp(node.pName, "DeviceReset"))
    {
        TUCAM_SLEEP(2000);
        return;
    }

    OnTimeStamp(&node);
    OnTrigger(&node);

    if (0 == strcmp(node.pName, "PixelFormat"))
    {
        emit sglUpdatePropertyElemEnum(this, "SensorBinning"); //Updating slave parameters for the same camera

        emit sglUpdatePropertyElemEnum(this, "BlackLevel"); //Updating slave parameters for the same camera
    }
    if (0 == strcmp(node.pName, "SensorBinning"))
    {
        emit sglUpdatePropertyElemEnum(this, "PixelFormat"); //Updating slave parameters for the same camera
    }
    if (0 == strcmp(node.pName, "BinningHorizontal") || 0 == strcmp(node.pName, "LineInfo"))
    {
        emit sglUpdatePropertyElemRange(this, "Width"); //Updating slave parameters for the same camera
    }
    emit sglRefreshUI("root");
    refreshPropertyAll();
	
    qDebug("Id name = %s", id.toLocal8Bit().data());

}

void CPanelAttributeDevice::OnTimeStamp(PTUCAM_ELEMENT pNode)
{
    if (NULL == m_opCam.hIdxTUCam)
    {
        return;
    }

    PCHAR pData = NULL;

    if (0 == strcmp(pNode->pName, "ImageStamping") || 0 == strcmp(pNode->pName, "TimeStamp"))
    {
        pData = *(pNode->pEntries + pNode->nVal);

        if (NULL == pData)
        {
            return;
        }

        if (0 == strcmp(pData, "ON"))
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLETIMESTAMP, 1);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLETIMESTAMP, 0);
        }
    }
}

void CPanelAttributeDevice::OnTrigger(PTUCAM_ELEMENT pNode)
{
    if (NULL == m_opCam.hIdxTUCam)
    {
        return;
    }

    PCHAR pData = NULL;
    TUCAM_ELEMENT node;

    if (0 == strcmp(pNode->pName, "TriggerMode") || 0 == strcmp(pNode->pName, "TriggerSource"))
    {
        QString idStr("TriggerMode");
        QByteArray byte0 = idStr.toLocal8Bit();
        node.pName = byte0.data();
        TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);

        pData = *(node.pEntries + node.nVal);

        if (NULL == pData)
        {
            return;
        }

        if (0 == strcmp(pData, "On"))
        {
            idStr = "TriggerSource";
            QByteArray byte = idStr.toLocal8Bit();
            node.pName = byte.data();
            TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
            pData = *(node.pEntries + node.nVal);
            if (0 == strcmp(pData, "Software"))
            {
                m_bTrigger = TRUE;
                m_bRam = TRUE;
            }
            else
            {
                m_bTrigger = TRUE;
                m_bRam = TRUE;
            }
        }
        else
        {
            m_bRam = FALSE;
            m_bTrigger = FALSE;
        }
    }
}

void CPanelAttributeDevice::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_nTmID)
    {
        if (NULL != m_opCam.hIdxTUCam)
        {
            PCHAR pData = NULL;
            TUCAM_ELEMENT node;
            QString str;
            TSMAPIDTOPROP::iterator it = m_timeMap.begin();
            TSMAPIDTOPROP::iterator itEnd = m_timeMap.end();

            TUCAM_VALUE_INFO valInfo;

            if (NULL !=  m_opCam.hIdxTUCam)
            {
                valInfo.nID = TUIDI_CONNECTSTATUS;
                if(TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
                {
                    if(1 == valInfo.nValue)
                    {
                         killTime();
                    }
                }
            }

            for (; it != itEnd; ++it)
            {
                QByteArray byte = it.key().toLocal8Bit();
                node.pName = byte.data();
                QtVariantProperty *Item = it.value();

                if (NULL == node.pName)
                {
                    continue;
                }

                if(m_mutex->tryLock())
                {
                    TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
                    TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);

                    m_mutex->unlock();

                    switch (node.Type)
                    {
                    case TU_ElemEnumeration:
                        pData = *(node.pEntries + node.nVal);
                        Item->setValue(node.nVal);
                        break;
                    case TU_ElemCommand:
                    case TU_ElemBoolean:
                        break;
                    case TU_ElemInteger:
                        if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                        {
                            str = IPV4IntegerToString(node.nVal);
                            Item->setValue(str);
                        }
                        else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                        {
                            str = MACIntegerToString(node.nVal);
                            Item->setValue(str);
                        }
                        else if (TU_REPRESENTATION_TIMESTAMP == node.Representation)
                        {
                            str = StampIntegerToString(node.nVal);
                            Item->setValue(str);
                        }
                        else
                        {
                            Item->setValue(node.nVal);
                        }
                        break;
                    case TU_ElemFloat:

                        if (0 == strcmp(node.pName, "SensorTemperature"))
                        {
                            if((node.dbVal - m_dbTemp) > 5.0f || (node.dbVal - m_dbTemp) < -5.0f)
                            {
                                m_dbTemp = node.dbVal;
                                valInfo.nID = TUIDI_CAMERA_LOG;
                            }
                        }
                        Item->setValue(node.dbVal);
                        break;

                    case TU_ElemRegister:
                    case TU_ElemString:

                    default: break;
                    }

                    SetElementPropVisiblity(node, Item);

                }
            }
        }
    }
}
void CPanelAttributeDevice::resizeEvent(QResizeEvent *event)
{
    QRect rc = this->parentWidget()->geometry();
    DEB_PRINT("TabWidget size: %d %d", rc.width(), rc.height());
    setGeometry(0, 0, rc.width(), rc.height());

    QWidget::resizeEvent(event);
}

void CPanelAttributeDevice::OnRefreshMap(const QString name)
{
    if (NULL != m_opCam.hIdxTUCam)
    {
        m_bIsChanged = false;
        TUCAM_ELEMENT node;
        QString str;
        PCHAR pData = NULL;
        TSMAPIDTOPROP::iterator it = m_refreshMap.begin();
        TSMAPIDTOPROP::iterator itEnd = m_refreshMap.end();

        for (; it != itEnd; ++it)
        {
            QByteArray byte = it.key().toLocal8Bit();
            node.pName = byte.data();
            QtVariantProperty *Item = it.value();

            if (NULL == node.pName)
            {
                continue;
            }

            m_mutex->lock();
            TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
            m_mutex->unlock();

            if (TU_ElemString != node.Type)
            {
                m_mutex->lock();
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
                m_mutex->unlock();
            }

            Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);

            QByteArray byte1 = name.toLocal8Bit();
            char* name1 = byte1.data();
            if (0 == strcmp(node.pName, name1))
            {
                continue;
            }

            switch (node.Access)
            {
            case TU_AM_WO:
            case TU_AM_RW:Item->setEnabled(m_itemEnable);  break;

            case TU_AM_NI:
            case TU_AM_NA:
            case TU_AM_RO:
            default:Item->setEnabled(false); break;
            }

            switch (node.Type)
            {
            case TU_ElemBoolean:
            case TU_ElemInteger:
            {
                if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                {
                    str = IPV4IntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                {
                    str = MACIntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else
                {
                    Item->setValue(node.nVal);
                }
            }
                break;
            case TU_ElemFloat:
                Item->setValue(node.dbVal);
                break;

            case TU_ElemString:

                pData = new char[node.nMax + 1];
                memset(pData, 0, node.nMax + 1);
                node.pTransfer = pData;
                m_mutex->lock();
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
                m_mutex->unlock();
                Item->setValue(node.pTransfer);
                TUCAM_DELBUF(pData);
                break;

            case TU_ElemEnumeration:
                pData = *(node.pEntries + node.nVal);
                Item->setValue(node.nVal);
                break;

            case TU_ElemCommand:
                break;

            case TU_ElemRegister:
            default: break;
            }

            SetElementPropVisiblity(node, Item);

            if (node.IsLocked)
            {
                Item->setEnabled(false);
            }
            else
            {
                Item->setEnabled((m_itemEnable && (TU_AM_WO == node.Access || TU_AM_RW == node.Access)) ? true : false);
            }

            if (0 == strcmp(node.pName, "DeviceVersion") && QString(node.pTransfer).contains("FF01"))
            {
                m_isSlaveDev = true;
            }
            OnTrigger(&node);
        }
        SetSlaveItemDisable();
        m_bIsChanged = true;
    }
}

void CPanelAttributeDevice::refreshElementItem(const QString &name)
{
    if (!m_opCam.hIdxTUCam || m_refreshMap.contains(name))
        return;

    m_bIsChanged = false;
    TUCAM_ELEMENT node;
    QString str;
    PCHAR pData = NULL;
    QtVariantProperty *Item = NULL;

    Item = m_refreshMap[name];
    if (Item)
    {
        QByteArray byte = name.toLocal8Bit();
        node.pName = byte.data();

        m_mutex->lock();
        TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
        m_mutex->unlock();

        if (TU_ElemString != node.Type)
        {
            m_mutex->lock();
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
            m_mutex->unlock();
        }

        Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);

        switch (node.Access)
        {
        case TU_AM_WO:
        case TU_AM_RW:Item->setEnabled(m_itemEnable);  break;

        case TU_AM_NI:
        case TU_AM_NA:
        case TU_AM_RO:
        default:Item->setEnabled(false); break;
        }

        switch (node.Type)
        {
        case TU_ElemBoolean:
        case TU_ElemInteger:
        {
            if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
            {
                str = IPV4IntegerToString(node.nVal);
                Item->setValue(str);
            }
            else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
            {
                str = MACIntegerToString(node.nVal);
                Item->setValue(str);
            }
            else
            {
                Item->setValue(node.nVal);
                DEB_PRINT("node %s : nVal=%d", node.pName, node.nVal);
            }
        }
            break;
        case TU_ElemFloat:
            Item->setValue(node.dbVal);
            break;

        case TU_ElemString:

            pData = new char[node.nMax + 1];
            memset(pData, 0, node.nMax + 1);
            node.pTransfer = pData;
            m_mutex->lock();
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
            m_mutex->unlock();
            Item->setValue(node.pTransfer);
            TUCAM_DELBUF(pData);
            break;

        case TU_ElemEnumeration:
            pData = *(node.pEntries + node.nVal);
            Item->setValue(node.nVal);
            break;

        case TU_ElemCommand:
            break;

        case TU_ElemRegister:
        default: break;
        }

        SetElementPropVisiblity(node, Item);

        if (node.IsLocked)
        {
            Item->setEnabled(false);
        }
        else
        {
            Item->setEnabled((m_itemEnable && (TU_AM_WO == node.Access || TU_AM_RW == node.Access)) ? true : false);
        }
    }

    m_bIsChanged = true;
}

void CPanelAttributeDevice::refreshElementItemRange(const QString &name)
{
    if (!m_opCam.hIdxTUCam || !m_refreshMap.contains(name))
        return;

    m_bIsChanged = false;
    TUCAM_ELEMENT node;
    QString str;
    QtVariantProperty *Item = NULL;

    Item = m_refreshMap[name];
    if (Item)
    {
        QByteArray byte = name.toLocal8Bit();
        node.pName = byte.data();

        m_mutex->lock();
        TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
        m_mutex->unlock();

        if (TU_ElemInteger == node.Type)
        {
            if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
            {
                str = IPV4IntegerToString(node.nVal);
                Item->setValue(str);
            }
            else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
            {
                str = MACIntegerToString(node.nVal);
                Item->setValue(str);
            }
            else if (TU_REPRESENTATION_TIMESTAMP == node.Representation)
            {
                str = StampIntegerToString(node.nVal);
                Item->setValue(str);
            }
            else
            {
                Item->setAttribute(QLatin1String("minimum"), node.nMin);
                Item->setAttribute(QLatin1String("maximum"), node.nMax);
                Item->setAttribute(QLatin1String("singleStep"), node.nStep);
                Item->setAttribute(QLatin1String("decimals"), 0);
                Item->setValue(node.nVal);
                DEB_PRINT("Cam%d %s val=%d", m_opCam.uiIdxOpen, node.pName, node.nVal);
            }
        }
    }

    m_bIsChanged = true;
}

void CPanelAttributeDevice::refreshElementItemEnum(const QString &idName)
{
    changePropertyElementEnum(idName);
}

void CPanelAttributeDevice::refreshPropertyAll()
{
    if (NULL == m_opCam.hIdxTUCam)
        return;

    m_bIsChanged = false;
    TUCAM_ELEMENT node;
    QString str;
    QStringList lstContent;
    PCHAR pData = NULL;
    TSMAPIDTOPROP::iterator it = m_refreshMap.begin();
    TSMAPIDTOPROP::iterator itEnd = m_refreshMap.end();

    for (; it != itEnd; ++it)
    {
        QByteArray byte = it.key().toLocal8Bit();
        node.pName = byte.data();
        QtVariantProperty *Item = it.value();
        if (NULL == node.pName)
        {
            continue;
        }

        m_mutex->lock();
        TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
        m_mutex->unlock();

        if (TU_ElemString != node.Type)
        {
            m_mutex->lock();
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
            m_mutex->unlock();
        }

        switch (node.Type)
        {
        case TU_ElemBoolean:
        case TU_ElemInteger:
        {
            if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
            {
                str = IPV4IntegerToString(node.nVal);
                Item->setValue(str);
            }
            else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
            {
                str = MACIntegerToString(node.nVal);
                Item->setValue(str);
            }
            else
            {
                Item->setAttribute(QLatin1String("minimum"), node.nMin);
                Item->setAttribute(QLatin1String("maximum"), node.nMax);
                Item->setAttribute(QLatin1String("singleStep"), node.nStep);
                Item->setAttribute(QLatin1String("decimals"), 0);
                Item->setValue(node.nVal);
            }
        }
            break;
        case TU_ElemFloat:
            Item->setValue(node.dbVal);
            break;

        case TU_ElemString:
            pData = new char[node.nMax + 1];
            memset(pData, 0, node.nMax + 1);
            node.pTransfer = pData;
            m_mutex->lock();
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
            m_mutex->unlock();
            Item->setValue(node.pTransfer);
            TUCAM_DELBUF(pData);
            break;

        case TU_ElemEnumeration:
            lstContent.clear();
            for (int j = 0; j <= node.nMax; ++j)
            {
                pData = *(node.pEntries + j);
                lstContent.append(pData);
            }
            pData = *(node.pEntries + node.nVal);
            Item->setAttribute(QLatin1String("enumNames"), lstContent);
            Item->setValue(node.nVal);
            break;

        case TU_ElemCommand:
            break;
        case TU_ElemRegister:
        default: break;
        }

        SetElementPropVisiblity(node, Item);

        if (node.IsLocked)
        {
            Item->setEnabled(false);
        }
        else
        {
            Item->setEnabled((m_itemEnable && (TU_AM_WO == node.Access || TU_AM_RW == node.Access)) ? true : false);
        }
    }

    SetSlaveItemDisable();
    m_bIsChanged = true;
}

void CPanelAttributeDevice::ReconnectCamera()
{
    //UnInitGraphicsPropertyUI();
    InitGraphicsPropertyUI();
}

void CPanelAttributeDevice::SetSlaveItemDisable()
{
    if (!m_isSlaveDev || !m_opCam.hIdxTUCam)
    {
        return;
    }

    QStringList itemNameList = QStringList() << "DeviceScanType";// << "Width" << "Height" << "OffsetX";
    for (int i = 0; i < itemNameList.size(); i++)
    {
        if (!m_refreshMap.contains(itemNameList.at(i)))
        {
            continue;
        }

        QtVariantProperty *Item = NULL;
        Item = m_refreshMap[itemNameList.at(i)];
        if (Item)
        {
            Item->setEnabled(false);
        }
    }
}

void CPanelAttributeDevice::UpdateTECOperationMode()
{
    char name[] = "TECOperationMode";
    TUCAM_ELEMENT node;
    node.pName = name;
    m_mutex->lock();
    if (TUCAMRET_SUCCESS != TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName))
    {
        m_mutex->unlock();
        return;
    }
    if (TUCAMRET_SUCCESS != TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node))
    {
        m_mutex->unlock();
        return;
    }
    m_mutex->unlock();
    if(0 != node.nVal)
    {
        node.nVal = 0;
        m_mutex->lock();
        if (TUCAMRET_SUCCESS != TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node))
        {
            m_mutex->unlock();
            return;
        }
        m_mutex->unlock();
        OnRefreshMap(name);
    }
}

void CPanelAttributeDevice::startTime()
{
    if(!m_bTime)
    {
        m_bTime = true;
        m_nTmID= startTimer(1000);
    }
}

void CPanelAttributeDevice::killTime()
{
    if(m_bTime)
    {
        killTimer(m_nTmID);
        m_bTime = false;
    }
}

void CPanelAttributeDevice::setItemsEnabled(bool en)
{
    emit sglRefreshUI("root");
}

void CPanelAttributeDevice::UnInitGraphicsPropertyUI()
{
    killTime();
    m_tmptoi.clear();
    m_tmitop.clear();
    m_timeMap.clear();
    m_refreshMap.clear();
    m_pTPBGrp->clear();

    TUCAM_DELOBJ(m_pTPBGrp);
    TUCAM_DELOBJ(m_pVEFGrp);
    TUCAM_DELOBJ(m_pVPMGrp);
    TUCAM_DELOBJ(m_pCommdFactory);
    TUCAM_DELOBJ(m_pCommdManager);
}

void CPanelAttributeDevice::AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id)
{
    m_tmitop[id]        = vproperty;
    m_tmptoi[vproperty] = id;

    property->addSubProperty(vproperty);

}

void CPanelAttributeDevice::PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote)
{
    vproperty->setToolTip(pNote->pDesc);

    if(TU_AM_WO == pNote->Access || TU_AM_RW == pNote->Access)
    {
//        vproperty->setEnabled(true);
        vproperty->setEnabled(m_itemEnable);
    }
    else
    {
        vproperty->setEnabled(false);
    }

    if (pNote->PollingTime)    // timer
    {
        m_timeMap[QString(pNote->pName)] = vproperty;
    }
    else
    {
        if (TU_ElemCategory != pNote->Type)
        {
            m_refreshMap[QString(pNote->pName)] = vproperty;
        }
    }
}

void CPanelAttributeDevice::removeAllSubProperty(QtVariantProperty *variProp)
{
    for (int i=variProp->subProperties().count()-1; i>=0; --i)
    {
        variProp->removeSubProperty(variProp->subProperties().at(i));
    }
}

void CPanelAttributeDevice::removeLastSubProperty(QtVariantProperty *variProp)
{
    int i=variProp->subProperties().count()-1;
    variProp->removeSubProperty(variProp->subProperties().at(i));
}

QString CPanelAttributeDevice::IPV4IntegerToString(quint32 ip)
{
    return QString("%1.%2.%3.%4")
            .arg((ip >> 24) & 0xFF)
            .arg((ip >> 16) & 0xFF)
            .arg((ip >> 8) & 0xFF)
            .arg(ip & 0xFF);
}

quint32 CPanelAttributeDevice::IPV4StringToInteger(const QString& ip)
{
    QStringList ips = ip.split(".");
    if(ips.size() == 4)
    {
        return ips.at(3).toInt()
                | ips.at(2).toInt() << 8
                | ips.at(1).toInt() << 16
                | ips.at(0).toInt() << 24;
    }
    return 0;
}

QString CPanelAttributeDevice::MACIntegerToString(quint64 mac)
{
    return QString("%1:%2:%3:%4:%5:%6")
            .arg((mac >> 40) & 0xFF, 0, 16).toUpper()
            .arg((mac >> 32) & 0xFF, 0, 16).toUpper()
            .arg((mac >> 24) & 0xFF, 0, 16).toUpper()
            .arg((mac >> 16) & 0xFF, 0, 16).toUpper()
            .arg((mac >> 8) & 0xFF, 0, 16).toUpper()
            .arg(mac & 0xFF, 0, 16).toUpper();
}

quint64 CPanelAttributeDevice::MACStringToInteger(const QString& mac)
{
    QStringList macs = mac.split(":");
    if(macs.size() == 6)
    {
        return macs.at(5).toInt()
                | macs.at(4).toInt() << 8
                | macs.at(3).toInt() << 16
                | macs.at(2).toInt() << 24
                | macs.at(1).toInt() << 32
                | macs.at(0).toInt() << 40;
    }
    return 0;
}

QString CPanelAttributeDevice::StampIntegerToString(quint64 stamp)
{
    INT32 nS = (INT32)(stamp / 1000 / 1000 / 1000);
    INT32 nNS = (INT32)(stamp % 1000000000);
    return QString("%1:%2:%3:%4:%5:%6")
            .arg((nS / 60 / 60) & 0xFF)
            .arg(((nS / 60) % 60) & 0xFF)
            .arg(((nS) % 60) & 0xFF)
            .arg(((nNS / 1000 / 1000) % 1000) & 0xFF)
            .arg(((nNS / 1000) % 1000) & 0xFF)
            .arg((nNS % 1000) & 0xFF);
}

void CPanelAttributeDevice::RefreshUI()
{
    if (NULL != m_opCam.hIdxTUCam)
    {
        m_bIsChanged = false;
        TUCAM_ELEMENT node;
        QString str;
        PCHAR pData = NULL;
        TSMAPIDTOPROP::iterator it = m_refreshMap.begin();
        TSMAPIDTOPROP::iterator itEnd = m_refreshMap.end();
        QStringList lstContent;
        for (; it != itEnd; ++it)
        {
            QByteArray byte = it.key().toLocal8Bit();
            node.pName = byte.data();
            QtVariantProperty *Item = it.value();

            if (NULL == node.pName)
            {
                continue;
            }

            m_mutex->lock();
            TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
            m_mutex->unlock();

            if (TU_ElemString != node.Type)
            {
                m_mutex->lock();
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);

                m_mutex->unlock();
            }

            Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);

            switch (node.Access)
            {
            case TU_AM_WO:
            case TU_AM_RW:Item->setEnabled(m_itemEnable);  break;
            case TU_AM_NI:
            case TU_AM_NA:
            case TU_AM_RO:
            default:Item->setEnabled(false); break;
            }

            switch (node.Type)
            {
            case TU_ElemBoolean:
            case TU_ElemInteger:
            {
                if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                {
                    str = IPV4IntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                {
                    str = MACIntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else
                {
                    Item->setAttribute(QLatin1String("minimum"), node.nMin);
                    Item->setAttribute(QLatin1String("maximum"), node.nMax);
                    Item->setAttribute(QLatin1String("singleStep"), node.nStep);
                    Item->setAttribute(QLatin1String("decimals"), 0);
                    Item->setValue(node.nVal);
                }
            }
                break;
            case TU_ElemFloat:
                Item->setValue(node.dbVal);
                break;

            case TU_ElemString:

                pData = new char[node.nMax + 1];
                memset(pData, 0, node.nMax + 1);
                node.pTransfer = pData;
                m_mutex->lock();//lock
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node);
                m_mutex->unlock();//unlock
                Item->setValue(node.pTransfer);
                TUCAM_DELBUF(pData);
                break;

            case TU_ElemEnumeration:
                lstContent.clear();
                for (int j = 0; j <= node.nMax; ++j)
                {
                    pData = *(node.pEntries + j);
                    lstContent.append(pData);
                }
                pData = *(node.pEntries + node.nVal);
                Item->setAttribute(QLatin1String("enumNames"), lstContent);
                Item->setValue(node.nVal);
                break;

            case TU_ElemCommand:
                break;

            case TU_ElemRegister:
            default: break;
            }

            SetElementPropVisiblity(node, Item);

            if (node.IsLocked)
            {
                Item->setEnabled(false);
            }
            else
            {
                Item->setEnabled((m_itemEnable && (TU_AM_WO == node.Access || TU_AM_RW == node.Access)) ? true : false);
            }

        }

        SetSlaveItemDisable();
        m_bIsChanged = true;
    }
}

void CPanelAttributeDevice::SetElementPropVisiblity(TUCAM_ELEMENT node, QtVariantProperty *item)
{
    if (node.Type == TU_ElemCategory)
        return;

    if (0 == m_pTPBGrp->items(item).size())
        return;
    QtBrowserItem *pBrwItem = m_pTPBGrp->items(item).at(0);
    if (pBrwItem->property() == item)
    {
        m_pTPBGrp->setItemVisible(pBrwItem, (node.Visibility <= m_visbility));
    }

}

void CPanelAttributeDevice::changePropertyElementEnum(const QString &idName)
{
    if (!m_opCam.hIdxTUCam || !m_tmitop.contains(idName))
        return;
    QtVariantProperty *vProperty = m_tmitop[idName];
    if (vProperty)
    {
        m_bIsChanged = false;
        TUCAM_ELEMENT node;
        QStringList lstContent;
        char *pData = NULL;

        //char name[256];
        QByteArray byte = idName.toLocal8Bit();
        node.pName = byte.data();

        m_mutex->lock();
        TUCAMRET nRet = TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName);
        m_mutex->unlock();
        if (TUCAMRET_SUCCESS == nRet)
        {
            QList<QtProperty *> subItemList = vProperty->subProperties();
            for (int i = subItemList.size()-1; i >= 0; --i)
            {
                vProperty->removeSubProperty(subItemList.at(i));
            }

            switch (node.Type)
            {
            case TU_ElemEnumeration:
                lstContent.clear();

                for (int j = 0; j <= node.nMax; ++j)
                {
                    pData = *(node.pEntries + j);
                    lstContent.append(pData);
                }
                pData = *(node.pEntries + node.nVal);
                vProperty->setAttribute(QLatin1String("enumNames"), lstContent);
                vProperty->setValue(node.nVal);
                PropertyEnable(vProperty, &node);
                break;
            default: break;
            }
            refreshElementItem(node.pName);
        }
        m_bIsChanged = true;
    }
}
