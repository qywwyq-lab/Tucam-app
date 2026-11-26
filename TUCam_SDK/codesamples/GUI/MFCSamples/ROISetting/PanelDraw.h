#pragma once

#include "HelperDraw.h"
#include "HelperCamera.h"

// CPanelDraw dialog

class CPanelDraw : public CDialogEx
{
    DECLARE_DYNAMIC(CPanelDraw)

public:
    CPanelDraw(CWnd* pParent = NULL);   // standard constructor
    virtual ~CPanelDraw();

    void SetHelperCameraPointer(CHelperCamera *helper);

    // Dialog Data
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_PANEL_DRAW };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

                                                        // Implementation
protected:

    // Generated message map functions
    afx_msg void OnSize(UINT nType, int cx, int cy);
    DECLARE_MESSAGE_MAP()

    void UpdateDrawingParameter();

    HelperDrawPtr m_helperDraw;     // draw helper object pointer
    CHelperCamera *m_helperCamera;  // camera helper object pointer
};
