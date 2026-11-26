// MoreParameters.cpp : implementation file
//

#include "stdafx.h"
#include "SamplePro.h"
#include "SampleProDlg.h"
#include "MoreParameters.h"
//#include "afxdialogex.h"


#define IDT_GET_TEMPERATURE   0x64        
#define IDT_SPC_TEMPERATURE   1000  // Interval 1 Second
#define IDT_GET_WHITE_BALANCE 0x67
#define IDT_SPC_WHITE_BALANCE 1000  // Interval 2 Second
#define IDT_GET_AUTO_LFTLEVEL 0x68
#define IDT_SPC_AUTO_LFTLEVEL 1000  // Interval 0.6 Second
#define IDT_GET_AUTO_RGTLEVEL 0x69
#define IDT_SPC_AUTO_RGTLEVEL 1000  // Interval 0.6 Second
// MoreParameters dialog

int  arr400DCTemp[][3]  ={
    //T  ,Kr ,Kb
    {2000,125,672},
    {2100,137,653},
    {2200,149,635},
    {2300,160,618},
    {2400,170,601},
    {2500,180,585},
    {2600,190,570},
    {2700,199,555},
    {2800,207,541},
    {2900,216,527},
    {3000,224,514},
    {3100,231,502},
    {3200,238,490},
    {3300,245,479},
    {3400,252,468},
    {3500,258,458},
    {3600,264,448},
    {3700,270,439},
    {3800,275,430},
    {3900,281,422},
    {4000,285,414},
    {4100,290,406},
    {4200,295,399},
    {4300,299,393},
    {4400,303,386},
    {4500,307,380},
    {4600,311,375},
    {4700,315,370},
    {4800,319,365},
    {4900,322,360},
    {5000,326,356},
    {5100,329,352},
    {5200,333,348},
    {5300,336,344},
    {5400,339,341},
    {5500,343,338},
    {5600,346,335},
    {5700,349,332},
    {5800,353,329},
    {5900,356,327},
    {6000,360,325},
    {6100,363,322},
    {6200,367,320},
    {6300,371,318},
    {6400,375,316},
    {6500,379,314},
    {6600,383,312},
    {6700,387,311},
    {6800,392,309},
    {6900,397,307},
    {7000,402,305},
    {7100,407,303},
    {7200,412,301},
    {7300,418,299},
    {7400,424,297},
    {7500,430,295},
    {7600,437,292},
    {7700,444,290},
    {7800,451,287},
    {7900,459,285},
    {8000,467,282},
    {8100,475,279},
    {8200,484,275},
    {8300,493,272},
    {8400,502,268},
    {8500,512,264},
};


int  arrTemp[][3]  ={
	//T  ,Kr ,Kb
	{2000, 194, 1540},
	{2100, 204,	1480},
	{2200, 215,	1422},
	{2300, 225,	1367},
	{2400, 235,	1314},
	{2500, 245,	1264},
	{2600, 254,	1216},
	{2700, 264,	1170},
	{2800, 273,	1126},
	{2900, 282,	1084},
	{3000, 291,	1044},
	{3100, 300,	1006},
	{3200, 308,	970},
	{3300, 317,	936},
	{3400, 325,	903},
	{3500, 333,	873},
	{3600, 341,	844},
	{3700, 348,	816},
	{3800, 356,	791},
	{3900, 363,	766},
	{4000, 371,	744},
	{4100, 378,	722},
	{4200, 385,	703},
	{4300, 391,	684},
	{4400, 398,	667},
	{4500, 404,	651},
	{4600, 411,	636},
	{4700, 417,	622},
	{4800, 423,	609},
	{4900, 429,	598},
	{5000, 435,	587},
	{5100, 440,	577},
	{5200, 446,	568},
	{5300, 451,	560},
	{5400, 456,	552},
	{5500, 462,	545},
	{5600, 467,	539},
	{5700, 471,	534},
	{5800, 476,	529},
	{5900, 481,	524},
	{6000, 485,	520},
	{6100, 490,	516},
	{6200, 494,	513},
	{6300, 498,	510},
	{6400, 502,	507},
	{6500, 506,	504},
	{6600, 510,	502},
	{6700, 514,	499},
	{6800, 517,	497},
	{6900, 521,	494},
	{7000, 524,	491},
	{7100, 528,	488},
	{7200, 531,	485},
	{7300, 534,	482},
	{7400, 537,	478},
	{7500, 540,	474},
	{7600, 543,	471},
	{7700, 546,	468},
	{7800, 548,	465},
	{7900, 551,	463},
	{8000, 554,	461},
	{8100, 556,	458},
	{8200, 558,	456},
	{8300, 561,	454},
	{8400, 563,	452},
	{8500, 565,	449},
	{8600, 567,	447},
	{8700, 569,	445},
	{8800, 571,	443},
	{8900, 573,	441},
	{9000, 575, 439},
	{9100, 577, 437},
	{9200, 579, 436},
	{9300, 580, 434},
	{9400, 582, 432},
	{9500, 583, 430},
	{9600, 585, 429},
	{9700, 586, 427},
	{9800, 588, 425},
	{9900, 589,	424},
	{10000,591,	422},
	{10100,592,	421},
	{10200,593,	419},
	{10300,594,	418},
	{10400,596,	416},
	{10500,597,	415},
	{10600,598,	413},
	{10700,599,	412},
	{10800,600,	411},
	{10900,601,	409},
	{11000,602,	408},
	{11100,603,	407},
	{11200,604,	405},
	{11300,605,	404},
	{11400,606,	403},
	{11500,607,	402},
	{11600,608,	400},
	{11700,609,	399},
	{11800,610,	398},
	{11900,611,	397},
	{12000,612,	395},
	{12100,613,	394},
	{12200,614,	393},
	{12300,615,	391},
	{12400,616,	390},
	{12500,617,	389},
	{12600,618,	388},
	{12700,618,	386},
	{12800,619,	385},
	{12900,620,	384},
	{13000,621,	383},
	{13100,622,	381},
	{13200,623,	380},
	{13300,625,	379},
	{13400,626,	377},
	{13500,627,	376},
	{13600,628,	374},
	{13700,629,	373},
	{13800,630,	372},
	{13900,631,	370},
	{14000,633,	369},
	{14100,634,	367},
	{14200,635,	366},
	{14300,637,	364},
	{14400,638,	362},
	{14500,640,	361},
	{14600,641,	359},
	{14700,643,	357},
	{14800,644, 356},
	{14900,646, 354},
	{15000,648,	352},
};

IMPLEMENT_DYNAMIC(MoreParameters, CDialog)

MoreParameters::MoreParameters(TUCAM_OPEN &opCam,CCameraControlMode* pParent)
	: CDialog(MoreParameters::IDD, pParent)
	, leftLevelValue(0)
	, rightLevelValue(0)
	, gammaValue(0)
	, contrastValue(0)
	, sharpnessValue(0)
	, offsetValue(0)
{
	m_opCam              = opCam;
	m_ccmode             = pParent;
    m_bRLvlRange         = TRUE;
    m_bGammaRange        = TRUE;
    m_bContrastRange     = TRUE;
    m_bSharpRange        = TRUE;
	m_bOffsetRange       = TRUE;
    m_bRGainRange        = TRUE;
    m_bGGainRange        = TRUE;
    m_bBGainRange        = TRUE;
    m_bSatRange          = TRUE;
    m_bClrTempRange      = TRUE;
	m_bHueRange			 = TRUE;
	m_bLightRange        = TRUE;
	m_bDpcRange          = TRUE;
    m_bShiftRange        = TRUE;
	m_bRotate            = FALSE;

	m_nMaxNoise          = 0;   
	m_nMaxDpc            = 0;
	m_uiShiftMin         = 0;
	m_uiShiftMax         = 0;
}

//MoreParameters::~MoreParameters()
//{
//}

void MoreParameters::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLD_LLEVEL, m_sldLLevel);
	DDX_Control(pDX, IDC_SLD_RLEVEL, m_sldRLevel);
	DDX_Control(pDX, IDC_SLD_COOL, m_sldCool);
	DDX_Control(pDX, IDC_COM_CURTEMP, m_cmbFan);
	DDX_Control(pDX, IDC_CHK_ATL, m_chkATLeft);
	DDX_Control(pDX, IDC_CHK_ATR, m_chkATRight);
	DDX_Control(pDX, IDC_SLD_CONTRAST, m_sldContrast);
	DDX_Control(pDX, IDC_SLD_SHARP, m_sldSharp);
	DDX_Control(pDX, IDC_SLD_GAMM, m_sldGamma);
	DDX_Control(pDX, IDC_SLD_RCHN, m_sldRGain);
	DDX_Control(pDX, IDC_SLD_GCHN, m_sldGGain);
	DDX_Control(pDX, IDC_SLD_BCHN, m_sldBGain);
	DDX_Control(pDX, IDC_SLD_SAT, m_sldSat);
	DDX_Control(pDX, IDC_SLD_CLRTEMP, m_sldClrTemp);
	DDX_Control(pDX, IDC_CHK_AB, m_chkWB);
	DDX_Control(pDX, IDC_CHK_DPC_OFF, m_chkDPCOff);
	DDX_Control(pDX, IDC_CHK_DPC_LOW, m_chkDPCLow);
	DDX_Control(pDX, IDC_CHK_DPC_MED, m_chkDPCMed);
	DDX_Control(pDX, IDC_CHK_DPC_HIGH, m_chkDPCHigh);
	DDX_Control(pDX, IDC_SLD_HUE, m_sldHue);
	DDX_Control(pDX, IDC_CHk_HFLIP, m_chkHFlip);
	DDX_Control(pDX, IDC_CHK_VFLIP, m_chkVFlip);
	DDX_Control(pDX, IDC_CHK_ROTR90, m_chkRotR90);
	DDX_Control(pDX, IDC_CHK_ROTL90, m_chkRotL90);
	DDX_Control(pDX, IDC_CHK_NEGATIVE, m_chkNegative);
	DDX_Control(pDX, IDC_CHK_HDR, m_chkHDR);
	DDX_Control(pDX, IDC_RAD_DC, m_radDC);
	DDX_Control(pDX, IDC_RAD_50, m_rad50);
	DDX_Control(pDX, IDC_RAD_60, m_rad60);
	DDX_Control(pDX, IDC_RAD_ROTL90, m_radRotL90);
	DDX_Control(pDX, IDC_RAD_ROTR90, m_radRotR90);
	DDX_Control(pDX, IDC_SLD_LIGHT, m_sldLight);
	DDX_Control(pDX, IDC_SLD_DPC, m_sldDpc);
	DDX_Control(pDX, IDC_SLD_OFFSET, m_sldOffset);
	DDX_Control(pDX, IDC_SLD_SHIFT, m_sldShift);
	DDX_Text(pDX, IDC_EDT_LLEVEL, leftLevelValue);
	DDX_Text(pDX, IDC_EDT_RLEVEL, rightLevelValue);
	DDX_Text(pDX, IDC_EDT_GAMMA, gammaValue);
	DDX_Text(pDX, IDC_EDT_CONTRAST, contrastValue);
	DDX_Text(pDX, IDC_EDT_SHARP, sharpnessValue);
	DDX_Text(pDX, IDC_EDT_OFFSET, offsetValue);
}


