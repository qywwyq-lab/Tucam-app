#pragma once

#include "HelperCamera.h"

// CPanelSave dialog

class CPanelSave : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelSave)

public:
    CPanelSave(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelSave();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    void SetHelperCameraPointer(CHelperCamera *helper);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_SAVE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

    // Implementation
protected:

	// Generated message map functions
    afx_msg void OnBnClickedButtonLive();
    afx_msg void OnBnClickedButtonSave();
    afx_msg void OnBnClickedButtonBrowse();
    afx_msg void OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg LRESULT OnMessageSaveStop(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

    void UpdateLiveButtonText();

    void SetImageSavePath(const CString &dir);
    void SetImageSaveName(const CString &name);
    void SetImageSaveFrames(const int &frames);

    int m_frames;
    CString m_path;
    CString m_name;

    CHelperCamera *m_helperCamera;      // camera helper object pointer   
    HelperImageSavePtr m_helperSave;    // image save helper object pointer
};
