// PanelAttributeDevice.cpp : implementation file
//

#include "stdafx.h"
#include "GenICamAttribute.h"
#include "PanelAttributeDevice.h"
#include "afxdialogex.h"
#include "GenICamAttributeDlg.h"

#include "PropertyGridButton.h"
#include "PropertyGridCheckBox.h"

#define MAX_GROUP 16
#define GENICAM_INTERFACE 0x06  // GenICam Interface

// CPanelAttributeDevice dialog

IMPLEMENT_DYNAMIC(CPanelAttributeDevice, CDialogEx)

CPanelAttributeDevice::CPanelAttributeDevice(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_ATTRIBUTE_DEVICE, pParent)
    , m_helperCamera(nullptr)
    , m_propertyDevice(nullptr)
    , m_visible(0)
    , m_temperature(0.0)
{

}

CPanelAttributeDevice::~CPanelAttributeDevice()
{
    m_mapTimer.clear();
    m_mapUpdated.clear();

    m_propertyDevice = nullptr;
}

void CPanelAttributeDevice::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    this->PostMessage(WM_MSG_PROPERTY_UPDATED, 1, LPARAM("Root"));
}

void CPanelAttributeDevice::InitPropertyGridContorl()
{
    if (nullptr != m_propertyDevice)
    {
        return;
    }

    CRect client;
    GetClientRect(client);

    m_propertyDevice = std::make_unique<CMFCPropertyGridCtrl>();

    // Create the property grid control window
    if (!m_propertyDevice->Create(WS_VISIBLE | WS_CHILD, CRect(0, 0, client.Width(), client.Height()), this, 1))
    {
        m_propertyDevice = nullptr;
    }

    // Set property grid control style
    m_propertyDevice->SetVSDotNetLook();
    m_propertyDevice->EnableHeaderCtrl(TRUE);
    m_propertyDevice->EnableDescriptionArea();
    m_propertyDevice->MarkModifiedProperties();

    // Parse the device features to the property grid control
    ParseFeatures();
}

void CPanelAttributeDevice::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CPanelAttributeDevice::PreTranslateMessage(MSG* pMsg)
{
    if ((pMsg->wParam == VK_ESCAPE))
    {
        return TRUE;
    }

    if ((pMsg->wParam == VK_RETURN))
    {
        UpdateData();
        return TRUE;
    }

    return CDialog::PreTranslateMessage(pMsg);
}


BEGIN_MESSAGE_MAP(CPanelAttributeDevice, CDialogEx)
    ON_REGISTERED_MESSAGE(AFX_WM_PROPERTY_CHANGED, &CPanelAttributeDevice::OnMessagePropertyChanged)
    ON_MESSAGE(WM_MSG_PROPERTY_UPDATED, &CPanelAttributeDevice::OnMessagePropertyUpdated)
    ON_MESSAGE(WM_MSG_CAMERA_DISCONNECT, &CPanelAttributeDevice::OnMessageCameraDisconnect)
    ON_WM_TIMER()
END_MESSAGE_MAP()


// CPanelAttributeDevice message handlers