BEGIN_MESSAGE_MAP(MoreParameters, CDialog)
    ON_BN_CLICKED(IDC_CHK_ATL, &MoreParameters::OnBnClickedChkAtl)
    ON_BN_CLICKED(IDC_CHK_ATR, &MoreParameters::OnBnClickedChkAtr)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_LLEVEL, &MoreParameters::OnNMCustomdrawSldLlevel)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_RLEVEL, &MoreParameters::OnNMCustomdrawSldRlevel)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_COOL, &MoreParameters::OnNMCustomdrawSldCool)
	ON_CBN_SELCHANGE(IDC_COM_CURTEMP, &MoreParameters::OnCbnSelchangeComCurtemp)
	ON_BN_CLICKED(IDC_BTN_DEFAULT, &MoreParameters::OnBnClickedBtnDefault)
	ON_WM_TIMER()
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_CONTRAST, &MoreParameters::OnNMCustomdrawSldContrast)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_GAMM, &MoreParameters::OnNMCustomdrawSldGamm)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_SHARP, &MoreParameters::OnNMCustomdrawSldSharp)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_RCHN, &MoreParameters::OnNMCustomdrawSldRchn)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_GCHN, &MoreParameters::OnNMCustomdrawSldGchn)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_BCHN, &MoreParameters::OnNMCustomdrawSldBchn)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_SAT, &MoreParameters::OnNMCustomdrawSldSat)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_CLRTEMP, &MoreParameters::OnNMCustomdrawSldClrtemp)
    ON_BN_CLICKED(IDC_BTN_WB, &MoreParameters::OnBnClickedBtnWb)
    ON_BN_CLICKED(IDC_CHK_AB, &MoreParameters::OnBnClickedChkAb)
    ON_BN_CLICKED(IDC_CHK_DPC_OFF, &MoreParameters::OnBnClickedChkDpcOff)
    ON_BN_CLICKED(IDC_CHK_DPC_LOW, &MoreParameters::OnBnClickedChkDpcLow)
    ON_BN_CLICKED(IDC_CHK_DPC_MED, &MoreParameters::OnBnClickedChkDpcMed)
    ON_BN_CLICKED(IDC_CHK_DPC_HIGH, &MoreParameters::OnBnClickedChkDpcHigh)
    ON_BN_CLICKED(IDC_BTN_BB, &MoreParameters::OnBnClickedBtnBb)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_HUE, &MoreParameters::OnNMCustomdrawSldHue)
	ON_BN_CLICKED(IDC_CHk_HFLIP, &MoreParameters::OnBnClickedChkHflip)
	ON_BN_CLICKED(IDC_CHK_VFLIP, &MoreParameters::OnBnClickedChkVflip)
	ON_BN_CLICKED(IDC_CHK_ROTR90, &MoreParameters::OnBnClickedChkRotr90)
	ON_BN_CLICKED(IDC_CHK_ROTL90, &MoreParameters::OnBnClickedChkRotl90)
	ON_BN_CLICKED(IDC_CHK_NEGATIVE, &MoreParameters::OnBnClickedChkNegative)
	ON_BN_CLICKED(IDC_CHK_HDR, &MoreParameters::OnBnClickedChkHdr)
	ON_BN_CLICKED(IDC_RAD_DC, &MoreParameters::OnBnClickedRadDc)
	ON_BN_CLICKED(IDC_RAD_50, &MoreParameters::OnBnClickedRad50)
	ON_BN_CLICKED(IDC_RAD_60, &MoreParameters::OnBnClickedRad60)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_LIGHT, &MoreParameters::OnNMCustomdrawSldLight)
	ON_BN_CLICKED(IDC_RAD_ROTR90, &MoreParameters::OnBnClickedRadRotr90)
	ON_BN_CLICKED(IDC_RAD_ROTL90, &MoreParameters::OnBnClickedRadRotl90)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_DPC, &MoreParameters::OnNMCustomdrawSldDpc)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_OFFSET, &MoreParameters::OnNMCustomdrawSldOffset)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLD_SHIFT, &MoreParameters::OnNMCustomdrawSldShift)
END_MESSAGE_MAP()


