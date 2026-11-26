#include "cameraproperty.h"
#include "ui_cameraproperty.h"
#include "genicammanager.h"

CameraProperty::CameraProperty(QWidget *parent, TUXML_DEVICE xml) :
    QWidget(parent),
    ui(new Ui::CameraProperty)
{
    ui->setupUi(this);

    this->setLayout(ui->verticalLayout);

    bindConnections();

    m_PropertyID.clear();
    m_PropertyMap.clear();
    m_PropertyTime.clear();
    m_PropertyRefresh.clear();

    m_pTPBGrp = NULL;
    m_pVEFGrp = NULL;
    m_pVPMGrp = NULL;
    m_pCommand= NULL;
    m_pCommandManager = NULL;

    hIdxTUCam = NULL;

    isInit         = false;
    isValueChanged = true;
    isConnect      = false;
    timeID         = 0;
    currentTemperature = 0;
    m_Xml          = xml;
    m_thread       = NULL;
}

CameraProperty::~CameraProperty()
{
    UnInitGraphicsPropertyUI();
    qDebug("CameraProperty::~CameraProperty()");
    delete ui;
}

void CameraProperty::InitUI()
{
    InitGraphicsPropertyUI();
}

void CameraProperty::UnInitUI()
{
    UnInitGraphicsPropertyUI();
}

void CameraProperty::UpdateUI()
{
    emit sglUpdate();
}

void CameraProperty::RefreshVisibility()
{
    UnInitGraphicsPropertyUI();
    InitGraphicsPropertyUI();
}

void CameraProperty::sltUpdate()
{
    OnRefreshMap("Root");
}

void CameraProperty::bindConnections()
{
    connect(this, SIGNAL(sglUpdate()), this, SLOT(sltUpdate()));
}

