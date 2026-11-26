#pragma once

#include "HelperCamera.h"
#include "HelperTrigger.h"
#include "afxwin.h"

// CPanelTriggerOutput dialog

class CPanelTriggerOutput : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelTriggerOutput)

public:
	CPanelTriggerOutput(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelTriggerOutput();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperTriggerPointer(CHelperTrigger *helper) { m_helperTrigger = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_TRIGGER_OUTPUT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);
    
    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedCheckEnabled();
    afx_msg void OnBnClickedButtonDelayOk();
    afx_msg void OnBnClickedButtonWidthOk();
    afx_msg void OnCbnSelchangeComboPort();
    afx_msg void OnCbnSelchangeComboKind();
    afx_msg void OnDeltaposSpinDelaySec(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinDelayMs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinDelayUs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinWidthSec(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinWidthMs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinWidthUs(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void UpdatePortRange();
    void UpdateKindRange();
    void UpdateEdgeModeRange();

    void EnabledEdgeMode();
    void EnabledDelayTime();
    void EnabledWidthTime();

    void SetDelayTime();
    void SetWidthTime();

    void UpdateDelayTime(long time);
    void UpdateWidthTime(long time);

    int m_delaySec;
    int m_delayMs;
    int m_delayUs;
    int m_widthSec;
    int m_widthMs;
    int m_widthUs;

    CComboBox m_kinds;
    CComboBox m_ports;
    CComboBox m_edgeMode;
    CButton m_trigOutEnabled;

    CHelperCamera *m_helperCamera;      // Camera helper object pointer   
    CHelperTrigger *m_helperTrigger;    // Trigger helper object pointer
};
