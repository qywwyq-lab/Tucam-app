#pragma once

#include "HelperCamera.h"

#define ID_TIMER_UPDATE_GPS 0x90    // The gps value update timer id
#define INTERVAL_UPDATE_GPS	1000	// Trigger the timer once per second

// CPanelGPS dialog

class CPanelGPS : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelGPS)

public:
	CPanelGPS(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelGPS();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_GPS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonStart();
    afx_msg void OnBnClickedButtonApply();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnDestroy();
    afx_msg void OnDeltaposSpinHour(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinMin(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();
    void UpdateGPSStartButtonText();

    void EnableGPSPanel(BOOL enabled);

    void UpdateStartTime();
    void UpdateFrameNumber();
    void UpdateIntervalTime();

    void RefreshIntervalTime();

    CString GetUTCTime();
    void GetLongitudeLatitude(CString &longitude, CString &latitude);

    int m_sec;
    int m_min;
    int m_hour;

    bool m_gpsStart;
    bool m_canIntervalChange;

    ULONGLONG m_frames;
    ULONGLONG m_interval;
    ULONGLONG m_intervalMin;

    CHelperCamera *m_helperCamera;  // Camera helper object pointer   
};
