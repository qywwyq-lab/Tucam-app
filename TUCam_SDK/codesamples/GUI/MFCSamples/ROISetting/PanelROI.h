#pragma once

#include "HelperCamera.h"

// CPanelROI dialog

class CPanelROI : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelROI)

public:
	CPanelROI(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelROI();

    void UpdateValue();
    void EnablePanelROI(BOOL isROI = FALSE);
    void EnablePanel(BOOL forceEnabled = FALSE, BOOL forced = FALSE);

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_ROI };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Implementation
protected:
    // Generated message map functions
    afx_msg void OnBnClickedButtonRoi();
    afx_msg void OnBnClickedButtonLive();
    DECLARE_MESSAGE_MAP()

    int m_width;
    int m_height;
    int m_startX;
    int m_startY;

    TUCAM_ROI_ATTR m_lastROI;
    CHelperCamera *m_helperCamera;  // camera helper object pointer
};