// MoreParameters message handlers
void MoreParameters::InitControlRange()
{
	if (NULL != m_opCam.hIdxTUCam)
    {
        char szRes[64] = {0};
        TUCAM_CAPA_ATTR  attrCapa;
        TUCAM_PROP_ATTR  attrProp;

		 // 获取自动色阶
        attrCapa.idCapa = TUIDC_ATLEVELS;
        if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
        {
            m_chkATLeft.EnableWindow(FALSE);
            m_chkATRight.EnableWindow(FALSE);
        }
        else
        {
            if (attrCapa.nValMax > 1)
            {
                m_chkATRight.ShowWindow(SW_SHOW);
                m_chkATLeft.ShowWindow(SW_SHOW);
            }
            else
            {
                m_chkATRight.ShowWindow(SW_HIDE);
                m_chkATLeft.ShowWindow(SW_HIDE);
            }

            m_chkATLeft.EnableWindow(TRUE);
            m_chkATRight.EnableWindow(TRUE);
        }

        // 获取色阶范围
        attrProp.nIdxChn= 0;                    // 使用默认通道
        attrProp.idProp = TUIDP_LFTLEVELS;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_sldLLevel.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldLLevel.SetPos((int)attrProp.dbValMin);
        }

        attrProp.idProp = TUIDP_RGTLEVELS;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bRLvlRange = FALSE;
            m_sldRLevel.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldRLevel.SetPos((int)attrProp.dbValMax);
        }

        // 获取伽玛范围
        attrProp.idProp = TUIDP_GAMMA;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bGammaRange = FALSE;
            m_sldGamma.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldGamma.SetPos((int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_GAMMA)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_GAMM)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_GAMMA)->EnableWindow(TRUE);
        }
        else
        {
            GetDlgItem(IDC_STA_GAMMA)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_GAMM)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_GAMMA)->EnableWindow(FALSE);
        }

        // 获取对比度范围
        attrProp.idProp = TUIDP_CONTRAST;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bContrastRange = FALSE;
            m_sldContrast.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldContrast.SetPos((int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_CONTRAST)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_CONTRAST)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_CONTRAST)->EnableWindow(TRUE);
        }
        else
        {
            GetDlgItem(IDC_STA_CONTRAST)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_CONTRAST)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_CONTRAST)->EnableWindow(FALSE);
        }

        // 获取锐化范围
        attrProp.idProp = TUIDP_SHARPNESS;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bSharpRange = FALSE;
            m_sldSharp.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldSharp.SetPos((int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_SHARP)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_SHARP)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_SHARP)->EnableWindow(TRUE);
        }
        else
        {
            GetDlgItem(IDC_STA_SHARP)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_SHARP)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_SHARP)->EnableWindow(FALSE);
        }

		// 获取OFFSET范围
		attrProp.idProp = TUIDP_BLACKLEVEL;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			m_bOffsetRange = FALSE;
			m_sldOffset.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
			m_sldOffset.SetPos((int)attrProp.dbValMax);

			GetDlgItem(IDC_STA_OFFSET)->EnableWindow(TRUE);
			GetDlgItem(IDC_SLD_OFFSET)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDT_OFFSET)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_STA_OFFSET)->EnableWindow(FALSE);
			GetDlgItem(IDC_SLD_OFFSET)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDT_OFFSET)->EnableWindow(FALSE);
		}

        // 获取色温范围
        attrProp.idProp = TUIDP_CLRTEMPERATURE;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bClrTempRange = FALSE;
            m_sldClrTemp.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(TRUE);

            GetDlgItem(IDC_STA_CLRTEMP)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_SLD_CLRTEMP)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_EDT_CLRTEMP)->ShowWindow(SW_SHOW);
        }
        else
        {
            GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(FALSE);
        }

        // 获取色彩增益
        attrProp.idProp = TUIDP_CHNLGAIN;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bRGainRange = FALSE;
            m_sldRGain.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_bGGainRange = FALSE;
            m_sldGGain.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_bBGainRange = FALSE;
            m_sldBGain.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_RCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_RCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_RCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_STA_GCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_GCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_GCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_STA_BCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_BCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_BCHN)->EnableWindow(TRUE);

            GetDlgItem(IDC_STA_RCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_SLD_RCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_EDT_RCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_STA_GCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_SLD_GCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_EDT_GCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_STA_BCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_SLD_BCHN)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_EDT_BCHN)->ShowWindow(SW_SHOW);

            GetDlgItem(IDC_GROUP_CLRCTRL)->ShowWindow(SW_SHOW);
        }
        else
        {
            GetDlgItem(IDC_STA_RCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_RCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_RCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_GCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_GCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_GCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_BCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_BCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_BCHN)->EnableWindow(FALSE);

            GetDlgItem(IDC_STA_RCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_SLD_RCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_EDT_RCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_STA_GCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_SLD_GCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_EDT_GCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_STA_BCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_SLD_BCHN)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_EDT_BCHN)->ShowWindow(SW_HIDE);

            GetDlgItem(IDC_STA_CLRTEMP)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_SLD_CLRTEMP)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_EDT_CLRTEMP)->ShowWindow(SW_HIDE);

            GetDlgItem(IDC_GROUP_CLRCTRL)->ShowWindow(SW_HIDE);
        }

        // 获取自动白平衡
        attrCapa.idCapa = TUIDC_ATWBALANCE;
        if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
        {
            GetDlgItem(IDC_BTN_WB)->EnableWindow(FALSE);
            GetDlgItem(IDC_CHK_AB)->EnableWindow(FALSE);
            GetDlgItem(IDC_CHK_AB)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_BTN_WB)->ShowWindow(SW_HIDE);
        }
        else
        {
            if (attrCapa.nValMax > 1)
            {
                GetDlgItem(IDC_BTN_WB)->ShowWindow(SW_HIDE);
                GetDlgItem(IDC_CHK_AB)->ShowWindow(SW_SHOW);
                GetDlgItem(IDC_CHK_AB)->EnableWindow(TRUE);
            }
            else
            {
                GetDlgItem(IDC_CHK_AB)->ShowWindow(SW_HIDE);
                GetDlgItem(IDC_BTN_WB)->ShowWindow(SW_SHOW);
                GetDlgItem(IDC_BTN_WB)->EnableWindow(TRUE);
            }
        }

        // 获取黑平衡
        attrCapa.idCapa = TUIDC_BLACKBALANCE;
        if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
        {
            GetDlgItem(IDC_BTN_BB)->EnableWindow(FALSE);
            GetDlgItem(IDC_BTN_BB)->ShowWindow(SW_HIDE);
        }
        else
        {
            GetDlgItem(IDC_BTN_BB)->EnableWindow(TRUE);
            GetDlgItem(IDC_BTN_BB)->ShowWindow(SW_SHOW);
        }

		// 获取移位范围
		attrCapa.idCapa = TUIDC_SHIFT;
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_bSatRange = FALSE;
			m_uiShiftMin = (UINT)attrCapa.nValMin;
			m_uiShiftMax = (UINT)attrCapa.nValMax;
			m_sldShift.SetRange((int)attrCapa.nValMin, (int)attrCapa.nValMax);

			GetDlgItem(IDC_STA_SHIFT)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_SLD_SHIFT)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_EDT_SHIFT)->ShowWindow(SW_SHOW);
		}
		else
		{
			GetDlgItem(IDC_STA_SHIFT)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_SLD_SHIFT)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDT_SHIFT)->ShowWindow(SW_HIDE);
		}

        // 获取饱和度范围
        attrProp.idProp = TUIDP_SATURATION;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_bSatRange = FALSE;
            m_sldSat.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);

            GetDlgItem(IDC_STA_SAT)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_SAT)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_SAT)->EnableWindow(TRUE);

            GetDlgItem(IDC_STA_SAT)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_SLD_SAT)->ShowWindow(SW_SHOW);
            GetDlgItem(IDC_EDT_SAT)->ShowWindow(SW_SHOW);
        }
        else
        {
            GetDlgItem(IDC_STA_SAT)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_SAT)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_SAT)->EnableWindow(FALSE);

            GetDlgItem(IDC_STA_SAT)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_SLD_SAT)->ShowWindow(SW_HIDE);
            GetDlgItem(IDC_EDT_SAT)->ShowWindow(SW_HIDE);
        }

		// 获取色调范围
		attrProp.idProp = TUIDP_HUE;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			m_bHueRange = FALSE;
			m_sldHue.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);

			GetDlgItem(IDC_STA_HUE)->EnableWindow(TRUE);
			GetDlgItem(IDC_SLD_HUE)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDT_HUE)->EnableWindow(TRUE);

			GetDlgItem(IDC_STA_HUE)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_SLD_HUE)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_EDT_HUE)->ShowWindow(SW_SHOW);
		}
		else
		{
			GetDlgItem(IDC_STA_HUE)->EnableWindow(FALSE);
			GetDlgItem(IDC_SLD_HUE)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDT_HUE)->EnableWindow(FALSE);

			GetDlgItem(IDC_STA_HUE)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_SLD_HUE)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDT_HUE)->ShowWindow(SW_HIDE);
		}

		// 获取亮度范围
		attrProp.idProp = TUIDP_LIGHT;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			m_bLightRange = FALSE;
			m_sldLight.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);

			GetDlgItem(IDC_STA_LIGHT)->EnableWindow(TRUE);
			GetDlgItem(IDC_SLD_LIGHT)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDT_LIGHT)->EnableWindow(TRUE);

			GetDlgItem(IDC_STA_LIGHT)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_SLD_LIGHT)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_EDT_LIGHT)->ShowWindow(SW_SHOW);
		}
		else
		{
			GetDlgItem(IDC_STA_LIGHT)->EnableWindow(FALSE);
			GetDlgItem(IDC_SLD_LIGHT)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDT_LIGHT)->EnableWindow(FALSE);

			GetDlgItem(IDC_STA_LIGHT)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_SLD_LIGHT)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDT_LIGHT)->ShowWindow(SW_HIDE);
		}

        // 获取DPC范围
		attrProp.idProp = TUIDP_NOISELEVEL;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
			m_nMaxNoise  = (int)(attrProp.dbValMax);
            GetDlgItem(IDC_GROUP_DPC)->EnableWindow(TRUE);
            if (m_nMaxNoise > 4)
            {
				GetDlgItem(IDC_CHK_DPC_OFF)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_LOW)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_MED)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_HIGH)->ShowWindow(SW_HIDE);
            }
			else
			{
				GetDlgItem(IDC_SLD_DPC)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_EDT_DPC)->ShowWindow(SW_HIDE);
			}
        }
		else
        {
            GetDlgItem(IDC_GROUP_DPC)->EnableWindow(FALSE);

            GetDlgItem(IDC_CHK_DPC_OFF)->EnableWindow(FALSE);
            GetDlgItem(IDC_CHK_DPC_LOW)->EnableWindow(FALSE);
            GetDlgItem(IDC_CHK_DPC_MED)->EnableWindow(FALSE);
            GetDlgItem(IDC_CHK_DPC_HIGH)->EnableWindow(FALSE);
        }

		attrProp.idProp = TUIDP_DPCLEVEL;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			m_nMaxDpc =  (int)attrProp.dbValMax;
			m_bDpcRange = FALSE;
			m_sldDpc.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            if (m_nMaxDpc > 4 || m_nMaxNoise == 0)
            {
				GetDlgItem(IDC_GROUP_DPC)->EnableWindow(TRUE);
				GetDlgItem(IDC_CHK_DPC_OFF)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_LOW)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_MED)->ShowWindow(SW_HIDE);
				GetDlgItem(IDC_CHK_DPC_HIGH)->ShowWindow(SW_HIDE);
            }
		}
		else
		{
			GetDlgItem(IDC_SLD_DPC)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_EDT_DPC)->ShowWindow(SW_HIDE);
		}

		// 获取温度范围
        attrProp.idProp = TUIDP_TEMPERATURE;
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
        {
            m_nMidTemp = (int)(attrProp.dbValMax / 2);
            m_sldCool.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
            m_sldCool.SetPos(m_nMidTemp);

            CString szTemp = _T("0 ℃");
            GetDlgItem(IDC_EDT_COOL)->SetWindowText(szTemp);

			if (DHYANA_400DC_PID == m_ccmode->m_nPID)
			{
				 TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_TEMPERATURE, m_nMidTemp);
			}
        }
        else
        {
            CString szTemp = _T("0 ℃");
            GetDlgItem(IDC_EDT_COOL)->SetWindowText(szTemp);

            m_sldCool.EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_COOL)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_COOL)->EnableWindow(FALSE);

            GetDlgItem(IDC_STA_TEMP)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_CURTMP)->EnableWindow(FALSE);
        }

        // 获取风扇档位范围
        attrCapa.idCapa = TUIDC_FAN_GEAR;
        if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
        {
            CString szFan;
            int nCnt = attrCapa.nValMax - attrCapa.nValMin + 1;
            
            for (int i=0; i<nCnt; ++i)
            {
                szFan.Format(_T("Fan %d"), (i+1));               
                m_cmbFan.InsertString(i, szFan);
            }

            m_cmbFan.SetCurSel(0);
        } 
        else
        {
            m_cmbFan.EnableWindow(FALSE);
        }
