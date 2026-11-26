
// TUSampleAdvancedDlg.cpp : 实现文件
//

#include "stdafx.h"
#include "TUSampleAdvanced.h"
#include "TUSampleAdvancedDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#ifndef _WIN64
#pragma comment(lib, "../sdk/lib/x86/TUCam.lib")
#else
#pragma comment(lib, "../sdk/lib/x64/TUCam.lib")
#endif

#pragma comment(lib, "vfw32.lib")

// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTUSampleAdvancedDlg 对话框

CTUSampleAdvancedDlg::CTUSampleAdvancedDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CTUSampleAdvancedDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

    m_bWaitting = FALSE;
    m_hThdWaitForFrame = NULL;

    m_opCam.hIdxTUCam = NULL;
    m_opCam.uiIdxOpen = 0;

    m_itApi.pstrConfigPath = "";
    m_itApi.uiCamCount = 0;   

    /* 绘制区域计算 */
    m_dbScale = 1.0f;

    m_nOffX = 0;
    m_nOffY = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    
    m_bPrevResize = TRUE;
    m_bProcResize = TRUE;
    m_nCurImgWid = 0;
    m_nCurImgHei = 0;
    m_nCurWinWid = 0;
    m_nCurWinHei = 0;

    m_cfBG = RGB(0, 0, 0);
    memset(m_cfCus, 0, sizeof(COLORREF) * 16);

    m_clrChoose.lStructSize = sizeof(CHOOSECOLOR);
    m_clrChoose.hwndOwner = NULL;
    m_clrChoose.rgbResult = m_cfBG;
    m_clrChoose.lpCustColors = (LPDWORD)m_cfCus;
    m_clrChoose.Flags = CC_RGBINIT | CC_FULLOPEN | CC_ANYCOLOR;
    m_clrChoose.lCustData = 0;
    m_clrChoose.lpfnHook = NULL;
    m_clrChoose.lpTemplateName = NULL;
}

void CTUSampleAdvancedDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_CMB_PYRAMID, m_cmbPyramid);
    DDX_Control(pDX, IDC_CMB_SPEED, m_cmbSpeed);
}

