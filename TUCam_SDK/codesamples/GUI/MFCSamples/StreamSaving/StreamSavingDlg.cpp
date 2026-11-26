
// StreamSavingDlg.cpp : implementation file
//

#include "stdafx.h"
#include "StreamSaving.h"
#include "StreamSavingDlg.h"
#include "afxdialogex.h"

#include <sstream>
#include <iomanip>
#include <iostream>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CStreamSavingDlg dialog

CStreamSavingDlg::CStreamSavingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_STREAMSAVING_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CStreamSavingDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CStreamSavingDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_MESSAGE(WM_MSG_CAPTURE_STOP, &CStreamSavingDlg::OnMessageCaptureStop)
    ON_MESSAGE(WM_MSG_CAPTURE_START, &CStreamSavingDlg::OnMessageCaptureStart)
    ON_WM_TIMER()
END_MESSAGE_MAP()

#include <crtdbg.h>

// CStreamSavingDlg message handlers

BOOL CStreamSavingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

    // Add extra initialization here
    ModifyStyle(WS_THICKFRAME | WS_MAXIMIZEBOX, 0);
    SetWindowPos(NULL, 0, 0, 800, 600, SWP_NOMOVE);
    CenterWindow(NULL);

    // Get the current path, used to store parameter group files
    CString path;
    GetCurrentDirectory(MAX_PATH, path.GetBuffer(MAX_PATH));
    m_helperCamera.InitApi((LPSTR)(LPCTSTR)path);

    if (!m_helperCamera.OpenByIndex())
    {
        AfxMessageBox(_T("Open camera failed!"));
    }

    InitPanelLayout();
    UpdateTitle();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CStreamSavingDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CStreamSavingDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

void CStreamSavingDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (ID_TIMER_UPDATE_FPS == nIDEvent)
    {
        UpdateFPS();
    }

    CDialogEx::OnTimer(nIDEvent);
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CStreamSavingDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CStreamSavingDlg::OnMessageCaptureStop(WPARAM wparam, LPARAM lparam)
{
    KillTimer(ID_TIMER_UPDATE_FPS);
    UpdateTitle();

    return 0L;
}

LRESULT CStreamSavingDlg::OnMessageCaptureStart(WPARAM wparam, LPARAM lparam)
{

    m_panelDraw.Invalidate();
    m_panelDraw.UpdateWindow();

    m_panelSave.ResetFps();

    SetTimer(ID_TIMER_UPDATE_FPS, INTERVAL_UPDATE_FPS, NULL);

    return 0L;
}

void CStreamSavingDlg::UpdateFPS()
{
    std::ostringstream ostream;
    ostream << std::fixed << std::setprecision(2) << m_panelSave.GetGrabingFrameRate();

    std::string fps = ostream.str();
    std::wstring wFPS(fps.begin(), fps.end());
    CString titleFPS = wFPS.c_str();

    CString titleText = m_titleText + "  " + titleFPS + "fps";

    this->SetWindowText(titleText);
}

void CStreamSavingDlg::UpdateTitle()
{

    if (m_titleText.IsEmpty())
    {
        // Get the camera model
        std::string name;
        m_helperCamera.GetInfo(TUIDI_CAMERA_MODEL, name);

        // Get the serial number
        std::string value;
        m_helperCamera.ReadSN(value);
        value = value.empty() ? "" : " [" + value + "]";

        std::string title = name + value;
        std::wstring wTitle(title.begin(), title.end());
        m_titleText = wTitle.c_str();
    }

    this->SetWindowText(m_titleText);
}

void CStreamSavingDlg::InitPanelLayout()
{
    CRect rectClient;
    GetClientRect(&rectClient);

    // Create contorl panel
    m_panelControl.Create(IDD_PANEL_CONTROL, this);
    m_panelControl.ShowWindow(SW_SHOW);

    m_panelControl.SetHelperCameraPointer(&m_helperCamera);
    m_panelControl.EnablePanel();
    m_panelControl.UpdateValue();

    CRect rectInfo;
    m_panelControl.GetClientRect(&rectInfo);

    // Create camera save panel
    CRect rectSave;
    m_panelSave.Create(IDD_PANEL_SAVE, this);
    m_panelSave.GetClientRect(&rectSave);
    m_panelSave.MoveWindow(0, rectInfo.Height(), rectInfo.Width(), rectSave.Height());
    m_panelSave.ShowWindow(SW_SHOW);

    m_panelSave.SetHelperCameraPointer(&m_helperCamera);
    m_panelSave.EnablePanel();
    m_panelSave.UpdateValue();
    m_panelSave.UpdateSaveFormat();

    // Create camera data frame drawing area
    m_panelDraw.Create(IDD_PANEL_DRAW, this);
    m_panelDraw.MoveWindow(rectInfo.Width(), 0, rectClient.Width() - rectInfo.Width(), rectClient.Height());
    m_panelDraw.ShowWindow(SW_SHOW);

    m_panelDraw.SetHelperCameraPointer(&m_helperCamera);
}