/*
		// 获取水平镜像
		attrCapa.idCapa = TUIDC_HORIZONTAL;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_chkHFlip.EnableWindow(FALSE);
		}
		else
		{
			m_chkHFlip.EnableWindow(TRUE);
		}

		// 获取垂直镜像
		attrCapa.idCapa = TUIDC_VERTICAL;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_chkVFlip.EnableWindow(FALSE);
		}
		else
		{
			m_chkVFlip.EnableWindow(TRUE);
		}

		// 获取右旋转90度
		attrCapa.idCapa = TUIDC_ROTATE_R90;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_radRotR90.EnableWindow(FALSE);

			m_radRotR90.ShowWindow(SW_HIDE);


//			m_chkRotR90.EnableWindow(FALSE);

//			m_chkRotR90.ShowWindow(SW_HIDE);
		}
		else
		{

			m_radRotR90.EnableWindow(TRUE);

			m_radRotR90.ShowWindow(SW_SHOW);

//			m_chkRotR90.EnableWindow(TRUE);

//			m_chkRotR90.ShowWindow(SW_SHOW);
		}

		// 获取左旋转90度
		attrCapa.idCapa = TUIDC_ROTATE_L90;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_radRotL90.EnableWindow(FALSE);

			m_radRotL90.ShowWindow(SW_HIDE);

// 			m_chkRotL90.EnableWindow(FALSE);
// 
// 			m_chkRotL90.ShowWindow(SW_HIDE);
		}
		else
		{
			m_radRotL90.EnableWindow(TRUE);

			m_radRotL90.ShowWindow(SW_SHOW);

// 			m_chkRotL90.EnableWindow(TRUE);
// 
// 			m_chkRotL90.ShowWindow(SW_SHOW);
		}

		// 获取负片
		attrCapa.idCapa = TUIDC_NEGATIVE;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_chkNegative.EnableWindow(FALSE);

			m_chkNegative.ShowWindow(SW_HIDE);
		}
		else
		{
			m_chkNegative.EnableWindow(TRUE);

			m_chkNegative.ShowWindow(SW_SHOW);
		}

		// 获取HDR
		attrCapa.idCapa = TUIDC_HDR;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_chkHDR.EnableWindow(FALSE);

			m_chkHDR.ShowWindow(SW_HIDE);
		}
		else
		{
			m_chkHDR.EnableWindow(TRUE);

			m_chkHDR.ShowWindow(SW_SHOW);
		}

		// 获取消频闪
		attrCapa.idCapa = TUIDC_ENABLEPOWEEFREQUENCY;
		if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
		{
			m_radDC.EnableWindow(FALSE);
			m_rad50.EnableWindow(FALSE);			
			m_rad60.EnableWindow(FALSE);

			m_radDC.ShowWindow(SW_HIDE);
			m_rad50.ShowWindow(SW_HIDE);
			m_rad60.ShowWindow(SW_HIDE);
		}
		else
		{
			m_radDC.EnableWindow(TRUE);
			m_rad50.EnableWindow(TRUE);			
			m_rad60.EnableWindow(TRUE);

			m_radDC.ShowWindow(SW_SHOW);
			m_rad50.ShowWindow(SW_SHOW);
			m_rad60.ShowWindow(SW_SHOW);
		}
*/
	}
//	SetTimer(IDT_GET_TEMPERATURE, IDT_SPC_TEMPERATURE, NULL);
}

void  MoreParameters::RefreshValue()                              // 初始化值
{
	if (NULL != m_opCam.hIdxTUCam)
    {
		// Set value
		int     nVal  = 0;
        double  dbVal = 0;
		CString szText= _T("");

        // 获取风扇档位
        if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_FAN_GEAR, &nVal))
        {
            m_cmbFan.SetCurSel(nVal);
        }

		// 获取当前自动色阶状态
        if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, &nVal))
        {           
            // 左自动色阶
            if (nVal & 0x01)
            {
                m_chkATLeft.SetCheck(1);

                GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(FALSE);
                GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(FALSE);

                 SetTimer(IDT_GET_AUTO_LFTLEVEL, IDT_SPC_AUTO_LFTLEVEL, NULL);
            }
            else
            {
                m_chkATLeft.SetCheck(0);

                GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(TRUE);
                GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(TRUE);
                GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(TRUE);

                KillTimer(IDT_GET_AUTO_LFTLEVEL);
            }

            // 右自动色阶
            if (nVal & 0x02)
            {
                m_chkATRight.SetCheck(1);

                GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(FALSE);
                GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(FALSE);

                SetTimer(IDT_GET_AUTO_RGTLEVEL, IDT_SPC_AUTO_RGTLEVEL, NULL);
            }
            else
            {
                m_chkATRight.SetCheck(0);

                GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(TRUE);
                GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(TRUE);
                GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(TRUE);

                KillTimer(IDT_GET_AUTO_RGTLEVEL);
            }
        }
       
        // 获取当前左色阶值
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, &dbVal))
        {    
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);    

            m_sldLLevel.SetPos(nVal);
        }

        // 获取当前右色阶值
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);  

            m_sldRLevel.SetPos(nVal);
        }

        // 获取当前伽玛值
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.2f"), nVal / 100.0f);
            GetDlgItem(IDC_EDT_GAMMA)->SetWindowText(szText);  

            m_sldGamma.SetPos(nVal);
        }

        // 获取当前对比度值
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CONTRAST, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_CONTRAST)->SetWindowText(szText);  

            m_sldContrast.SetPos(nVal);
        }

        // 获取当前锐化值
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_SHARPNESS, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_SHARP)->SetWindowText(szText);  

            m_sldSharp.SetPos(nVal);
        }

		// 获取当前OFFSET值
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_BLACKLEVEL, &dbVal))
		{  
			nVal = (int)dbVal;
			szText.Format(_T("%d"), nVal);
			GetDlgItem(IDC_EDT_OFFSET)->SetWindowText(szText);  

			m_sldOffset.SetPos(nVal);
		}

        // 获取白平衡状态
        if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ATWBALANCE, &nVal))
        {
            if (nVal > 1)
            {
                m_chkWB.SetCheck(1);

                GetDlgItem(IDC_SLD_RCHN)->EnableWindow(FALSE); 
                GetDlgItem(IDC_SLD_GCHN)->EnableWindow(FALSE); 
                GetDlgItem(IDC_SLD_BCHN)->EnableWindow(FALSE); 

                GetDlgItem(IDC_STA_RCHN)->EnableWindow(FALSE);
                GetDlgItem(IDC_STA_GCHN)->EnableWindow(FALSE);
                GetDlgItem(IDC_STA_BCHN)->EnableWindow(FALSE);

                GetDlgItem(IDC_EDT_RCHN)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_GCHN)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_BCHN)->EnableWindow(FALSE);

                GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(FALSE);
                GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(FALSE);

                GetDlgItem(IDC_BTN_BB)->EnableWindow(FALSE);
            }
            else
            {
                m_chkWB.SetCheck(0);

                GetDlgItem(IDC_SLD_RCHN)->EnableWindow(TRUE); 
                GetDlgItem(IDC_SLD_GCHN)->EnableWindow(TRUE); 
                GetDlgItem(IDC_SLD_BCHN)->EnableWindow(TRUE); 

                GetDlgItem(IDC_STA_RCHN)->EnableWindow(TRUE);
                GetDlgItem(IDC_STA_GCHN)->EnableWindow(TRUE);
                GetDlgItem(IDC_STA_BCHN)->EnableWindow(TRUE);

                GetDlgItem(IDC_EDT_RCHN)->EnableWindow(TRUE);
                GetDlgItem(IDC_EDT_GCHN)->EnableWindow(TRUE);
                GetDlgItem(IDC_EDT_BCHN)->EnableWindow(TRUE);

                // 获取当前色温
                if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CLRTEMPERATURE, &dbVal))
                {  
                    nVal = (int)dbVal;

					char sz[32] = {0};
					TUCAM_VALUE_TEXT valText;
					valText.nID = TUIDP_CLRTEMPERATURE;
					valText.dbValue = nVal;
					valText.nTextSize = 32;
					valText.pText = sz;

					TUCAM_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);    

     				GetDlgItem(IDC_EDT_CLRTEMP)->SetWindowText(valText.pText);

                    m_sldClrTemp.SetPos(nVal);

                    GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(TRUE);
                    GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(TRUE);
                    GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(TRUE);

                }
                else
                {
                    GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(FALSE);
                    GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(FALSE);
                    GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(FALSE);
                }

                TUCAM_CAPA_ATTR attrCapa;
                attrCapa.idCapa = TUIDC_BLACKBALANCE;
                if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
                {
                    GetDlgItem(IDC_BTN_BB)->EnableWindow(TRUE);
                }
                else
                {
                    GetDlgItem(IDC_BTN_BB)->EnableWindow(FALSE);
                }
            }
        }

		// 获取当前移位值
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_SHIFT, &nVal))
		{  
			int nCnt = m_uiShiftMax - m_uiShiftMin + 1;
			szText.Format(_T("%d~%d"), (6 + nCnt - nVal), (m_uiShiftMax - nVal));
			GetDlgItem(IDC_EDT_SHIFT)->SetWindowText(szText);  

			m_bShiftRange = FALSE;
			m_sldShift.SetPos(nVal);
			m_bShiftRange = TRUE; 
		}

        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);  

            m_sldRGain.SetPos(nVal);
        }

        // 获取当前Green通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 2))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);  

            m_sldGGain.SetPos(nVal);
        }

        // 获取当前Blue通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);  

            m_sldBGain.SetPos(nVal);
        }

        // 获取当前饱和度
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_SATURATION, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_SAT)->SetWindowText(szText);  

            m_sldSat.SetPos(nVal);
        }

		// 获取当前色调
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_HUE, &dbVal))
		{  
			nVal = (int)dbVal;
			szText.Format(_T("%d"), nVal - 180);
			GetDlgItem(IDC_EDT_HUE)->SetWindowText(szText);  

			m_sldHue.SetPos(nVal);
		}

		// 获取当前亮度
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_LIGHT, &dbVal))
		{  
			nVal = (int)dbVal;
			szText.Format(_T("%d"), nVal);
			GetDlgItem(IDC_EDT_LIGHT)->SetWindowText(szText);  

			m_sldLight.SetPos(nVal);
		}

		// 获取降噪值
		if(m_nMaxDpc > 4 || m_nMaxNoise == 0)
		{
			if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_DPCLEVEL, &dbVal))
			{  
				nVal = (int)dbVal;
				szText.Format(_T("%d"), nVal);
				GetDlgItem(IDC_EDT_DPC)->SetWindowText(szText);  

				m_sldDpc.SetPos(nVal);
			}
		}
		else
		{
			if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, &dbVal))
			{  
				nVal = (int)dbVal;

				switch (nVal)
				{
				case 1:
					{
						m_chkDPCOff.SetCheck(FALSE);
						m_chkDPCLow.SetCheck(TRUE);
						m_chkDPCMed.SetCheck(FALSE);
						m_chkDPCHigh.SetCheck(FALSE);
					}
					break;
				case 2:
					{
						m_chkDPCOff.SetCheck(FALSE);
						m_chkDPCLow.SetCheck(FALSE);
						m_chkDPCMed.SetCheck(TRUE);
						m_chkDPCHigh.SetCheck(FALSE);
					}
					break;
				case 3:
					{
						m_chkDPCOff.SetCheck(FALSE);
						m_chkDPCLow.SetCheck(FALSE);
						m_chkDPCMed.SetCheck(FALSE);
						m_chkDPCHigh.SetCheck(TRUE);
					}
					break;
				case 0:
				default:
					{
						m_chkDPCOff.SetCheck(TRUE);
						m_chkDPCLow.SetCheck(FALSE);
						m_chkDPCMed.SetCheck(FALSE);
						m_chkDPCHigh.SetCheck(FALSE);
					}
					break;
				}
			}
		}

		// 获取当前水平镜像状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_HORIZONTAL, &nVal))
		{
			m_chkHFlip.SetCheck(nVal ? TRUE : FALSE);
		}

		// 获取当前垂直镜像状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_VERTICAL, &nVal))
		{
			m_chkVFlip.SetCheck(nVal ? TRUE : FALSE);
            m_ccmode->m_isVertically = m_chkVFlip.GetCheck();
			OnVerticallyInverse();
		}

		// 获取当前右旋转90度状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_R90, &nVal))
		{
//			m_chkRotR90.SetCheck(nVal ? TRUE : FALSE);
			m_radRotR90.SetCheck(nVal ? TRUE : FALSE);
			m_bRotate = TRUE;
		}

		// 获取当前左旋转90度状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_L90, &nVal))
		{
//			m_chkRotL90.SetCheck(nVal ? TRUE : FALSE);
			m_radRotL90.SetCheck(nVal ? TRUE : FALSE);
		}

		// 获取当前负片状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_NEGATIVE, &nVal))
		{
			m_chkNegative.SetCheck(nVal ? TRUE : FALSE);
		}

		// 获取当前HDR状态
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_HDR, &nVal))
		{
			m_chkHDR.SetCheck(nVal ? TRUE : FALSE);
		}

		// 获取消频闪
		if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ENABLEPOWEEFREQUENCY, &nVal))
		{		
			if (0 == nVal)
			{
				m_radDC.SetCheck(TRUE);
				m_rad50.SetCheck(FALSE);
				m_rad60.SetCheck(FALSE);
			}
			else
			{
				m_radDC.SetCheck(FALSE);
				if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_POWEEFREQUENCY, &dbVal))
				{	
					if (0x32 == (int)dbVal)
					{
						m_rad50.SetCheck(TRUE);
						m_rad60.SetCheck(FALSE);
					}

					if (0x3C == (int)dbVal)
					{
						m_rad50.SetCheck(FALSE);
						m_rad60.SetCheck(TRUE);
					}
				}
			}
		}
	}
}

