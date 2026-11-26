#pragma once

#include "HelperCamera.h"


// CPanelControl dialog

class CPanelControl : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelControl)

public:
    CPanelControl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelControl();

    void UpdateValue();
    void EnablePanel(BOOL forceEnabled = FALSE, BOOL forced = FALSE);

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_CONTROL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Implementation
protected:
    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();

    CHelperCamera *m_helperCamera;  // camera helper object pointer
};
