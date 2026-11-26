
// ROISettingDlg.h : header file
//

#pragma once

#include "PanelROI.h"
#include "PanelDraw.h"
#include "HelperCamera.h"

#define WM_MSG_CAPTURE_STOP (WM_USER + 220)
#define WM_MSG_CAPTURE_START (WM_USER + 221)

// CROISettingDlg dialog
class CROISettingDlg : public CDialogEx
{
// Construction
public:
	CROISettingDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ROISETTING_DIALOG };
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

    CPanelROI m_panelROI;           // camera roi setting panel
    CPanelDraw m_panelDraw;         // camera data frame drawing area panel
    CHelperCamera m_helperCamera;   // camera helper object

};
