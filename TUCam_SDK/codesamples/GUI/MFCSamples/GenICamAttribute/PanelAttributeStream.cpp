// PanelAttributeStream.cpp : implementation file
//

#include "stdafx.h"
#include "GenICamAttribute.h"
#include "PanelAttributeStream.h"
#include "afxdialogex.h"
#include "GenICamAttributeDlg.h"

#include "PropertyGridButton.h"
#include "PropertyGridCheckBox.h"

#define MAX_GROUP 16

// CPanelAttributeStream dialog

IMPLEMENT_DYNAMIC(CPanelAttributeStream, CDialogEx)

CPanelAttributeStream::CPanelAttributeStream(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_ATTRIBUTE_STREAM, pParent)
    , m_helperCamera(nullptr)
    , m_propertyStream(nullptr)
    , m_visible(0)
{

}

CPanelAttributeStream::~CPanelAttributeStream()
{
    KillTimer(ID_TIMER_POLLING_STREAM);

    m_mapTimer.clear();
    m_mapUpdated.clear();
}

void CPanelAttributeStream::InitPropertyGridContorl()
{
    if (nullptr != m_propertyStream)
    {
        return;
    }

    CRect client;
    GetClientRect(client);

    m_propertyStream = std::make_unique<CMFCPropertyGridCtrl>();

    // Create the property grid control window
    if (!m_propertyStream->Create(WS_VISIBLE | WS_CHILD, CRect(0, 0, client.Width(), client.Height()), this, 1))
    {
        m_propertyStream = nullptr;
    }

    // Set property grid control style
    m_propertyStream->SetVSDotNetLook();
    m_propertyStream->EnableHeaderCtrl(TRUE);
    m_propertyStream->EnableDescriptionArea();
    m_propertyStream->MarkModifiedProperties();

    // Parse the device features to the property grid control
    ParseFeatures();
}

void CPanelAttributeStream::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BOOL CPanelAttributeStream::PreTranslateMessage(MSG* pMsg)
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

BEGIN_MESSAGE_MAP(CPanelAttributeStream, CDialogEx)
    ON_REGISTERED_MESSAGE(AFX_WM_PROPERTY_CHANGED, &CPanelAttributeStream::OnMessagePropertyChanged)
    ON_MESSAGE(WM_MSG_PROPERTY_STREAM_UPDATED, &CPanelAttributeStream::OnMessagePropertyUpdated)
END_MESSAGE_MAP()


// CPanelAttributeStream message handlers

void CPanelAttributeStream::OnTimer(UINT_PTR nIDEvent)
{
    if (nullptr == m_helperCamera)
    {
        CDialogEx::OnTimer(nIDEvent);
        return;
    }

    if (ID_TIMER_POLLING_STREAM == nIDEvent)
    {
        CMFCPropertyGridProperty *prop = nullptr;

        TUCAM_ELEMENT node;
        TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();
        for (auto it = m_mapTimer.begin(); it != m_mapTimer.end(); ++it)
        {
            node.pName = it->first;

            m_mutexElement.lock();
            TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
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
                    text.Format(_T("%I64d"), node.nVal);
                    value = (COleVariant)(text);
                }
                break;

            case TU_ElemFloat:
                value.dblVal = node.dbVal;
                break;

            case TU_ElemRegister:
            case TU_ElemString:
            default:
                break;
            }

            prop->SetValue(value);
        }
    }

    CDialogEx::OnTimer(nIDEvent);
}

LRESULT CPanelAttributeStream::OnMessagePropertyUpdated(WPARAM wparam, LPARAM lparam)
{
    if (nullptr == m_helperCamera)
    {
        return 0L;
    }

    auto name = reinterpret_cast<char *>(lparam);
    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *group = nullptr;

    TUCAM_ELEMENT node;
    for (auto it = m_mapUpdated.begin(); it != m_mapUpdated.end(); ++it)
    {
        node.pName = it->first;
        if (nullptr == node.pName)
        {
            continue;
        }

        m_mutexElement.lock();
        TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);
        m_mutexElement.unlock();

        if (TU_ElemString != node.Type)
        {
            m_mutexElement.lock();
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
            m_mutexElement.unlock();
        }

        prop->Enable((TU_AM_WO == node.Access || TU_AM_RW == node.Access) ? 1 : 0);

        if (0 == strcmp(node.pName, name))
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
//              prop->EnableSpinControl(FALSE, (int)node.nMin, (int)node.nMax);
            }
            break;
        case TU_AM_NI:
        case TU_AM_NA:
        case TU_AM_RO:
        default:
            prop->Enable(0);
            break;
        }

        // Upate the property grid control value
        switch (node.Type)
        {
        case TU_ElemBoolean:
            (0 == node.nVal) ? (prop->SetValue(_variant_t(false))) : (prop->SetValue(_variant_t(true)));
            break;

        case TU_ElemInteger:
            {
                CString text;
                text.Format(_T("%I64d"), node.nVal);
                prop->SetValue(text);
            }
            break;
        case TU_ElemFloat:
            prop->SetValue((_variant_t)(double)node.dbVal);
            break;

        case TU_ElemString:
            {
                auto data = std::make_unique<uint8_t[]>(node.nMax + 1);
                memset(data.get(), 0, node.nMax + 1);
                node.pTransfer = (PCHAR)data.get();
                m_mutexElement.lock();
                TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
                m_mutexElement.unlock();
                prop->SetValue((_variant_t)node.pTransfer);
                data = nullptr;
            }
            break;

        case TU_ElemEnumeration:
            {
                prop->RemoveAllOptions();
                prop->AllowEdit(0);
                for (int j = 0; j <= node.nMax; ++j)
                {
                    auto data = *(node.pEntries + j);
                    prop->AddOption(CString(data));
                }
                auto data = *(node.pEntries + node.nVal);
                prop->SetValue((_variant_t)data);
            }
            break;

        case TU_ElemCommand:
            prop->SetValue((_variant_t)(int)node.nVal);
            break;

        case TU_ElemRegister:
        default: break;
        }
    }

    return 0L;
}

