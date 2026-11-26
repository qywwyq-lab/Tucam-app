// PicViewMode.cpp : 实现文件
//

#include "stdafx.h"
#include "SamplePro.h"
#include "CapProgress.h"


// CPicViewMode 对话框

IMPLEMENT_DYNAMIC(CCapProgress, CDialog)

CCapProgress::CCapProgress(CWnd* pParent /*=NULL*/)
: CDialog(CCapProgress::IDD, pParent)
{
}

CCapProgress::~CCapProgress()
{
}

void CCapProgress::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PRO_CAP, m_Progress);
}


BEGIN_MESSAGE_MAP(CCapProgress, CDialog)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

HBRUSH CCapProgress::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  在此更改 DC 的任何属性
	pDC->SetTextColor(RGB(0,0,0));
	if (pWnd->GetDlgCtrlID() == IDC_STA_STATUS)
	{
		pDC->SetBkColor(RGB(160,160,160));
	}
	//pDC->SetBkMode(TRANSPARENT);
	// TODO: Return a different brush if the default is not desired
	return (HBRUSH)GetStockObject(NULL_BRUSH);  //
}

// CCapProgress 消息处理程序
void CCapProgress::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
}


BOOL CCapProgress::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类
	if((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))
	{  
		return TRUE;  
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CCapProgress::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	// TODO: Add your message handler code here
	CRect rt;
	GetClientRect(&rt);
    dc.SetBkColor(RGB(0,0,0));
	return;
	// Do not call CDialog::OnPaint() for painting messages
}