void CameraProperty::InitGraphicsPropertyUI()
{
    if(isInit)
        return;

    isInit = true;

    hIdxTUCam = CameraInterfaceManager::GetInstance()->GetCameraHandle();

    if(NULL == hIdxTUCam)
    {
        return;
    }

    TUCAM_DELOBJ(m_pTPBGrp);
    TUCAM_DELOBJ(m_pVEFGrp);
    TUCAM_DELOBJ(m_pVPMGrp);

    TUCAM_DELOBJ(m_pCommand);
    TUCAM_DELOBJ(m_pCommandManager);

    if(TU_CAMERA_XML == m_Xml)
    {
        GenicamManager::GetInstance()->ClearCommonNameList();
    }

    // ch:属性 | en:Property
    QtProperty *groupItem = NULL;
    QtProperty *group[10] = {NULL};

    // ch:单元 | en:Item
    QtVariantProperty *Item = NULL;
    QStringList listContent;
    QString str;

    // ch:解析功能 | en:ParseFeatures
    bool  visible    = false;
    int   visibility = CameraInterfaceManager::GetInstance()->GetVisibility();
    int   Level = 0;
    int   subLevel = 0;
    char *pData = NULL;
    TUCAM_ELEMENT node;

    m_pTPBGrp = new QtTreePropertyBrowser(this);
    m_pVEFGrp = new QtVariantEditorFactory(this);
    m_pVPMGrp = new QtVariantPropertyManager(this);
    m_pCommand = new CommandProperty(this);
    m_pCommandManager = new CommandPropertyManager(this);

    node.pName = (char *)"Root";
    while(TUCAMRET_SUCCESS == CameraInterfaceManager::GetInstance()->GetGenicamElementNext(&node, m_Xml))
    {
        visible = (node.Visibility <= visibility || 0x00 != node.PollingTime);

        if (node.pDisplayName != NULL)
        {
            subLevel = max(node.Level - 1, 0);
            if (TU_ElemCategory != node.Type && Level > subLevel)
            {
                if (NULL != group[subLevel])
                {
                    Level = subLevel;
                    groupItem  = group[Level];
                }
            }

            if (node.Visibility >= TU_VS_Invisible)
            {
                continue;
            }

            switch (node.Type)
            {
            case TU_ElemCategory:
            {
                Level = max(node.Level, (BYTE)0);
                group[Level] = m_pVPMGrp->addProperty(QtVariantPropertyManager::groupTypeId(), node.pDisplayName);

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
                if(!visible)
                    break;

                Item = m_pVPMGrp->addProperty(QVariant::Bool, node.pDisplayName);
                Item->setValue((qint64)node.nVal);
                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                break;

            case TU_ElemInteger:
                if(!visible)
                    break;

                if (TU_REPRESENTATION_HEX_NUMBER == node.Representation)
                {
                    Item = m_pVPMGrp->addProperty(QVariant::String, node.pDisplayName);
                    str = HEXIntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                {
                    Item = m_pVPMGrp->addProperty(QVariant::String, node.pDisplayName);
                    str = IPV4IntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                {
                    Item = m_pVPMGrp->addProperty(QVariant::String, node.pDisplayName);
                    str = MACIntegerToString(node.nVal);
                    Item->setValue(str);
                }
                else
                {
                    Item = m_pVPMGrp->addProperty(QVariant::Double, node.pDisplayName);
                    Item->setAttribute(QLatin1String("minimum"), (qint64)node.nMin);
                    Item->setAttribute(QLatin1String("maximum"), (qint64)node.nMax);
                    Item->setAttribute(QLatin1String("singleStep"), (qint64)node.nStep);
                    Item->setAttribute(QLatin1String("decimals"), 0);
                    Item->setValue((qint64)node.nVal);
                }
                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                break;

            case TU_ElemFloat:
                if(!visible)
                    break;

                Item = m_pVPMGrp->addProperty(QVariant::Double, node.pDisplayName);
                Item->setValue(node.dbVal);
                Item->setAttribute(QLatin1String("minimum"), node.dbMin);
                Item->setAttribute(QLatin1String("maximum"), node.dbMax);
                Item->setAttribute(QLatin1String("singleStep"), node.dbStep);
                Item->setAttribute(QLatin1String("decimals"), (qint64)node.DisplayPrecision);
                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                break;

            case TU_ElemString:
                if(!visible)
                    break;

                pData = new char[node.nMax + 1];
                memset(pData, 0, node.nMax + 1);
                node.pTransfer = pData;
                CameraInterfaceManager::GetInstance()->GetGenicamElement(&node, m_Xml);
                Item = m_pVPMGrp->addProperty(QVariant::String, node.pDisplayName);
                Item->setValue(QString::fromLocal8Bit(node.pTransfer));
                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                TUCAM_DELBUF(pData);
                break;

            case TU_ElemEnumeration:
                if(!visible)
                    break;

                listContent.clear();
                Item = m_pVPMGrp->addProperty(QtVariantPropertyManager::enumTypeId(), node.pDisplayName);
                for (int j = 0; j <= node.nMax; ++j)
                {
                    pData = *(node.pEntries + j);
                    listContent.append(pData);
                }
                pData = *(node.pEntries + node.nVal);
                Item->setAttribute(QLatin1String("enumNames"), listContent);
                Item->setValue((qint64)node.nVal);
                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                break;

            case TU_ElemCommand:
                if(!visible)
                    break;

                Item = (QtVariantProperty *)m_pCommandManager->addProperty(node.pDisplayName);
                m_pCommandManager->setValue(Item, "Execute");

                PropertyEnable(Item, &node);
                AddPropertyMap(groupItem, Item, node.pDisplayName);
                m_pTPBGrp->setFactoryForManager(m_pCommandManager, m_pCommand);
                break;

            case TU_ElemRegister:
            default: break;
            }

            OnAddCommon(&node);
            OnTimeStamp(&node);
        }
    }

    StartTime();
    isConnect   = true;
    ui->verticalLayout->addWidget(m_pTPBGrp);

    m_pTPBGrp->setResizeMode(QtTreePropertyBrowser::Interactive);
    m_pTPBGrp->setSplitterPosition(170);

    QList<QtBrowserItem *> list = m_pTPBGrp->topLevelItems();
    QListIterator<QtBrowserItem *> it(list);
    while (it.hasNext()) {
        QtBrowserItem *item = it.next();
        m_pTPBGrp->setExpanded(item, false);
    }

    connect(m_pCommand, SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
    connect(m_pVPMGrp,  SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
}

void CameraProperty::UnInitGraphicsPropertyUI()
{
    isConnect = false;
    KillTime();

    if (NULL != m_thread)
    {
        m_thread->wait();
    }

    m_PropertyID.clear();
    m_PropertyMap.clear();
    m_PropertyTime.clear();
    m_PropertyRefresh.clear();
    m_pTPBGrp->clear();

    TUCAM_DELOBJ(m_pTPBGrp);
    TUCAM_DELOBJ(m_pVEFGrp);
    TUCAM_DELOBJ(m_pVPMGrp);
    TUCAM_DELOBJ(m_pCommand);
    TUCAM_DELOBJ(m_pCommandManager);

    isInit = false;
    hIdxTUCam = NULL;
    qDebug("CameraProperty::UnInitGraphicsPropertyUI()");
}

// ch:定时刷新相机参数值 | en:Timed refresh camera parameters
void CameraProperty::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == timeID)
    {
        if(NULL == hIdxTUCam || !isConnect)
        {
            KillTime();
            return;
        }

        if (NULL == m_thread)
        {
            m_thread = new QThread();
            moveToThread(m_thread);
            connect(m_thread, SIGNAL(started()), this, SLOT(slotTimeEvent()), Qt::DirectConnection);
        }

        if (!m_thread->isRunning())
        {
            m_thread->start();
        }
    }
}

// ch:相机参数值变化 | en:Camera value change
void CameraProperty::valueChanged(QtProperty *property, const QVariant &value)
{
    if (!isConnect)
        return;

    if (!m_PropertyID.contains(property))
        return;

    if (!isValueChanged)
        return;

    bool pollingTime = false;

    QString id = m_PropertyID[property];

    mutexTimeID.lock();
    pollingTime = m_PropertyTime.contains(id) && !property->isEnabled();
    mutexTimeID.unlock();

    if (pollingTime)
        return;

    QString strText;
    char *pData = NULL;
    char nodeName[100] = {0};
    TUCAM_ELEMENT node;
    node.pDisplayName = nodeName;
    strcpy(node.pDisplayName, id.toLocal8Bit().data());
    CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node, m_Xml);

    switch (node.Type)
    {
    case TU_ElemBoolean:
        node.nVal = value.toInt();
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        break;

    case TU_ElemInteger:
        if (TU_REPRESENTATION_HEX_NUMBER == node.Representation)
        {
            node.nVal = HEXStringToInteger(value.toString());
        }
        else if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
        {
            node.nVal = IPV4StringToInteger(value.toString());
        }
        else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
        {
            node.nVal = MACStringToInteger(value.toString());
        }
        else
        {
            node.nVal = min(max((value.toLongLong() / node.nStep) * node.nStep, node.nMin), node.nMax);
        }
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        break;

    case TU_ElemFloat:
        node.dbVal = min(max(value.toDouble(), node.dbMin), node.dbMax);
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        break;

    case TU_ElemRegister:
    case TU_ElemString:
        strText = value.toString();
        pData = new char[strText.toLocal8Bit().length() + 1];
        memset(pData, 0, strText.toLocal8Bit().length() + 1);
        memcpy(pData, strText.toLocal8Bit().data(), strText.toLocal8Bit().length());
        node.pTransfer = pData;
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        TUCAM_DELBUF(pData);
        break;

    case TU_ElemEnumeration:
        node.nVal = value.toInt();
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        break;

    case TU_ElemCommand:
        node.nVal = node.nDefault;
        CameraInterfaceManager::GetInstance()->SetGenicamElement(&node, m_Xml);
        break;

    default: break;
    }

    OnTimeStamp(&node);

    if (0 == strcmp(node.pDisplayName, "width"))
    {
        GenicamManager::GetInstance()->LimitBufferHeight();
    }

    if (0 == strcmp(node.pName, "PixelFormat") || 0 == strcmp(node.pName, "PixelSize"))
    {
        GenicamManager::GetInstance()->UpdateDepth();
        GenicamManager::GetInstance()->UpdateLevelsRange();
    }

    if (0 == strcmp(node.pDisplayName, "DeviceReset"))
    {
        GenicamManager::GetInstance()->ResetUI();
    }
    else
    {
        GenicamManager::GetInstance()->UpdateUI();
    }

    qDebug("Id name = %s", id.toLocal8Bit().data());
}

void CameraProperty::StartTime()
{
    if(0 != timeID)
    {
        return;
    }

    timeID      = startTimer(1000);
}

void CameraProperty::KillTime()
{
    if(0 == timeID)
    {
        return;
    }
    killTimer(timeID);
    timeID = 0;
}

void CameraProperty::AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id)
{
    m_PropertyMap[id]         = vproperty;          // ch:添加id与属性指针映射 | en:Add id and attribute pointer mappings
    m_PropertyID[vproperty]   = id;                 // ch:添加属性指针与id映射 | en:Add a mapping between a property pointer and an id

    property->addSubProperty(vproperty);            // ch:添加子属性 | en:Add subattribute
}

// ch:刷新相机参数 | en:Refresh camera parameters
void CameraProperty::OnRefreshMap(const QString name)
{
    if (NULL == hIdxTUCam || !isConnect)
    {
        return;
    }

    isValueChanged = false;
    int  visibility = CameraInterfaceManager::GetInstance()->GetVisibility();
    char nodeName[100] = {0};
    QStringList listContent;
    TUCAM_ELEMENT node;
    QString str;
    PCHAR pData = NULL;
    TSMAPIDTOPROP::const_iterator it = m_PropertyRefresh.begin();
    TSMAPIDTOPROP::const_iterator itEnd = m_PropertyRefresh.end();
    QtVariantProperty *Item = NULL;
    for (; it != itEnd; ++it)
    {
        node.pDisplayName = nodeName;
        strcpy(node.pDisplayName, it.key().toLocal8Bit().data());

        Item = it.value();

        if (0 == strcmp(node.pDisplayName, name.toLocal8Bit().data()))
        {
            continue;
        }

        if (NULL == node.pDisplayName || NULL == Item)
        {
            qDebug("[OnRefreshMap] - nodeName = %s", nodeName);
            continue;
        }

        mutexID.lock();
        CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node, m_Xml);
        mutexID.unlock();

        if (TU_ElemString != node.Type)
        {
            mutexID.lock();
            CameraInterfaceManager::GetInstance()->GetGenicamElement(&node, m_Xml);
            mutexID.unlock();
        }

        Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);

        switch (node.Access)
        {
        case TU_AM_WO:
        case TU_AM_RW:Item->setEnabled(true);  break;
        case TU_AM_NI:
        case TU_AM_NA:
        case TU_AM_RO:
        default:Item->setEnabled(false); break;
        }

        switch (node.Type)
        {
        case TU_ElemBoolean:
        case TU_ElemInteger:

            if (TU_REPRESENTATION_HEX_NUMBER == node.Representation)
            {
                str = HEXIntegerToString(node.nVal);
                Item->setValue(str);
            }
            else if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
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
                Item->setAttribute(QLatin1String("minimum"), (qint64)node.nMin);
                Item->setAttribute(QLatin1String("maximum"), (qint64)node.nMax);
                Item->setAttribute(QLatin1String("singleStep"), (qint64)node.nStep);
                Item->setValue((qint64)node.nVal);
            }
            SetPropertyTip(Item, &node);
            break;
        case TU_ElemFloat:
            Item->setAttribute(QLatin1String("minimum"), node.dbMin);
            Item->setAttribute(QLatin1String("maximum"), node.dbMax);
            Item->setAttribute(QLatin1String("singleStep"), node.dbStep);
            Item->setValue(node.dbVal);
            SetPropertyTip(Item, &node);
            break;

        case TU_ElemString:

            pData = new char[node.nMax + 1];
            memset(pData, 0, node.nMax + 1);
            node.pTransfer = pData;
            mutexID.lock();
            CameraInterfaceManager::GetInstance()->GetGenicamElement(&node, m_Xml);
            mutexID.unlock();
            Item->setValue(QString::fromLocal8Bit(node.pTransfer));
            TUCAM_DELBUF(pData);
            break;

        case TU_ElemEnumeration:
            listContent.clear();
            for (int i = 0; i <= node.nMax; ++i)
            {
                pData = *(node.pEntries + i);
                listContent.append(pData);
            }

            Item->setAttribute(QLatin1String("enumNames"), listContent);
            pData = *(node.pEntries + node.nVal);
            Item->setValue((qint64)node.nVal);
            break;

        case TU_ElemCommand:
        case TU_ElemRegister:
        default: break;
        }

        if (node.IsLocked)
        {
            Item->setEnabled(false);
        }
        else
        {
            Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);
        }

        if (0 == strcmp(node.pName, "PixelFormat"))
        {
            GenicamManager::GetInstance()->UpdateLevelsRange();
        }

        m_pTPBGrp->setItemVisible(m_pTPBGrp->topLevelItem(Item), node.Visibility <= visibility);
    }

    isValueChanged = true;
}

