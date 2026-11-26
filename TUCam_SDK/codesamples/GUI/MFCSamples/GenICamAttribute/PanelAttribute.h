#pragma once


#include "HelperCamera.h"
#include "afxwin.h"

#include "PanelAttributeDevice.h"
#include "PanelAttributeStream.h"
#include "afxcmn.h"

// CPanelAttribute dialog

class CPanelAttribute : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelAttribute)

public:
	CPanelAttribute(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelAttribute();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    void DestroyPropertyGrid();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_ATTRIBUTE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
                                                            
    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnCbnSelchangeComboVisible();
    afx_msg void OnTcnSelchangeTabGenicam(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void InitPanelChildren();
    void UpdateVisibleRange();

    void UpdateLiveButtonText();

    CComboBox m_visibles;
    CTabCtrl m_tabAttribute;

    CHelperCamera *m_helperCamera;          // Camera helper object pointer   

    CPanelAttributeDevice *m_pageDevice;    // Device attribute panel page object pointer
    CPanelAttributeStream *m_pageStream;    // Stream attribute panel page object pointer
};
