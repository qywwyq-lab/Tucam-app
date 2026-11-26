#pragma once

// CCameraControlMode 对话框
#define UPSPIN					-1				         // 曝光时间编辑框上箭头
#define DOWNSPIN				1				         // 曝光事件编辑框下箭头
	
#define STEP_VSCROLL			10		
#define STEP_MOVE				50

#include <vfw.h>
#include "../sdk/inc/TUCamApi.h"                         // 导入SDK头文件
#include "../sdk/inc/MPTiff.h"
#include "afxwin.h"
#include "afxcmn.h"
#include <dbt.h>
#include "TUButton.h"
#include <queue>
#include <vector>


#define  PAGE_CNT 7                                     // 总共7个Tab小功能
#define  MAKETAG(a,b,c,d) (a | (b << 8) | (c << 16) | (d << 24))
#define  TUDBG_PRINTF(format,...)	{char dbgMsg[1024] = {0}; sprintf_s(dbgMsg, "" format"", ##__VA_ARGS__); OutputDebugStringA(dbgMsg);}

#define FL20BW_PID_SSC183IM1    0xE40D                   // FL20BW 
#define DHYANA_D401D_PID        0xE005                   // Dhyana401D
#define DHYANA_D201D_PID        0xE007                   // Dhyana201D
#define DHYANA_400BSIV2_PID     0xE408                   // Dhyana400BSIV2
#define DHYANA_D4040_PID        0xE40E                   // Dhyana4040
#define DHYANA_400DC_PID        0xEC03                   // Dhyana400DC
#define DHYANA_D95V2_PID        0xE40F                   // Dhyana95V2.0
#define DHYANA_D95V1_PID        0xE406                   // Dhyana95V1.0

#define DHYANA_1605BSI_PID      0xE424                   // Dhyana1605BSI
#define DHYANA_ULTRA1605_PID    0xE425                   // Dhyana Ultra 1605

#define  TUMSG_LABEL  WM_USER + 0x224                    // 消息标识宏               

// typedef enum the image mode support 400bsi
typedef enum
{
	TUIM_BSICMS          = 0x01,             // cms mode
	TUIM_BSIHDR          = 0x02,             // hdr mode
	TUIM_BSIGLOBAL_RESET = 0x03,             // global reset
}TUCAM_IMAGE_400BSIMODES;

// typedef enum the image mode support 400bsiv3
typedef enum
{
	TUIM_CMS          = 0x01,             // cms mode
	TUIM_HDR          = 0x02,             // hdr mode
	TUIM_HIGHSPEED    = 0x03,             // high speed hg lg
	TUIM_GLOBAL_RESET = 0x04,             // global reset
}TUCAM_IMAGE_400BSIV3MODES;

// the show label
typedef struct _tagSHOWLABEL_ATTR
{
	UINT   nChannels;                          // [in/out] The Channels
	UINT   nR;                                 // [in/out] The nR
	UINT   nG;                                 // [in/out] The nG
	UINT   nB;                                 // [in/out] The nB
    UINT   nScale;                             // [in/out] The Scale
	UINT   nPosX;                              // [in/out] The x pos
	UINT   nPosY;                              // [in/out] The y pos
	UINT   nWidth;                             // [in/out] The width
	UINT   nHeight;                            // [in/out] The height

}SHOWLABEL_ATTR, *PSHOWLABEL_ATTR;

//  相机缓存节点信息
typedef struct _tagBUFFER_NODE
{
    int             nID;                        // node ID
    int             nBufSize;                   // buffer size
    unsigned char   *pBuf;                      // buffer pointer

    _tagBUFFER_NODE *pBufNodeNext;        // next node pointer
    _tagBUFFER_NODE *pBufNodePrev;        // prev node pointer

} BUFFER_NODE, *PBUFFER_NODE;

typedef std::vector<UCHAR *> TUCAM_VECBUF;
typedef std::vector<BOOL>    TUCAM_VECSAVE;
typedef std::vector<BOOL>    TUCAM_VECROI;
typedef std::vector<PBUFFER_NODE> TUCAM_VECNODES;

