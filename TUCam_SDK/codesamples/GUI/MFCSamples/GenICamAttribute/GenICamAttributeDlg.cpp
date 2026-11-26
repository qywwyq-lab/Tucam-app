
// GenICamAttributeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "GenICamAttribute.h"
#include "GenICamAttributeDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGenICamAttributeDlg dialog



CGenICamAttributeDlg::CGenICamAttributeDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_GENICAMATTRIBUTE_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CGenICamAttributeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGenICamAttributeDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_MESSAGE(WM_MSG_CAPTURE_STOP, &CGenICamAttributeDlg::OnMessageCaptureStop)
    ON_MESSAGE(WM_MSG_CAPTURE_START, &CGenICamAttributeDlg::OnMessageCaptureStart)
END_MESSAGE_MAP()


// CGenICamAttributeDlg message handlers

BOOL CGenICamAttributeDlg::OnInitDialog()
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

void CGenICamAttributeDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CGenICamAttributeDlg::OnPaint()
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
HCURSOR CGenICamAttributeDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CGenICamAttributeDlg::OnMessageCaptureStop(WPARAM wparam, LPARAM lparam)
{
    return 0L;
}

LRESULT CGenICamAttributeDlg::OnMessageCaptureStart(WPARAM wparam, LPARAM lparam)
{
    m_panelDraw.Invalidate();
    m_panelDraw.UpdateWindow();

    return 0L;
}

void CGenICamAttributeDlg::UpdateTitle()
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

void CGenICamAttributeDlg::InitPanelLayout()
{
    CRect rectClient;
    GetClientRect(&rectClient);

    // Create camera GenICam attribute panel
    m_panelAttribute.Create(IDD_PANEL_ATTRIBUTE, this);
    m_panelAttribute.ShowWindow(SW_SHOW);

    m_panelAttribute.SetHelperCameraPointer(&m_helperCamera);
    m_panelAttribute.EnablePanel();
    m_panelAttribute.UpdateParameterRange();
    m_panelAttribute.UpdateValue();

    CRect rectAttribute;
    m_panelAttribute.GetClientRect(&rectAttribute);

    // Create camera data frame drawing area
    m_panelDraw.Create(IDD_PANEL_DRAW, this);
    m_panelDraw.MoveWindow(rectAttribute.Width(), 0, rectClient.Width() - rectAttribute.Width(), rectClient.Height());
    m_panelDraw.ShowWindow(SW_SHOW);

    m_panelDraw.SetHelperCameraPointer(&m_helperCamera);
}
