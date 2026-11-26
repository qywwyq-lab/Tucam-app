// PicViewMode.cpp : 实现文件
//

#include "stdafx.h"
#include "SamplePro.h"
#include "PicViewMode.h"
#include "SampleProDlg.h"

// CPicViewMode 对话框
#define  OFFSET 19   // 显示滚动条挡住的图像数据
#define  WIDTHMAX   32767
#define  HEIGHTMAX  32767

IMPLEMENT_DYNAMIC(CPicViewMode, CDialog)

CPicViewMode::CPicViewMode(CWnd* pParent /*=NULL*/)
	: CDialog(CPicViewMode::IDD, pParent)
{
	m_bTrackDown = FALSE;
	m_nMoveX     = 0;
	m_nMoveY     = 0;
    m_nMouseX    = 0;
	m_nMouseY    = 0;
	m_nOffsetX   = 0;
	m_nOffsetY   = 0;

	m_bShowScale = FALSE;
}

CPicViewMode::~CPicViewMode()
{
}

void CPicViewMode::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CPicViewMode, CDialog)
	ON_WM_SIZE()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_VSCROLL()
	ON_WM_HSCROLL()
END_MESSAGE_MAP()


// CPicViewMode 消息处理程序

void CPicViewMode::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
}

BOOL CPicViewMode::PreTranslateMessage(MSG* pMsg)
{
    // TODO: 在此添加专用代码和/或调用基类
    if((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))
    {  
        return TRUE;  
    }

    return CDialog::PreTranslateMessage(pMsg);
}

void CPicViewMode::OnMove(BOOL bTrack, CPoint point)
{
	int nX = point.x;
	int nY = point.y;
	((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nMoveX = nX;
	((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nMoveY = nY;

	int nDrawWidth = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth;
	int nDrawHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight;
	int m_nDrawOffX= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX;
	int m_nDrawOffY= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY;
	int m_nCliWidth= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliWidth1;
	int m_nCliHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliHeight1;
	float fScale  = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_fScale;
	int nMaxScrollPos    = 0;
	int nScrollPos       = 0;

	if (bTrack && (nDrawWidth > m_nCliWidth || nDrawHeight > m_nCliHeight))
	{
		if (nDrawWidth > m_nCliWidth)
		{
			m_nOffsetY = OFFSET;
			int m_nLengthX = (int)((nX-m_nMoveX));
			m_nDrawOffX    = min(m_nDrawOffX+m_nLengthX,0);
			m_nDrawOffX = max(m_nDrawOffX, m_nCliWidth - nDrawWidth - m_nOffsetX);

			GetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollHinfo.nMax-m_ScrollHinfo.nPage+1;
			nScrollPos = m_nDrawOffX*nMaxScrollPos / (m_nCliWidth - nDrawWidth - m_nOffsetX);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollHinfo.nPos = nScrollPos;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);					    // 更新滑块位置
		}
		else
		{
			m_nOffsetY = 0;
		}

		if (nDrawHeight > m_nCliHeight)
		{
			m_nOffsetX = OFFSET;
			int m_nLengthY = (int)((nY-m_nMoveY));
			m_nDrawOffY    = min(m_nDrawOffY+m_nLengthY,0);
			m_nDrawOffY = max(m_nDrawOffY, m_nCliHeight - nDrawHeight - m_nOffsetY);

			GetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollVinfo.nMax-m_ScrollVinfo.nPage+1;
			nScrollPos = m_nDrawOffY*nMaxScrollPos / (m_nCliHeight - nDrawHeight - m_nOffsetY);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollVinfo.nPos = nScrollPos;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);					    // 更新滑块位置	 
         	}
		else
		{
			m_nOffsetX = 0;
		}

		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX  = m_nDrawOffX;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY  = m_nDrawOffY;
		m_nMoveX     = point.x;
		m_nMoveY     = point.y;
	}
}

void CPicViewMode::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_nMouseX    = point.x;
	m_nMouseY    = point.y;
    OnMove(m_bTrackDown, point);
	CDialog::OnMouseMove(nFlags, point);
}

void CPicViewMode::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_bTrackDown = TRUE;
	m_nMoveX     = point.x;
	m_nMoveY     = point.y;
	((CSampleProDlg *)this->GetParent())->SetFocus();
	CDialog::OnLButtonDown(nFlags, point);
}

