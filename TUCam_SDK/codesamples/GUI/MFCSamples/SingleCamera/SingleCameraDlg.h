
// SingleCameraDlg.h : header file
//

#pragma once

#include "HelperCamera.h"

#include "PanelDraw.h"
#include "PanelControl.h"
#include "PanelInformation.h"

#define WM_MSG_CAMERA_OPEN (WM_USER + 122)
#define WM_MSG_CAMERA_CLOSE (WM_USER + 123)

#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)
#define WM_MSG_UPDATE_PANEL_DRAW (WM_USER + 222)

#define ID_TIMER_UPDATE_FPS 0x80    // The fps value update timer id
#define INTERVAL_UPDATE_FPS	1000	// Trigger the timer once per second

// CSingleCameraDlg dialog
class CSingleCameraDlg : public CDialogEx
{
// Construction
public:
	CSingleCameraDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SINGLECAMERA_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:

    // Generated message map functions
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint();
    afx_msg void OnDestroy();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg LRESULT OnMessageCameraOpen(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCameraClose(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCaptureStop(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCaptureStart(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageUpdatePanelDraw(WPARAM wparam, LPARAM lparam);
    DECLARE_MESSAGE_MAP()

    void UpdateFPS();
    void UpdateTitle();
    void InitPanelLayout();

	HICON m_hIcon;

    CString m_titleText;                // the dialog title text

    CPanelDraw m_panelDraw;             // camera data frame drawing area panel
    CHelperCamera m_helperCamera;       // camera helper object
    CPanelControl m_panelControl;       // camera control panel
    CPanelInformation m_panelInfo;      // camera information panel
};