void CPanelAttributeDevice::OnTimer(UINT_PTR nIDEvent)
{
    if (nullptr == m_helperCamera)
    {
        CDialogEx::OnTimer(nIDEvent);
        return;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    if (ID_TIMER_POLLING_DEVICE == nIDEvent)
    {
        CMFCPropertyGridProperty *prop = nullptr;

        TUCAM_ELEMENT node;
        for (auto it = m_mapTimer.begin(); it != m_mapTimer.end(); ++it)
        {
            node.pName = it->first;

            m_mutexElement.lock();
            TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName);
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node);
            m_mutexElement.unlock();

            prop = (CMFCPropertyGridProperty*)(it->second);
            COleVariant value = prop->GetValue();

            switch (node.Type)
            {
            case TU_ElemEnumeration:
                {
                    auto data = *(node.pEntries + node.nVal);
                    value = (COleVariant)(CString(data));
                }
                break;

            case TU_ElemBoolean:
                (0 == node.nVal) ? (prop->SetValue(_variant_t(false))) : (prop->SetValue(_variant_t(true)));
                break;

            case TU_ElemCommand:
            case TU_ElemInteger:
                {
                    CString text;
                    if (NULL != strstr(node.pName, "Timestamp"))
                    {
                        text.Format(_T("%I64u"), node.nVal);
                    }
                    else
                    {
                        text.Format(_T("%I64d"), node.nVal);
                    }

                    value = (COleVariant)(text);
                }
                break;

            case TU_ElemFloat:
                value.dblVal = node.dbVal;
                if (0 == strcmp(node.pName, "SensorTemperature"))
                {
                    // Get the current temperature
                    if ((node.dbVal - m_temperature) > 5.0f || (node.dbVal - m_temperature) < -5.0f)
                    {
                        m_temperature = node.dbVal;
                    }
                }
                break;

            case TU_ElemRegister:
            case TU_ElemString:
            default: 
                break;
            }

            prop->SetValue(value);
        }
    }
    else if (ID_TIMER_CONNECTION == nIDEvent)
    {
        // Get camera connection status
        TUCAM_VALUE_INFO valInfo;       
        valInfo.nID = TUIDI_CONNECTSTATUS;

        if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(opCam.hIdxTUCam, &valInfo))
        {
            if (1 == valInfo.nValue)
            {
                KillTimer(ID_TIMER_CONNECTION);
                KillTimer(ID_TIMER_POLLING_DEVICE);

                PostMessage(WM_MSG_CAMERA_DISCONNECT, NULL, (LPARAM)valInfo.nValue);
            }
        }
    }

    CDialogEx::OnTimer(nIDEvent);
}

LRESULT CPanelAttributeDevice::OnMessagePropertyUpdated(WPARAM wparam, LPARAM lparam)
{
    if (nullptr == m_helperCamera)
    {
        return 0L;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    auto name = reinterpret_cast<char *>(lparam);

    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *group = nullptr;

    TUCAM_ELEMENT node;
    auto it = m_mapUpdated.begin();
    auto itEnd = m_mapUpdated.end();

    for (; it != itEnd; ++it)
    {
        node.pName = it->first;
        if (nullptr == node.pName)
        {
            continue;
        }

        prop = (CMFCPropertyGridProperty*)(it->second);
        auto value = prop->GetValue();

        m_mutexElement.lock();
        TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName);
        m_mutexElement.unlock();

        if (TU_ElemString != node.Type)
        {
            m_mutexElement.lock();
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node);
            m_mutexElement.unlock();          
        }

        prop->Enable((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? 1 : 0);

        if (/*node.Access == TU_AM_RO ||*/ 0 == strcmp(node.pName, name))
        {
            continue;
        }
            
        // Access permissions for the current feature node
        switch (node.Access)
        {
        case TU_AM_WO:
        case TU_AM_RW:
            prop->Enable(1); 
            if (node.Type == TU_ElemInteger)
            {
                // not support
 //             prop->EnableSpinControl(FALSE, (int)node.nMin, (int)node.nMax);
            }
            break;
        case TU_AM_NI:
        case TU_AM_NA:
        case TU_AM_RO:
        default:
            prop->Enable(0); 
            break;
        }

        CString text;
        CHAR *data = nullptr;

        // Upate the property grid control value
        switch (node.Type)
        {

        case TU_ElemBoolean:
            (0 == node.nVal) ? (prop->SetValue(_variant_t(false))) : (prop->SetValue(_variant_t(true)));
            break;

        case TU_ElemInteger:
            {
                if (NULL != strstr(node.pName, "Timestamp"))
                {
                    text.Format(_T("%I64u"), node.nVal);
                }
                else
                {
                    auto val = min(max(node.nVal, node.nMin), node.nMax);
                    text.Format(_T("%I64d"), val);
                }

                prop->SetValue(text);
            }
            break;

        case TU_ElemFloat:
            {
                auto val = min(max(node.dbVal, node.dbMin), node.dbMax);
                prop->SetValue((_variant_t)(double)val);
            }
            break;

        case TU_ElemString:
            {
                auto buffer = std::make_unique<uint8_t[]>(node.nMax + 1);
                memset(buffer.get(), 0, node.nMax + 1);
                node.pTransfer = (PCHAR)buffer.get();
                m_mutexElement.lock();
                TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node);
                m_mutexElement.unlock();
                prop->SetValue((_variant_t)node.pTransfer);
                buffer = nullptr;
            }
            break;

        case TU_ElemEnumeration:
            {
                prop->RemoveAllOptions();
                prop->AllowEdit(0);

                for (int j = 0; j <= node.nMax; ++j)
                {
                    data = *(node.pEntries + j);
                    prop->AddOption(CString(data));
                }

                data = *(node.pEntries + node.nVal);
                prop->SetValue((_variant_t)data);
            }
            break;

        case TU_ElemCommand:
            prop->SetValue((_variant_t)(int)node.nVal);
            break;

        case TU_ElemRegister:
        default: break;
        }

        if (0 == strcmp(node.pName, "PixelFormat"))
        {
            // Refresh level range
        }

        prop->Show(node.Visibility <= m_visible);

    }

    return 0L;
}