BEGIN_MESSAGE_MAP(CTUSampleAdvancedDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
    ON_BN_CLICKED(IDC_BTN_LIVE, &CTUSampleAdvancedDlg::OnBnClickedBtnLive)
    ON_BN_CLICKED(IDC_BTN_EDF, &CTUSampleAdvancedDlg::OnBnClickedBtnEdf)
    ON_BN_CLICKED(IDC_BTN_STITCH, &CTUSampleAdvancedDlg::OnBnClickedBtnStitch)
    ON_CBN_SELCHANGE(IDC_CMB_PYRAMID, &CTUSampleAdvancedDlg::OnCbnSelchangeCmbPyramid)
    ON_CBN_SELCHANGE(IDC_CMB_SPEED, &CTUSampleAdvancedDlg::OnCbnSelchangeCmbSpeed)
    ON_WM_SIZE()
    ON_WM_DESTROY()
    ON_MESSAGE(TUMSG_FPS, OnTUMessageFps)
    ON_MESSAGE(TUMSG_FIN_PROC, OnTUMessageFinProc)
    ON_STN_CLICKED(IDC_PIC_BGCOLOR, &CTUSampleAdvancedDlg::OnStnClickedPicBgcolor)
END_MESSAGE_MAP()

// 等待数据线程实体
void __cdecl CTUSampleAdvancedDlg::WaitForFrameThread(LPVOID lParam)
{
    OutputDebugString(_T("Enter wait for frame thread!\n"));

    CTUSampleAdvancedDlg *pIn = (CTUSampleAdvancedDlg *)lParam;

    pIn->m_nOffX = 0;
    pIn->m_nOffY = 0;
    pIn->m_nWidth = 0;
    pIn->m_nHeight = 0;
    pIn->m_nCurImgWid = 0;
    pIn->m_nCurImgHei = 0;

    while (pIn->m_bWaitting)
    {
        // 计算帧率
        pIn->m_dwFrmCnt++;                              // 帧数加1
        pIn->m_dwITm = GetTickCount() - pIn->m_dwSTm;   // 计算间隔时间 ms
        if (pIn->m_dwITm > 1000)
        {
            pIn->m_fFps = pIn->m_dwFrmCnt * 1000000.0f / pIn->m_dwITm;
            
            pIn->PostMessage(TUMSG_FPS, NULL, (LPARAM)pIn->m_fFps);

            pIn->m_dwSTm = GetTickCount();
            pIn->m_dwFrmCnt = 0;
        }

        pIn->m_frame.ucFormatGet = TUFRM_FMT_USUAl;
        if (TUCAMRET_SUCCESS == TUCAM_Buf_WaitForFrame(pIn->m_opCam.hIdxTUCam, &pIn->m_frame))
        {
            // 改变显示区域
            double dbScale = 1.0f;

            if (pIn->m_bPrevResize ||  pIn->m_nCurImgWid != pIn->m_frame.usWidth || pIn->m_nCurImgHei != pIn->m_frame.usHeight)
            {
                pIn->m_bPrevResize = FALSE;

                pIn->m_nCurImgWid = pIn->m_frame.usWidth;
                pIn->m_nCurImgHei = pIn->m_frame.usHeight;

                double dbScaleX = (double)(pIn->m_nCurWinWid * 1.0f) / pIn->m_nCurImgWid;
                double dbScaleY = (double)(pIn->m_nCurWinHei * 1.0f) / pIn->m_nCurImgHei;

                dbScale = dbScaleX > dbScaleY ? dbScaleY : dbScaleX;

                pIn->m_dbScale = dbScale;

                if (dbScale < 1)
                {
                    pIn->m_nWidth = (int)(dbScale * pIn->m_nCurImgWid);
                    pIn->m_nHeight = (int)(dbScale * pIn->m_nCurImgHei);
                }
                else
                {
                    pIn->m_nWidth = pIn->m_nCurImgWid;
                    pIn->m_nHeight = pIn->m_nCurImgHei;
                }

                pIn->m_nWidth = max(4, (pIn->m_nWidth >> 2) << 2);
                pIn->m_nHeight = max(4, (pIn->m_nHeight >> 2) << 2);

                pIn->m_nOffX = (pIn->m_nCurWinWid - pIn->m_nWidth) / 2;
                pIn->m_nOffY = (pIn->m_nCurWinHei - pIn->m_nHeight) / 2;
            }

            if (NULL != pIn->m_frame.pBuffer)
            {
                PUCHAR pBuf = pIn->m_frame.pBuffer + pIn->m_frame.usHeader;

                pIn->m_drawing.pFrame = &pIn->m_frame;

                pIn->m_drawing.nDstX = pIn->m_nOffX;
                pIn->m_drawing.nDstY = pIn->m_nOffY;
                pIn->m_drawing.nDstWidth = pIn->m_nWidth;
                pIn->m_drawing.nDstHeight = pIn->m_nHeight;

                pIn->m_drawing.nSrcX = 0;
                pIn->m_drawing.nSrcY = 0;
                pIn->m_drawing.nSrcWidth = pIn->m_nCurImgWid;
                pIn->m_drawing.nSrcHeight = pIn->m_nCurImgHei;

                // 绘制图像
                TUCAM_Draw_Frame(pIn->m_opCam.hIdxTUCam, &pIn->m_drawing);

                if (pIn->m_bProcessing)
                    TUCAM_Proc_UpdateFrame(pIn->m_opCam.hIdxTUCam, &pIn->m_frame);
            }
        }
    }

    SetEvent(pIn->m_hThdWaitForFrame);

    OutputDebugString(_T("Leave wait for frame thread!\n"));

    _endthread();
}

// 等待图像数据处理线程实体
void __cdecl CTUSampleAdvancedDlg::WaitForFrameProcThread(LPVOID lParam)
{
    OutputDebugString(_T("Enter wait for frame process thread!\n"));

    CTUSampleAdvancedDlg *pIn = (CTUSampleAdvancedDlg *)lParam;

    TUCAMRET nRet = TUCAMRET_SUCCESS;
    PTUCAM_FRAME pFrame = NULL;

    while (pIn->m_bProcessing)
    {
        nRet = TUCAM_Proc_WaitForFrame(pIn->m_opCam.hIdxTUCam, &pFrame);

        if (TUCAMRET_SUCCESS == nRet)
        {
            pIn->DoDrawingProc(pFrame);
        }
        else if (TUCAMRET_NO_MEMORY == nRet)
        {
            pIn->PostMessage(TUMSG_FIN_PROC, 0, 0);
        }
    }

    SetEvent(pIn->m_hThdWaitForProcFrame);

    OutputDebugString(_T("Leave wait for frame process thread!\n"));

    _endthread();
}

// CTUSampleAdvancedDlg 消息处理程序

BOOL CTUSampleAdvancedDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	// 执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO:  在此添加额外的初始化代码

    //全屏显示
    ShowWindow(SW_SHOWMAXIMIZED);

    // 获取当前地址
    CString strPath;
    GetCurrentDirectory(MAX_PATH, strPath.GetBuffer(MAX_PATH));

    m_itApi.pstrConfigPath = (LPSTR)(LPCTSTR)strPath;
    m_itApi.uiCamCount = 0;

    // 初始化SDK API环境
    TUCAM_Api_Init(&m_itApi);

    if (0 == m_itApi.uiCamCount)
    {
        AfxMessageBox(_T("There is no camera!"));
        return TRUE;
    }

    m_opCam.uiIdxOpen = 0;
    TUCAM_Dev_Open(&m_opCam);

    if (NULL == m_opCam.hIdxTUCam)
    {
        AfxMessageBox(_T("Open camera failed!"));
        return TRUE;
    }

    // 获取相机通道数
    TUCAM_VALUE_INFO valInfo;
    valInfo.nValue = 1;
    valInfo.nID = TUIDI_CAMERA_CHANNELS;
    TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo);

    m_itDraw.hWnd = GetDlgItem(IDC_PIC_PREVIEW)->GetSafeHwnd();
    m_itDraw.ucChannels = valInfo.nValue;
    m_itDraw.nWidth = 2048;
    m_itDraw.nHeight = 2048;
    TUCAM_Draw_Init(m_opCam.hIdxTUCam, m_itDraw);

    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_VERCORRECTION, 1);

    OnInitParameter();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CTUSampleAdvancedDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CTUSampleAdvancedDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}

    if (NULL != GetDlgItem(IDC_PIC_BGCOLOR))
    {
        CRect rc;
        GetDlgItem(IDC_PIC_BGCOLOR)->GetClientRect(&rc);   // 获取区域
        FillRect(GetDlgItem(IDC_PIC_BGCOLOR)->GetDC()->GetSafeHdc(), &rc, CBrush(m_cfBG));     // 填充颜色
    }   
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CTUSampleAdvancedDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTUSampleAdvancedDlg::OnInitParameter()
{
    OnRefreshRange();
    OnUpdateValue();
}