void CPicViewMode::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_bTrackDown = FALSE;
	CDialog::OnLButtonUp(nFlags, point);
}

void CPicViewMode::MouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	int nWidth   = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCurWidth;
	int nHeight  = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCurHeight;
	int nChn     = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCurChannel;
	int nDrawWidth = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth;
	int nDrawHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight;
	int m_nDrawOffX= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX;
    int m_nDrawOffY= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY;
	int m_nCliWidth= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliWidth1;
	int m_nCliHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliHeight1;
	int nCurWidth  = nDrawWidth;
	int nCurHeight = nDrawHeight;
	float fScale = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_fScale;
    float fOriScale = fScale;
	float fZoom[8] = {0.125f, 0.25f, 0.5f, 1.0f, 2.0f, 4.0f, 8.0f, 16.0f};
	float fMulti = 0.0f;
	int   nMulti = 0;

	if (3 == nChn)
	{
		int nMaxLen = max(nWidth, nHeight);
		if (nMaxLen > 2048)
		{
			for (int i = 0; i < 8; ++i)
			{
				fZoom[i] = fZoom[i] / 8;
			}
		}
		else if (nMaxLen > 1024)
		{
			for (int i = 0; i < 8; ++i)
			{
				fZoom[i] = fZoom[i] / 4;
			}
		}
		else if (nMaxLen > 512)
		{
			for (int i = 0; i < 8; ++i)
			{
				fZoom[i] = fZoom[i] / 2;
			}
		}
	}
	else
	{
		if (nWidth > 2048 || nHeight > 2048)
		{
			if (nWidth > nHeight)
			{
				fMulti = WIDTHMAX *1.0f / nWidth;
			}
			else
			{
				fMulti = WIDTHMAX *1.0f / nHeight;
			}

			nMulti = (int)(fMulti * 10);
			fMulti = nMulti / 10.0f;
			for (int i = 0; i < 8; ++i)
			{
				fZoom[i] = fMulti / (1 << (7 - i));
			}
		}
	}

	if (zDelta > 0)
	{
		if (fScale < fZoom[0])        // 0.125f
			fScale = fZoom[0];
		else if (fScale < fZoom[1])   // 0.25f
			fScale = fZoom[1];
		else if (fScale < fZoom[2])   // 0.5f
			fScale = fZoom[2];
		else if (fScale < fZoom[3])   // 1.0f
			fScale = fZoom[3];
		else if (fScale < fZoom[4])   // 2.0f
			fScale = fZoom[4];
		else if (fScale < fZoom[5])   // 4.0f
			fScale = fZoom[5];
		else if (fScale < fZoom[6])   // 8.0f
			fScale = fZoom[6];         //(nWidth > 2048 || nHeight > 2048) ? 8.0f : 16.0f;
		else
			fScale = fZoom[7];         //(nWidth > 2048 || nHeight > 2048) ? 8.0f : 16.0f;
	}
	else
	{
		if (fScale > fZoom[7])         // 16.0f
			fScale = fZoom[7];
		else if (fScale > fZoom[6])    // 8.0f
			fScale = fZoom[6];
		else if (fScale > fZoom[5])    // 4.0f
			fScale = fZoom[5];
		else if (fScale > fZoom[4])    // 2.0f
			fScale = fZoom[4];
		else if (fScale > fZoom[3])    // 1.0f
			fScale = fZoom[3];
		else if (fScale > fZoom[2])    // 0.5f
			fScale = fZoom[2];
		else if (fScale > fZoom[1])    // 0.25f
			fScale = fZoom[1];
		else
			fScale = fZoom[0];
	}

	if (fOriScale == fScale)
	{
		return;
	}

	nDrawWidth = (int)((double)fScale * nWidth);
	nDrawHeight= (int)((double)fScale * nHeight);

	nDrawWidth = max(4, (nDrawWidth >> 2) << 2);
	nDrawHeight = max(4, (nDrawHeight >> 2) << 2);

	SetVScroll(m_nCliHeight, nDrawHeight);
	SetHScroll(m_nCliWidth, nDrawWidth);

	if (m_nCliWidth > nDrawWidth || m_nCliHeight > nDrawHeight)
	{
		m_nDrawOffX = (m_nCliWidth - nDrawWidth) / 2 ;
		m_nDrawOffY = (m_nCliHeight - nDrawHeight) / 2;
		m_nOffsetX = 0;
		m_nOffsetY = 0;
	}
	else
	{
		int nX0 = (int)((m_nMouseX - m_nDrawOffX) / fOriScale) ;
		int nY0 = (int)((m_nMouseY - m_nDrawOffY) / fOriScale);
		int nX = (int)(m_nMouseX - nX0*fScale);
		int nY = (int)(m_nMouseY - nY0*fScale);
		
		int nMaxScrollPos    = 0;
		int nScrollPos       = 0;
		if (nDrawWidth > m_nCliWidth)
		{
			m_nOffsetY     = OFFSET;
			m_nDrawOffX    = min(nX,0);
			m_nDrawOffX = max(m_nDrawOffX, m_nCliWidth - nDrawWidth - m_nOffsetX);

			GetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollHinfo.nMax-m_ScrollHinfo.nPage+1;
			nScrollPos = m_nDrawOffX*nMaxScrollPos / (m_nCliWidth - nDrawWidth - m_nOffsetX);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollHinfo.nPos = nScrollPos;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);					    // 更新滑块位置
		}
		else
		{
			m_nOffsetY = 0;
		}

		if (nDrawHeight > m_nCliHeight)
		{
			m_nOffsetX     = OFFSET;
			m_nDrawOffY    = min(nY,0);
			m_nDrawOffY = max(m_nDrawOffY, m_nCliHeight - nDrawHeight - m_nOffsetY);

			GetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollVinfo.nMax-m_ScrollVinfo.nPage+1;
			nScrollPos = m_nDrawOffY*nMaxScrollPos / (m_nCliHeight - nDrawHeight - m_nOffsetY);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollVinfo.nPos = nScrollPos;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);					    // 更新滑块位置	 
        }
		else
		{
			m_nOffsetX = 0;
		}
	}

	if (nDrawWidth != nCurWidth || nDrawHeight != nCurHeight)
	{
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth = nDrawWidth;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight= nDrawHeight;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX  = m_nDrawOffX;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY  = m_nDrawOffY;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_fScale     = fScale;
	}

	Sleep(50);
	Invalidate();

}

