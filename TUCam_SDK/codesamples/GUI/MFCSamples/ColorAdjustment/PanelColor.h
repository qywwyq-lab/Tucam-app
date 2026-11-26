#pragma once

#include "HelperCamera.h"
#include "afxwin.h"
#include "afxcmn.h"

// CPanelColor dialog

class CPanelColor : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelColor)

public:
	CPanelColor(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelColor();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_COLOR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonDefault();
    afx_msg void OnCbnSelchangeComboAwbMode();
    afx_msg void OnNMCustomdrawSliderRed(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderGreen(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderBlue(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderColorTemperature(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderSaturation(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderHue(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnNMCustomdrawSliderLight(NMHDR *pNMHDR, LRESULT *pResult);
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();
    void UpdateGainRedRange();
    void UpdateGainBlueRange();
    void UpdateGainGreenRange();
    void UpdateAutoWhiteBalanceMode();
    void UpdateColorTemperatureRange();

    void UpdateHueRange();
    void UpdateLightRange();
    void UpdateSaturationRange();

    void UpdataColorTemperature();

    void EnableAutoWhiteBalance(BOOL isAuto = FALSE);
    
    CComboBox m_awbModes;

    CSliderCtrl m_gainRed;
    CSliderCtrl m_gainGreen;
    CSliderCtrl m_gainBlue;
    CSliderCtrl m_colorTemperature;
    CSliderCtrl m_saturation;
    CSliderCtrl m_hue;
    CSliderCtrl m_light;

    BOOL m_isColor;

    CHelperCamera *m_helperCamera;  // camera helper object pointer   
};
