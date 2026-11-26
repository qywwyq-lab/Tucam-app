
// TUSampleAdvancedDlg.h : 头文件
//

#pragma once

#include "../sdk/inc/TUCamApi.h"

#include <vfw.h>
#include "afxwin.h"

#ifndef TUCAM_FREEBUF
#define TUCAM_FREEBUF(pBuf)  {if(NULL != pBuf) free(pBuf); pBuf = NULL;}
#endif

#define  TUMSG_FPS       WM_USER + 0x222            // 帧率消息标识宏
#define  TUMSG_FIN_PROC  WM_USER + 0x223            // 结束图像处理

// 显示数据
typedef struct _tagTSCAM_DRAW
{
    HDC				    hDC;            // 绘制位图DC
    HWND                hDraw;          // 绘制窗口句柄
    HBRUSH              hBrush;         // 背景画刷
    HDRAWDIB		    hDib;           // 绘制位图DIB
    BITMAPINFO          *pbmi;          // 位图信息对象指针 
    TUPROC_TYPE         procType;       // 图像处理类型

    double				dbScale;		// 缩放比例

    int                 nOffX;          // 水平偏移  
    int                 nOffY;          // 垂直偏移
    int                 nWidth;         // 绘制宽度
    int                 nHeight;        // 绘制高度

    int                 nCurImgWid;     // 当前图像宽度
    int                 nCurImgHei;     // 当前图像高度
    int                 nCurWinWid;     // 当前窗口宽度
    int                 nCurWinHei;     // 当前窗口高度

}TSCAM_DRAW, *PTSCAM_DRAW;

// CTUSampleAdvancedDlg 对话框
class CTUSampleAdvancedDlg : public CDialogEx
{
// 构造
public:
	CTUSampleAdvancedDlg(CWnd* pParent = NULL);	// 标准构造函数

// 对话框数据
	enum { IDD = IDD_TUSAMPLEADVANCED_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持

    void OnInitParameter();
    void OnRefreshRange();
    void OnUpdateValue();

    void StartWaitForFrame();
    void StopWaitForFrame();

    void StartWaitForProcFrame(TUPROC_TYPE procType = TUPROC_EDF);
    void StopWaitForProcFrame();

    void InitProcDrawingResource(TUPROC_TYPE procType = TUPROC_EDF);    // 初始化图像处理绘制资源
    void UnInitProcDrawingResource();                                   // 反初始化图像处理绘制资源
    void DoDrawingProc(PTUCAM_FRAME pFrame);                    // 处理图像绘制

    static void __cdecl WaitForFrameThread(LPVOID lParam);      // 等待数据线程实体
    static void __cdecl WaitForFrameProcThread(LPVOID lParam);  // 等待图像数据处理线程实体

    /* 相机初始化参数 */
    TUCAM_INIT          m_itApi;                        // 初始化SDK环境
    TUCAM_OPEN          m_opCam;                        // 打开相机参数
    TUCAM_FRAME         m_frame;                        // 帧对象
    TUCAM_DRAW_INIT     m_itDraw;                       // 绘制初始化参数
    TUCAM_DRAW          m_drawing;                      // 绘制参数

    BOOL                m_bWaitting;                    // 捕获相机数据
    HANDLE              m_hThdWaitForFrame;             // 数据捕获线程句柄

    /* 帧率计算 */
    DWORD               m_dwSTm;                        // 开始计数
    DWORD               m_dwITm;                        // 间隔时间
    DWORD               m_dwFrmCnt;                     // 帧数统计
    float               m_fFps;                         // 帧率

    /* 绘制预览区域计算 */
    double				m_dbScale;		                // 缩放比例

    int                 m_nOffX;                        // 水平偏移  
    int                 m_nOffY;                        // 垂直偏移
    int                 m_nWidth;                       // 绘制宽度
    int                 m_nHeight;                      // 绘制高度

    BOOL                m_bPrevResize;                  // 是否改变预览窗口大小
    BOOL                m_bProcResize;                  // 是否改变处理窗口大小
    int                 m_nCurImgWid;                   // 当前图像宽度
    int                 m_nCurImgHei;                   // 当前图像高度
    int                 m_nCurWinWid;                   // 当前窗口宽度
    int                 m_nCurWinHei;                   // 当前窗口高度

    /* 图像处理 */
    BOOL                m_bProcessing;                  // 是否正在图像处理
    HANDLE              m_hThdWaitForProcFrame;         // 图像处理线程

    TSCAM_DRAW          m_drawProc;                     // 处理显示对象

    /* 拼接参数 */
    HBRUSH		        m_hbrBG;
    COLORREF	        m_cfBG;
    COLORREF	        m_cfCus[16];
    CHOOSECOLOR	        m_clrChoose;

// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
    afx_msg void OnBnClickedBtnLive();
    afx_msg void OnBnClickedBtnEdf();
    afx_msg void OnBnClickedBtnStitch();
    afx_msg void OnCbnSelchangeCmbPyramid();
    afx_msg void OnCbnSelchangeCmbSpeed();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnDestroy();
    afx_msg LRESULT OnTUMessageFps(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnTUMessageFinProc(WPARAM wParam, LPARAM lParam);
    afx_msg void OnStnClickedPicBgcolor();
    CComboBox m_cmbPyramid;
    CComboBox m_cmbSpeed;
};