LRESULT CPanelAttributeDevice::OnMessagePropertyChanged(WPARAM wParam, LPARAM lParam)
{
    if (nullptr == m_helperCamera)
    {
        return 0L;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    CMFCPropertyGridProperty *prop = (CMFCPropertyGridProperty *)lParam;
    if (nullptr == prop)
    {
        return 0L;
    }

    TUCAM_ELEMENT node;
    COleVariant value = prop->GetValue();

    CString name = prop->GetName();
    std::wstring wName(name.GetString());
    std::string path(wName.begin(), wName.end());
    node.pName = (PCHAR)path.c_str();

    m_mutexElement.lock();
    TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName);
    m_mutexElement.unlock();

    if (nullptr == node.pName)
    {
        return 0L;
    }

    bool isLiving = m_helperCamera->IsCapturing();

    // The parameter settings for the following feature nodes require disabling the data flow
    if (0 == strcmp(node.pName, "PixelFormat")
        || 0 == strcmp(node.pName, "DeviceReset")
        || 0 == strcmp(node.pName, "TriggerMode")
        || 0 == strcmp(node.pName, "ConnectionReset")
        || 0 == strcmp(node.pName, "Binning")
        || 0 == strcmp(node.pName, "BinningHorizontal")
        || 0 == strcmp(node.pName, "BinningVertical")
        || 0 == strcmp(node.pName, "Width")
        || 0 == strcmp(node.pName, "Height")
        || 0 == strcmp(node.pName, "OffsetX")
        || 0 == strcmp(node.pName, "OffsetY")
        || 0 == strcmp(node.pName, "Connection Config"))
    {
        if (isLiving)
        {
            m_helperCamera->StopCapturing();
            this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
        }
    }

    m_mutexElement.lock();

    switch (node.Type)
    {
    case TU_ElemEnumeration:
        for (int i = 0; i <= prop->GetOptionCount(); ++i)
        {
            CString item = prop->GetOption(i);
            if (0 == item.Compare(CString(value)))
            {
                node.nVal = i;
                TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);
                break;
            }
        }
        break;

    case TU_ElemBoolean:
        (VARIANT_TRUE == value.boolVal) ? (node.nVal = 1) : (node.nVal = 0);
        TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);
        break;

    case TU_ElemCommand:
    case TU_ElemInteger:
        {
            CString valueText = CString(value);
            std::wstring wValue(valueText.GetBuffer());
            std::string valueAscii(wValue.begin(), wValue.end());
            auto valueInt64 = _atoi64(valueAscii.c_str());
            node.nVal = max(valueInt64, node.nMin);
            node.nVal = min(node.nVal, node.nMax);
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);

            valueText.Format(_T("%I64d"), node.nVal);
            prop->SetValue(valueText);
        }
        break;

    case TU_ElemFloat:
        node.dbVal = value.dblVal;
        TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);

        if (value.dblVal != node.dbVal)
        {
            value.dblVal = node.dbVal;
            prop->SetValue(value);
        }
        break;

    case TU_ElemRegister:
    case TU_ElemString:
        {
            CString valueText = CString(value);
            std::wstring wValue(valueText.GetBuffer());
            std::string valueAscii(wValue.begin(), wValue.end());
            node.pTransfer = (PCHAR)valueAscii.c_str();
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);
        }
        break;

    default: break;
    }

    m_mutexElement.unlock();

    if (0 == strcmp(node.pName, "DeviceReset"))
    {
        PostMessage(WM_MSG_CAMERA_RESET, NULL, NULL);
//      m_bReset = TRUE;
        return 0;
    }

    if (0 == strcmp(node.pName, "ImageStamping") || 0 == strcmp(node.pName, "TimeStamp"))
    {
        m_helperCamera->SetCapaValue(TUIDC_ENABLETIMESTAMP, (node.nVal == 0 ? 1 : 0));
    }

    if (0 == strcmp(node.pName, "PixelFormat"))
    {
        // Refresh level range
    }

    UpdateTriggerValue(node);

    if (isLiving)
    {
        m_helperCamera->StartCapturing();   
        this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

//    PostMessage(WM_MSG_PROPERTY_UPDATED, 1, LPARAM(node.pName));
    SendMessage(WM_MSG_PROPERTY_UPDATED, 1, LPARAM(node.pName));

    return 0L;
}

