
// MultipleCameraDlg.cpp : implementation file
//

#include "stdafx.h"
#include "MultipleCamera.h"
#include "MultipleCameraDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMultipleCameraDlg dialog


CMultipleCameraDlg::CMultipleCameraDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_MULTIPLECAMERA_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMultipleCameraDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMultipleCameraDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_MESSAGE(WM_MSG_SAVE_ALL, &CMultipleCameraDlg::OnMessageSaveAll)
    ON_MESSAGE(WM_MSG_CAMERA_OPEN, &CMultipleCameraDlg::OnMessageCameraOpen)
    ON_MESSAGE(WM_MSG_CAMERA_CLOSE, &CMultipleCameraDlg::OnMessageCameraClose)
    ON_MESSAGE(WM_MSG_UPDATE_PANEL_MAIN, &CMultipleCameraDlg::OnMessageUpdatePanelMain)
END_MESSAGE_MAP()


// CMultipleCameraDlg message handlers

BOOL CMultipleCameraDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

    // Add extra initialization here
    ModifyStyle(WS_THICKFRAME | WS_MAXIMIZEBOX, 0);

    // Get the current path, used to store parameter group files
    CString path;
    GetCurrentDirectory(MAX_PATH, path.GetBuffer(MAX_PATH));
    CHelperCamera::InitApi((LPSTR)(LPCTSTR)path);

    InitPanelLayout();
    InitDialogCameras();
    
	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CMultipleCameraDlg::OnPaint()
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

void CMultipleCameraDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    DestroyDialogCameras();
    DestroyHelperCameras();

    CHelperCamera::UninitApi();
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CMultipleCameraDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

LRESULT CMultipleCameraDlg::OnMessageSaveAll(WPARAM wparam, LPARAM lparam)
{
    auto count = m_dialogCameras.size();
    
    for (size_t i = 0; i < count; ++i)
    {
        m_dialogCameras.at(i)->OnClickSave();
    }

    return 0L;
}

LRESULT CMultipleCameraDlg::OnMessageCameraOpen(WPARAM wparam, LPARAM lparam)
{
    OpenNewCameraDialog((int)wparam);
    m_panelMain.EnablePanel();

    return 0L;
}

LRESULT CMultipleCameraDlg::OnMessageCameraClose(WPARAM wparam, LPARAM lparam)
{
    CloseCameraDialog((int)wparam);
    m_panelMain.EnablePanel();

    return 0L;
}

LRESULT CMultipleCameraDlg::OnMessageUpdatePanelMain(WPARAM wparam, LPARAM lparam)
{
    int index = (int)wparam;
    m_dialogCameras.at(index) = nullptr;
    m_helperCameras.at(index) = nullptr;
    m_panelMain.EnablePanel();

    return 0L;
}

void CMultipleCameraDlg::InitPanelLayout()
{
    // create camera control panel
    m_panelMain.Create(IDD_PANEL_MAIN, this);
    m_panelMain.ShowWindow(SW_SHOW);
    m_panelMain.SetHelperCameraPtrs(&m_helperCameras);
    m_panelMain.EnumerateCameras();

    CRect rectControl;
    m_panelMain.GetWindowRect(&rectControl);

    // Move the window to its position on the screen
    int widthScreen = GetSystemMetrics(SM_CXSCREEN);
    int heightScreen = GetSystemMetrics(SM_CYSCREEN);

    int widthControl = rectControl.Width() + 20;
    int heightControl = rectControl.Height();

    SetWindowPos(NULL, ((widthScreen - widthControl) >> 2), ((heightScreen - heightControl) >> 1), widthControl, heightControl, SWP_SHOWWINDOW);
}

void CMultipleCameraDlg::InitDialogCameras()
{
    auto count = CHelperCamera::GetNumberCameras();

    // After call InitPanelLayout function
    // Init the dialog camera object pointer list
    for (int i = 0; i < count; ++i)
    {
        m_dialogCameras.emplace_back(nullptr);
    }
}

void CMultipleCameraDlg::DestroyDialogCameras()
{
    auto count = m_dialogCameras.size();

    for (int i = 0; i < count; ++i)
    {
        m_dialogCameras.at(i) = nullptr;
    }
}

void CMultipleCameraDlg::DestroyHelperCameras()
{
    auto count = m_helperCameras.size();

    for (int i = 0; i < count; ++i)
    {
        m_helperCameras.at(i) = nullptr;
    }
}

void CMultipleCameraDlg::CloseCameraDialog(int index)
{
    if (nullptr == m_dialogCameras.at(index))
    {
        return;
    }

    // Close the camera dialog
    auto dialog = m_dialogCameras.at(index).get();
    dialog->SendMessage(WM_CLOSE);

    m_dialogCameras.at(index) = nullptr;
}

void CMultipleCameraDlg::OpenNewCameraDialog(int index)
{
    if (nullptr != m_dialogCameras.at(index))
    {
        return;
    }

    // Create modeless dialog box
    auto dialogCamera = std::make_unique<CDialogCamera>();

    // Find the helper camera object pointer by index 
    dialogCamera->SetCameraIndex(index);
    dialogCamera->SetHelperCameraPointer(m_helperCameras.at(index).get());
   
    dialogCamera->Create(IDD_DIALOG_CAMERA);
    dialogCamera->ShowWindow(SW_SHOWNORMAL);
    dialogCamera->UpdateTitle();

    m_dialogCameras.at(index) = std::move(dialogCamera);
}



