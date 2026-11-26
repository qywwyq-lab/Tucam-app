
// RollingScanDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RollingScan.h"
#include "RollingScanDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CRollingScanDlg dialog



CRollingScanDlg::CRollingScanDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ROLLINGSCAN_DIALOG, pParent)
    , m_helperScan(nullptr)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CRollingScanDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CRollingScanDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
END_MESSAGE_MAP()


// CRollingScanDlg message handlers

BOOL CRollingScanDlg::OnInitDialog()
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

void CRollingScanDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CRollingScanDlg::OnPaint()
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

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CRollingScanDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CRollingScanDlg::OnMessageCaptureStop(WPARAM wparam, LPARAM lparam)
{
    return 0L;
}

LRESULT CRollingScanDlg::OnMessageCaptureStart(WPARAM wparam, LPARAM lparam)
{
    m_panelDraw.Invalidate();
    m_panelDraw.UpdateWindow();

    return 0L;
}

void CRollingScanDlg::UpdateTitle()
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
    CString titleText = wTitle.c_str();

    this->SetWindowText(titleText);
}

void CRollingScanDlg::InitPanelLayout()
{
    m_helperScan = std::make_unique<CHelperRollingScan>(m_helperCamera.GetHandleParameter());

    CRect rectClient;
    GetClientRect(&rectClient);

    // Create rolling scan setting panel
    m_panelScan.Create(IDD_PANEL_SCAN, this);
    m_panelScan.ShowWindow(SW_SHOW);

    m_panelScan.SetHelperCameraPointer(&m_helperCamera);
    m_panelScan.SetHelperRollingScanPointer(m_helperScan.get());
    m_panelScan.EnablePanel();
    m_panelScan.UpdateParameterRange();
    m_panelScan.UpdateValue();

    CRect rectScan;
    m_panelScan.GetClientRect(&rectScan);

    // Create camera data frame drawing area
    m_panelDraw.Create(IDD_PANEL_DRAW, this);
    m_panelDraw.MoveWindow(rectScan.Width(), 0, rectClient.Width() - rectScan.Width(), rectClient.Height());
    m_panelDraw.ShowWindow(SW_SHOW);

    m_panelDraw.SetHelperCameraPointer(&m_helperCamera);
}
