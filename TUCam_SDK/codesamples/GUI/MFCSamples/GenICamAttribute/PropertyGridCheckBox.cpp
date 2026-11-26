/*
MFCPropertyCheckBox.cpp
*/
#include "stdafx.h"
#include "PropertyGridCheckBox.h"

CPropertyGridCheckBox::CPropertyGridCheckBox(const CString &strName, bool bIsChecked, LPCTSTR lpszDescr)
	: CMFCPropertyGridProperty(strName, COleVariant(), lpszDescr)
{
	m_varValue = _variant_t(bIsChecked);
	m_varValueOrig = _variant_t(bIsChecked);
}

void CPropertyGridCheckBox::OnDrawValue(CDC * pDC, CRect rect)
{
	ASSERT_VALID(this);
	ASSERT_VALID(pDC);
	ASSERT_VALID(m_pWndList);
	if (m_varValue.vt == VT_BOOL)
	{
		rect.right = rect.left + (rect.bottom - rect.top);
		
        // Draw checkbox, method one (recommended)
		CMFCVisualManager::GetInstance()->OnDrawCheckBox(pDC, rect, m_varValue.boolVal, m_varValue.boolVal, m_bEnabled);
		
        // Draw checkbox, method two
		/*UINT uStyle = DFCS_BUTTONCHECK;
		if (m_varValue.boolVal)
			uStyle |= DFCS_CHECKED ;//| DFCS_PUSHED
		pDC->DrawFrameControl(rect, DFC_BUTTON, uStyle);*/
	}
}

BOOL CPropertyGridCheckBox::OnEdit(LPPOINT lptClick)
{
	ASSERT_VALID(this);
	ASSERT_VALID(m_pWndList);
	if (m_varValue.vt == VT_BOOL)
	{
		if (m_varValue.boolVal)
			m_varValue.boolVal = VARIANT_FALSE;
		else
			m_varValue.boolVal = VARIANT_TRUE;

		Redraw();

        // Generate value change event
		this->m_pWndList->OnPropertyChanged(this);
	}
	return TRUE;
}