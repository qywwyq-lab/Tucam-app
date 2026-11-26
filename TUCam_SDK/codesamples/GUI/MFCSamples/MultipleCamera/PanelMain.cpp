// PanelControl1.cpp : implementation file
//

#include "stdafx.h"
#include "MultipleCamera.h"
#include "PanelMain.h"
#include "afxdialogex.h"
#include "MultipleCameraDlg.h"

// CPanelControl dialog

IMPLEMENT_DYNAMIC(CPanelMain, CDialogEx)

CPanelMain::CPanelMain(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_MAIN, pParent)
{
}

CPanelMain::~CPanelMain()
{
}

void CPanelMain::EnablePanel()
{
    if (0 == m_cameras.GetCount())
    {
        GetDlgItem(IDC_BUTTON_OPEN)->EnableWindow(FALSE);
        GetDlgItem(IDC_BUTTON_SAVE_ALL)->EnableWindow(FALSE);

        return;
    }

    auto index = m_cameras.GetCurSel();
    auto helperCamera = m_helperCameras->at(index).get();

    auto enabled = (nullptr != helperCamera) ? TRUE : FALSE;

    GetDlgItem(IDC_BUTTON_OPEN)->EnableWindow(TRUE);
    GetDlgItem(IDC_BUTTON_SAVE_ALL)->EnableWindow(enabled);
/*
    auto index = m_cameras.GetCurSel();
    auto helperCamera = m_helperCameras->at(index).get();

    auto enabled = (nullptr != helperCamera) ? TRUE : FALSE;
    enabled = enabled && !helperCamera->IsImageSaving();
    
    GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_BROWSE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_NAME)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_NAME)->EnableWindow(enabled);
    
    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);
*/
}

void CPanelMain::UpdateValue()
{
    auto index = m_cameras.GetCurSel();
    auto helperCamera = m_helperCameras->at(index).get();

    if (nullptr == helperCamera)
    {
        return;
    }

    if (helperCamera->IsOpened())
    {
        GetDlgItem(IDC_BUTTON_OPEN)->SetWindowText(_T("Close"));
    }
    else
    {
        GetDlgItem(IDC_BUTTON_OPEN)->SetWindowText(_T("Open"));
    }
}

void CPanelMain::EnumerateCameras()
{
    if (nullptr == m_helperCameras)
    {
        return;
    }

    m_cameras.ResetContent();
    m_helperCameras->clear();

    auto count = CHelperCamera::GetNumberCameras();

    // Get cmaera name string insert combobox 
    for (int i = 0; i < count; ++i)
    {
        std::string name;
        CHelperCamera::GetInfoEx(i, TUIDI_CAMERA_MODEL, name);

        std::wstring wName(name.begin(), name.end());
        CString text(wName.c_str());
        m_cameras.InsertString(i, text);

        m_helperCameras->emplace_back(nullptr);
    }

    m_cameras.SetCurSel(0);

    EnablePanel();
}

void CPanelMain::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_DEVICES, m_cameras);
}

BEGIN_MESSAGE_MAP(CPanelMain, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_OPEN, &CPanelMain::OnBnClickedButtonOpen)
    ON_BN_CLICKED(IDC_BUTTON_SAVE_ALL, &CPanelMain::OnBnClickedButtonSaveAll)
    ON_CBN_SELCHANGE(IDC_COMBO_DEVICES, &CPanelMain::OnCbnSelchangeComboDevices)
END_MESSAGE_MAP()


// CPanelControl message handlers


void CPanelMain::OnBnClickedButtonOpen()
{
    if (0 == m_cameras.GetCount())
    {
        return;
    }

    int index = m_cameras.GetCurSel();
    auto camera = m_helperCameras->at(index).get();

    if (nullptr != camera)
    {
        // Close the camera by selected index
        this->GetParent()->SendMessage(WM_MSG_CAMERA_CLOSE, (WPARAM)index);
        UpdateValue();

        return;
    }

    auto helperCamera = std::make_unique<CHelperCamera>();
    if (helperCamera->OpenByIndex(index))
    {
        m_helperCameras->at(index) = std::move(helperCamera);

        UpdateValue();
        this->GetParent()->PostMessage(WM_MSG_CAMERA_OPEN, (WPARAM)index);

        return;
    }

    AfxMessageBox(_T("Open camera failed!"));
}

void CPanelMain::OnBnClickedButtonSaveAll()
{
    this->GetParent()->PostMessage(WM_MSG_SAVE_ALL);
}

void CPanelMain::OnCbnSelchangeComboDevices()
{
    EnablePanel();
    UpdateValue();
}

