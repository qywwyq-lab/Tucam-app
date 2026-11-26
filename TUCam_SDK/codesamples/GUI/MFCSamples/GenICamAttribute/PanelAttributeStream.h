#pragma once

#include <map>
#include <mutex>
#include "HelperCamera.h"
#include "afxpropertygridctrl.h"

#define WM_MSG_PROPERTY_STREAM_UPDATED (WM_USER + 0x254)

#define INTERVAL_POLLING_TIME 1000	    // Trigger the timer once per second
#define ID_TIMER_POLLING_STREAM 0x92    // The camera feature polling time 

using ElementMap = std::map<char *, void *>;
using PropertyStreamPtr = std::unique_ptr<CMFCPropertyGridCtrl>;

// CPanelAttributeStream dialog

class CPanelAttributeStream : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelAttributeStream)

public:
	CPanelAttributeStream(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelAttributeStream();

    void InitPropertyGridContorl();

    void DestroyPropertyGrid();

    void SetVisible(int visible) { m_visible = visible; }
    void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_ATTRIBUTE_STREAM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    // Implementation
protected:

    // Generated message map functions
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg LRESULT OnMessagePropertyUpdated(WPARAM wparam, LPARAM lparam);
    afx_msg LRESULT OnMessagePropertyChanged(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

protected:

    void ParseFeatures();
    void DeleteProperty(CMFCPropertyGridProperty *item);

    int m_visible;

    ElementMap m_mapTimer;      // Polling timer feature node pointer map
    ElementMap m_mapUpdated;    // Updated feature node pointer map

    std::mutex m_mutexElement;  // Attribute element setting mutex object

    CHelperCamera *m_helperCamera;      // Camera helper object pointer
    PropertyStreamPtr m_propertyStream; // The property grid control object  
};
