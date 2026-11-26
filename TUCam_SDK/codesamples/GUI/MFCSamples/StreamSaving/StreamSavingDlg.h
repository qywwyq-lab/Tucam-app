
// StreamSavingDlg.h : header file
//

#pragma once

#include "PanelDraw.h"
#include "PanelSave.h"
#include "PanelControl.h"
#include "HelperCamera.h"

#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)

#define ID_TIMER_UPDATE_FPS 0x80    // The fps value update timer id
#define INTERVAL_UPDATE_FPS	1000	// Trigger the timer once per second

// CStreamSavingDlg dialog
class CStreamSavingDlg : public CDialogEx
{
// Construction
public:
	CStreamSavingDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STREAMSAVING_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
    afx_msg void OnDestroy();
	afx_msg void OnPaint();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg HCURSOR OnQueryDragIcon();
    afx_msg LRESULT OnMessageCaptureStop(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCaptureStart(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

    void UpdateFPS();
    void UpdateTitle();
    void InitPanelLayout();

    CString m_titleText;            // the dialog title text

    CPanelDraw m_panelDraw;         // camera data frame drawing area panel
    CPanelSave m_panelSave;         // camera save setting panel
    CPanelControl m_panelControl;   // camera control setting panel
    CHelperCamera m_helperCamera;   // camera helper object
};
