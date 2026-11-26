/*
PropertyGridCheckBox.h
*/
#pragma once
#include "afxpropertygridctrl.h"
class CPropertyGridCheckBox : public CMFCPropertyGridProperty
{
public:
    CPropertyGridCheckBox(const CString &strGroupName, bool bIsChecked = FALSE, LPCTSTR lpszDescr = NULL);
	
	virtual void OnDrawValue(CDC* pDC, CRect rect);
	virtual BOOL OnEdit(LPPOINT lptClick);
};