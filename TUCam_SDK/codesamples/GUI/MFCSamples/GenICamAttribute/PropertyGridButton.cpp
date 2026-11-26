#include "stdafx.h"
#include "PropertyGridButton.h"
#include "afxtoolbarcomboboxbutton.h"

#define AFX_PROP_HAS_LIST 0x0001
#define AFX_PROP_HAS_BUTTON 0x0002
#define AFX_PROP_HAS_SPIN 0x0004

#define visualManager CMFCVisualManager::GetInstance()


/////////////////////////////////////////////////////////////////////////////
// CMFCPGProperty

IMPLEMENT_DYNAMIC(CMFCPGProperty, CMFCPropertyGridProperty)

CMFCPGProperty::CMFCPGProperty(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr, DWORD_PTR dwData)
	: CMFCPropertyGridProperty(strName, COleVariant(varValue), lpszDescr, dwData)
{
}

CMFCPGProperty::CMFCPGProperty(const CString& strGroupName, DWORD_PTR dwData, BOOL bIsValueList)
	: CMFCPropertyGridProperty(strGroupName, dwData, bIsValueList)
{
}

CMFCPGProperty::~CMFCPGProperty()
{
}

/////////////////////////////////////////////////////////////////////////////
// CPropertyGridButton

IMPLEMENT_DYNAMIC(CPropertyGridButton, CMFCPGProperty)

CPropertyGridButton::CPropertyGridButton(const CString& strName, const COleVariant& varValue, LPCTSTR lpszDescr, DWORD_PTR dwData)
: CMFCPGProperty(strName, COleVariant(varValue), lpszDescr, dwData)
{
	m_strName = strName;
	m_dwFlags = AFX_PROP_HAS_BUTTON;
    m_iCount = 0;
    m_iDrawBtnType = 0;
	AllowEdit(FALSE);
}

CPropertyGridButton::~CPropertyGridButton()
{
}

void CPropertyGridButton::OnClickButton(CPoint point)
{
	m_iDrawBtnType = 1;
	Redraw();
	m_pWndList->OnPropertyChanged(this);
	m_iDrawBtnType = 0;
	Redraw();
}

BOOL CPropertyGridButton::OnDblClk(CPoint point)
{
	return TRUE;
}

void CPropertyGridButton::OnDrawValue(CDC* pDC, CRect rect)
{
	m_rtButton = rect;
	AdjustButtonRect();
}

void CPropertyGridButton::OnDrawButton(CDC* pDC, CRect rect)
{
	ASSERT_VALID(this);
	ASSERT_VALID(pDC);
	ASSERT_VALID(m_pWndList);

	CMFCToolBarComboBoxButton button;
	//CMFCToolBarButton button;
	rect = m_rtButton;

	CRect tmpRect = rect;
	tmpRect.left = tmpRect.left + 1;
	tmpRect.top = tmpRect.top + 1;
	tmpRect.right = tmpRect.right - 1;
	tmpRect.bottom = tmpRect.bottom - 1;

	CBrush border(COLORREF(RGB(0, 0, 0)));
	pDC->FillRect(rect, &border);
    CString outstr;
    if (m_iDrawBtnType == 1) {
        CBrush lbd(COLORREF(RGB(150, 150, 150)));
        pDC->FillRect(tmpRect, &lbd);
    } else {
        pDC->FillRect(tmpRect, m_pWndList->DrawControlBarColors() ? &(GetGlobalData()->brBarFace) : &(GetGlobalData()->brBtnFace));
    }
	CString str = m_strName;//_T("Press ...");
	pDC->DrawText(str, rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

	CMFCVisualManager::AFX_BUTTON_STATE state = m_bButtonIsDown ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsRegular;
	visualManager->OnDrawButtonBorder(pDC, &button, rect, state);

	if (m_bButtonIsFocused) {
		CRect rectFocus = rect;
		rectFocus.DeflateRect(2, 2);

		pDC->DrawFocusRect(rectFocus);
	}
}

void CPropertyGridButton::AdjustButtonRect()
{
	ASSERT_VALID(this);

	m_rectButton = m_Rect;
	m_rectButton.left += m_pWndList->GetPropertyColumnWidth() - m_rectButton.Height();
	m_rectButton.top++;
}

void CPropertyGridButton::OnSetSelection(CMFCPropertyGridProperty* /*pOldSel*/)
{
	return;
	CPoint ptCursor;
	::GetCursorPos(&ptCursor);
	ScreenToClient(m_pWndList->m_hWnd, &ptCursor);

	if (m_rtButton.PtInRect(ptCursor)) {
		m_iDrawBtnType = 1;
		Redraw();
	}
}

void CPropertyGridButton::SetButtonStyle(UINT msg, CPoint point)
{
	return;
	m_iBtnMsg = msg;
	if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
		if (m_rtButton.PtInRect(point))	{
			m_iDrawBtnType = 1;
			Redraw();
		}
	} else {
		m_iDrawBtnType = 0;
		Redraw();
	}
}

/////////////////////////////////////////////////////////////////////////////
// CMFCPGCtrl

IMPLEMENT_DYNAMIC(CMFCPGCtrl, CMFCPropertyGridCtrl)

BEGIN_MESSAGE_MAP(CMFCPGCtrl, CMFCPropertyGridCtrl)
END_MESSAGE_MAP()

BOOL CMFCPGCtrl::PreTranslateMessage(MSG* pMsg)
{
	UINT msg = pMsg->message;
	
	if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP || msg == WM_LBUTTONDBLCLK) {
		if (m_pSel != NULL && m_pSel->IsKindOf(RUNTIME_CLASS(CPropertyGridButton))) {
            CPropertyGridButton* pSel = (CPropertyGridButton*)m_pSel;
			CPoint ptCursor;
			::GetCursorPos(&ptCursor);
			ScreenToClient(&ptCursor);

			pSel->SetButtonStyle(msg, ptCursor);
        }
    }

    return CMFCPropertyGridCtrl::PreTranslateMessage(pMsg);
}