#pragma once

#include "HelperCamera.h"
#include "HelperImageSave.h"

// CPanelMain dialog

class CPanelMain : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelMain)

public:
    CPanelMain(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelMain();

    void EnablePanel();
    void UpdateValue();
    void EnumerateCameras();

    inline void SetHelperCameraPtrs(HelperCameraPtrs *cameras) { m_helperCameras = cameras; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_MAIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonOpen();
    afx_msg void OnBnClickedButtonSaveAll();
    afx_msg void OnCbnSelchangeComboDevices();
	DECLARE_MESSAGE_MAP()

    CComboBox m_cameras;                // List of connected camera names
    HelperCameraPtrs *m_helperCameras;  // List of camera helper objects pointer   
};
