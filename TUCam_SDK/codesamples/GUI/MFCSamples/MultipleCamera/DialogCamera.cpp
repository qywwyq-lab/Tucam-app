// DialogCamera.cpp : implementation file
//

#include "stdafx.h"
#include "MultipleCamera.h"
#include "DialogCamera.h"
#include "afxdialogex.h"
#include "MultipleCameraDlg.h"

#include <sstream>
#include <iomanip>
#include <iostream>

// CDialogCamera dialog

IMPLEMENT_DYNAMIC(CDialogCamera, CDialogEx)

CDialogCamera::CDialogCamera(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_CAMERA, pParent)
    , m_index(0)
    , m_titleText(_T(""))
    , m_helperCamera(nullptr)
{

}

CDialogCamera::~CDialogCamera()
{
    if (nullptr != m_helperCamera)
    {
        m_helperCamera->Close();
    }
}

void CDialogCamera::UpdateTitle()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_titleText.IsEmpty())
    {
        // Get the camera model
        std::string name;
        m_helperCamera->GetInfo(TUIDI_CAMERA_MODEL, name);

        // Get the serial number
        std::string value;
        m_helperCamera->ReadSN(value);
        value = value.empty() ? "" : " [" + value + "]";

        std::string title = name + value;
        std::wstring wTitle(title.begin(), title.end());
        m_titleText = wTitle.c_str();
    }

    this->SetWindowText(m_titleText);
}

void CDialogCamera::OnClickSave()
{
    WPARAM wParam = BN_CLICKED;
    wParam <<= 16;
    wParam |= IDC_BUTTON_SAVE;

    auto button = (CButton *)m_panelControl.GetDlgItem(IDC_BUTTON_SAVE);
    m_panelControl.PostMessage(WM_COMMAND, wParam, (LPARAM)button->GetSafeHwnd());
}

void CDialogCamera::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDialogCamera, CDialogEx)
    ON_WM_CLOSE()
    ON_MESSAGE(WM_MSG_CAPTURE_STOP, &CDialogCamera::OnMessageCaptureStop)
    ON_MESSAGE(WM_MSG_CAPTURE_START, &CDialogCamera::OnMessageCaptureStart)
    ON_MESSAGE(WM_MSG_UPDATE_PANEL_DRAW, &CDialogCamera::OnMessageUpdatePanelDraw)
    ON_WM_TIMER()
END_MESSAGE_MAP()


// CDialogCamera message handlers

BOOL CDialogCamera::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // Add extra initialization here
    InitPanelLayout();

    return TRUE;  // return TRUE unless you set the focus to a control
                  // EXCEPTION: OCX Property Pages should return FALSE
}

void CDialogCamera::OnClose()
{
    // Add your message handler code here and/or call default
    if (nullptr != m_helperCamera)
    {
        m_helperCamera->Close();
        m_helperCamera = nullptr;
    }

    GetParent()->PostMessage(WM_MSG_UPDATE_PANEL_MAIN, (WPARAM)m_index);

    CDialogEx::OnClose();
}

void CDialogCamera::OnTimer(UINT_PTR nIDEvent)
{
    if (ID_TIMER_UPDATE_FPS == nIDEvent)
    {
        UpdateFPS();
    }

    CDialogEx::OnTimer(nIDEvent);
}

LRESULT CDialogCamera::OnMessageCaptureStop(WPARAM wparam, LPARAM lparam)
{
    KillTimer(ID_TIMER_UPDATE_FPS);
    UpdateTitle();

    return 0L;
}

LRESULT CDialogCamera::OnMessageCaptureStart(WPARAM wparam, LPARAM lparam)
{
    SetTimer(ID_TIMER_UPDATE_FPS, INTERVAL_UPDATE_FPS, NULL);

    return 0L;
}

LRESULT CDialogCamera::OnMessageUpdatePanelDraw(WPARAM wparam, LPARAM lparam)
{
    m_panelDraw.Invalidate();
    m_panelDraw.UpdateWindow();

    return 0L;
}

void CDialogCamera::UpdateFPS()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    std::ostringstream ostream;
    ostream << std::fixed << std::setprecision(2) << m_helperCamera->GetDrawingFrameRate();

    std::string fps = ostream.str();
    std::wstring wFPS(fps.begin(), fps.end());
    CString titleFPS = wFPS.c_str();

    CString titleText = m_titleText + "  " + titleFPS + "fps";

    this->SetWindowText(titleText);
}

void CDialogCamera::InitPanelLayout()
{
    int width = 680;
    int height = 480;

    this->SetWindowPos(NULL, 0, 0, width, height, SWP_NOMOVE);

    CRect rectClient;
    GetClientRect(&rectClient);

    // Create camera control panel
    m_panelControl.Create(IDD_PANEL_CONTROL, this);
    m_panelControl.SetHelperCameraPointer(m_helperCamera);
    m_panelControl.ShowWindow(SW_SHOW);
    m_panelControl.UpdateParameterRange();
    m_panelControl.EnablePanel();
    m_panelControl.UpdateValue();

    CRect rectControl;
    m_panelControl.GetClientRect(&rectControl);

    // Create camera data frame drawing area
    m_panelDraw.Create(IDD_PANEL_DRAW, this);
    m_panelDraw.MoveWindow(rectControl.Width(), 0, rectClient.Width() - rectControl.Width(), rectClient.Height());
    m_panelDraw.ShowWindow(SW_SHOW);
    m_panelDraw.SetHelperCameraPointer(m_helperCamera);
}