void MoreParameters::RefreshOpen(TUCAM_OPEN &opCam)             // 刷新
{
	m_opCam  = opCam;
}

void MoreParameters::RefreshBtn()
{
	int nVal = 0;

	// 获取当前自动色阶状态
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, &nVal))
	{           
		// 左自动色阶
		if (nVal & 0x01)
		{
			GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(FALSE);
			GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(FALSE);
		}
		else
		{
			GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(TRUE);
			GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(TRUE);
		}

		// 右自动色阶
		if (nVal & 0x02)
		{
			GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(FALSE);
			GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(FALSE);
			GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(FALSE);
		}
		else
		{
			GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(TRUE);
			GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(TRUE);
			GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(TRUE);
		}
	}
}

void MoreParameters::RefreshLevelRange()
{
	TUCAM_PROP_ATTR  attrProp;
    // 获取色阶范围
    attrProp.nIdxChn= 0;                    // 使用默认通道
    attrProp.idProp = TUIDP_LFTLEVELS;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        m_sldLLevel.SetPos(m_sldLLevel.GetRangeMin());

        m_sldLLevel.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
        m_sldLLevel.SetPos((int)attrProp.dbValMin);
    }

    attrProp.idProp = TUIDP_RGTLEVELS;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        m_sldRLevel.SetPos(m_sldRLevel.GetRangeMax());

        m_bRLvlRange = TRUE/*FALSE*/;
        m_sldRLevel.SetRange((int)attrProp.dbValMin, (int)attrProp.dbValMax);
        m_sldRLevel.SetPos((int)attrProp.dbValMax);
	}

	int     nVal  = 0;
    double  dbVal = 0;
	CString szText= _T("");
	// 获取当前左色阶值
	if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, &dbVal))
	{    
		if (TUCAMRET_SUCCESS == TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, dbVal)) 
		{
			nVal = (int)dbVal;
			szText.Format(_T("%d"), nVal);
			GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);    

			m_sldLLevel.SetPos(nVal);
		}
	}

	// 获取当前右色阶值
	if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, &dbVal))
	{  
		if (TUCAMRET_SUCCESS == TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, dbVal)) 
		{
			nVal = (int)dbVal;
			szText.Format(_T("%d"), nVal);
			GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);  

			m_sldRLevel.SetPos(nVal);
		}
	}
}

void MoreParameters::UpdataColorTemperature()
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.idProp = TUIDP_CLRTEMPERATURE;
    attrProp.nIdxChn= 0;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        int i = 0;
        int nKr = 0;
        int nKb = 0;
        int nDa = 0;
        int nIdx = 0;
        int nMin = (int)attrProp.dbValMin;
        int nMax = (int)attrProp.dbValMax + 1;
        int nData[131] = {0}; 

        int nR  = 0;
        int nB  = 0;

        double dbVal = 0.0f;

        TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1);
        nR = (int)dbVal;

        TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3);
        nB = (int)dbVal;

		if (DHYANA_400DC_PID == m_ccmode->m_nPID)
		{
			nDa = abs(nR - arr400DCTemp[0][1]) + abs(nB - arr400DCTemp[0][2]);
		}
		else
		{
			nDa = abs(nR - arrTemp[0][1]) + abs(nB - arrTemp[0][2]);
		}

        for (i=nMin; i<nMax; ++i)
        {
			if (DHYANA_400DC_PID == m_ccmode->m_nPID)
			{
				nKr = nR - arr400DCTemp[i][1];
				nKb = nB - arr400DCTemp[i][2];
			}
			else
			{
				nKr = nR - arrTemp[i][1];
				nKb = nB - arrTemp[i][2];
			}

            nData[i] = abs(nKr) + abs(nKb);

            if (nDa > nData[i])
            {
                nDa = nData[i];
                nIdx= i;
            }
        }

		char sz[32] = {0};
		TUCAM_VALUE_TEXT valText;
		valText.nID = TUIDP_CLRTEMPERATURE;
		valText.dbValue = nIdx;
		valText.nTextSize = 32;
		valText.pText = sz;

		TUCAM_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);    

		GetDlgItem(IDC_EDT_CLRTEMP)->SetWindowText(valText.pText);

        m_bClrTempRange = FALSE;
        m_sldClrTemp.SetPos(nIdx);
    }
}

void MoreParameters::OnTimer(UINT_PTR nIDEvent)
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值

    if (IDT_GET_TEMPERATURE == nIDEvent) 
    {
        double dblVal = 1.0f;

        if (NULL != m_opCam.hIdxTUCam)
        {
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_TEMPERATURE, &dblVal))
            {
                CString sz;
                sz.Format(_T("%.2f ℃"), dblVal);
                GetDlgItem(IDC_STA_TEMP)->SetWindowText(sz);
            }
        }
    }
    else if (IDT_GET_WHITE_BALANCE == nIDEvent)
    {
        //KillTimer(IDT_GET_WHITE_BALANCE);

        int nVal = 0;
        double dbVal = 1.0f;
        CString szText;
        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);  

            m_sldRGain.SetPos(nVal);
        }
        
        // 获取当前Green通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 2))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);  

            m_sldGGain.SetPos(nVal);
        }

        // 获取当前Blue通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);  

            m_sldBGain.SetPos(nVal);
        }
    }
    else if (IDT_GET_AUTO_RGTLEVEL == nIDEvent)
    {
        int nVal = 0;
        double dbVal = 1.0f;
        CString szText;
        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);  

            m_sldRLevel.SetPos(nVal);
        } 
    }
    else if (IDT_GET_AUTO_LFTLEVEL == nIDEvent)
    {
        int nVal = 0;
        double dbVal = 1.0f;
        CString szText;
        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, &dbVal))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%d"), nVal);
            GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);  

            m_sldLLevel.SetPos(nVal);
        } 
    }
   
    CDialog::OnTimer(nIDEvent);
}