void CameraProperty::slotTimeEvent()
{
    try
    {
        mutexTimeID.lock();
        OnTimeEvent();
        mutexTimeID.unlock();
    }
    catch (...)
    {
        qDebug("[timerEvent] - catch....");
    }
    m_thread->quit();
}

void CameraProperty::OnTimeEvent()
{
    char nodeName[100] = {0};
    int ret = 0;
    PCHAR pData = NULL;
    TUCAM_ELEMENT node;
    QString str;

    ///isValueChanged = false;
    TSMAPIDTOPROP::const_iterator it = m_PropertyTime.begin();
    TSMAPIDTOPROP::const_iterator itEnd = m_PropertyTime.end();
    QtVariantProperty *pollingTimeItem = NULL;

    for (; it != itEnd; ++it)
    {
        if (!isConnect)
        {
            break;
        }

        if (m_PropertyTime.isEmpty())
        {
            break;
        }

        node.pDisplayName = nodeName;
        strcpy(node.pDisplayName, it.key().toLocal8Bit().data());
        pollingTimeItem = it.value();

        if (NULL == node.pDisplayName || NULL == pollingTimeItem)
        {
            qDebug("[timerEvent] - nodeName = %s", nodeName);
            continue;
        }

        if(mutexID.tryLock())
        {
            ret = CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node, m_Xml);
            mutexID.unlock();

            if (TUCAMRET_SUCCESS != ret)
            {
                qDebug("[timerEvent] - name = %s, ret = %x",node.pName, ret);
                continue;
                ///KillTime();
                ///break;
            }

            if (!node.IsLocked && ((TU_AM_WO == node.Access || TU_AM_RW == node.Access)))
            {
                pollingTimeItem->setEnabled(true);
            }
            else
            {
                pollingTimeItem->setEnabled(false);
            }

            switch (node.Type)
            {
            case TU_ElemEnumeration:
                pData = *(node.pEntries + node.nVal);
                if (node.nVal != pollingTimeItem->value().toInt())
                {
                    pollingTimeItem->setValue((qint64)node.nVal);
                }
                break;
            case TU_ElemCommand:
                break;
            case TU_ElemBoolean:
            case TU_ElemInteger:

                if (TU_REPRESENTATION_HEX_NUMBER == node.Representation)
                {
                    str = HEXIntegerToString(node.nVal);
                    pollingTimeItem->setValue(str);
                }
                else if (TU_REPRESENTATION_IPV4ADDRESS == node.Representation)
                {
                    str = IPV4IntegerToString(node.nVal);
                    pollingTimeItem->setValue(str);
                }
                else if (TU_REPRESENTATION_MACADDRESS == node.Representation)
                {
                    str = MACIntegerToString(node.nVal);
                    pollingTimeItem->setValue(str);
                }
                else
                {
                    if (node.nVal != pollingTimeItem->value().toLongLong())
                    {
                        pollingTimeItem->setValue((qint64)node.nVal);
                    }
                    pollingTimeItem->setAttribute(QLatin1String("minimum"), (qint64)node.nMin);
                    pollingTimeItem->setAttribute(QLatin1String("maximum"), (qint64)node.nMax);
                    pollingTimeItem->setAttribute(QLatin1String("singleStep"), (qint64)node.nStep);
                    SetPropertyTip(pollingTimeItem, &node);
                }
                break;
            case TU_ElemFloat:
                if (0 == strcmp(node.pDisplayName, "SensorTemperature"))
                {
                    if((node.dbVal - currentTemperature) > 5.0f || (node.dbVal - currentTemperature) < -5.0f)
                    {
                        currentTemperature = node.dbVal;
                    }
                }

                if (node.dbVal != pollingTimeItem->value().toDouble())
                {
                    pollingTimeItem->setValue(node.dbVal);
                }
                pollingTimeItem->setAttribute(QLatin1String("minimum"), node.dbMin);
                pollingTimeItem->setAttribute(QLatin1String("maximum"), node.dbMax);
                pollingTimeItem->setAttribute(QLatin1String("singleStep"), node.dbStep);
                SetPropertyTip(pollingTimeItem, &node);
                break;

            case TU_ElemRegister:
            case TU_ElemString:

            default: break;
            }
        }
    }
    ///isValueChanged = true;
}
// ch:增加相机常用功能参数 | en:Add the common function parameters of the camera
void CameraProperty::OnAddCommon(PTUCAM_ELEMENT pNode)
{
    if(TU_CAMERA_XML != m_Xml)
    {
       return;
    }

    QString txt = pNode->pDisplayName;
    if (txt.contains("ExpTime") || txt.contains("FrameRate")
            || txt.contains("SensorMode") || txt.contains("ImageSelect"))
    {
        GenicamManager::GetInstance()->SetCommonNameList(txt);
    }
}