void CTUSampleAdvancedDlg::OnRefreshRange()
{
    TUCAM_PPROP_ATTR attr;
    attr.procType = TUPROC_EDF;
    attr.idPProp = TUIDPP_EDF_QUALITY;

    CString szVal;
    char szRes[64] = { 0 };
    TUCAM_VALUE_TEXT valText;

    valText.nTextSize = 64;
    valText.pText = &szRes[0];

    if (TUCAMRET_SUCCESS == TUCAM_Proc_Prop_GetAttr(m_opCam.hIdxTUCam, &attr))
    {
        m_cmbPyramid.EnableWindow(TRUE);
        GetDlgItem(IDC_BTN_EDF)->EnableWindow(TRUE);

        int nCnt = (int)(attr.dbValMax - attr.dbValMin + 1);

        m_cmbPyramid.ResetContent();

        valText.nID = TUIDPP_EDF_QUALITY;
        for (int i = 0; i < nCnt; ++i)
        {
            valText.dbValue = i+1;
            TUCAM_Proc_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);
            szVal = valText.pText;
            m_cmbPyramid.InsertString(i, szVal);
        }

        m_cmbPyramid.SetCurSel((int)attr.dbValDft - 1);
    }
    else
    {
        m_cmbPyramid.EnableWindow(FALSE);
        GetDlgItem(IDC_BTN_EDF)->EnableWindow(FALSE);
    }

    attr.procType = TUPROC_STITCH;
    attr.idPProp = TUIDPP_STITCH_SPEED;
    if (TUCAMRET_SUCCESS == TUCAM_Proc_Prop_GetAttr(m_opCam.hIdxTUCam, &attr))
    {
        m_cmbSpeed.EnableWindow(TRUE);
        GetDlgItem(IDC_BTN_STITCH)->EnableWindow(TRUE);

        int nCnt = (int)(attr.dbValMax - attr.dbValMin + 1);

        m_cmbSpeed.ResetContent();

        valText.nID = TUIDPP_STITCH_SPEED;
        for (int i = 0; i < nCnt; ++i)
        {
            valText.dbValue = i;
            TUCAM_Proc_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);
            szVal = valText.pText;
            m_cmbSpeed.InsertString(i, szVal);
        }

        m_cmbSpeed.SetCurSel((int)attr.dbValDft);
    }
    else
    {
        m_cmbSpeed.EnableWindow(FALSE);
        GetDlgItem(IDC_BTN_STITCH)->EnableWindow(FALSE);
    }

}