BOOL MoreParameters::PreTranslateMessage(MSG* pMsg)
{
	if ((pMsg->wParam == VK_ESCAPE) /*||(pMsg->message == WM_MOUSEWHEEL)*/)
	{
		return TRUE;
	}
	if (pMsg->wParam == VK_RETURN)
	{
		UpdateData();
		switch (GetFocus()->GetDlgCtrlID())
		{
		case IDC_EDT_LLEVEL:
			m_sldLLevel.SetPos(leftLevelValue);
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, leftLevelValue);
			break;
		case IDC_EDT_RLEVEL:
			m_sldRLevel.SetPos(rightLevelValue); 
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, rightLevelValue);
			break;
		case IDC_EDT_GAMMA:
			m_sldGamma.SetPos(gammaValue * 100); 
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, gammaValue * 100);
			break;
		case IDC_EDT_CONTRAST:
			m_sldContrast.SetPos(contrastValue); 
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CONTRAST, contrastValue);
			break;
		case IDC_EDT_SHARP:
			m_sldSharp.SetPos(sharpnessValue);
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_SHARPNESS, sharpnessValue);
			break;
		case IDC_EDT_OFFSET:
			m_sldOffset.SetPos(offsetValue);
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_BLACKLEVEL, offsetValue);
			break;
		default:
			break;
		}
		return TRUE;
	}

	if (TranslateAccelerator(m_hWnd, m_ccmode->hAccKey, pMsg))
	{
		return TRUE;
	}

    return CDialog::PreTranslateMessage(pMsg);
}

/*
void MoreParameters::OnBnClickedChkAutolevel()
{
	// TODO: Add your control notification handler code here
	if (NULL != m_opCam.hIdxTUCam)
    {
        if (m_chkATLevels.GetCheck())
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, 3);

            GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(FALSE);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, 0);

            GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(TRUE);


            int nVal = 0;
            double dbVal = 1.0f;
            CString szText;

            // 获取当前左色阶值
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, &dbVal))
            {    
                nVal = (int)dbVal;
                szText.Format(_T("%d"), nVal);
                GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);    

                m_sldLLevel.SetPos(nVal);
            }

            // 获取当前右色阶值
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, &dbVal))
            {  
                nVal = (int)dbVal;
                szText.Format(_T("%d"), nVal);
                GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);  

                m_sldRLevel.SetPos(nVal);
            }
        }
    }
}
*/

void MoreParameters::OnNMCustomdrawSldLlevel(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: Add your control notification handler code here
	if (NULL != m_sldLLevel.GetSafeHwnd() && NULL != m_sldRLevel.GetSafeHwnd())
    {
        int nLLevel = m_sldLLevel.GetPos();
        int nRLevel = m_sldRLevel.GetPos();

        if (nLLevel >= nRLevel)
        {
            nRLevel = nLLevel + 1;
            m_sldRLevel.SetPos(nRLevel);

            CString szText = _T("");
            szText.Format(_T("%d"), nRLevel);
            GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);
        }
        // 设置左色阶值
        if (NULL != m_opCam.hIdxTUCam)
        {
            if (TUCAMRET_SUCCESS == TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, (1.0f * m_sldLLevel.GetPos()))) 
            {
                CString szText = _T("");
                szText.Format(_T("%d"), m_sldLLevel.GetPos());
                GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);
            }
        }
    }
	*pResult = 0;
}


void MoreParameters::OnBnClickedChkAtl()
{
	// TODO: Add your control notification handler code here
	if (NULL != m_opCam.hIdxTUCam)
    {
        int nLVal = m_chkATLeft.GetCheck() ? 1 : 0;
        int nRVal = m_chkATRight.GetCheck() ? 1 : 0;
        int nVal  = (nRVal << 1) | nLVal;

        if (0 != nVal)
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HISTC, 1);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HISTC, 0);
        }

        if (m_chkATLeft.GetCheck())
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, nVal);

            GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(FALSE);

            SetTimer(IDT_GET_AUTO_LFTLEVEL, IDT_SPC_AUTO_LFTLEVEL, NULL);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, nVal);

            GetDlgItem(IDC_STA_LLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_LLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_LLEVEL)->EnableWindow(TRUE);

            KillTimer(IDT_GET_AUTO_LFTLEVEL);

            int nVal = 0;
            double dbVal = 1.0f;
            CString szText;

            // 获取当前左色阶值
            TUCAM_PROP_ATTR attrProp;
            attrProp.nIdxChn= 0;                
            attrProp.idProp = TUIDP_LFTLEVELS;
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
            {
                TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, attrProp.dbValDft);

                nVal = (int)attrProp.dbValDft;
                szText.Format(_T("%d"), nVal);
                GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);    

                m_sldLLevel.SetPos(nVal);
            }
        }
    }
}

void MoreParameters::OnNMCustomdrawSldRlevel(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: Add your control notification handler code here
	if (!m_bRLvlRange)
    {
        m_bRLvlRange = TRUE;
        return;
    }

    if (NULL != m_sldLLevel.GetSafeHwnd() && NULL != m_sldRLevel.GetSafeHwnd())
    {
        int nLLevel = m_sldLLevel.GetPos();
        int nRLevel = m_sldRLevel.GetPos();

        if (nLLevel >= nRLevel)
        {
            nLLevel = nRLevel-1;
            nLLevel = nLLevel < 0 ?  0 : nLLevel;
            m_sldLLevel.SetPos(nLLevel);

            CString szText = _T("");
            szText.Format(_T("%d"), nLLevel);
            GetDlgItem(IDC_EDT_LLEVEL)->SetWindowText(szText);
        }

        // 设置右色阶值
        if (NULL != m_opCam.hIdxTUCam)
        {
            if (TUCAMRET_SUCCESS == TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, (1.0f * m_sldRLevel.GetPos()))) 
            {
                CString szText = _T("");
                szText.Format(_T("%d"), m_sldRLevel.GetPos());
                GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);
            }
        }
    }
	*pResult = 0;
}


void MoreParameters::OnBnClickedChkAtr()
{
	// TODO: Add your control notification handler code here
	if (NULL != m_opCam.hIdxTUCam)
    {
        int nLVal = m_chkATLeft.GetCheck() ? 1 : 0;
        int nRVal = m_chkATRight.GetCheck() ? 1 : 0;
        int nVal  = (nRVal << 1) | nLVal;

        if (0 != nVal)
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HISTC, 1);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HISTC, 0);
        }

        if (m_chkATRight.GetCheck())
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, nVal);

            SetTimer(IDT_GET_AUTO_RGTLEVEL, IDT_SPC_AUTO_RGTLEVEL, NULL);

            GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(FALSE);
        }
        else
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, nVal);

            GetDlgItem(IDC_STA_RLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_SLD_RLEVEL)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_RLEVEL)->EnableWindow(TRUE);

            KillTimer(IDT_GET_AUTO_RGTLEVEL);

            int nVal = 0;
            double dbVal = 1.0f;
            CString szText;

            // 获取当前右色阶值
            TUCAM_PROP_ATTR attrProp;
            attrProp.nIdxChn= 0;                
            attrProp.idProp = TUIDP_RGTLEVELS;
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
            {
                TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, attrProp.dbValDft);

                nVal = (int)attrProp.dbValDft;
                szText.Format(_T("%d"), nVal);
                GetDlgItem(IDC_EDT_RLEVEL)->SetWindowText(szText);    

                m_sldRLevel.SetPos(nVal);
            }
        }
    }
}


void MoreParameters::OnNMCustomdrawSldCool(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: Add your control notification handler code here
	if (NULL != m_opCam.hIdxTUCam && m_sldCool.IsWindowEnabled())
    {
        CString szTemp;
        int nVal = m_sldCool.GetPos();
        szTemp.Format(_T("%d ℃"), (nVal - m_nMidTemp));
        GetDlgItem(IDC_EDT_COOL)->SetWindowText(szTemp);

        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_TEMPERATURE, nVal);
    }
	*pResult = 0;
}


void MoreParameters::OnCbnSelchangeComCurtemp()
{
	// TODO: Add your control notification handler code here
	if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_FAN_GEAR, m_cmbFan.GetCurSel());
    }
}


void MoreParameters::OnBnClickedBtnDefault()
{
	// TODO: Add your control notification handler code here
    char szRes[64] = {0};
    TUCAM_CAPA_ATTR  attrCapa;
    TUCAM_PROP_ATTR  attrProp;

	BOOL bWaitting = m_ccmode->m_bWaitting;
	int i = m_ccmode->m_nCamIndex;

	if (m_ccmode->m_vecSaving[i])
	{
		return;
	}

	if (m_ccmode->m_bWaitting && m_bRotate)
	{
		m_ccmode->StopWaitForFrame();   // 停止取图
	}

    // 获取自动色阶
    attrCapa.idCapa = TUIDC_ATLEVELS;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
    {
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATLEVELS, attrCapa.nValDft);
    }

    // 获取色阶范围
    // 使用默认通道
    attrProp.nIdxChn= 0;                
    attrProp.idProp = TUIDP_LFTLEVELS;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LFTLEVELS, attrProp.dbValDft);
    }

    attrProp.idProp = TUIDP_RGTLEVELS;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_RGTLEVELS, attrProp.dbValDft);
    }

    // 获取伽玛范围
    attrProp.idProp = TUIDP_GAMMA;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, attrProp.dbValDft);
    }

    // 获取对比度范围
    attrProp.idProp = TUIDP_CONTRAST;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CONTRAST, attrProp.dbValDft);
    }

    // 获取锐化范围
    attrProp.idProp = TUIDP_SHARPNESS;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_SHARPNESS, attrProp.dbValDft);
    }

	// 获取Offset范围
	attrProp.idProp = TUIDP_BLACKLEVEL;
	if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_BLACKLEVEL, attrProp.dbValDft);
	}

    // 获取色温范围
    attrProp.idProp = TUIDP_CLRTEMPERATURE;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CLRTEMPERATURE, attrProp.dbValDft);
    }

    // 获取色彩增益
    attrProp.idProp = TUIDP_CHNLGAIN;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, attrProp.dbValDft, 1);
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, attrProp.dbValDft, 2);
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, attrProp.dbValDft, 3);
    }

    // 获取自动白平衡
    attrCapa.idCapa = TUIDC_ATWBALANCE;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
    {
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATWBALANCE, attrCapa.nValDft);
    }

    // 获取饱和度范围
    attrProp.idProp = TUIDP_SATURATION;
    if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_SATURATION, attrProp.dbValDft);
    }

    // 获取DPC值
	if (m_nMaxDpc > 4 || m_nMaxNoise == 0)
	{
		attrProp.idProp = TUIDP_DPCLEVEL;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_DPCLEVEL, attrProp.dbValDft);
		}
	}
	else
	{
		attrProp.idProp = TUIDP_NOISELEVEL;
		if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
		{
			TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, attrProp.dbValDft);
		}

	}

	// 获取色调值
	attrProp.idProp = TUIDP_HUE;
	if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_HUE, attrProp.dbValDft);
	}

	// 获取亮度值
	attrProp.idProp = TUIDP_LIGHT;
	if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LIGHT, attrProp.dbValDft);
	}

	// 设置水平镜像
	attrCapa.idCapa = TUIDC_HORIZONTAL;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HORIZONTAL, attrCapa.nValDft);
	}

	// 设置垂直镜像
	attrCapa.idCapa = TUIDC_VERTICAL;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_VERTICAL, attrCapa.nValDft);
	}

	// 设置L90
	attrCapa.idCapa = TUIDC_ROTATE_L90;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_L90, attrCapa.nValDft);
	}

	// 设置R90
	attrCapa.idCapa = TUIDC_ROTATE_R90;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_R90, attrCapa.nValDft);
	}

	// 设置负片
	attrCapa.idCapa = TUIDC_NEGATIVE;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_NEGATIVE, attrCapa.nValDft);
	}

	// 设置HDR
	attrCapa.idCapa = TUIDC_HDR;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HDR, attrCapa.nValDft);
	}

	// 设置Shift
	attrCapa.idCapa = TUIDC_SHIFT;
	if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_SHIFT, attrCapa.nValDft);
	}

	// 设置DC
	TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLEPOWEEFREQUENCY, 0);

	RefreshValue();

    if (bWaitting && m_bRotate)
	{
		m_ccmode->StartWaitForFrame();   // 开始取图
	}

	if (m_bRotate)
	{
		((CSampleProDlg *)this->GetParent()->GetParent())->m_PicViewMode.GetDlgItem(IDC_STA_PIC)->Invalidate();
	}
}

