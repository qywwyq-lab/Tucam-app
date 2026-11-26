#pragma once
#include "afxpropertygridctrl.h"

/*============================================================================*/
// CMFCPGProperty object

class CMFCPGProperty : public CMFCPropertyGridProperty
{
	DECLARE_DYNAMIC(CMFCPGProperty)

	friend class CMFCPGCtrl;
	CMFCPGProperty(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0);
	CMFCPGProperty(const CString& strGroupName, DWORD_PTR dwData = 0, BOOL bIsValueList = FALSE);
	~CMFCPGProperty();
};

/*============================================================================*/
// CPropertyGridButton object

class CPropertyGridButton : public CMFCPGProperty
{
	DECLARE_DYNAMIC(CPropertyGridButton)

public:
    CPropertyGridButton(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0);
	~CPropertyGridButton();

// Overrides
public:
	virtual void OnClickButton(CPoint point);
	virtual BOOL OnDblClk(CPoint point);
	virtual void OnDrawValue(CDC* pDC, CRect rect);
	virtual void OnDrawButton(CDC* pDC, CRect rectButton);
	virtual void AdjustButtonRect();
	virtual void OnSetSelection(CMFCPropertyGridProperty* /*pOldSel*/);
	void SetButtonStyle(UINT msg, CPoint point);
	CRect& GetrtButton(){ return m_rtButton; }

private:
	CString m_strName;
    int m_iCount;
    int m_iDrawBtnType;
	CRect m_rtButton;
	UINT m_iBtnMsg;
};

/*============================================================================*/
// CMFCPropertyGridCtrl window

class  CMFCPGCtrl : public CMFCPropertyGridCtrl
{
	DECLARE_DYNAMIC(CMFCPGCtrl)

	friend class CMFCPGProperty;
	friend class CPropertyGridButton;

public:
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    DECLARE_MESSAGE_MAP()

};
