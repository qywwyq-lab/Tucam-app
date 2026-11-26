#pragma once

#include "HelperCamera.h"
#include "afxcmn.h"
#include "afxwin.h"

#define INTERVAL_UPDATE_ATLEVELS  1000	// Trigger the timer once per second
#define ID_TIMER_UPDATE_ATLEFT 0x71     // The auto left levels value update timer id
#define ID_TIMER_UPDATE_ATRIGHT 0x72    // The auto levels value update timer id

// CPanelImage dialog

class CPanelImage : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelImage)

public:
	CPanelImage(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelImage();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_IMAGE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonDefault();
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg void OnBnClickedCheckAtlevelLeft();
    afx_msg void OnBnClickedCheckAtlevelRight();
    afx_msg void OnNMCustomdrawSliderLevelLeft(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderLevelRight(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderGamma(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderContrast(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderSharpen(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderOffset(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderPermeability(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderDpc(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinPercentage(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();
    void UpdateLevelLeftRange();
    void UpdateLevelRightRange();
    void UpdateGammaRange();
    void UpdateContrastRange();
    void UpdateShaprenRange();
    void UpdateOffsetRange();
    void UpdatePermeabilityRange();
    void UpdateDPCRange();

    void UpdateIgnorePercentage();
    void UpdateIgnorePercentageStep();
    void SetIgnorePercentage(const double &value);

    void UpdateAutoLevelsLeft();
    void UpdateAutoLevelsRight();

    CSliderCtrl m_levelLeft;
    CSliderCtrl m_levelRight;
    CSliderCtrl m_gamma;
    CSliderCtrl m_contrast;
    CSliderCtrl m_sharpen;
    CSliderCtrl m_offset;
    CSliderCtrl m_permeability;
    CSliderCtrl m_dpc;

    CButton m_atLevelLeft;
    CButton m_atLevelRight;

    double m_percentageStep;
    double m_percentageValue;

    CHelperCamera *m_helperCamera;  // camera helper object pointer
};