void CTUSampleAdvancedDlg::OnUpdateValue()
{
    double dbVal = 0;
    double dbR = 0;
    double dbG = 0;
    double dbB = 0;

    if (TUCAMRET_SUCCESS == TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_EDF_QUALITY, &dbVal))
    {
        m_cmbPyramid.SetCurSel((int)dbVal - 1);
    }

    if (TUCAMRET_SUCCESS == TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_SPEED, &dbVal))
    {
        m_cmbSpeed.SetCurSel((int)dbVal);
    }

    TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_RED, &dbR);
    TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_GREEN, &dbG);
    TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_BLUE, &dbB);

    m_cfBG = RGB(dbR, dbG, dbB);
}

void CTUSampleAdvancedDlg::StartWaitForFrame()
{
    if (m_bWaitting)
    {
        return;
    }

    m_bWaitting = TRUE;

    if (NULL == m_hThdWaitForFrame)
    {
        m_frame.pBuffer = NULL;
        m_frame.ucFormatGet = TUFRM_FMT_USUAl;
        m_frame.uiRsdSize = 1;                              // how many frames do you want

        TUCAM_Buf_Alloc(m_opCam.hIdxTUCam, &m_frame);       // Alloc buffer after set resolution or set ROI attribute
        TUCAM_Cap_Start(m_opCam.hIdxTUCam, TUCCM_SEQUENCE); // Start capture

        m_dwFrmCnt = 0;                                     // reset frame count
        m_dwSTm = GetTickCount();                           // reset start tick count

        m_hThdWaitForFrame = CreateEvent(NULL, TRUE, FALSE, NULL);
        _beginthread(WaitForFrameThread, 0, this);          // Start capturing thread
    }
}

void CTUSampleAdvancedDlg::StopWaitForFrame() 
{
    if (!m_bWaitting)
    {
        return;
    }
    m_bWaitting = FALSE;

    if (NULL != m_hThdWaitForFrame)
    {
        TUCAM_Buf_AbortWait(m_opCam.hIdxTUCam);             // If you called TUCAM_Buf_WaitForFrames()

        WaitForSingleObject(m_hThdWaitForFrame, INFINITE);
        CloseHandle(m_hThdWaitForFrame);
        m_hThdWaitForFrame = NULL;

        TUCAM_Cap_Stop(m_opCam.hIdxTUCam);                  // Stop capture   
        TUCAM_Buf_Release(m_opCam.hIdxTUCam);               // Release alloc buffer after stop capture and quit drawing thread
    }
}

