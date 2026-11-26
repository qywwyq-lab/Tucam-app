#pragma once

#include <map>
#include <mutex>
#include <memory>
#include "HelperCamera.h"
#include "afxpropertygridctrl.h"

#define WM_MSG_CAMERA_RESET (WM_USER + 0x251)
#define WM_MSG_PROPERTY_UPDATED (WM_USER + 0x252)
#define WM_MSG_CAMERA_DISCONNECT (WM_USER + 0x253)

#define ID_TIMER_CONNECTION 0x90        // The camera connection status
#define ID_TIMER_POLLING_DEVICE 0x91    // The camera feature polling time 
#define INTERVAL_POLLING_TIME 1000	    // Trigger the timer once per second

using ElementMap = std::map<char *, void *>;
using PropertyDevicePtr = std::unique_ptr<CMFCPropertyGridCtrl>;
using ReconnectThreadPtr = std::unique_ptr<std::thread>;

// CPanelAttributeDevice dialog

class CPanelAttributeDevice : public CDialogEx
{
	DECLARE_DYNAMIC(CPanelAttributeDevice)

public:
	CPanelAttributeDevice(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPanelAttributeDevice();

    void UpdateValue();
    void InitPropertyGridContorl();

    void DestroyPropertyGrid();

    void SetVisible(int visible) { m_visible = visible; }
    void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PANEL_ATTRIBUTE_DEVICE };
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
    afx_msg LRESULT OnMessageCameraDisconnect(WPARAM wparam, LPARAM lparam);
	DECLARE_MESSAGE_MAP()

protected:

    void ParseFeatures();
    void UpdateTriggerValue(TUCAM_ELEMENT &node);
    void UpdateTimeStampValue(TUCAM_ELEMENT &node);

    void DeleteProperty(CMFCPropertyGridProperty* pPropItem);

    int m_visible;
    double m_temperature;

    ElementMap m_mapTimer;      // Polling timer feature node pointer map
    ElementMap m_mapUpdated;    // Updated feature node pointer map

    std::mutex m_mutexElement;  // Attribute element setting mutex object

    CHelperCamera *m_helperCamera;          // Camera helper object pointer
    PropertyDevicePtr m_propertyDevice;     // The property grid control object          
};
