#pragma once
#include "afxcmn.h"


// CCapProgress 对话框

class CCapProgress : public CDialog
{
	DECLARE_DYNAMIC(CCapProgress)

public:
	CCapProgress(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CCapProgress();

	// 对话框数据
	enum { IDD = IDD_DLG_PROGRESS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();

	//    afx_msg void OnClose();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CProgressCtrl m_Progress;
};