void CTUSampleAdvancedDlg::StartWaitForProcFrame(TUPROC_TYPE procType /*= TUPROC_EDF*/)
{
    if (m_bProcessing)
    {
        return;
    }

    m_bProcessing = TRUE;

    InitProcDrawingResource(procType);

    if (NULL == m_hThdWaitForProcFrame)
    {
        TUCAM_Proc_Start(m_opCam.hIdxTUCam, procType); 

        m_hThdWaitForProcFrame = CreateEvent(NULL, TRUE, FALSE, NULL);
        _beginthread(WaitForFrameProcThread, 0, this);          
    }    
}

void CTUSampleAdvancedDlg::StopWaitForProcFrame()
{
    if (!m_bProcessing)
    {
        return;
    }

    m_bProcessing = FALSE;

    if (NULL != m_hThdWaitForProcFrame)
    {
        TUCAM_Proc_AbortWait(m_opCam.hIdxTUCam);             

        WaitForSingleObject(m_hThdWaitForProcFrame, INFINITE);
        CloseHandle(m_hThdWaitForProcFrame);
        m_hThdWaitForProcFrame = NULL;

        SYSTEMTIME tmSys;
        GetLocalTime(&tmSys);

        char szFName[4096];

        if (TUPROC_EDF == m_drawProc.procType)
        {
            sprintf_s(szFName, (".\\EDF_%04d%02d%02d%02d%02d%02d"), tmSys.wYear, tmSys.wMonth, tmSys.wDay, tmSys.wHour, tmSys.wMinute, tmSys.wSecond);
        }
        else if (TUPROC_STITCH == m_drawProc.procType)
        {
            sprintf_s(szFName, (".\\STITCH_%04d%02d%02d%02d%02d%02d"), tmSys.wYear, tmSys.wMonth, tmSys.wDay, tmSys.wHour, tmSys.wMinute, tmSys.wSecond);
        }

        TUCAM_FILE_SAVE fs;
        fs.nSaveFmt = TUFMT_TIF;
        fs.pstrSavePath = szFName;
        fs.pFrame = NULL;

        TUCAM_Proc_Stop(m_opCam.hIdxTUCam, fs);                 
    }

    UnInitProcDrawingResource();
}

void CTUSampleAdvancedDlg::InitProcDrawingResource(TUPROC_TYPE procType /*= TUPROC_EDF*/)
{
    TUCAM_FREEBUF(m_drawProc.pbmi);

    INT32 nSize = sizeof(BITMAPINFOHEADER) + 1024;
    m_drawProc.pbmi = (BITMAPINFO *)malloc(nSize);

    if (NULL == m_drawProc.pbmi)
    {
        return;
    }

    memset(m_drawProc.pbmi, 0, nSize);

    BITMAPINFOHEADER *pbmih = &(m_drawProc.pbmi->bmiHeader);

    pbmih->biSize = sizeof(BITMAPINFOHEADER);       // The size of object
    pbmih->biPlanes = 1;                            // The image planes
    pbmih->biBitCount = 24;                         // The image bit count 
    pbmih->biCompression = BI_RGB;                  // The image compression format
    pbmih->biClrUsed = 0;

    RGBQUAD *pRGBQuad = m_drawProc.pbmi->bmiColors;

    for (int i = 0; i < 256; ++i)
    {
        pRGBQuad[i].rgbBlue = pRGBQuad[i].rgbGreen = pRGBQuad[i].rgbRed = (BYTE)i;
    }

    HWND hDraw = GetDlgItem(IDC_PIC_PROC)->GetSafeHwnd();

    m_drawProc.hDraw = hDraw;

    m_drawProc.hDC = ::GetDC(hDraw);
    m_drawProc.hDib = ::DrawDibOpen();

    m_drawProc.nOffX = 0;
    m_drawProc.nOffY = 0;
    m_drawProc.nWidth = 640;
    m_drawProc.nHeight = 480;

    m_drawProc.nCurImgWid = 0;
    m_drawProc.nCurImgHei = 0;

    m_drawProc.dbScale = 1.0f;

    m_drawProc.procType = procType;

    m_drawProc.hBrush = CreateSolidBrush(RGB(105, 105, 105));
}

