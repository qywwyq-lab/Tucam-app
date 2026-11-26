#pragma once

#include "HelperCamera.h"
#include "HelperTrigger.h"
#include "afxwin.h"

// CPanelTriggerInput dialog

class CPanelTriggerInput : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelTriggerInput)

public:
	CPanelTriggerInput(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelTriggerInput();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperTriggerPointer(CHelperTrigger *helper) { m_helperTrigger = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_TRIGGER_INPUT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonStop();
    afx_msg void OnBnClickedButtonSnap();
    afx_msg void OnBnClickedButtonOK();
    afx_msg void OnCbnSelchangeComboMode();
    afx_msg void OnCbnSelchangeComboExposureMode();
    afx_msg void OnCbnSelchangeComboEdgeMode();
    afx_msg void OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinFilter(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinMs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinUs(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void ApplyTrigger();

    void UpdateLiveButtonText();

    void EnabledEdgeMode();
    void EnabledDelayTime();
    void EnabledExposureMode();
    void EnabledSignalFilter();
    void EnabledFramesPerSignal();

    void UpdateEdgeModeRange();
    void UpdateTriggerModeRange();
    void UpdateExposureModeRange();

    void UpdateDelayTime(long time);

    void SetDelayTime();
    void SetSignalFilter();
    void SetFramesPerSignal();
    
    int m_filter;
    int m_frames;
    int m_delayUs;
    int m_delayMs;
    int m_delaySec;

    CComboBox m_modes;
    CComboBox m_edgeMode;
    CComboBox m_exposureMode;

    CHelperCamera *m_helperCamera;      // Camera helper object pointer   
    CHelperTrigger *m_helperTrigger;    // Trigger helper object pointer
};
