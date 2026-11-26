// PanelScan.cpp : implementation file
//

#include "stdafx.h"
#include "RollingScan.h"
#include "PanelScan.h"
#include "afxdialogex.h"
#include "RollingScanDlg.h"


// CPanelScan dialog

IMPLEMENT_DYNAMIC(CPanelScan, CDialogEx)

CPanelScan::CPanelScan(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_SCAN, pParent)
    , m_helperScan(nullptr)
    , m_helperCamera(nullptr)
{

}

CPanelScan::~CPanelScan()
{
}

void CPanelScan::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);

    enabled = enabled && ((nullptr == m_helperScan || !m_helperScan->SupportedRollingScan()) ? FALSE : TRUE);

    GetDlgItem(IDC_LABEL_SCAN_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_SCAN_MODE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LINE_TIME)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LINE_TIME)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_LINE_TIME)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_SLIT_HEIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SLIT_HEIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_SLIT_HEIGHT)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_UNIT)->EnableWindow(enabled);
    GetDlgItem(IDC_EDIT_ROLLING_SPEED)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_ROLLING_SPEED)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_DIRECTION)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_DIRECTION)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_DIRECTION_RESET)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_DIRECTION_RESET)->EnableWindow(enabled);
}

void CPanelScan::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    if (nullptr == m_helperScan)
    {
        return;
    }

    // Get the current rolling scan mode
    m_modes.SetCurSel(m_helperScan->GetRollingScanMode());

    // Get the current line time delay value 
    auto lineTime = (int)m_helperScan->GetLineIntervalTime();
    m_lineTimeDelay.SetPos(lineTime);

    CString text;
    text.Format(_T("%d"), lineTime);
    GetDlgItem(IDC_EDIT_LINE_TIME)->SetWindowText(text);
   
    // Get the current slit height value
    auto slitHeight = m_helperScan->GetSlitHeight();
    m_slitHeight.SetPos(slitHeight);

    text.Format(_T("%d"), slitHeight);
    GetDlgItem(IDC_EDIT_SLIT_HEIGHT)->SetWindowText(text);

    // Get the rolling speed
    text.Format(_T("%.2f"), m_helperScan->GetLineIntervalTime());
    GetDlgItem(IDC_EDIT_ROLLING_SPEED)->SetWindowText(text);

    m_directions.SetCurSel(m_helperScan->GetReadoutDirection());
    m_directionResets.SetCurSel(m_helperScan->GetReadoutDirectionReset());

    EnableRollingScan();
}

void CPanelScan::UpdateParameterRange()
{
    UpdateScanModeRange();
    UpdateDirectionRange();
    UpdateSlitHeightRange();
    UpdateLineTimeDelyaRange();
    UpdateDirectionResetRange();
}

void CPanelScan::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_SCAN_MODE, m_modes);
    DDX_Control(pDX, IDC_COMBO_DIRECTION, m_directions);
    DDX_Control(pDX, IDC_COMBO_DIRECTION_RESET, m_directionResets);
    DDX_Control(pDX, IDC_SLIDER_LINE_TIME, m_lineTimeDelay);
    DDX_Control(pDX, IDC_SLIDER_SLIT_HEIGHT, m_slitHeight);
}


BEGIN_MESSAGE_MAP(CPanelScan, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelScan::OnBnClickedButtonLive)
    ON_CBN_SELCHANGE(IDC_COMBO_SCAN_MODE, &CPanelScan::OnCbnSelchangeComboScanMode)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_LINE_TIME, &CPanelScan::OnNMCustomdrawSliderLineTime)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_SLIT_HEIGHT, &CPanelScan::OnNMCustomdrawSliderSlitHeight)
    ON_CBN_SELCHANGE(IDC_COMBO_DIRECTION, &CPanelScan::OnCbnSelchangeComboDirection)
    ON_CBN_SELCHANGE(IDC_COMBO_DIRECTION_RESET, &CPanelScan::OnCbnSelchangeComboDirectionReset)
END_MESSAGE_MAP()


// CPanelScan message handlers

void CPanelScan::OnBnClickedButtonLive()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }
    else
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

    UpdateLiveButtonText();
}

void CPanelScan::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelScan::UpdateScanModeRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList modes;
    m_helperScan->GetRollingScanModeList(modes);

    auto count = (int)modes.size();

    m_modes.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string name = modes.at(i);
        std::wstring wName(name.begin(), name.end());

        CString modeName = wName.c_str();
        m_modes.InsertString(i, modeName);
    }

    m_modes.SetCurSel(0);
}

void CPanelScan::UpdateDirectionRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList directions;
    m_helperScan->GetReadoutDirectionList(directions);

    auto count = (int)directions.size();

    m_directions.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string name = directions.at(i);
        std::wstring wName(name.begin(), name.end());

        CString modeName = wName.c_str();
        m_directions.InsertString(i, modeName);
    }

    m_directions.SetCurSel(0);
}