class CCameraControlMode : public CDialog
{
	DECLARE_DYNAMIC(CCameraControlMode)

public:
	CCameraControlMode(CWnd* pParent = NULL);           // 标准构造函数
	virtual ~CCameraControlMode();
	CDialog *m_tabPage[PAGE_CNT];                       // 子对话框指针

	BOOL ShowImageInfo(TUCAM_FRAME &frame);             // 显示图像信息
	BOOL DrawCenter(TUCAM_FRAME &frame);
    void InitDrawingResource();                         // 初始化绘制资源
    void UnInitDrawingResource();                       // 反初始化绘制资源

	void InitInformationNone();
    void InitInformation();                             // 初始化信息
    void InitControlRange();                            // 初始化控件范围
    void EnableControl(BOOL bLiving = FALSE);           // 控件使能  
	void UpdataPic();                                   // 刷新显示界面
	void UpdataInvalidate();                            // 刷新显示界面
//  void EnableTriggerControl(BOOL bEnable = FALSE);    // 触发控制使能
    void RefreshValue();                                // 刷新控件值
    void UpdateExposureTime(DWORD dwExp);               // 更新曝光时间 

    void ProgressStatus(int nCur, int nMin, int nMax, BOOL bShow = TRUE);             // 控件使能    

    void StartWaitForFrame();  
    void StopWaitForFrame();  
    void StartSaveFrames();
    void StopSaveFrames();

	int ChangeCamIndex(int nCamIndex = 0);              // 设置相机

	static void OnCallbackBuffer(void *pClient);

	bool FlipVertically(TUCAM_FRAME &frame);            // 将frame数据垂直镜像
	bool SaveImgToDisk(TUCAM_FRAME &frame);
    bool SaveImgToDisk(TUCAM_RAWIMG_HEADER Frame);
  
    bool GetSystemMemorySize(UINT64 &uiMemTotal, UINT64 &uiMemFree); // 获取内存信息

    int CreateProcessedNodes(int count);
    void DestroyProcessedNodes();

    void ProcesseFrame(PTUCAM_RAWIMG_HEADER dst, PTUCAM_RAWIMG_HEADER src);
    bool FlipVertically(PTUCAM_RAWIMG_HEADER dst, PTUCAM_RAWIMG_HEADER src, const UINT32 &widthStep, int header = 1024);

    void AcqSavedImg();
    void AcqProcessedImg(PTUCAM_RAWIMG_HEADER frame);

    void SaveImgToDisk();
    bool SaveImgToDisk(PTUCAM_RAWIMG_HEADER frame, int header = 1024);

    bool CreateMultiFile(PTUCAM_RAWIMG_HEADER frame);
    void CloseMultiFile(PTUCAM_RAWIMG_HEADER frame = NULL);

// 对话框数据
	enum { IDD = IDD_DLG_CTL}; 

protected:
	//LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam); // 禁用窗口移动
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

public:
	HACCEL hAccKey;
	HBRUSH hBrush;
public:

    static void __cdecl AcqThreadLoop(LPVOID lParam);       // 数据获取处理线程实体
    static void __cdecl DiskThreadLoop(LPVOID lParam);      // 保存数据线程实体

    static void __cdecl WaitForFrameThread(LPVOID lParam);  // 等待数据线程实体
	static void __cdecl WaitForFrame2Thread(LPVOID lParam); // 等待数据线程实体
	static void __cdecl WaitForFrame3Thread(LPVOID lParam); // 等待数据线程实体
	static void __cdecl WaitForFrame4Thread(LPVOID lParam); // 等待数据线程实体

	CFont				m_fntEdit;						// 相机控制模块标题栏字体
	CString				m_strFilePath;					// 文件地址
	BOOL				m_bShowScroll;					// 是否显示滚动条

	int					m_nCamCtlView_Width;			// 相机控制区宽度
	int					m_nCamCtlView_Heigth;			// 相机控制区高度
	int					m_nFactScreen_Width;			// 实际窗口宽度
	int					m_nFactScreen_Heigth;			// 实际窗口高度
	int					m_nScrollWindow_Y;				// 屏幕滚动（恢复相机控制区域原状）
    int					m_nScrollMaxHeight;				// 屏幕滚动（恢复相机控制区域原状）

