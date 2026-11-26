#pragma once

#include "HelperCamera.h"
#include "afxwin.h"
#include "afxcmn.h"

#define ID_TIMER_UPDATE_AE  0x70    // The auto exposure value update timer id
#define INTERVAL_UPDATE_AE	1000	// Trigger the timer once per second

// CPanelControl dialog

class CPanelControl : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelControl)

public:
    CPanelControl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelControl();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();
    void SetHelperCameraPointer(CHelperCamera *helper);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_CONTROL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

// Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonExp();
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonSave();
    afx_msg void OnBnClickedButtonBrowse();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnCbnSelchangeComboAeMode();
    afx_msg void OnCbnSelchangeComboResolution();
    afx_msg void OnDeltaposSpinUs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinMs(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderGlobalGain(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg LRESULT OnMessageSaveStop(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();
    void UpdateResolutionRange();
    void UpdateGlobalGainRange();
    void UpdateAutoExposureMode();
    void UpdateExposureTimeRange();
    void UpdateExposureTime(unsigned long exposure);
    void EnableAutoExposure(BOOL isAuto = FALSE);

    void SetImageSavePath(const CString &dir);
    void SetImageSaveName(const CString &name);
    void SetImageSaveFrames(const int &frames);

    int m_frames;
    CString m_path;
    CString m_name;

    int m_expMS;
    int m_expUS;
    int m_expSec;
    int m_expStep;

    CSliderCtrl m_globalGain;

    CComboBox m_aeModes;                // list of camera auto exposure mode
    CComboBox m_resolutions;            // list of camera resolution
    CHelperCamera *m_helperCamera;      // camera helper object pointer   
    HelperImageSavePtr m_helperSave;    // image save helper object pointer
};