LRESULT CPanelAttributeDevice::OnMessageCameraDisconnect(WPARAM wparam, LPARAM lparam)
{
    if (nullptr == m_helperCamera)
    {
        return 0L;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }

    ::MessageBox(0, _T("The camera has been disconnected and close the window!"), _T("GenICamAttribute"), MB_OK);

    this->GetParent()->GetParent()->SendMessage(WM_CLOSE);

    return 0L;
}


void CPanelAttributeDevice::ParseFeatures()
{
    if (nullptr == m_propertyDevice || nullptr == m_helperCamera)
    {
        return;
    }

    BYTE level = 0;
    int triMode = TUCCM_SEQUENCE;
    CString text;
    TUCAM_ELEMENT node;
    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *groups[MAX_GROUP] = { nullptr };
    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    m_mapTimer.clear();
    m_mapUpdated.clear();

    // Traverse from the root node
    node.pName = "Root";
    while (TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttrNext(opCam.hIdxTUCam, &node, node.pName))
    {
        if (nullptr == node.pName)
        {
            continue;
        }

        prop = nullptr;

        switch (node.Type)
        {
        case TU_ElemCategory:
            {
                // Create category feature node 
                level = max(node.Level, 0);
                groups[level] = new CMFCPropertyGridProperty(CString(node.pName));
                groups[level]->Expand(FALSE);
                groups[level]->Enable(FALSE);
                if (0 == level)
                {
                    m_propertyDevice->AddProperty(groups[level]);
                }
                else
                {
                    groups[(level - 1)]->AddSubItem(groups[level]);
                }
                continue;
            }

        case TU_ElemBoolean:
            // Create boolean category feature node 
            {
                CString desc(node.pDesc);
                prop = new CPropertyGridCheckBox(CString(node.pName), (node.nVal ? true : false), desc.GetBuffer());
            }
            break;

        case TU_ElemInteger:
            if (NULL != strstr(node.pName, "Timestamp"))
            {
                text.Format(_T("%I64u"), node.nVal);
            }
            else
            {
                text.Format(_T("%I64d"), node.nVal);
            }
            
            {
                // Create integer category feature node 
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)text.GetBuffer(), desc.GetBuffer());
            }

            break;

        case TU_ElemFloat:
            {
                // Create double category feature node 
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)(double)node.dbVal, desc.GetBuffer());
            }
            break;


        case TU_ElemString:
            {
                auto data = std::make_unique<uint8_t[]>(node.nMax + 1);
                memset(data.get(), 0, node.nMax + 1);
                node.pTransfer = (PCHAR)data.get();
                TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node);

                // Create string category feature node 
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)node.pTransfer, desc.GetBuffer());
                data = nullptr;
            }
            break;

        case TU_ElemEnumeration:
            {
                // Create enumeration category feature node 
                auto entry = *(node.pEntries + node.nVal);
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)entry, desc.GetBuffer());
                prop->AllowEdit(0);
                for (int j = 0; j <= node.nMax; ++j)
                {
                    entry = *(node.pEntries + j);
                    prop->AddOption(CString(entry));
                }
            }
            break;

        case TU_ElemCommand:
            {
                // Create command category feature node 
                CString desc(node.pDesc);
                prop = new CPropertyGridButton(CString(node.pName), (_variant_t)(int)node.nVal, desc.GetBuffer());
            }

            break;

        case TU_ElemRegister:
        default: break;
            {
                // Create reigister category feature node 
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)"", desc.GetBuffer());
                prop->Enable(FALSE);
            }
        }

        if (nullptr == prop)
        {
            continue;
        }

        // timer
        if (node.PollingTime)   
        {
            m_mapTimer.insert(std::pair<char *, void *>(node.pName, (void *)prop));
        }
        else
        {
            if (TU_ElemCategory != node.Type)
            {
                m_mapUpdated.insert(std::pair<char *, void *>(node.pName, (void *)prop));
                prop->Show(node.Visibility <= m_visible);
            }
        }

        prop->Enable((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? 1 : 0);
        groups[level]->AddSubItem(prop);

        UpdateTriggerValue(node);
        UpdateTimeStampValue(node);

    }

    m_propertyDevice->ExpandAll(TRUE);

    SetTimer(ID_TIMER_CONNECTION, INTERVAL_POLLING_TIME, NULL);
    SetTimer(ID_TIMER_POLLING_DEVICE, INTERVAL_POLLING_TIME, NULL);
}

