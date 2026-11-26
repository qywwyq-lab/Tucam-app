#include "PanelAttributeStream.h"
//#include "ui_CPanelAttributeStream.h"
#include "tucommondef.h"

CPanelAttributeStream::CPanelAttributeStream(TUCAM_OPEN &opCam, QWidget *parent) :
    QWidget(parent)
{

    this->setWindowFlags(Qt::SubWindow);
    this->setAttribute(Qt::WA_DeleteOnClose);

    QRect rc = parent->geometry();
    this->setMinimumWidth(rc.width());
    this->setMinimumHeight(rc.height());

    for (int i=this->children().size()-1; i>=0; i--)
    {
        QWidget *tmp = (QWidget*)this->children().at(i);
        tmp->setGeometry(tmp->x(), tmp->y(), tmp->width(), tmp->height());
    }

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
    m_bTime = false;
    m_mutex = new QMutex();
    m_isSlaveDev = false;

    InitGraphicsPropertyUI();
}

CPanelAttributeStream::~CPanelAttributeStream()
{
    if (NULL != m_mutex)
    {
        delete m_mutex;
        m_mutex = NULL;
    }
    UnInitGraphicsPropertyUI();
}

void CPanelAttributeStream::SetParent(void *pParam)
{
}

void CPanelAttributeStream::SetopCam(TUCAM_OPEN &opCam)
{
    m_opCam = opCam;
}

void CPanelAttributeStream::RefreshValue()
{
    OnRefreshMap("Root");
}

void CPanelAttributeStream::InitGraphicsPropertyUI()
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
        while(TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttrNext(m_opCam.hIdxTUCam, &node, node.pName,TU_CAMERALINK_XML))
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

                    Item = m_pVPMGrp->addProperty(QVariant::Double, node.pName);
                    Item->setAttribute(QLatin1String("minimum"), node.nMin);
                    Item->setAttribute(QLatin1String("maximum"), node.nMax);
                    Item->setAttribute(QLatin1String("singleStep"), node.nStep);
                    Item->setAttribute(QLatin1String("decimals"), 0);
                    Item->setValue(node.nVal);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemFloat:
                    Item = m_pVPMGrp->addProperty(QVariant::Double, node.pName);
                    Item->setValue(node.dbVal);
                    PropertyEnable(Item, &node);
                    AddPropertyMap(groupItem, Item, node.pName);
                    break;

                case TU_ElemString:
                    if (node.nMax >= 0 && node.nMax <= 1024) //qwb add
                    {
                        pData = new char[node.nMax + 1];
                        memset(pData, 0, node.nMax + 1);
                        node.pTransfer = pData;
                        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
                        Item = m_pVPMGrp->addProperty(QVariant::String, node.pName);
                        Item->setValue(node.pTransfer);
                        PropertyEnable(Item, &node);
                        AddPropertyMap(groupItem, Item, node.pName);
                        TUCAM_DELBUF(pData);
                    }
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

            }
        }

        startTime();

        m_pTPBGrp->adjustSize();
        m_pTPBGrp->setGeometry(0, 0, 320, 580);
        m_pTPBGrp->setResizeMode(QtTreePropertyBrowser::Interactive);
        m_pTPBGrp->setSplitterPosition(160);

        QList<QtBrowserItem *> list = m_pTPBGrp->topLevelItems();
        QListIterator<QtBrowserItem *> it(list);
        while (it.hasNext()) {
            QtBrowserItem *item = it.next();
            m_pTPBGrp->setExpanded(item, false);
        }

        connect(m_pVPMGrp, SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
        connect(m_pCommdFactory, SIGNAL(valueChanged(QtProperty *, const QVariant &)), this, SLOT(valueChanged(QtProperty *, const QVariant &)));
    }
}