void MoreParameters::OnNMCustomdrawSldContrast(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设对比度值，防止值被改变
    if (!m_bContrastRange)
    {
        m_bContrastRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CONTRAST, m_sldContrast.GetPos());               

        CString szText = _T("");
        szText.Format(_T("%d"), m_sldContrast.GetPos());
        GetDlgItem(IDC_EDT_CONTRAST)->SetWindowText(szText);
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldGamm(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设伽马值，防止值被改变
    if (!m_bGammaRange)
    {
        m_bGammaRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, m_sldGamma.GetPos());               

        CString szText = _T("");
        szText.Format(_T("%.2f"), m_sldGamma.GetPos() / 100.0f);
        GetDlgItem(IDC_EDT_GAMMA)->SetWindowText(szText);
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldSharp(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设对锐化值，防止值被改变
    if (!m_bSharpRange)
    {
        m_bSharpRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_SHARPNESS, m_sldSharp.GetPos());               

        CString szText = _T("");
        szText.Format(_T("%d"), m_sldSharp.GetPos());
        GetDlgItem(IDC_EDT_SHARP)->SetWindowText(szText);
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldRchn(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设置Red通道，防止值被改变
    if (!m_bRGainRange)
    {
        m_bRGainRange = TRUE;
        return;
    }
    
    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, (m_sldRGain.GetPos() * 1.0f), 1);               

        CString szText = _T("");
        szText.Format(_T("%.1f"), m_sldRGain.GetPos() / 2.0f);
        GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);

        UpdataColorTemperature();
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldGchn(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设置Green通道，防止值被改变
    if (!m_bGGainRange)
    {
        m_bGGainRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, (m_sldGGain.GetPos() * 1.0f), 2);               

        CString szText = _T("");
        szText.Format(_T("%.1f"), m_sldGGain.GetPos() / 2.0f);
        GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);

        UpdataColorTemperature();
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldBchn(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设置Blue通道，防止值被改变
    if (!m_bBGainRange)
    {
        m_bBGainRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, (m_sldBGain.GetPos() * 1.0f), 3);               

        CString szText = _T("");
        szText.Format(_T("%.1f"), m_sldBGain.GetPos() / 2.0f);
        GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);

        UpdataColorTemperature();
    }


    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldSat(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设置饱和度，防止值被改变
    if (!m_bSatRange)
    {
        m_bSatRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_SATURATION, m_sldSat.GetPos());               

        CString szText = _T("");
        szText.Format(_T("%d"), m_sldSat.GetPos());
        GetDlgItem(IDC_EDT_SAT)->SetWindowText(szText);
    }

    *pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldClrtemp(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码

    // 设CMS值，防止值被改变
    if (!m_bClrTempRange)
    {
        m_bClrTempRange = TRUE;
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CLRTEMPERATURE, m_sldClrTemp.GetPos());               


		char sz[32] = {0};
		TUCAM_VALUE_TEXT valText;
		valText.nID = TUIDP_CLRTEMPERATURE;
		valText.dbValue = m_sldClrTemp.GetPos();
		valText.nTextSize = 32;
		valText.pText = sz;

		TUCAM_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);    

        CString szText = _T("");
        GetDlgItem(IDC_EDT_CLRTEMP)->SetWindowText(valText.pText);


        int nVal = 0;
        double dbVal = 1.0f;
        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);  

			m_bRGainRange = FALSE;
            m_sldRGain.SetPos(nVal);
        }

        // 获取当前Green通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 2))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);  

			m_bGGainRange = FALSE;
            m_sldGGain.SetPos(nVal);
        }

        // 获取当前Blue通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);  

			m_bBGainRange = FALSE;
            m_sldBGain.SetPos(nVal);
        }
    }


    *pResult = 0;
}

void MoreParameters::OnBnClickedBtnWb()
{
    // TODO: 在此添加控件通知处理程序代码

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATWBALANCE, 1);

        SetTimer(IDT_GET_WHITE_BALANCE, IDT_SPC_WHITE_BALANCE, NULL);
    }
}

void MoreParameters::OnBnClickedChkAb()
{
    // TODO: 在此添加控件通知处理程序代码
    if (NULL != m_opCam.hIdxTUCam)
    {
        if (m_chkWB.GetCheck())
        {
            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATWBALANCE, 2);  

			CString szText;
			//TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, 210);
			//szText.Format(_T("%.2f"), 2.1);
			//GetDlgItem(IDC_EDT_GAMMA)->SetWindowText(szText);  

			//m_bGammaRange = FALSE;
			//m_sldGamma.SetPos(210);

            GetDlgItem(IDC_SLD_RCHN)->EnableWindow(FALSE); 
            GetDlgItem(IDC_SLD_GCHN)->EnableWindow(FALSE); 
            GetDlgItem(IDC_SLD_BCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(FALSE);

            GetDlgItem(IDC_STA_RCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_GCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_BCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(FALSE);

            GetDlgItem(IDC_EDT_RCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_GCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_BCHN)->EnableWindow(FALSE);
            GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(FALSE);

            GetDlgItem(IDC_BTN_BB)->EnableWindow(FALSE);
        }
        else
        {

            TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ATWBALANCE, 0);

            int nVal = 0;
            double dbVal = 1.0f;
            CString szText;
            // 获取当前Red通道增益
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1))
            {  
				m_bRGainRange = FALSE;
                nVal = (int)dbVal;
                szText.Format(_T("%.1f"), nVal / 2.0f);
                GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);  

                m_sldRGain.SetPos(nVal);
				TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, dbVal, 1);
            }

            // 获取当前Green通道增益
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 2))
            {  
				m_bGGainRange = FALSE;
                nVal = (int)dbVal;
                szText.Format(_T("%.1f"), nVal / 2.0f);
                GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);  

                m_sldGGain.SetPos(nVal);
				TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, dbVal, 2);
            }

            // 获取当前Blue通道增益
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3))
            {  
				m_bBGainRange = FALSE;
                nVal = (int)dbVal;
                szText.Format(_T("%.1f"), nVal / 2.0f);
                GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);  

                m_sldBGain.SetPos(nVal);
				TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, dbVal, 3);
            }

            GetDlgItem(IDC_SLD_RCHN)->EnableWindow(TRUE); 
            GetDlgItem(IDC_SLD_GCHN)->EnableWindow(TRUE); 
            GetDlgItem(IDC_SLD_BCHN)->EnableWindow(TRUE); 

            GetDlgItem(IDC_STA_RCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_STA_GCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_STA_BCHN)->EnableWindow(TRUE);

            GetDlgItem(IDC_EDT_RCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_GCHN)->EnableWindow(TRUE);
            GetDlgItem(IDC_EDT_BCHN)->EnableWindow(TRUE);

            // 获取色温范围
            TUCAM_PROP_ATTR attrProp;
            attrProp.idProp = TUIDP_CLRTEMPERATURE;
            attrProp.nIdxChn= 0;
            if (TUCAMRET_SUCCESS == TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp))
            {
                m_bClrTempRange = FALSE;
                GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(TRUE);
                GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(TRUE);
                GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(TRUE);
            }
            else
            {
                m_bClrTempRange = FALSE;
                GetDlgItem(IDC_STA_CLRTEMP)->EnableWindow(FALSE);
                GetDlgItem(IDC_SLD_CLRTEMP)->EnableWindow(FALSE);
                GetDlgItem(IDC_EDT_CLRTEMP)->EnableWindow(FALSE);
            }

            TUCAM_CAPA_ATTR attrCapa;
            attrCapa.idCapa = TUIDC_BLACKBALANCE;
            if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
            {
                GetDlgItem(IDC_BTN_BB)->EnableWindow(TRUE);
            }
            else
            {
                GetDlgItem(IDC_BTN_BB)->EnableWindow(FALSE);
            }

			UpdataColorTemperature();
        }
    }
}

