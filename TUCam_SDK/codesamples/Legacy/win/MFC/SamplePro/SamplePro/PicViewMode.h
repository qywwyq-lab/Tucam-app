#pragma once

#include "CameraControlMode.h"

// CPicViewMode 对话框

class CPicViewMode : public CDialog
{
	DECLARE_DYNAMIC(CPicViewMode)

public:
	CPicViewMode(CWnd* pParent = NULL);   // 标准构造函数
	virtual ~CPicViewMode();

// 对话框数据
	enum { IDD = IDD_DLG_PICVIEW };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:

	afx_msg void OnSize(UINT nType, int cx, int cy);
    virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
private:
	BOOL m_bTrackDown; 
    int  m_nMoveX;
	int  m_nMoveY;
	int  m_nMouseX;
	int  m_nMouseY;
	int  m_nOffsetX;
	int  m_nOffsetY;

    SCROLLINFO			m_ScrollVinfo;					// ???????
	SCROLLINFO			m_ScrollHinfo;					// ???????

private:
	void OnMove(BOOL bTrack, CPoint point);

public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	void MouseWheel(UINT nFlags, short zDelta, CPoint pt);

	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void  SetVScroll(int nHeight = 1, int nMax = 1);
	void  SetHScroll(int nWidth = 1, int nMax = 1);
    void  RefreshPic(BOOL bShow = TRUE);   // 界面大小更新
public:
	BOOL  m_bShowScale;
};