void CameraProperty::OnTimeStamp(PTUCAM_ELEMENT pNode)
{
    if (NULL == hIdxTUCam)
    {
        return;
    }

    PCHAR pData = NULL;

    if (0 == strcmp(pNode->pDisplayName, "ImageStamping") || 0 == strcmp(pNode->pDisplayName, "TimeStamp"))
    {
        pData = *(pNode->pEntries + pNode->nVal);

        if (NULL == pData)
        {
            return;
        }

        if (0 == strcmp(pData, "ON"))
        {
            CameraInterfaceManager::GetInstance()->SetCapaValue(TUIDC_ENABLETIMESTAMP, 1);
        }
        else
        {
            CameraInterfaceManager::GetInstance()->SetCapaValue(TUIDC_ENABLETIMESTAMP, 0);
        }
    }
}

void CameraProperty::PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote)
{
    SetPropertyTip(vproperty, pNote);

    if(TU_AM_WO == pNote->Access || TU_AM_RW == pNote->Access)
    {
        vproperty->setEnabled(!pNote->IsLocked);
    }
    else
    {
        vproperty->setEnabled(false);
    }

    if (pNote->PollingTime)    // ch:定时器 | en:Timer
    {
        m_PropertyTime[QString(pNote->pDisplayName)] = vproperty;
    }
    else
    {
        if (TU_ElemCategory != pNote->Type)
        {
            m_PropertyRefresh[QString(pNote->pDisplayName)] = vproperty;
        }
    }
}

