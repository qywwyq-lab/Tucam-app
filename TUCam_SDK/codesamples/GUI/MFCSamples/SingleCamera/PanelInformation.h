#pragma once

#include "afxwin.h"
#include "HelperCamera.h"

// CPanelInformation dialog

class CPanelInformation : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelInformation)

public:
	CPanelInformation(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelInformation();

    void EnablePanel();
    void UpdateValues();
    void EnumerateCameras();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_INFORMATION };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

// Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonOpen();
	DECLARE_MESSAGE_MAP()

    CComboBox m_names;              // List of connected camera names
    CHelperCamera *m_helperCamera;  // camera helper object pointer
};
