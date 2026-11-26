#pragma once

#include "CameraControlMode.h"
#include "afxwin.h"
#include "../sdk/inc/globalsubjectapi.h"
#include "afxcmn.h"
// CameraControl dialog
// class CCameraControlMode;
#define  TUMSG_FPS  WM_USER + 0x222                     // 帧率消息标识宏

class CameraControl : public CDialog, public TSObserver
{
	DECLARE_DYNAMIC(CameraControl)

public:
	//CameraControl(CWnd* pParent = NULL);   // standard constructor
	//virtual ~CameraControl();
	CameraControl(TUCAM_OPEN &opCam, CCameraControlMode* pParent);
    ~CameraControl();

	void UpdateObserver(int message, void *param);

	void InitControlRange();                            // 初始化控件范围
    void RefreshValue();                                // 刷新控件值
	void RefreshBtn(BOOL bLiving = FALSE);              // 刷新按钮
	void BtnShow(BOOL mLiving = FALSE);                 // 预览相机按钮状态显示
    void RefreshOpen(TUCAM_OPEN &opCam);                // 刷新
	enum { IDD = IDD_DLG_CAMCONTROL };

	void  UpdateExposureTime(DWORD dwExp);              // 更新曝光时间 
    void  RefreshRate();                                // 更新帧率配置
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	virtual BOOL PreTranslateMessage(MSG* pMsg);        // 禁用按键
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedBtnLive();                  // 预览按钮
	afx_msg void OnTimer(UINT_PTR nIDEvent);            // 帧率显示

private:

	TUCAM_OPEN          m_opCam;                        // 打开相机参数
	CCameraControlMode* m_ccmode;                       // 控制模式指针
	BOOL                m_bSupportWaterCool;            // 支持水冷
private:
	void LedShow(BOOL bLed);                            // Led灯按钮状态
	void PIEnableShow(BOOL bPI);                        // PI加热膜按钮状态
	void DSNUEnableShow(BOOL bDSNU);                    // DSNU按钮状态
	void PRNUEnableShow(BOOL bPRNU);                    // PRNU按钮状态
    void SetGain();                                     // 设置增益值
	void GainModeEnable();                              // 增益模式使能
	void GainModeShow();                                // 增益模式勾选

	bool IsDhyana400BSIV3() { return m_nPID == 0xE419 || m_nPID == 0xE420; }
public:
	/* 曝光时间 */
	int				    m_uSec;							// 秒钟
	int				    m_uMs;							// 毫秒
	int				    m_uUs;							// 微秒

	UINT                m_uiExpStep;                    // 曝光时间步长
	BOOL                m_bRatioRange;                  // 设置PixelRatio范围   
	BOOL                m_bTargetRange;                 // 设置目标值范围   
	CComboBox           m_cmbRes;                       // 分辨率ComboBox
	CButton             m_chkBDep;                      // Bit数切换
	CButton             m_chkAE;                        // 自动曝光按钮
	CSliderCtrl         m_sldTgr;                       // 自动曝光目标值设置
	BOOL                m_bFirst;                       // 统计帧率 
	UINT                m_ucount;                       // 周期计数
	
//  float               m_ffps;                         // 帧率
	float               m_favg;                         // 当前平均帧率
	float               m_ffast;                        // 当前最快帧率
	float               m_fslow;                        // 当前最慢帧率
	int                 m_nGain;                        // 增益模式
	CSliderCtrl         m_sldGain;                      // 设置增益
    BOOL                m_bGainRange;                   // 设置增益范围 
    UINT                m_uiMaxGain;                    // 增益最大值

	int					m_nPID;

    BOOL                m_bSprtCMS;                     
    BOOL                m_bLedState;                    // Led灯状态
	BOOL                m_bPIState;                     // PI加热膜状态
	BOOL                m_bDSNUState;                   // DSNU状态
	BOOL                m_bPRNUState;                   // PRNU状态
    int                 m_nImgModeMin;
	int                 m_nImgModeMax;

	int                 m_nMidTTemp;                    // 温度换算值
	BOOL                m_bTempChange;                  // 设置温度值  
	BOOL                m_bTEC;                         // 设置制冷开关
	BOOL                m_bAlarmState;
	BOOL				m_bMessageBoxShow;
//  float               m_fValTemp;

	afx_msg void OnCbnSelchangeCmbRes();                                // 分辨率设置        
	afx_msg void OnBnClickedChkAe();                                    // 自动曝光按钮
	afx_msg void OnNMCustomdrawSldTgr(NMHDR *pNMHDR, LRESULT *pResult); // 自动曝光目标值
	afx_msg void OnDeltaposSpnSec(NMHDR *pNMHDR, LRESULT *pResult);     // 曝光时间 秒
	afx_msg void OnDeltaposSpnMs(NMHDR *pNMHDR, LRESULT *pResult);      // 曝光时间 微秒
	afx_msg void OnDeltaposSpnUs(NMHDR *pNMHDR, LRESULT *pResult);      // 曝光时间 毫秒
	afx_msg void OnBnClickedBtnExptm();                                 // 下曝光时间
	afx_msg void OnBnClickedChkBitofdepth();                            // 图像位数
	afx_msg void OnBnClickedRadioHdr();                                 // HDR函数
	afx_msg void OnBnClickedRadioHighgain();                            // 高增益函数
	afx_msg void OnBnClickedRadioLowgain();                             // 低增益函数
    afx_msg void OnNMCustomdrawSldGain(NMHDR *pNMHDR, LRESULT *pResult);// 增益
	afx_msg LRESULT OnTUMessageFps(WPARAM wParam, LPARAM lParam);       // 帧率显示
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDestroy();
    afx_msg void OnBnClickedBtnOnceae();
    afx_msg void OnBnClickedCms();
	afx_msg void OnBnClickedBtnUsbled();
	afx_msg void OnBnClickedBtnPienable();
	CComboBox m_cmbBitOfDepth;                           
	afx_msg void OnCbnSelchangeCmbBitofdepth();

	CComboBox m_cmbTestImg;
	double m_dbFrameRate;
	afx_msg void OnBnClickedBtnRate();
	afx_msg void OnCbnSelchangeCmbTestimg();
	afx_msg void OnBnClickedBtnDsnu();
	afx_msg void OnBnClickedBtnPrnu();
	CComboBox m_cmbFan;
	afx_msg void OnCbnSelchangeCmbFan();
	afx_msg void OnBnClickedBtnTec();
	afx_msg void OnNMCustomdrawSldCooltarget(NMHDR *pNMHDR, LRESULT *pResult);
	void TECShow(BOOL bVal);
	CSliderCtrl m_sldCoolT;
	CComboBox m_cmbGain;
	afx_msg void OnCbnSelchangeCmbGain();
	CComboBox m_cmbShutter;
	afx_msg void OnCbnSelchangeCmbShutter();
	afx_msg void OnBnClickedChkTimestamp();
	CButton m_chkTimestamp;
	afx_msg void OnCbnSelchangeCmbImgselect();
	CComboBox m_cmbImgSelect;
	CSliderCtrl m_sldRatio;
	afx_msg void OnNMCustomdrawSldRatio(NMHDR *pNMHDR, LRESULT *pResult);
	void UpdateBitOfDepthEnum();
};