void CameraProperty::SetPropertyTip(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote)
{
    QString txt = pNote->pDesc;
    QString name = QString(pNote->pName);

    if(name.contains("Chunk"))
    {
        vproperty->setToolTip(txt);
        return;
    }

    QString gap = tr("\r\n");
    QString min;
    QString max;
    QString increment;

    if (TU_ElemInteger == pNote->Type)
    {
         min = tr("Min:") + QString::number(pNote->nMin);
         max = tr("Max:") +QString::number(pNote->nMax);
         increment = tr("Increment:") + QString::number(pNote->nStep);
         txt += (gap + min + gap + max + gap + increment);
    }

    if (TU_ElemFloat == pNote->Type)
    {
        min = tr("Min:") + QString::number(pNote->dbMin);
        max = tr("Max:") + QString::number(pNote->dbMax);
        txt += (gap + min + gap + max);
    }
    vproperty->setToolTip(txt);
}

void CameraProperty::RemoveAllSubProperty(QtVariantProperty *variProp)
{
    for (int i=variProp->subProperties().count()-1; i>=0; --i)
    {
        variProp->removeSubProperty(variProp->subProperties().at(i));
    }
}

void CameraProperty::RemoveLastSubProperty(QtVariantProperty *variProp)
{
    int i=variProp->subProperties().count()-1;
    variProp->removeSubProperty(variProp->subProperties().at(i));
}

