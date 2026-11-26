
// SingleCameraDlg.cpp : implementation file
//

#include "stdafx.h"
#include "SingleCamera.h"
#include "SingleCameraDlg.h"
#include "afxdialogex.h"

#include <sstream>
#include <iomanip>
#include <iostream>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSingleCameraDlg dialog



CSingleCameraDlg::CSingleCameraDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SINGLECAMERA_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CSingleCameraDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CSingleCameraDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_MESSAGE(WM_MSG_CAMERA_OPEN, &CSingleCameraDlg::OnMessageCameraOpen)
    ON_MESSAGE(WM_MSG_CAMERA_CLOSE, &CSingleCameraDlg::OnMessageCameraClose)
    ON_MESSAGE(WM_MSG_CAPTURE_STOP, &CSingleCameraDlg::OnMessageCaptureStop)
    ON_MESSAGE(WM_MSG_CAPTURE_START, &CSingleCameraDlg::OnMessageCaptureStart)
    ON_MESSAGE(WM_MSG_UPDATE_PANEL_DRAW, &CSingleCameraDlg::OnMessageUpdatePanelDraw)
    ON_WM_TIMER()
END_MESSAGE_MAP()


// CSingleCameraDlg message handlers

BOOL CSingleCameraDlg::OnInitDialog()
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

    InitPanelLayout();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CSingleCameraDlg::OnPaint()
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

void CSingleCameraDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CSingleCameraDlg::OnTimer(UINT_PTR nIDEvent)
{
    if (ID_TIMER_UPDATE_FPS == nIDEvent)
    {
        UpdateFPS();
    }

    CDialogEx::OnTimer(nIDEvent);
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSingleCameraDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CSingleCameraDlg::OnMessageCameraOpen(WPARAM wparam, LPARAM lparam)
{
    // After open camera, refresh control status 
    m_panelControl.EnablePanel();
    m_panelControl.UpdateParameterRange();
    m_panelControl.UpdateValue();

    m_panelDraw.SetHelperCameraPointer(&m_helperCamera);

    UpdateTitle();
    
    return 0L;
}

LRESULT CSingleCameraDlg::OnMessageCameraClose(WPARAM wparam, LPARAM lparam)
{
    // After close camera, refresh control status 
    m_panelControl.UpdateValue();
    m_panelControl.EnablePanel();

    m_titleText = "SingleCamera";
    UpdateTitle();

    return 0L;
}

LRESULT CSingleCameraDlg::OnMessageCaptureStop(WPARAM wparam, LPARAM lparam)
{
    KillTimer(ID_TIMER_UPDATE_FPS);
    UpdateTitle();

    return 0L;
}

LRESULT CSingleCameraDlg::OnMessageCaptureStart(WPARAM wparam, LPARAM lparam)
{
    SetTimer(ID_TIMER_UPDATE_FPS, INTERVAL_UPDATE_FPS, NULL);

    return 0L;
}

LRESULT CSingleCameraDlg::OnMessageUpdatePanelDraw(WPARAM wparam, LPARAM lparam)
{
    m_panelDraw.Invalidate();
    m_panelDraw.UpdateWindow();

    return 0L;
}

void CSingleCameraDlg::UpdateFPS()
{
    std::ostringstream ostream;
    ostream << std::fixed << std::setprecision(2) << m_helperCamera.GetDrawingFrameRate();

    std::string fps = ostream.str();
    std::wstring wFPS(fps.begin(), fps.end());
    CString titleFPS = wFPS.c_str();

    CString titleText = m_titleText + "  " + titleFPS + "fps";

    this->SetWindowText(titleText);
}

void CSingleCameraDlg::UpdateTitle()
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

void CSingleCameraDlg::InitPanelLayout()
{
    CRect rectClient;
    GetClientRect(&rectClient);

    // Create camera information panel
    m_panelInfo.Create(IDD_PANEL_INFORMATION, this);
    m_panelInfo.ShowWindow(SW_SHOW);

    m_panelInfo.SetHelperCameraPointer(&m_helperCamera);
    m_panelInfo.EnumerateCameras();

    CRect rectInfo;
    m_panelInfo.GetClientRect(&rectInfo);

    // Create camera control panel
    CRect rectControl;
    m_panelControl.Create(IDD_PANEL_CONTROL, this);
    m_panelControl.GetClientRect(&rectControl);
    m_panelControl.MoveWindow(0, rectInfo.Height(), rectInfo.Width(), rectControl.Height());
    m_panelControl.ShowWindow(SW_SHOW);   

    m_panelControl.SetHelperCameraPointer(&m_helperCamera);
    m_panelControl.EnablePanel();

    // Create camera data frame drawing area
    m_panelDraw.Create(IDD_PANEL_DRAW, this);
    m_panelDraw.MoveWindow(rectInfo.Width(), 0, rectClient.Width() - rectInfo.Width(), rectClient.Height());
    m_panelDraw.ShowWindow(SW_SHOW);

    m_panelDraw.SetHelperCameraPointer(&m_helperCamera);
}