void MoreParameters::OnBnClickedChkDpcOff()
{
    // TODO: 在此添加控件通知处理程序代码
    if (!m_chkDPCOff.GetCheck() && !m_chkDPCLow.GetCheck() && !m_chkDPCMed.GetCheck() && !m_chkDPCHigh.GetCheck())
    {
        m_chkDPCOff.SetCheck(TRUE);
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, 0);

        m_chkDPCLow.SetCheck(FALSE);
        m_chkDPCMed.SetCheck(FALSE);
        m_chkDPCHigh.SetCheck(FALSE);
    }
}

void MoreParameters::OnBnClickedChkDpcLow()
{
    // TODO: 在此添加控件通知处理程序代码
    if (!m_chkDPCOff.GetCheck() && !m_chkDPCLow.GetCheck() && !m_chkDPCMed.GetCheck() && !m_chkDPCHigh.GetCheck())
    {
        m_chkDPCLow.SetCheck(TRUE);
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, 1);

        m_chkDPCOff.SetCheck(FALSE);
        m_chkDPCMed.SetCheck(FALSE);
        m_chkDPCHigh.SetCheck(FALSE);
    }
}

void MoreParameters::OnBnClickedChkDpcMed()
{
    // TODO: 在此添加控件通知处理程序代码
    if (!m_chkDPCOff.GetCheck() && !m_chkDPCLow.GetCheck() && !m_chkDPCMed.GetCheck() && !m_chkDPCHigh.GetCheck())
    {
        m_chkDPCMed.SetCheck(TRUE);
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, 2);

        m_chkDPCOff.SetCheck(FALSE);
        m_chkDPCLow.SetCheck(FALSE);
        m_chkDPCHigh.SetCheck(FALSE);
    }
}

void MoreParameters::OnBnClickedChkDpcHigh()
{
    // TODO: 在此添加控件通知处理程序代码
    if (!m_chkDPCOff.GetCheck() && !m_chkDPCLow.GetCheck() && !m_chkDPCMed.GetCheck() && !m_chkDPCHigh.GetCheck())
    {
        m_chkDPCHigh.SetCheck(TRUE);
        return;
    }

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_NOISELEVEL, 3);

        m_chkDPCOff.SetCheck(FALSE);
        m_chkDPCLow.SetCheck(FALSE);
        m_chkDPCMed.SetCheck(FALSE);
    }
}

void MoreParameters::OnBnClickedBtnBb()
{
    // TODO: 在此添加控件通知处理程序代码

    if (NULL != m_opCam.hIdxTUCam)
    {
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_BLACKBALANCE, 1);

        int nVal = 0;
        double dbVal = 1.0f;
        CString szText;
        // 获取当前Red通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 1))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_RCHN)->SetWindowText(szText);  

            m_sldRGain.SetPos(nVal);
        }

        // 获取当前Green通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 2))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_GCHN)->SetWindowText(szText);  

            m_sldGGain.SetPos(nVal);
        }

        // 获取当前Blue通道增益
        if (TUCAMRET_SUCCESS == TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_CHNLGAIN, &dbVal, 3))
        {  
            nVal = (int)dbVal;
            szText.Format(_T("%.1f"), nVal / 2.0f);
            GetDlgItem(IDC_EDT_BCHN)->SetWindowText(szText);  

            m_sldBGain.SetPos(nVal);
        }

		UpdataColorTemperature();
		//TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_GAMMA, 140);
		//szText.Format(_T("%.2f"), 1.40f);
		//GetDlgItem(IDC_EDT_GAMMA)->SetWindowText(szText);  

		//m_sldGamma.SetPos(140);
    }
}

void MoreParameters::OnNMCustomdrawSldHue(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	// 设置色调范围，防止值被改变
	if (!m_bHueRange)
	{
		m_bHueRange = TRUE;
		return;
	}

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_HUE, m_sldHue.GetPos());               

		CString szText = _T("");
		szText.Format(_T("%d"), (m_sldHue.GetPos() - 180));
		GetDlgItem(IDC_EDT_HUE)->SetWindowText(szText);
	}

	*pResult = 0;
}

void MoreParameters::OnBnClickedChkHflip()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HORIZONTAL, m_chkHFlip.GetCheck());
	}
}

void MoreParameters::OnBnClickedChkVflip()
{
	// TODO: 在此添加控件通知处理程序代码
	if (NULL != m_opCam.hIdxTUCam)
	{
        m_ccmode->m_isVertically = m_chkVFlip.GetCheck();
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_VERTICAL, m_chkVFlip.GetCheck());
		OnVerticallyInverse();
	}
}

void MoreParameters::OnBnClickedChkRotr90()
{
	// TODO: 在此添加控件通知处理程序代码
	if (NULL != m_opCam.hIdxTUCam)
	{
		m_ccmode->SetRotate((m_chkRotR90.GetCheck() ? 1 : 0));
	}
}

void MoreParameters::OnBnClickedChkRotl90()
{
	// TODO: 在此添加控件通知处理程序代码
	if (NULL != m_opCam.hIdxTUCam)
	{
		m_ccmode->SetRotate((m_chkRotL90.GetCheck() ? 1 : 0), FALSE);
	}
}

void MoreParameters::OnBnClickedChkNegative()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_NEGATIVE, (m_chkNegative.GetCheck() ? 1 : 0));
	}		
}

void MoreParameters::OnBnClickedChkHdr()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_HDR, (m_chkHDR.GetCheck() ? 1 : 0));
	}	
}

void MoreParameters::OnBnClickedRadDc()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{

		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLEPOWEEFREQUENCY, 0);

		m_rad50.SetCheck(FALSE);
		m_rad60.SetCheck(FALSE);
	}
}

void MoreParameters::OnBnClickedRad50()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{

		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLEPOWEEFREQUENCY, 1);
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_POWEEFREQUENCY, 0x32);

		m_radDC.SetCheck(FALSE);
		m_rad60.SetCheck(FALSE);
	}
}

void MoreParameters::OnBnClickedRad60()
{
	// TODO: 在此添加控件通知处理程序代码
	if (NULL != m_opCam.hIdxTUCam)
	{

		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ENABLEPOWEEFREQUENCY, 1);
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_POWEEFREQUENCY, 0x3C);

		m_radDC.SetCheck(FALSE);
		m_rad50.SetCheck(FALSE);
	}
}

void MoreParameters::OnNMCustomdrawSldLight(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	// 设置亮度范围，防止值被改变
	if (!m_bLightRange)
	{
		m_bLightRange = TRUE;
		return;
	}

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_LIGHT, m_sldLight.GetPos());               

		CString szText = _T("");
		szText.Format(_T("%d"), m_sldLight.GetPos());
		GetDlgItem(IDC_EDT_LIGHT)->SetWindowText(szText);
	}

	*pResult = 0;
}

void MoreParameters::OnBnClickedRadRotr90()
{
	// TODO: 在此添加控件通知处理程序代码

	if (NULL != m_opCam.hIdxTUCam)
	{
		int nVal = 0;
		TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_R90, &nVal);

		m_ccmode->SetRotate((nVal == 0 ? 1 : 0));
		m_radRotR90.SetCheck((nVal == 0 ? 1 : 0));
	}
}

void MoreParameters::OnBnClickedRadRotl90()
{
	// TODO: 在此添加控件通知处理程序代码
	if (NULL != m_opCam.hIdxTUCam)
	{
		int nVal = 0;
		TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROTATE_L90, &nVal);

		m_ccmode->SetRotate((nVal == 0 ? 1 : 0), FALSE);
		m_radRotL90.SetCheck((nVal == 0 ? 1 : 0));
	}
}

void MoreParameters::OnNMCustomdrawSldDpc(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	// 设对DPC，防止值被改变
	if (!m_bDpcRange)
	{
		m_bDpcRange = TRUE;
		return;
	}
    
	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_DPCLEVEL, m_sldDpc.GetPos());               

		CString szText = _T("");
		szText.Format(_T("%d"), m_sldDpc.GetPos());
		GetDlgItem(IDC_EDT_DPC)->SetWindowText(szText);
	}

	*pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldOffset(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码

	// 设对锐化值，防止值被改变
	if (!m_bOffsetRange)
	{
		m_bOffsetRange = TRUE;
		return;
	}

	if (NULL != m_opCam.hIdxTUCam)
	{
		TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_BLACKLEVEL, m_sldOffset.GetPos());               

		CString szText = _T("");
		szText.Format(_T("%d"), m_sldOffset.GetPos());
		GetDlgItem(IDC_EDT_OFFSET)->SetWindowText(szText);
	}

	*pResult = 0;
}

void MoreParameters::OnNMCustomdrawSldShift(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (!m_bShiftRange)
	{
		m_bShiftRange = TRUE;
		return;
	}
   
	if (NULL != m_opCam.hIdxTUCam)
	{
		int nPos = m_sldShift.GetPos();
		int nShift = 0;
		TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_SHIFT, &nShift);  
        if (nPos == nShift)
        {
			return;
        }

		TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_SHIFT, nPos);          

		CString szText = _T("");
		int nCnt = m_uiShiftMax - m_uiShiftMin + 1;
		szText.Format(_T("%d~%d"), (6 + nCnt - nPos), (m_uiShiftMax - nPos));
		GetDlgItem(IDC_EDT_SHIFT)->SetWindowText(szText);  
	}
	*pResult = 0;

}

void  MoreParameters::OnVerticallyInverse()
{
	if (m_ccmode->IsDhyana1605() || m_ccmode->IsDhyana95V2() || m_ccmode->IsDhyana401D())
	{
		m_ccmode->m_isVertically = !m_ccmode->m_isVertically;
	}
}