void CTUSampleAdvancedDlg::UnInitProcDrawingResource()
{
    TUCAM_FREEBUF(m_drawProc.pbmi);

    if (NULL != m_drawProc.hDib)
    {
        ::DrawDibClose(m_drawProc.hDib);
        m_drawProc.hDib = NULL;
    }

    if (NULL != m_drawProc.hDC)
    {
        ::ReleaseDC(m_drawProc.hDraw, m_drawProc.hDC);
        m_drawProc.hDC = NULL;
    }

    DeleteObject(m_drawProc.hBrush);
}

void CTUSampleAdvancedDlg::DoDrawingProc(PTUCAM_FRAME pFrame)
{
    if (NULL == pFrame || NULL == pFrame->pBuffer)
        return;

    double dbScale = 1.0f;

    if (m_bProcResize || m_drawProc.nCurImgWid != pFrame->usWidth || m_drawProc.nCurImgHei != pFrame->usHeight)
    {
        m_bProcResize = FALSE;

        m_drawProc.nCurImgWid = m_drawProc.pbmi->bmiHeader.biWidth = pFrame->usWidth;
        m_drawProc.nCurImgHei = m_drawProc.pbmi->bmiHeader.biHeight = pFrame->usHeight;

        double dbScaleX = (double)(m_drawProc.nCurWinWid * 1.0f) / m_drawProc.nCurImgWid;
        double dbScaleY = (double)(m_drawProc.nCurWinHei * 1.0f) / m_drawProc.nCurImgHei;

        dbScale = dbScaleX > dbScaleY ? dbScaleY : dbScaleX;

        m_drawProc.dbScale = dbScale;

        if (dbScale < 1)
        {
            m_drawProc.nWidth = (int)(dbScale * m_drawProc.nCurImgWid);
            m_drawProc.nHeight = (int)(dbScale * m_drawProc.nCurImgHei);
        }
        else
        {
            m_drawProc.nWidth = m_drawProc.nCurImgWid;
            m_drawProc.nHeight = m_drawProc.nCurImgHei;
        }

        m_drawProc.nWidth = max(4, (m_drawProc.nWidth >> 2) << 2);
        m_drawProc.nHeight = max(4, (m_drawProc.nHeight >> 2) << 2);

        m_drawProc.nOffX = (m_drawProc.nCurWinWid - m_drawProc.nWidth) / 2;
        m_drawProc.nOffY = (m_drawProc.nCurWinHei - m_drawProc.nHeight) / 2;
    }

    // Update the background
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = m_drawProc.nCurWinWid;
    rc.bottom = m_drawProc.nCurWinHei;
    FillRect(m_drawProc.hDC, &rc, m_drawProc.hBrush);

    if (3 == pFrame->ucChannels)
    {
        m_drawProc.pbmi->bmiHeader.biBitCount = 24;
        m_drawProc.pbmi->bmiHeader.biClrUsed = 0;
    }
    else
    {
        m_drawProc.pbmi->bmiHeader.biBitCount = 8;
        m_drawProc.pbmi->bmiHeader.biClrUsed = 256;
    }

    ::DrawDibDraw(m_drawProc.hDib, m_drawProc.hDC, m_drawProc.nOffX, m_drawProc.nOffY, m_drawProc.nWidth, m_drawProc.nHeight,
        &m_drawProc.pbmi->bmiHeader, (pFrame->pBuffer + pFrame->usHeader), 0, 0, m_drawProc.pbmi->bmiHeader.biWidth, m_drawProc.pbmi->bmiHeader.biHeight, 0);
    
    // 绘制拼接导航
    if (m_bProcessing && TUPROC_STITCH == m_drawProc.procType)
    {
        double dbValid = 0;
        double dbAreaX = 0;
        double dbAreaY = 0;
        double dbNextX = 0;
        double dbNextY = 0;

        int nPWid = 1;
        HPEN hpA = CreatePen(PS_DASHDOT, 2, RGB(0, 255, 0));	    // Green
        HPEN hpM = CreatePen(PS_DASHDOT, nPWid, RGB(255, 255, 0));	// Yellow
        HPEN hpE = CreatePen(PS_DASHDOT, nPWid, RGB(255, 0, 0));	// Red
        HGDIOBJ hOldPen = SelectObject(m_drawProc.hDC, hpA);

        HGDIOBJ hbr = GetStockObject(NULL_BRUSH);
        HGDIOBJ hOldBrush = SelectObject(m_drawProc.hDC, hbr);

        TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_AREA_X, &dbAreaX);
        TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_AREA_Y, &dbAreaY);

        int nx = (int)(m_drawProc.dbScale * dbAreaX) + m_drawProc.nOffX + nPWid;
        int ny = (int)(m_drawProc.dbScale * dbAreaY) + m_drawProc.nOffY + nPWid;
        int nw = (int)(m_drawProc.dbScale * m_frame.usWidth) + nx - nPWid - 1;
        int nh = (int)(m_drawProc.dbScale * m_frame.usHeight) + ny - nPWid - 1;

        int nsh = m_drawProc.nHeight + 2 * m_drawProc.nOffY;
        int nTop = nsh - nh;
        int nLeft = nx;
        int nRight = nw;
        int nBottom = nsh - ny;

        // 绘制矩形框区域
        Rectangle(m_drawProc.hDC, nLeft, nTop, nRight, nBottom);

        TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_NEXT_X, &dbNextX);
        TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_NEXT_Y, &dbNextY);

        nx += (int)(m_drawProc.dbScale * dbNextX);
        ny += (int)(m_drawProc.dbScale * dbNextY);
        nw += (int)(m_drawProc.dbScale * dbNextX);
        nh += (int)(m_drawProc.dbScale * dbNextY);

        nTop = nsh - nh;
        nLeft = nx;
        nRight = nw;
        nBottom = nsh - ny;

        TUCAM_Proc_Prop_GetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_VALID, &dbValid);

        if ((BOOL)dbValid)
        {
            SelectObject(m_drawProc.hDC, hpM);
            Rectangle(m_drawProc.hDC, nLeft, nTop, nRight, nBottom);
        }
        else
        {
            SelectObject(m_drawProc.hDC, hpE);
            Rectangle(m_drawProc.hDC, nLeft, nTop, nRight, nBottom);
        }

        SelectObject(m_drawProc.hDC, hOldPen);
        DeleteObject(hpA);
        DeleteObject(hpM);
        DeleteObject(hpE);
    }
}

