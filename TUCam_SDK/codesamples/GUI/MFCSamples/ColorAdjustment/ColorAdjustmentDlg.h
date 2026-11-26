
// ColorAdjustmentDlg.h : header file
//

#pragma once

#include "PanelDraw.h"
#include "PanelColor.h"
#include "HelperCamera.h"

#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)

// CColorAdjustmentDlg dialog
class CColorAdjustmentDlg : public CDialogEx
{
// Construction
public:
	CColorAdjustmentDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_COLORADJUSTMENT_DIALOG };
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

    CPanelDraw m_panelDraw;         // camera data frame drawing area panel
    CPanelColor m_panelColor;       // color adjustment panel
    CHelperCamera m_helperCamera;   // camera helper object
};