	SCROLLINFO			m_Scrollinfo;					// 滚动条信息

    /* 相机初始化参数 */
    TUCAM_INIT          m_itApi;                        // 初始化SDK环境
    TUCAM_OPEN          m_opCam;                        // 打开相机参数

	std::vector<TUCAM_OPEN>		m_vecopCam;             // 多相机句柄
	std::vector<TUCAM_FRAME>	m_vecframe;             // 多相机帧
	std::vector<TUCAM_TRIGGER_ATTR>		m_vectgrAttr;   // 多相机触发结构体参数

	BOOL                m_bWaitting;                    // 捕获相机数据
	BOOL                m_bWaitting2;                   // 捕获相机数据
	BOOL                m_bWaitting3;                   // 捕获相机数据
	BOOL                m_bWaitting4;                   // 捕获相机数据
	BOOL                m_bLiving;                      // 预览相机

	TUCAM_VECSAVE       m_vecSaving;                    // 图像保存
	BOOL                m_bSaving;                      // 图像保存

	TUCAM_VECROI        m_bvecRoiEnable;
	BOOL                m_bRoiEnable;

	int                 m_nCntSave;                     // 保存计数
	int                 m_nFmtSave;                     // 保存格式
	int                 m_nFmtCnt;                      // 格式计数

    char                m_cPath[MAX_PATH];              // 保存路径

    /* 位图绘制参数 */
    HANDLE              m_hThdDraw;                     // 显示线程句柄
    BITMAPINFOHEADER    m_bmpInfo;                      // 位图头部信息
    HDC				    m_hDC;                          // 绘制位图DC
    HDRAWDIB		    m_hDib;                         // 绘制位图DIB
    TUCAM_FRAME         m_frame;                        // 帧对象
    TUCAM_DRAW_INIT     m_itDraw;                       // 绘制初始化参数
    TUCAM_DRAW          m_drawing;                      // 绘制参数
	TUCAM_DRAW          m_drawing2;                     // 绘制参数
	TUCAM_DRAW          m_drawing3;                     // 绘制参数
	TUCAM_DRAW          m_drawing4;                     // 绘制参数

    /* 帧率计算 */
    DWORD               m_dwSTm;                        // 开始计数
    DWORD               m_dwITm;                        // 间隔时间
    DWORD               m_dwFrmCnt;                     // 帧数统计
    float               m_fFps;                         // 帧率

    /* 绘制区域计算 */
	float               m_fScale;                       // 缩放比例
	float               m_fScale2;                      // 缩放比例
	float               m_fScale3;                      // 缩放比例
	float               m_fScale4;                      // 缩放比例

	int                 m_nCurWidth;                    // 当前宽度
	int                 m_nCurHeight;                   // 当前高度
	int                 m_nCurChannel;                  // 当前通道
	int                 m_nCliWidth;                    // 当前客户端宽度
	int                 m_nCliHeight;                   // 当前客户端高度

	int                 m_nCliWidth1;                   // 当前客户端宽度
	int                 m_nCliHeight1;                  // 当前客户端高度
   
	int                 m_nCurWidth2;                   // 当前宽度
	int                 m_nCurHeight2;                  // 当前高度

	int                 m_nCurWidth3;                   // 当前宽度
	int                 m_nCurHeight3;                  // 当前高度

	int                 m_nCurWidth4;                   // 当前宽度
	int                 m_nCurHeight4;                  // 当前高度

	int                 m_nDrawOffX;                    // 水平偏移  
	int                 m_nDrawOffY;                    // 垂直偏移
	int                 m_nDrawWidth;                   // 绘制宽度
	int                 m_nDrawHeight;                  // 绘制高度

	int                 m_nDrawOffX2;                   // 水平偏移  
	int                 m_nDrawOffY2;                   // 垂直偏移
	int                 m_nDrawWidth2;                  // 绘制宽度
	int                 m_nDrawHeight2;                 // 绘制高度

	int                 m_nDrawOffX3;                   // 水平偏移  
	int                 m_nDrawOffY3;                   // 垂直偏移
	int                 m_nDrawWidth3;                  // 绘制宽度
	int                 m_nDrawHeight3;                 // 绘制高度

