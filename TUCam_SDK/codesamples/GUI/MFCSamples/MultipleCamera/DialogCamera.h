#pragma once

#include "PanelDraw.h"
#include "PanelControl.h"
#include "HelperCamera.h"
#include "HelperImageSave.h"

#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)
#define WM_MSG_UPDATE_PANEL_DRAW (WM_USER + 222)

#define ID_TIMER_UPDATE_FPS 0x80    // The fps value update timer id
#define INTERVAL_UPDATE_FPS	1000	// Trigger the timer once per second

// CDialogCamera dialog

class CDialogCamera : public CDialogEx
{
	DECLARE_DYNAMIC(CDialogCamera)

public:
	CDialogCamera(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDialogCamera();

    void UpdateTitle();
    void OnClickSave();
    
    inline void SetCameraIndex(int index = 0) { m_index = index; }
    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_CAMERA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:

    // Generated message map functions
    virtual BOOL OnInitDialog();
    afx_msg void OnClose();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg LRESULT OnMessageCaptureStop(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCaptureStart(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageUpdatePanelDraw(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()   

    void UpdateFPS();
    void InitPanelLayout();   

    int m_index;                        // the camera index
    CString m_titleText;                // the dialog title text
    CPanelDraw m_panelDraw;             // camera data frame drawing area panel object
    CPanelControl m_panelControl;       // cmaera control panel object
    CHelperCamera *m_helperCamera;      // camera helper object pointer
};