void CPanelAttributeStream::valueChanged(QtProperty *property, const QVariant &value)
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
    QByteArray byte0 = id.toLocal8Bit();
    node.pName = byte0.data();
    TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);

    switch (node.Type)
    {
    case TU_ElemBoolean:
        node.nVal = value.toInt();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        break;

    case TU_ElemInteger:

        node.nVal = value.toULongLong();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        m_tmitop[id]->setValue(node.nVal);
        break;

    case TU_ElemFloat:
        node.dbVal = value.toDouble();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        m_tmitop[id]->setValue(node.dbVal);
        break;

    case TU_ElemRegister:
    case TU_ElemString:
    {
        QByteArray byte = value.toString().toLocal8Bit();
        node.pTransfer = byte.data();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        break;
    }
    case TU_ElemEnumeration:
        node.nVal = value.toInt();
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        break;

    case TU_ElemCommand:
        node.nVal = node.nDefault;
        TUCAM_GenICam_SetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        break;

    default: break;
    }

    OnRefreshMap(id);

    qDebug("Id name = %s", id.toLocal8Bit().data());

}

void CPanelAttributeStream::timerEvent(QTimerEvent *event)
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
                    TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);
                    TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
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
                        Item->setValue(node.nVal);
                        break;
                    case TU_ElemFloat:
                        Item->setValue(node.dbVal);
                        break;

                    case TU_ElemRegister:
                    case TU_ElemString:

                    default: break;
                    }
                }
            }
        }
    }
}

void CPanelAttributeStream::OnRefreshMap(const QString name)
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
            TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);
            m_mutex->unlock();

            if (TU_ElemString != node.Type)
            {
                m_mutex->lock();
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
                m_mutex->unlock();
            }

            Item->setEnabled((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? true : false);

            QByteArray byte1 = name.toLocal8Bit();
            char* name1 = byte1.data();
            if (0 == strcmp(node.pName, name1))
                continue;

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
            {
               Item->setValue(node.nVal);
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
                TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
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
            }
            else if (0 == strcmp(node.pName, "DeviceVersion") && QString(node.pTransfer).contains("FF01"))
            {
                m_isSlaveDev = true;
            }
        }

        SetSlaveItemDisable();
        m_bIsChanged = true;
    }
}

void CPanelAttributeStream::startTime()
{
    if(!m_bTime)
    {
        m_bTime = true;
        m_nTmID= startTimer(1000);
    }
}

void CPanelAttributeStream::killTime()
{
    if(m_bTime)
    {
        killTimer(m_nTmID);
        m_bTime = false;
    }
}

void CPanelAttributeStream::SetSlaveItemDisable()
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

void CPanelAttributeStream::UnInitGraphicsPropertyUI()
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

void CPanelAttributeStream::refreshPropertyAll()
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
        TUCAM_GenICam_ElementAttr(m_opCam.hIdxTUCam, &node, node.pName,TU_CAMERALINK_XML);
        m_mutex->unlock();

        if (TU_ElemString != node.Type)
        {
            m_mutex->lock();
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node,TU_CAMERALINK_XML);
            m_mutex->unlock();
        }

        switch (node.Type)
        {
        case TU_ElemBoolean:
        case TU_ElemInteger:
        {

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
            TUCAM_GenICam_GetElementValue(m_opCam.hIdxTUCam, &node,TU_CAMERALINK_XML);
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


        if (node.IsLocked)
        {
            Item->setEnabled(false);
        }
        else
        {
            Item->setEnabled(((TU_AM_WO == node.Access || TU_AM_RW == node.Access)) ? true : false);
        }


    }

    SetSlaveItemDisable();
    m_bIsChanged = true;
}

void CPanelAttributeStream::ReconnectCamera()
{
    InitGraphicsPropertyUI();
}

void CPanelAttributeStream::AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id)
{
    m_tmitop[id] = vproperty;
    m_tmptoi[vproperty] = id;

    property->addSubProperty(vproperty);

}

void CPanelAttributeStream::PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote)
{
    vproperty->setToolTip(pNote->pDesc);

    if(TU_AM_WO == pNote->Access || TU_AM_RW == pNote->Access)
    {
        vproperty->setEnabled(true);
    }
    else
    {
        vproperty->setEnabled(false);
    }

    if (pNote->PollingTime)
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

void CPanelAttributeStream::removeAllSubProperty(QtVariantProperty *variProp)
{
    for (int i=variProp->subProperties().count()-1; i>=0; --i)
    {
        variProp->removeSubProperty(variProp->subProperties().at(i));
    }
}

void CPanelAttributeStream::removeLastSubProperty(QtVariantProperty *variProp)
{
    int i=variProp->subProperties().count()-1;
    variProp->removeSubProperty(variProp->subProperties().at(i));
}