	int                 m_nDrawOffX4;                   // 水平偏移  
	int                 m_nDrawOffY4;                   // 垂直偏移
	int                 m_nDrawWidth4;                  // 绘制宽度
	int                 m_nDrawHeight4;                 // 绘制高度
    
	int					m_nPID;                         // 相机PID
	int                 m_nBCD;

    /* 触发 */
    BOOL                m_bTgrMode;                     // 触发模式
    BOOL                m_bTrigger;                     // 触发状态
    HANDLE              m_hThdTrigger;                  // 触发线程句柄
    
    HANDLE              m_hThdDiskLoop;                 // 数据保存线程句柄
    
    HANDLE              m_hThdAcqLoop;                  // 数据获取处理线程句柄

	HANDLE              m_hThdWaitForFrame;             // 数据捕获线程句柄

	HANDLE              m_hThdWaitForFrame2;            // 数据捕获线程句柄

	HANDLE              m_hThdWaitForFrame3;            // 数据捕获线程句柄

	HANDLE              m_hThdWaitForFrame4;            // 数据捕获线程句柄

    int                 m_nCnt;

	UINT                m_uiTriFrame;                   // 触发帧

	UINT32              m_nopCamCount;                  // 相机个数
    /*保存命名规则 ImageName+Times+Frames*/
    UINT                m_uiCapTimes;                   // 次数
    UINT                m_uiCapFrames;                  // 帧数
    UINT                m_uiRecTimes;                   // 次数

	DWORD				m_dwTmTrigger;

	HDEVNOTIFY			m_hHDevNotify;
	HDEVNOTIFY			m_hLDevNotify;
	HDEVNOTIFY			m_hUDevNotify;
    
public:
	/*相机开关*/
	BOOL OnBnClickedBtnLive();

	/*相机ROI按钮*/
	BOOL OnBtnRoiFunction();

	/*相机自定义ROI功能*/
	BOOL OnChkRoiFunction();

	/*相机录像*/
	BOOL OnBtnRecord();

	/*相机色阶范围刷新*/
	BOOL OnRefreshLevelRange();

	/*相机界面Raw按钮刷新*/
	BOOL OnBtnRefreshRaw(BOOL bRaw = FALSE);

	/*设置旋转*/
	BOOL SetRotate(int nRotate, bool bRight = TRUE);

	/*改变窗口大小*/
	afx_msg void OnSize(UINT nType, int cx, int cy);

	/*滚动条事件*/
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	/*设置滚动条尺寸大小*/
	void SetScrollSize(int nWidth, int nHeigth);

	/*关闭销毁*/
    afx_msg void OnDestroy();

	/*INFO收缩按钮*/
	afx_msg void OnBnClickedBtnInfo();

    afx_msg void OnBnClickedBtnControlcontrol();
    afx_msg void OnBnClickedBtnImagecapture();
    afx_msg void OnBnClickedBtnMorepara();
    afx_msg void OnBnClickedBtnRoi();
    afx_msg void OnBnClickedBtnTrigger();
	afx_msg void OnBnClickedBtnOutputtriger();

	/*功能界面选择*/
	//afx_msg void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);
    
	/*禁用键盘按键*/
    virtual BOOL PreTranslateMessage(MSG* pMsg);

    void UpdateControl();

	INT                 m_nPicNum;    // 拍照图片数量
    BOOL                m_bUseTm;
    CString             m_szPicName;  // 文件名称信息
	int                 m_nRecTm;     // 录像计时

    int m_nTriMode;

	int                 m_nCamIndex;  // 相机索引
	/* 录像 */
    BOOL                m_bRecording;                   // 是否正在录像  
    
	/* 标签页 */
	//CTabCtrl            m_tab;                          //添加一个CTab功能模块

	
	/* ROI绘制 */
	BOOL               m_bChk;
	UINT               m_uHOffset;
    UINT               m_uVOffset;
    UINT               m_uWidth;
    UINT               m_uHeight;

	DWORD              m_dwFccHandler;                // 编码解码器句柄  

