#pragma once

#include "HelperQueue.h"
#include "HelperCamera.h"
#include "HelperStreamSave.h"
#include "afxwin.h"

// CPanelSave dialog

class CPanelSave : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelSave)

public:
	CPanelSave(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelSave();

    void ResetFps();
    double GetGrabingFrameRate();

    void EnablePanel();
    void UpdateValue();
    void UpdateSaveFormat();

    void SetHelperCameraPointer(CHelperCamera *helper);

    static void OnCallbackRawData(void *contex);

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_SAVE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnBnClickedButtonSave();
    afx_msg void OnBnClickedButtonBrowse();
    afx_msg void OnCbnSelchangeComboFormat();
    afx_msg void OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinStacks(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg void OnDeltaposSpinBuffers(NMHDR *pNMHDR, LRESULT *pResult);
    afx_msg LRESULT OnMessageSaveStop(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()
    
    void SetImageSavePath(const CString &dir);
    void SetImageSaveName(const CString &name);
    void SetImageSaveFrames(const int &frames);
    void SetImageSaveStacks(const int &stacks);
    void SetImageSaveFormat(const int &format);

    void StopSaving();
    void StartSaving();
    void SetBufferNumbers(const int &frames);

    void CopyFrame(DataBlock *block, PTUCAM_RAWIMG_HEADER src);
    bool FlipVertically(PTUCAM_FRAME dst, PTUCAM_RAWIMG_HEADER src, const int &widthStep);

    int m_frames;
    int m_stacks;
    int m_buffers;
    int m_numUnderrun;
    CString m_path;
    CString m_name;
    CComboBox m_format;

    CHelperFps m_helperFps;             // the fps helper object
    CHelperQueue m_helperQueue;         // the frame data buffer queue object
    CHelperCamera *m_helperCamera;      // camera helper object pointer  
    HelperStreamSavePtr m_helperSave;   // stream save helper object pointer
};