LRESULT CPanelAttributeStream::OnMessagePropertyChanged(WPARAM wParam, LPARAM lParam)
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
    node.pName = (PCHAR)name.GetBuffer();

    bool isLiving = m_helperCamera->IsCapturing();
    if (isLiving)
    {
        // The parameter settings for the following feature nodes require disabling the data flow
        m_helperCamera->StopCapturing();
        this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }

    m_mutexElement.lock();
    TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML);
    m_mutexElement.unlock();

    if (nullptr == node.pName)
    {
        if (isLiving)
        {
            m_helperCamera->StartCapturing();
            this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
        }

        return 0L;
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
                TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
                break;
            }
        }
        break;

    case TU_ElemBoolean:
        (VARIANT_TRUE == value.boolVal) ? (node.nVal = 1) : (node.nVal = 0);
        TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node);
        break;

    case TU_ElemCommand:
        node.nVal = value.intVal;
        TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        break;

    case TU_ElemInteger:
        {
            CString valueText = CString(value);
            std::wstring wValue(valueText.GetBuffer());
            std::string valueAscii(wValue.begin(), wValue.end());
            auto valueInt64 = _atoi64(valueAscii.c_str());
            node.nVal = max(valueInt64, 0);
            node.nVal = min(node.nVal, node.nMax);
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
            valueText.Format(_T("%I64d"), node.nVal);
            prop->SetValue(valueText);
        }
        break;

    case TU_ElemFloat:
        node.dbVal = value.dblVal;
        TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
        TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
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
            TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);

            auto data = std::make_unique<uint8_t[]>(node.nMax + 1);
            memset(data.get(), 0, node.nMax + 1);
            node.pTransfer = (PCHAR)data.get();
            TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
            prop->SetValue((_variant_t)node.pTransfer);
            data = nullptr;
        }
        break;
    default: 
        break;
    }

    PostMessage(WM_MSG_PROPERTY_STREAM_UPDATED, 1, LPARAM(node.pName));

    m_mutexElement.unlock();

    if (isLiving)
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

    return 0L;
}

void CPanelAttributeStream::ParseFeatures()
{
    if (nullptr == m_propertyStream || nullptr == m_helperCamera)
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
    while (TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttrNext(opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML))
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
            level = max(node.Level, 0);
            groups[level] = new CMFCPropertyGridProperty(CString(node.pName));
            groups[level]->Expand(FALSE);
            groups[level]->Enable(FALSE);
            if (0 == level)
            {
                m_propertyStream->AddProperty(groups[level]);
            }
            else
            {
                groups[(level - 1)]->AddSubItem(groups[level]);
            }
            continue;
        }

        case TU_ElemBoolean:
            {
                CString desc(node.pDesc);
                prop = new CPropertyGridCheckBox(CString(node.pName), (node.nVal ? true : false), desc.GetBuffer());
            }
            break;

        case TU_ElemInteger:
            {
                CString desc(node.pDesc);
                text.Format(_T("%I64d"), node.nVal);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)text.GetBuffer(), desc.GetBuffer());
            }
            break;

        case TU_ElemFloat:
            {
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)(double)node.dbVal, desc.GetBuffer());
            }
           
            break;

        case TU_ElemString:
            {
                auto data = std::make_unique<uint8_t[]>(node.nMax + 1);
                memset(data.get(), 0, node.nMax + 1);
                node.pTransfer = (PCHAR)data.get();
                TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, &node, TU_CAMERALINK_XML);
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)node.pTransfer, desc.GetBuffer());
                data = nullptr;
            }
            break;

        case TU_ElemEnumeration:
            {
                auto data = *(node.pEntries + node.nVal);
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)data, desc.GetBuffer());
                prop->AllowEdit(0);
                for (int j = 0; j <= node.nMax; ++j)
                {
                    data = *(node.pEntries + j);
                    prop->AddOption(CString(data));
                }
            }
            break;

        case TU_ElemCommand:
            {
                CString desc(node.pDesc);
                prop = new CPropertyGridButton(CString(node.pName), (_variant_t)(int)node.nVal, desc.GetBuffer());
            }
            break;

        case TU_ElemRegister:
        default: break;
            {
                CString desc(node.pDesc);
                prop = new CMFCPropertyGridProperty(CString(node.pName), (_variant_t)"", desc.GetBuffer());
                prop->Enable(FALSE);
            }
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
    }

    m_propertyStream->ExpandAll(TRUE);
//  m_bIniCamera = FALSE;
    SetTimer(ID_TIMER_POLLING_STREAM, INTERVAL_POLLING_TIME, NULL);
}

void CPanelAttributeStream::DestroyPropertyGrid()
{
    if (nullptr == m_propertyStream)
    {
        return;
    }

    KillTimer(ID_TIMER_POLLING_STREAM);

    m_mapTimer.clear();
    m_mapUpdated.clear();

    CMFCPropertyGridProperty *prop = nullptr;
    CMFCPropertyGridProperty *group = nullptr;

    auto count = m_propertyStream->GetPropertyCount();

    for (int i = count - 1; i >= 0; --i)
    {
        group = m_propertyStream->GetProperty(i);
        DeleteProperty(group);
        m_propertyStream->DeleteProperty(group);
        TUCAM_DELOBJ(group);
    }

    m_propertyStream->RemoveAll();
}

void CPanelAttributeStream::DeleteProperty(CMFCPropertyGridProperty* item)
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