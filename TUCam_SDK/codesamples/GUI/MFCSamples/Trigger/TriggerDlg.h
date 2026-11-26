
// TriggerDlg.h : header file
//

#pragma once

#include "HelperCamera.h"

#include "PanelDraw.h"
#include "PanelTriggerInput.h"
#include "PanelTriggerOutput.h"


#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)

// CTriggerDlg dialog
class CTriggerDlg : public CDialogEx
{
// Construction
public:
	CTriggerDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TRIGGER_DIALOG };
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
	afx_msg HCURSOR OnQueryDragIcon();
    afx_msg LRESULT OnMessageCaptureStop(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessageCaptureStart(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

    void UpdateTitle();
    void InitPanelLayout();

    CPanelDraw m_panelDraw;             // Camera data frame drawing area panel
    CHelperCamera m_helperCamera;       // Camera helper object
    HelperTriggerPtr m_helperTrigger;   // Trigger helper object

    CPanelTriggerInput m_panelTrigIn;   // Trigger input setting panel
    CPanelTriggerOutput m_panelTrigOut; // Trigger output setting panel
};
