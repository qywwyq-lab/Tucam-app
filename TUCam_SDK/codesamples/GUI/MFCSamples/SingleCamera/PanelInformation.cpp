// Information.cpp : implementation file
//

#include "stdafx.h"
#include "SingleCamera.h"
#include "PanelInformation.h"
#include "afxdialogex.h"
#include "SingleCameraDlg.h"

// CPanelInformation dialog

IMPLEMENT_DYNAMIC(CPanelInformation, CDialogEx)

CPanelInformation::CPanelInformation(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_INFORMATION, pParent)
    , m_helperCamera(nullptr)
{

}

CPanelInformation::~CPanelInformation()
{
}

void CPanelInformation::EnablePanel()
{
    BOOL enabled = (0 == m_names.GetCount() || nullptr == m_helperCamera) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_OPEN)->EnableWindow(enabled);

    auto index = m_names.GetCurSel();
    enabled = m_helperCamera->IsOpened() ? TRUE : FALSE;

    GetDlgItem(IDC_TEXT_SN)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SN)->EnableWindow(enabled);

    GetDlgItem(IDC_TEXT_FIRMWARE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FIRMWARE)->EnableWindow(enabled);

    GetDlgItem(IDC_TEXT_VERSION)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_INTERFACE)->EnableWindow(enabled);
}

void CPanelInformation::UpdateValues()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (!m_helperCamera->IsOpened())
    {
        GetDlgItem(IDC_TEXT_SN)->SetWindowText(_T(""));
        GetDlgItem(IDC_TEXT_VERSION)->SetWindowText(_T(""));
        GetDlgItem(IDC_TEXT_FIRMWARE)->SetWindowText(_T(""));

        return;
    }

    // Get the serial number
    std::string value;
    m_helperCamera->ReadSN(value);
    std::wstring wSn(value.begin(), value.end());
    CString textSn(wSn.c_str());
    GetDlgItem(IDC_TEXT_SN)->SetWindowText(textSn);

    // Get the camera firmware version
    m_helperCamera->GetInfo(TUIDI_VERSION_FRMW, value);

    std::wstring wFWVer(value.begin(), value.end());
    CString textFwVer(wFWVer.c_str());
    GetDlgItem(IDC_TEXT_FIRMWARE)->SetWindowText(textFwVer);

    // Get the camera interface type
    std::string type;
    m_helperCamera->GetInterfaceType(type, value);

    std::wstring wType(type.begin(), type.end());
    CString textType(wType.c_str());
    GetDlgItem(IDC_LABEL_INTERFACE)->SetWindowText(textType);

    std::wstring wValue(value.begin(), value.end());
    CString textValue(wValue.c_str());
    GetDlgItem(IDC_TEXT_VERSION)->SetWindowText(textValue);
}

void CPanelInformation::EnumerateCameras()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_names.ResetContent();

    auto count = m_helperCamera->GetNumberCameras();

    // Get cmaera name string insert combobox 
    for (int i = 0; i < count; ++i)
    {
        std::string name;
        m_helperCamera->GetInfoEx(i, TUIDI_CAMERA_MODEL, name);

        std::wstring wName(name.begin(), name.end());
        CString text(wName.c_str());
        m_names.InsertString(i, text);
    }

    m_names.SetCurSel(0);

    EnablePanel();
}

void CPanelInformation::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_DEVICES, m_names);
}

BOOL CPanelInformation::PreTranslateMessage(MSG* pMsg)
{
    if ((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))
    {
        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelInformation, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_OPEN, &CPanelInformation::OnBnClickedButtonOpen)
END_MESSAGE_MAP()


// CInformation message handlers

void CPanelInformation::OnBnClickedButtonOpen()
{
    if (0 == m_names.GetCount() || nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsOpened())
    {
        // Close the camera by selected index
        m_helperCamera->Close();
        m_names.EnableWindow(TRUE);
        GetDlgItem(IDC_BUTTON_OPEN)->SetWindowText(_T("Open"));
        EnablePanel();
        UpdateValues();

        this->GetParent()->PostMessage(WM_MSG_CAMERA_CLOSE);

        return;
    }

    // Open the camera by selected index
    auto index = m_names.GetCurSel();
    if (m_helperCamera->OpenByIndex(index))
    {
        m_names.EnableWindow(FALSE);
        GetDlgItem(IDC_BUTTON_OPEN)->SetWindowText(_T("Close"));
        EnablePanel();
        UpdateValues();

        this->GetParent()->PostMessage(WM_MSG_CAMERA_OPEN);

        return;
    }

    AfxMessageBox(_T("Open camera failed!"));
}