void CTUSampleAdvancedDlg::OnBnClickedBtnLive()
{
    // TODO:  在此添加控件通知处理程序代码

    if (m_bWaitting)
    {
        StopWaitForFrame();
        GetDlgItem(IDC_BTN_LIVE)->SetWindowText(_T("Live"));
    }
    else
    {
        StartWaitForFrame();
        GetDlgItem(IDC_BTN_LIVE)->SetWindowText(_T("Stop"));
    }
}

void CTUSampleAdvancedDlg::OnBnClickedBtnEdf()
{
    // TODO:  在此添加控件通知处理程序代码

    if (!m_bWaitting)
    {
        return;
    }

    if (m_bProcessing)
    {
        StopWaitForProcFrame();
        GetDlgItem(IDC_BTN_EDF)->SetWindowText(_T("Start EDF"));
    }
    else
    {
        StartWaitForProcFrame();
        GetDlgItem(IDC_BTN_EDF)->SetWindowText(_T("Stop EDF"));
    }
}


void CTUSampleAdvancedDlg::OnBnClickedBtnStitch()
{
    // TODO:  在此添加控件通知处理程序代码

    if (!m_bWaitting)
    {
        return;
    }

    if (m_bProcessing)
    {
        StopWaitForProcFrame();
        GetDlgItem(IDC_BTN_STITCH)->SetWindowText(_T("Start Stitch"));
    }
    else
    {
        StartWaitForProcFrame(TUPROC_STITCH);
        GetDlgItem(IDC_BTN_STITCH)->SetWindowText(_T("Stop Stitch"));
    }
}


void CTUSampleAdvancedDlg::OnCbnSelchangeCmbPyramid()
{
    // TODO:  在此添加控件通知处理程序代码
    TUCAM_Proc_Prop_SetValue(m_opCam.hIdxTUCam, TUIDPP_EDF_QUALITY, m_cmbPyramid.GetCurSel() + 1);
}


