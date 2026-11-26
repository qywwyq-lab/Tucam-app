// PanelAttribute.cpp : implementation file
//

#include "stdafx.h"
#include "GenICamAttribute.h"
#include "PanelAttribute.h"
#include "afxdialogex.h"
#include "GenICamAttributeDlg.h"

// CPanelAttribute dialog

IMPLEMENT_DYNAMIC(CPanelAttribute, CDialogEx)

CPanelAttribute::CPanelAttribute(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_ATTRIBUTE, pParent)
    , m_pageDevice(nullptr)
    , m_pageStream(nullptr)
{

}

CPanelAttribute::~CPanelAttribute()
{
    TUCAM_DELOBJ(m_pageDevice);
    TUCAM_DELOBJ(m_pageStream);
}

void CPanelAttribute::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);
}

void CPanelAttribute::UpdateValue()
{
    UpdateLiveButtonText();
}

void CPanelAttribute::UpdateParameterRange()
{
    InitPanelChildren();
    UpdateVisibleRange();
}

void CPanelAttribute::DestroyPropertyGrid()
{
    if (nullptr != m_pageDevice)
    {
        m_pageDevice->DestroyPropertyGrid();
    }

    if (nullptr != m_pageStream)
    {
        m_pageStream->DestroyPropertyGrid();
    }
}

void CPanelAttribute::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_VISIBLE, m_visibles);
    DDX_Control(pDX, IDC_TAB_GENICAM, m_tabAttribute);
}


BEGIN_MESSAGE_MAP(CPanelAttribute, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelAttribute::OnBnClickedButtonLive)
    ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_GENICAM, &CPanelAttribute::OnTcnSelchangeTabGenicam)
    ON_CBN_SELCHANGE(IDC_COMBO_VISIBLE, &CPanelAttribute::OnCbnSelchangeComboVisible)
END_MESSAGE_MAP()


// CPanelAttribute message handlers

void CPanelAttribute::OnBnClickedButtonLive()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }
    else
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

    UpdateLiveButtonText();
}

void CPanelAttribute::OnCbnSelchangeComboVisible()
{
    if (nullptr == m_helperCamera || nullptr == m_pageDevice)
    {
        return;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    int value = m_visibles.GetCurSel();
    TUCAM_Capa_SetValue(opCam.hIdxTUCam, TUIDC_VISIBILITY, value);
    m_pageDevice->SetVisible(value);
    m_pageDevice->UpdateValue();
}

void CPanelAttribute::OnTcnSelchangeTabGenicam(NMHDR *pNMHDR, LRESULT *pResult)
{
    switch (m_tabAttribute.GetCurSel())
    {
    case 0:
        if (nullptr != m_pageDevice) (m_pageDevice->ShowWindow(SW_SHOW));
        if (nullptr != m_pageStream) (m_pageStream->ShowWindow(SW_HIDE));
        GetDlgItem(IDC_COMBO_VISIBLE)->EnableWindow(TRUE);
        break;
    case 1:
        if (nullptr != m_pageDevice) (m_pageDevice->ShowWindow(SW_HIDE));
        if (nullptr != m_pageStream) (m_pageStream->ShowWindow(SW_SHOW));
        GetDlgItem(IDC_COMBO_VISIBLE)->EnableWindow(FALSE);
        break;
    default:
        break;
    }


    *pResult = 0;
}

void  CPanelAttribute::InitPanelChildren()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    TUCAM_OPEN opCam = m_helperCamera->GetHandleParameter();

    m_tabAttribute.DeleteAllItems();

    // Insert the first page
    m_tabAttribute.InsertItem(0, _T("Device Properties"));
    if (nullptr == m_pageDevice)
    {
        m_pageDevice = new CPanelAttributeDevice(this);
        m_pageDevice->Create(IDD_PANEL_ATTRIBUTE_DEVICE, &m_tabAttribute);
        m_pageDevice->SetHelperCameraPointer(m_helperCamera);
    }

    CRect rect;
    m_tabAttribute.GetClientRect(rect);
    rect.top += 20;
    rect.bottom -= 0;
    rect.left += 0;
    rect.right -= 0;
    m_pageDevice->MoveWindow(&rect);

    int value = 0;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(opCam.hIdxTUCam, TUIDC_VISIBILITY, &value))
    {
        m_visibles.SetCurSel(value);
        m_pageDevice->SetVisible(value);
    }
    m_pageDevice->InitPropertyGridContorl();
    m_pageDevice->ShowWindow(SW_SHOW);


    TUCAM_ELEMENT node;
    node.pName = "Root";
    if (TUCAMRET_SUCCESS == TUCAM_GenICam_ElementAttrNext(opCam.hIdxTUCam, &node, node.pName, TU_CAMERALINK_XML))
    {
        m_tabAttribute.InsertItem(1, _T("Stream Properties"));
        if (nullptr == m_pageStream)
        {
            m_pageStream = new CPanelAttributeStream(this);
            m_pageStream->Create(IDD_PANEL_ATTRIBUTE_STREAM, &m_tabAttribute);
            m_pageStream->SetHelperCameraPointer(m_helperCamera);
        }

        m_pageDevice->MoveWindow(&rect);
        m_pageStream->InitPropertyGridContorl();
        m_pageStream->ShowWindow(SW_HIDE);
    }

//    SetTimer(IDT_GET_COUNTER, IDT_SPC_COUNTER, NULL);
}

void CPanelAttribute::UpdateVisibleRange()
{
    m_visibles.ResetContent();
    m_visibles.InsertString(0, _T("Beginner"));
    m_visibles.InsertString(1, _T("Expert"));
    m_visibles.InsertString(2, _T("Guru"));
    m_visibles.SetCurSel(0);
}

void CPanelAttribute::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}