void CPanelAttributeDevice::UpdateTriggerValue(TUCAM_ELEMENT &node)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = TUIDI_BUS;

    if (TUCAMRET_SUCCESS != TUCAM_Dev_GetInfo(opCam.hIdxTUCam, &valInfo) || GENICAM_INTERFACE != valInfo.nValue)
    {
        return;
    }

    if (0 != strcmp(node.pName, "TriggerMode") && 0 != strcmp(node.pName, "TriggerSource"))
    {
        return;
    }

    TUCAM_ELEMENT triNode;
    triNode.pName = "TriggerMode";
    TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &triNode, triNode.pName);
    TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &triNode);

    auto data = *(triNode.pEntries + triNode.nVal);
    if (nullptr == data)
    {
        return;
    }

    if (0 == strcmp(data, "On"))
    {
        node.pName = "TriggerSource";
        TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName);
        TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node);

        data = *(node.pEntries + node.nVal);
        if (0 == strcmp(data, "Software"))
        {
            // Software trigger
        }
    }
    else
    {
        // turn off trigger
    }
}

void CPanelAttributeDevice::UpdateTimeStampValue(TUCAM_ELEMENT &node)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (0 != strcmp(node.pName, "ImageStamping") && 0 != strcmp(node.pName, "TimeStamp"))
    {
        return;
    }

    auto data = *(node.pEntries + node.nVal);
    if (nullptr == data)
    {
        return;
    }

    m_helperCamera->SetCapaValue(TUIDC_ENABLETIMESTAMP, (0 == strcmp(data, "ON") ? 1 : 0));
}

void CPanelAttributeDevice::DestroyPropertyGrid()
{
    if (nullptr == m_propertyDevice)
    {
        return;
    }

    KillTimer(ID_TIMER_CONNECTION);
    KillTimer(ID_TIMER_POLLING_DEVICE);

    m_mapTimer.clear();
    m_mapUpdated.clear();

    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *group = nullptr;

    auto count = m_propertyDevice->GetPropertyCount();

    for (int i = count - 1; i >= 0; --i)
    {
        group = m_propertyDevice->GetProperty(i);
        DeleteProperty(group);
        m_propertyDevice->DeleteProperty(group);
        TUCAM_DELOBJ(group);
    }

    m_propertyDevice->RemoveAll();
}

void CPanelAttributeDevice::DeleteProperty(CMFCPropertyGridProperty *item)
{
    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *group = item;

    auto count = group->GetSubItemsCount();

    for (int i = count - 1; i >= 0; --i)
    {
        prop = group->GetSubItem(i);
        if (0 != prop->GetSubItemsCount())
        {
            DeleteProperty(prop);
        }

        group->RemoveSubItem(prop);
        TUCAM_DELOBJ(prop);
    }
}