	BOOL               OnCaptureSnap();               // View 拍照
	BOOL               OnCaptureRecord();             // View 录像
	BOOL               OnCaptureTriger();             // View 触发
	BOOL               OnCapturePlay();               // Viww 预览
    
	BOOL               m_bshow0;                      //表示是否收缩的标志位
	BOOL               m_bshow1;                      //表示是否收缩的标志位
	BOOL               m_bshow2;                      //表示是否收缩的标志位
	BOOL               m_bshow3;                      //表示是否收缩的标志位
	BOOL               m_bshow4;                      //表示是否收缩的标志位
	BOOL               m_bshow5;                      //表示是否收缩的标志位
	BOOL               m_bshow6;                      //表示是否收缩的标志位
	BOOL               m_bshow7;                      //表示是否收缩的标志位

	CRect              rectSmall;                     //收缩时显示最小化
	CRect              rectLarge;                     //扩展时显示最大化
	int                m_nheight;                     //滚动条高度

	int                m_nDepth;                      //位深
	int                m_nDepth2;                     //位深
	int                m_nDepth3;                     //位深
	int                m_nDepth4;                     //位深

	int                m_nImgMode;                    //图像模式

    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg LRESULT OnDeviceChange(WPARAM wParam, LPARAM lParam);

    CTUButton m_btnInfo;
    CTUButton m_btnCtrl;
    CTUButton m_btnImgCap;
    CTUButton m_btnROI;
    CTUButton m_btnTrigger;
	CTUButton m_btnOutputTrigger;
    CTUButton m_btnImgAdjustment;
    afx_msg void OnSetFocus(CWnd* pOldWnd);

	int                m_nMoveX;                   // 图像上鼠标位置X
	int                m_nMoveY;                   // 图像上鼠标位置Y
 
	SHOWLABEL_ATTR     Showlabel;                  // 图像信息显示
	BOOL               m_bFit;                     // 图像自适应
	BOOL               m_bCameralink;
	BOOL               m_bPreview;
	bool               IsDhyana1605()     { return m_nPID == 0xE424 || m_nPID == 0xE425; }
	bool               IsDhyana400BSIV3() { return m_nPID == 0xE419 || m_nPID == 0xE420; }
	bool               IsDhyana400DC()    { return m_nPID == 0xEC03; }
	bool               IsDhyana95V2()     { return m_nPID == 0xE40F; }
	bool               IsDhyana401D()     { return m_nPID == 0xE005; }
	bool               IsDhyana95V2New()  { return m_nPID == 0xE40F && m_nBCD >= 0x2000; }
	bool               IsDhyana401DNew()  { return m_nPID == 0xE005 && m_nBCD >= 0x2000; }
	bool               IsDhyanaFL20BW()   { return m_nPID == 0xE40D; }
	bool               IsDhyana201D()     { return m_nPID == 0xE007; }
	bool IsDhyana400BSIV3New() { return IsDhyana400BSIV3() && m_nBCD >= 0x2000; }

	int                m_nImgSize;
	TUCAM_VECBUF       m_vecBuf;                   // 图像数据
	int                m_nRamBufCnt;               // 内存计数
	BOOL               m_bImgToRam;                // 图像数据写到内存
	BOOL               m_bImgToDisk;               // 图像数据写到硬盘
	int                m_nStackNum;
    int                m_nBufferNum;
    BOOL               m_isVertically;
    int                m_nStackNumCnt;
	BOOL               m_bTimeStamp;
    int m_acqSavedFrames;
    HANDLE m_hToBeSavedFramesEvent;
    CRITICAL_SECTION   m_csToBeSavedFrames;
    std::queue<PTUCAM_RAWIMG_HEADER>  m_toBeSavedFrames;

    HANDLE m_hToBeProcessedFramesEvent;
    CRITICAL_SECTION   m_csToBeProcessedFrames;
    std::queue<PTUCAM_RAWIMG_HEADER>  m_toBeProcessedFrames;

    int m_nodesCount;
    PBUFFER_NODE m_currentNodes;
    TUCAM_VECNODES m_processedNodes;
	bool               m_bFixHeader;
};
