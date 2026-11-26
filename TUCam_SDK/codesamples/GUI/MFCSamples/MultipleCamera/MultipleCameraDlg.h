
// MultipleCameraDlg.h : header file
//

#pragma once

#include <vector>
#include "DialogCamera.h"
#include "HelperCamera.h"
#include "PanelMain.h"

#define WM_MSG_CAMERA_OPEN (WM_USER + 122)
#define WM_MSG_CAMERA_CLOSE (WM_USER + 123)
#define WM_MSG_UPDATE_PANEL_MAIN (WM_USER + 124)
#define WM_MSG_SAVE_ALL (WM_USER + 125)

using DialogCameraPtr = std::unique_ptr<CDialogCamera>;
using DialogCameraPtrs = std::vector<DialogCameraPtr>;

// CMultipleCameraDlg dialog
class CMultipleCameraDlg : public CDialogEx
{
// Construction
public:
	CMultipleCameraDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MULTIPLECAMERA_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

    // Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
    afx_msg void OnDestroy();
	afx_msg HCURSOR OnQueryDragIcon();
    afx_msg LRESULT OnMessageSaveAll(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCameraOpen(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCameraClose(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageUpdatePanelMain(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

    void UpdateFPS();
    void InitPanelLayout();
    void InitDialogCameras();
    void DestroyDialogCameras();
    void DestroyHelperCameras();
    void CloseCameraDialog(int index);
    void OpenNewCameraDialog(int index);

    HICON m_hIcon;

    CPanelMain m_panelMain;             // camera main panel
    HelperCameraPtrs m_helperCameras;   // list of camera helper object pointer
    DialogCameraPtrs m_dialogCameras;   // list of camera dialog object pointer
};
