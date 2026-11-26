#pragma once

#include "CameraControlMode.h"
#include "afxwin.h"
// OutputTrigger 对话框

// the camera triggerout attribute
typedef struct _tagTUCAM_PATAM_TRGOUTPUT
{                      
	INT32   nTgrOutMode;                           
	INT32   nEdgeMode;                            
	INT32   nDelayTm;                              
	INT32   nWidth;                                
}TUCAM_PATAM_TRGOUTPUT;

typedef struct _tagTUCAM_TRGOUTPUT
{
	INT32   nTgrOutPort;                           // [in/out] The port of triggerout 
	TUCAM_PATAM_TRGOUTPUT TgrPort1;
    TUCAM_PATAM_TRGOUTPUT TgrPort2;
	TUCAM_PATAM_TRGOUTPUT TgrPort3;
}TUCAM_TRGOUTPUT;

class OutputTrigger : public CDialog
{
	DECLARE_DYNAMIC(OutputTrigger)

public:
	//OutputTrigger(CWnd* pParent = NULL);   // 标准构造函数
	//virtual ~OutputTrigger();
	OutputTrigger(TUCAM_OPEN &opCam,CCameraControlMode* pParent); 
	void InitControlRange();                            // 初始化控件范围
	void RefreshValue();                                // 刷新控件值   
	void RefreshOpen(TUCAM_OPEN &opCam);                // 刷新
// 对话框数据
	enum { IDD = IDD_DLG_OUTPUTTRIGER };

	void EnableOutPutTriggerControl(BOOL bEnable = FALSE);    // 触发输出控制使能

	void EnableControl(INT nKind);                            // 模式切换控制使能
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	virtual BOOL PreTranslateMessage(MSG* pMsg);        // 禁用按键
	DECLARE_MESSAGE_MAP()

private:

	TUCAM_OPEN          m_opCam;                        // 打开相机参数
	CCameraControlMode* m_ccmode;                       // 控制模式指针

private:

	void UpdateDelayTime(int nDelay);
	void UpdateWidth(int nWidth);
	void UpdateRadio();
	void UpdateOutPutTgr();

public:
	afx_msg void OnCbnSelchangeCmbPort();
	CComboBox m_cmbPort;

	BOOL m_bDSecChange;
	BOOL m_bDMsChange;
	BOOL m_bDUsChange;
	BOOL m_bWSecChange;
	BOOL m_bWMsChange;
	BOOL m_bWUsChange;

	INT m_nTgrPort;
	INT m_nKind;
	INT m_nEdge;
	INT m_nDelay;
	INT m_nWidth;

	UINT m_uDSec;
	UINT m_uDMs;
	UINT m_uDUs;
	UINT m_uWSec;
	UINT m_uWMs;
	UINT m_uWUs;
	
	TUCAM_TRGOUTPUT m_tgrOutAttr;

	afx_msg void OnBnClickedRadioExpstart();
	afx_msg void OnBnClickedRadioReadend();
	afx_msg void OnBnClickedRadioGloexp();
	afx_msg void OnBnClickedRadioLow();
	afx_msg void OnBnClickedRadioHigh();
	afx_msg void OnBnClickedRadioRise();
	afx_msg void OnBnClickedRadioFall();

	afx_msg void OnDeltaposSpnDsec(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpnDms(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpnDus(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpnWsec(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpnWms(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpnWus(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnEnChangeEdtDus();
	afx_msg void OnEnChangeEdtDms();
	afx_msg void OnEnChangeEdtDsec();
	afx_msg void OnEnChangeEdtWus();
	afx_msg void OnEnChangeEdtWms();
	afx_msg void OnEnChangeEdtWsec();
	BOOL m_bTriggerOutEn;
	afx_msg void OnBnClickedChkTrioenable();
	afx_msg void OnBnClickedRadioTriready();
};