// 水平滚动条
void CPicViewMode::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int nMaxPos = 0;
	int nDrawHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight;
	int m_nDrawOffY= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY;
	int m_nCliHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliHeight1;

	GetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
	nMaxPos = m_ScrollVinfo.nMax-m_ScrollVinfo.nPage+1;

	switch (nSBCode)
	{
	case SB_BOTTOM:																    // 滑块滚动到最底部
		{
			m_ScrollVinfo.nPos = nMaxPos;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);					    // 更新滑块位置	 
		}
		break;

	case SB_TOP:																    // 滑块滚动到最顶部
		{
			m_ScrollVinfo.nPos = m_ScrollVinfo.nMin;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;

	case SB_LINEUP:																     // 单击上箭头
		{
			m_ScrollVinfo.nPos -= 1;
			if (m_ScrollVinfo.nPos < m_ScrollVinfo.nMin)
			{
				m_ScrollVinfo.nPos = m_ScrollVinfo.nMin;
				break;
			}
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;

	case SB_LINEDOWN:															    // 单击下箭头
		{
			m_ScrollVinfo.nPos += 1;
			if (m_ScrollVinfo.nPos > nMaxPos)
			{
				m_ScrollVinfo.nPos = nMaxPos;
				break;
			}
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;

	case SB_PAGEUP:																// 单击滑块上方空白区域
		{
			int cx = 1;
			cx = min(cx, (m_ScrollVinfo.nPos-m_ScrollVinfo.nMin));
			m_ScrollVinfo.nPos -= cx;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;

	case SB_PAGEDOWN:															// 单击滑块下方空白区域
		{
			int cx = 1;
			cx = min(cx, (nMaxPos-m_ScrollVinfo.nPos));
			m_ScrollVinfo.nPos += cx;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;

	case SB_ENDSCROLL:															// 鼠标离开滑块，结束滑块拖动
		break;
	case SB_THUMBPOSITION: 
		break;

	case SB_THUMBTRACK:															// 拖动滑块
		{
			m_ScrollVinfo.nPos = nPos;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
		}
		break;		
	}

	m_nDrawOffY    = m_ScrollVinfo.nPos*(m_nCliHeight-nDrawHeight-m_nOffsetY)/nMaxPos;
	m_nDrawOffY = max(min(m_nDrawOffY, 0), m_nCliHeight - nDrawHeight - m_nOffsetY);
	((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY  = m_nDrawOffY;
	
	CDialog::OnVScroll(nSBCode, nPos, pScrollBar);
}

// 垂直滚动条
void CPicViewMode::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int nMaxPos = 0;
	int nDrawWidth= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth;
	int m_nDrawOffX= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX;
	int m_nCliWidth= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliWidth1;

	GetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
	nMaxPos = m_ScrollHinfo.nMax-m_ScrollHinfo.nPage+1;

	switch (nSBCode)
	{
	case SB_BOTTOM:																    // 滑块滚动到最底部
		{
			m_ScrollHinfo.nPos = nMaxPos;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);					    // 更新滑块位置	 
		}
		break;

	case SB_TOP:																    // 滑块滚动到最顶部
		{
			m_ScrollHinfo.nPos = m_ScrollHinfo.nMin;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;

	case SB_LINEUP:																     // 单击上箭头
		{
			m_ScrollHinfo.nPos -= 1;
			if (m_ScrollHinfo.nPos < m_ScrollHinfo.nMin)
			{
				m_ScrollHinfo.nPos = m_ScrollHinfo.nMin;
				break;
			}
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;

	case SB_LINEDOWN:															    // 单击下箭头
		{
			m_ScrollHinfo.nPos += 1;
			if (m_ScrollHinfo.nPos > nMaxPos)
			{
				m_ScrollHinfo.nPos = nMaxPos;
				break;
			}
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;

	case SB_PAGEUP:																// 单击滑块上方空白区域
		{
			int cx = 1;
			cx = min(cx, (m_ScrollHinfo.nPos-m_ScrollHinfo.nMin));
			m_ScrollHinfo.nPos -= cx;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;

	case SB_PAGEDOWN:															// 单击滑块下方空白区域
		{
			int cx = 1;
			cx = min(cx, (nMaxPos-m_ScrollHinfo.nPos));
			m_ScrollHinfo.nPos += cx;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;

	case SB_ENDSCROLL:															// 鼠标离开滑块，结束滑块拖动
		break;
	case SB_THUMBPOSITION: 
		break;

	case SB_THUMBTRACK:															// 拖动滑块
		{
			m_ScrollHinfo.nPos = nPos;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
		}
		break;		
	}

	m_nDrawOffX = m_ScrollHinfo.nPos*(m_nCliWidth - nDrawWidth - m_nOffsetX) / nMaxPos;
	m_nDrawOffX = max(min(m_nDrawOffX, 0), m_nCliWidth - nDrawWidth - m_nOffsetX);
	((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX  = m_nDrawOffX;
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

//设置垂直滚动条、滑块
void CPicViewMode::SetVScroll(int nHeight, int nMax)
{
	//设置垂直滚动条
	m_ScrollVinfo.cbSize	 = sizeof(m_ScrollVinfo);
	m_ScrollVinfo.fMask	     = SIF_ALL;

	//滚动块自身长度通常有如下关系：其长度/滚动条长度（含两个箭头）= nPage/(nMax+2),另外nPage取值-1时，滚动条会不见了
	m_ScrollVinfo.nPage	   = nHeight / STEP_VSCROLL;
	m_ScrollVinfo.nMax	   = nMax / STEP_VSCROLL ;  
	m_ScrollVinfo.nMin	   = 0;
	m_ScrollVinfo.nTrackPos = 0;
	m_ScrollVinfo.nPos	   = max((nMax-nHeight)/(2*STEP_VSCROLL),0);                             

	//设置滚动条信息
	SetScrollInfo(SB_VERT, &m_ScrollVinfo);

	//Invalidate();
}

//设置水平滚动条、滑块
void  CPicViewMode::SetHScroll(int nWidth, int nMax)
{
	//设置垂直滚动条
	m_ScrollHinfo.cbSize	 = sizeof(m_ScrollHinfo);
	m_ScrollHinfo.fMask	     = SIF_ALL;

	//滚动块自身长度通常有如下关系：其长度/滚动条长度（含两个箭头）= nPage/(nMax+2),另外nPage取值-1时，滚动条会不见了
	m_ScrollHinfo.nPage	   = nWidth / STEP_VSCROLL;
	m_ScrollHinfo.nMax	   = nMax / STEP_VSCROLL ;  
	m_ScrollHinfo.nMin	   = 0;
	m_ScrollHinfo.nTrackPos = 0;
	m_ScrollHinfo.nPos	   = max((nMax-nWidth)/(2*STEP_VSCROLL),0);                             

	//设置滚动条信息
	SetScrollInfo(SB_HORZ, &m_ScrollHinfo);

	//Invalidate();
}

// 界面大小更新
void  CPicViewMode::RefreshPic(BOOL bShow)
{
	int nWidth   = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCurWidth;
	int nHeight  = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCurHeight;
	int nDrawWidth = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth;
	int nDrawHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight;
	int m_nDrawOffX= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX;
	int m_nDrawOffY= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY;
	int m_nCliWidth= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliWidth1;
	int m_nCliHeight= ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nCliHeight1;
	int nCurWidth  = nDrawWidth;
	int nCurHeight = nDrawHeight;
	float fScale = ((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_fScale;

	nDrawWidth = (int)(fScale * nWidth);
	nDrawHeight= (int)(fScale * nHeight);

	nDrawWidth = max(4, (nDrawWidth >> 2) << 2);
	nDrawHeight = max(4, (nDrawHeight >> 2) << 2);

	SetVScroll(m_nCliHeight, nDrawHeight);
	SetHScroll(m_nCliWidth, nDrawWidth);

	if ((m_nCliWidth > nDrawWidth || m_nCliHeight > nDrawHeight) || m_nDrawOffX > 0 ||  m_nDrawOffY > 0)
	{
		m_nDrawOffX = (m_nCliWidth - nDrawWidth) / 2 ;
		m_nDrawOffY = (m_nCliHeight - nDrawHeight) / 2;
		m_nOffsetX = 0;
		m_nOffsetY = 0;
	}
	else
	{
		int nMaxScrollPos    = 0;
		int nScrollPos       = 0;

		if (nDrawWidth > m_nCliWidth)
		{
			m_nOffsetY = OFFSET;
			m_nDrawOffX    = min(m_nDrawOffX,0);
			m_nDrawOffX = max(m_nDrawOffX, m_nCliWidth - nDrawWidth - m_nOffsetX);

			GetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollHinfo.nMax-m_ScrollHinfo.nPage+1;
			nScrollPos = m_nDrawOffX*nMaxScrollPos / (m_nCliWidth - nDrawWidth - m_nOffsetX);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollHinfo.nPos = nScrollPos;
			SetScrollInfo(SB_HORZ, &m_ScrollHinfo, SIF_ALL);					    // 更新滑块位置
		}
		else
		{
			m_nOffsetY = 0;
		}

		if (nDrawHeight > m_nCliHeight)
		{
			m_nOffsetX = OFFSET;
			m_nDrawOffY    = min(m_nDrawOffY,0);
			m_nDrawOffY = max(m_nDrawOffY, m_nCliHeight - nDrawHeight - m_nOffsetY);

			GetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);
			nMaxScrollPos = m_ScrollVinfo.nMax-m_ScrollVinfo.nPage+1;
			nScrollPos = m_nDrawOffY*nMaxScrollPos / (m_nCliHeight - nDrawHeight - m_nOffsetY);
			nScrollPos    = max(min(nScrollPos,nMaxScrollPos),0);
			m_ScrollVinfo.nPos = nScrollPos;
			SetScrollInfo(SB_VERT, &m_ScrollVinfo, SIF_ALL);					    // 更新滑块位置	 
        	}
		else
		{
			m_nOffsetX = 0;
		}
	}

	if (bShow)
	{
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawWidth = nDrawWidth;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawHeight= nDrawHeight;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffX  = m_nDrawOffX;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_nDrawOffY  = m_nDrawOffY;
		((CSampleProDlg *)this->GetParent())->m_CamCtlMode.m_fScale     = fScale;
	}

	Invalidate();
}