#pragma once

#include "HelperCamera.h"
#include "HelperRollingScan.h"
#include "afxwin.h"
#include "afxcmn.h"

// CPanelScan dialog

class CPanelScan : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelScan)

public:
	CPanelScan(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelScan();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperRollingScanPointer(CHelperRollingScan *helper) { m_helperScan = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_SCAN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
                                                            
    // Implementation
protected:
    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnCbnSelchangeComboScanMode();
    afx_msg void OnNMCustomdrawSliderLineTime(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderSlitHeight(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnCbnSelchangeComboDirection();
    afx_msg void OnCbnSelchangeComboDirectionReset();
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();

    void UpdateScanModeRange();
    void UpdateDirectionRange();
    void UpdateSlitHeightRange();
    void UpdateLineTimeDelyaRange();
    void UpdateDirectionResetRange();

    void EnableRollingScan();

    CComboBox m_modes;
    CComboBox m_directions;
    CComboBox m_directionResets;
    CSliderCtrl m_lineTimeDelay;
    CSliderCtrl m_slitHeight;

    CHelperCamera *m_helperCamera;      // camera helper object pointer
    CHelperRollingScan *m_helperScan;   // camera helper object pointer
};