QString  CameraProperty::HEXIntegerToString(quint64 val)
{
    return QString::number(val, 16).toUpper();
}

quint64  CameraProperty::HEXStringToInteger(const QString& val)
{
    QRegExp hexRegex("^[0-9a-fA-F]+$");
    QString str = "";
    for (int i = 0; i < val.length(); ++ i)
    {
        if (-1 != hexRegex.indexIn(val.at(i)))
        {
            str += val.at(i);
        }
    }

    bool ok;
    quint64 value = str.toULongLong(&ok,16);
    return ok ? value : 0;
}

QString CameraProperty::IPV4IntegerToString(quint32 ip)
{
    return QString("%1.%2.%3.%4")
            .arg((ip >> 24) & 0xFF)
            .arg((ip >> 16) & 0xFF)
            .arg((ip >> 8) & 0xFF)
            .arg(ip & 0xFF);
}

quint32 CameraProperty::IPV4StringToInteger(const QString& ip)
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

QString CameraProperty::MACIntegerToString(quint64 mac)
{
    return QString("%1:%2:%3:%4:%5:%6")
            .arg((mac >> 40) & 0xFF,  2, 16, QLatin1Char('0')).toUpper()
            .arg((mac >> 32) & 0xFF,  2, 16, QLatin1Char('0')).toUpper()
            .arg((mac >> 24) & 0xFF,  2, 16, QLatin1Char('0')).toUpper()
            .arg((mac >> 16) & 0xFF,  2, 16, QLatin1Char('0')).toUpper()
            .arg((mac >> 8) & 0xFF,  2, 16, QLatin1Char('0')).toUpper()
            .arg(mac & 0xFF,  2, 16, QLatin1Char('0')).toUpper();
}

quint64 CameraProperty::MACStringToInteger(const QString& mac)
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