void CPanelScan::UpdateSlitHeightRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto slitHeightAttr = m_helperScan->GetSlitHeightAttr();

    m_slitHeight.SetTicFreq(1);
    m_slitHeight.SetLineSize(slitHeightAttr.nValStep);
    m_slitHeight.SetRange(slitHeightAttr.nValMin, slitHeightAttr.nValMax);
}

void CPanelScan::UpdateLineTimeDelyaRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto lineTimeAttr = m_helperScan->GetLineTimeDelayAttr();

    m_lineTimeDelay.SetTicFreq(1);
    m_lineTimeDelay.SetRange(lineTimeAttr.nValMin, lineTimeAttr.nValMax);

    auto linetimedelay = m_helperScan->GetLineTimeDelay();
    m_lineTimeDelay.SetPos(linetimedelay);
}

void CPanelScan::UpdateDirectionResetRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList resets;
    m_helperScan->GetReadoutDirectionList(resets);

    auto count = (int)resets.size();

    m_directionResets.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string name = resets.at(i);
        std::wstring wName(name.begin(), name.end());

        CString modeName = wName.c_str();
        m_directionResets.InsertString(i, modeName);
    }

    m_directionResets.SetCurSel(0);
}

void CPanelScan::EnableRollingScan()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto scanMode = m_helperScan->GetRollingScanMode();

    BOOL isDelayMode = (CHelperRollingScan::LINE_TIME_DELAY == scanMode ? TRUE : FALSE);
    GetDlgItem(IDC_EDIT_LINE_TIME)->EnableWindow(isDelayMode);
    GetDlgItem(IDC_LABEL_LINE_TIME)->EnableWindow(isDelayMode);
    GetDlgItem(IDC_SLIDER_LINE_TIME)->EnableWindow(isDelayMode);

    BOOL isSlitHeightMode = (CHelperRollingScan::SLIT_HEIGHT == scanMode ? TRUE : FALSE);
    GetDlgItem(IDC_EDIT_SLIT_HEIGHT)->EnableWindow(isSlitHeightMode);
    GetDlgItem(IDC_LABEL_SLIT_HEIGHT)->EnableWindow(isSlitHeightMode);
    GetDlgItem(IDC_SLIDER_SLIT_HEIGHT)->EnableWindow(isSlitHeightMode);

    
    int imgMode = m_helperCamera->GetCapaValue(TUIDC_IMGMODESELECT);
    bool isNonOffMode = (0x05 == imgMode) ? false : true;

    GetDlgItem(IDC_LABEL_UNIT)->EnableWindow(isNonOffMode);
    GetDlgItem(IDC_EDIT_ROLLING_SPEED)->EnableWindow(isNonOffMode);
    GetDlgItem(IDC_LABEL_ROLLING_SPEED)->EnableWindow(isNonOffMode);

    GetDlgItem(IDC_LABEL_DIRECTION)->EnableWindow(isNonOffMode);
    GetDlgItem(IDC_COMBO_DIRECTION)->EnableWindow(isNonOffMode);

    GetDlgItem(IDC_LABEL_DIRECTION_RESET)->EnableWindow(isNonOffMode);
    GetDlgItem(IDC_COMBO_DIRECTION_RESET)->EnableWindow(isNonOffMode);
    
    if (m_helperScan->GetReadoutDirection() != TUCTD_DOWNUPCYC)
    {
        GetDlgItem(IDC_LABEL_DIRECTION_RESET)->EnableWindow(FALSE);
        GetDlgItem(IDC_COMBO_DIRECTION_RESET)->EnableWindow(FALSE);
    }
}

void CPanelScan::OnCbnSelchangeComboScanMode()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetRollingScanMode(m_modes.GetCurSel());
    UpdateValue();
}


void CPanelScan::OnNMCustomdrawSliderLineTime(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
   
    if (nullptr != m_helperScan)
    {
        m_helperScan->SetLineTimeDelay(m_lineTimeDelay.GetPos());
        UpdateValue();
    }

    *pResult = 0;
}


void CPanelScan::OnNMCustomdrawSliderSlitHeight(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    if (nullptr != m_helperScan)
    {
        m_helperScan->SetSlitHeight(m_slitHeight.GetPos());
        UpdateValue();
    }

    *pResult = 0;
}


void CPanelScan::OnCbnSelchangeComboDirection()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetReadoutDirection(m_directions.GetCurSel());
    UpdateValue();
}


void CPanelScan::OnCbnSelchangeComboDirectionReset()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetReadoutDirectionReset(m_directionResets.GetCurSel());
    UpdateValue();
}