void CTUSampleAdvancedDlg::OnCbnSelchangeCmbSpeed()
{
    // TODO:  在此添加控件通知处理程序代码
    TUCAM_Proc_Prop_SetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_SPEED, m_cmbSpeed.GetCurSel());
}


void CTUSampleAdvancedDlg::OnSize(UINT nType, int cx, int cy)
{
    CDialogEx::OnSize(nType, cx, cy);

    // TODO:  在此处添加消息处理程序代码

    CRect rcWin;
    GetWindowRect(&rcWin);

    int nLft = 300;
    int nTop = 10;
    int nWidth = rcWin.Width() - nLft - 28;
    int nHeight = rcWin.Height() - GetSystemMetrics(SM_CYSIZE) - nTop * 4;

    if (NULL != GetDlgItem(IDC_PIC_PREVIEW))
    {
        GetDlgItem(IDC_PIC_PREVIEW)->MoveWindow(nLft, nTop, nWidth * 2/ 5, nHeight);
        GetDlgItem(IDC_PIC_PREVIEW)->Invalidate();

        m_bPrevResize = TRUE;
        m_nCurWinWid = nWidth * 2 / 5;
        m_nCurWinHei = nHeight;
    }    

    if (NULL != GetDlgItem(IDC_PIC_PROC))
    {
        GetDlgItem(IDC_PIC_PROC)->MoveWindow((nLft + nWidth * 2 / 5 + 2), nTop, nWidth * 3 / 5, nHeight);
        GetDlgItem(IDC_PIC_PROC)->Invalidate();

        m_bProcResize = TRUE;
        m_drawProc.nCurWinWid = nWidth * 3 / 5;
        m_drawProc.nCurWinHei = nHeight;
    }   
}

void CTUSampleAdvancedDlg::OnDestroy()
{
    CDialogEx::OnDestroy();

    // TODO:  在此处添加消息处理程序代码

    if (m_bWaitting)
    {
        StopWaitForFrame();
    }

    TUCAM_Dev_Close(m_opCam.hIdxTUCam);     // 关闭相机
    TUCAM_Draw_Uninit(m_opCam.hIdxTUCam);   // 释放绘图资源
    TUCAM_Api_Uninit();                     // 释放SDK 资源环境
}

LRESULT CTUSampleAdvancedDlg::OnTUMessageFps(WPARAM wParam, LPARAM lParam)
{
    int nFps = (int)lParam;
    float m_dfps = nFps / 1000.0f;
    CString szFps;
    szFps.Format(_T("%.2f fps"), m_dfps);
    GetDlgItem(IDC_LABV_FPS)->SetWindowText(szFps);

    return 0;
}

LRESULT CTUSampleAdvancedDlg::OnTUMessageFinProc(WPARAM wParam, LPARAM lParam)
{
    AfxMessageBox(_T("No memory for image processing and stop image processing!"));

    if (TUPROC_EDF == m_drawProc.procType)
    {
        OnBnClickedBtnEdf();
    }
    else if (TUPROC_STITCH == m_drawProc.procType)
    {
        OnBnClickedBtnStitch();
    }

    return 0;
}

void CTUSampleAdvancedDlg::OnStnClickedPicBgcolor()
{
    // TODO:  在此添加控件通知处理程序代码

    m_clrChoose.hwndOwner = this->GetSafeHwnd();
    m_clrChoose.rgbResult = m_cfBG;

    if (ChooseColor(&m_clrChoose))
    {
        m_cfBG = m_clrChoose.rgbResult;
        int nR = GetRValue(m_cfBG);
        int nG = GetGValue(m_cfBG);
        int nB = GetBValue(m_cfBG);

        TUCAM_Proc_Prop_SetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_RED, nR);
        TUCAM_Proc_Prop_SetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_GREEN, nG);
        TUCAM_Proc_Prop_SetValue(m_opCam.hIdxTUCam, TUIDPP_STITCH_BGC_BLUE, nB);

        Invalidate();
        UpdateWindow();
    }
}
