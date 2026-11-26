// PanelColor.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustment.h"
#include "PanelColor.h"
#include "afxdialogex.h"
#include "ColorAdjustmentDlg.h"

// CPanelColor dialog

IMPLEMENT_DYNAMIC(CPanelColor, CDialogEx)

CPanelColor::CPanelColor(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_COLOR, pParent)
    , m_isColor(FALSE)
{

}

CPanelColor::~CPanelColor()
{
}

void CPanelColor::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_DEFAULT)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_AWB_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_AWB_MODE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_RED)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_RED)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_RED)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_GREEN)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_GREEN)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_GREEN)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_BLUE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_BLUE)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_BLUE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_COLOR_TEMPERATURE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_COLOR_TEMPERATURE)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_COLOR_TEMPERATURE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_SATURATION)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SATURATION)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_SATURATION)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_HUE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_HUE)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_HUE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_LIGHT)->EnableWindow(enabled);
}

void CPanelColor::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    // Get current gain red value
    double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    m_gainRed.SetPos((int)gainRed);

    // Get current gain green value
    double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
    m_gainGreen.SetPos((int)gainGreen);

    // Get current gain blue value
    double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    m_gainBlue.SetPos((int)gainBlue);

    // Get current hue value
    double hue = m_helperCamera->GetPropValue(TUIDP_HUE);
    m_hue.SetPos((int)hue);

    // Get current light value
    double light = m_helperCamera->GetPropValue(TUIDP_LIGHT);
    m_light.SetPos((int)light);

    // Get current saturation value
    double saturation = m_helperCamera->GetPropValue(TUIDP_SATURATION);
    m_saturation.SetPos((int)saturation);

    // Get current auto exposure mode
    if (0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_awbModes.SetCurSel(0);
        EnableAutoWhiteBalance(FALSE);
    }
    else
    {
        m_awbModes.SetCurSel(1);
        EnableAutoWhiteBalance(TRUE);
    }

    UpdataColorTemperature();
}

void CPanelColor::UpdateParameterRange()
{
    UpdateGainRedRange();
    UpdateGainBlueRange();
    UpdateGainGreenRange();
    UpdateAutoWhiteBalanceMode();
    UpdateColorTemperatureRange();

    UpdateHueRange();
    UpdateLightRange();
    UpdateSaturationRange();
}

void CPanelColor::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_AWB_MODE, m_awbModes);
    DDX_Control(pDX, IDC_SLIDER_RED, m_gainRed);
    DDX_Control(pDX, IDC_SLIDER_GREEN, m_gainGreen);
    DDX_Control(pDX, IDC_SLIDER_BLUE, m_gainBlue);
    DDX_Control(pDX, IDC_SLIDER_COLOR_TEMPERATURE, m_colorTemperature);
    DDX_Control(pDX, IDC_SLIDER_SATURATION, m_saturation);
    DDX_Control(pDX, IDC_SLIDER_HUE, m_hue);
    DDX_Control(pDX, IDC_SLIDER_LIGHT, m_light);
}

BOOL CPanelColor::PreTranslateMessage(MSG* pMsg)
{
    if ((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))
    {
        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelColor, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelColor::OnBnClickedButtonLive)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_RED, &CPanelColor::OnNMCustomdrawSliderRed)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_GREEN, &CPanelColor::OnNMCustomdrawSliderGreen)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_BLUE, &CPanelColor::OnNMCustomdrawSliderBlue)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_COLOR_TEMPERATURE, &CPanelColor::OnNMCustomdrawSliderColorTemperature)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_SATURATION, &CPanelColor::OnNMCustomdrawSliderSaturation)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_HUE, &CPanelColor::OnNMCustomdrawSliderHue)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_LIGHT, &CPanelColor::OnNMCustomdrawSliderLight)
    ON_BN_CLICKED(IDC_BUTTON_DEFAULT, &CPanelColor::OnBnClickedButtonDefault)
    ON_CBN_SELCHANGE(IDC_COMBO_AWB_MODE, &CPanelColor::OnCbnSelchangeComboAwbMode)
END_MESSAGE_MAP()


// CPanelColor message handlers


void CPanelColor::OnBnClickedButtonLive()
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

void CPanelColor::OnBnClickedButtonDefault()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double propValue;

    // Set default gain red value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 1))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 1);
    }

    // Set default gain green value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 2))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 2);
    }

    // Set default gain blue value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 3))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 3);
    }

    // Set default light value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LIGHT, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, propValue);
    }

    // Set default saturation value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SATURATION, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, propValue);
    }

    // Set default hue value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_HUE, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_HUE, propValue);
    }

    // Set default light value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LIGHT, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, propValue);
    }

    // Set default saturation value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SATURATION, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, propValue);
    }

    int capaValue;

    // Set default white balance
    if (m_helperCamera->GetCapaDefaultValue(TUIDC_ATWBALANCE, capaValue))
    {
        m_helperCamera->SetCapaValue(TUIDC_ATWBALANCE, capaValue);
    }

    UpdateValue();
}

void CPanelColor::OnCbnSelchangeComboAwbMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int index = m_awbModes.GetCurSel();

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Determine whether it is a continuous auto white balance or a single auto white balance
    if (0 != index && m_helperCamera->GetCapaRange(TUIDC_ATWBALANCE, minValue, maxValue, step))
    {
        index = (maxValue > 1) ? 2 : 1;
    }

    // Enable auto white balance before turning on the timer
    m_helperCamera->SetCapaValue(TUIDC_ATWBALANCE, index);
    EnableAutoWhiteBalance((0 == index ? FALSE : TRUE));

    if (0 != index)
    {
        return;
    }

    // Get current gain red value
    double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    m_gainRed.SetPos((int)gainRed);

    // Get current gain green value
    double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
    m_gainGreen.SetPos((int)gainGreen);

    // Get current gain blue value
    double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    m_gainBlue.SetPos((int)gainBlue);

    // Update the color temperature value
    UpdataColorTemperature();
}

void CPanelColor::OnNMCustomdrawSliderRed(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_gainRed.GetPos();

    CString szText = _T("");
    szText.Format(_T("%.1f"), nPos / 2.0);
    GetDlgItem(IDC_EDIT_RED)->SetWindowText(szText);

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, (double)nPos, 1);
        UpdataColorTemperature();
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderGreen(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_gainGreen.GetPos();

    CString szText = _T("");
    szText.Format(_T("%.1f"), nPos / 2.0);
    GetDlgItem(IDC_EDIT_GREEN)->SetWindowText(szText);

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, (double)nPos, 2);
        UpdataColorTemperature();
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderBlue(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_gainBlue.GetPos();

    CString szText = _T("");
    szText.Format(_T("%.1f"), nPos / 2.0);
    GetDlgItem(IDC_EDIT_BLUE)->SetWindowText(szText);

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, (double)nPos, 3);
        UpdataColorTemperature();
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderColorTemperature(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    int nPos = m_colorTemperature.GetPos();

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CLRTEMPERATURE, (double)nPos);

        // Get current gain red value
        double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
        m_gainRed.SetPos((int)gainRed);

        // Get current gain green value
        double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
        m_gainGreen.SetPos((int)gainGreen);

        // Get current gain blue value
        double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
        m_gainBlue.SetPos((int)gainBlue);
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderSaturation(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_saturation.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_SATURATION)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, (double)nPos);
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderHue(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_hue.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos - 180);
    GetDlgItem(IDC_EDIT_HUE)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_HUE, (double)nPos);
    }

    *pResult = 0;
}


void CPanelColor::OnNMCustomdrawSliderLight(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_light.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_LIGHT)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, (double)nPos);
    }

    *pResult = 0;
}

void CPanelColor::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}


void CPanelColor::UpdateGainRedRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain red range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 1))
    {
        // Is color camera
        m_isColor = TRUE;
        m_gainRed.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_RED)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_RED)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_RED)->EnableWindow(FALSE);
}

void CPanelColor::UpdateGainBlueRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain blue range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 3))
    {
        m_gainBlue.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_BLUE)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_BLUE)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_BLUE)->EnableWindow(FALSE);
}

void CPanelColor::UpdateGainGreenRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain green range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 2))
    {
        m_gainGreen.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_GREEN)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_GREEN)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_GREEN)->EnableWindow(FALSE);
}

void CPanelColor::UpdateAutoWhiteBalanceMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Update auto whitebalance mode
    if (!m_helperCamera->GetCapaRange(TUIDC_ATWBALANCE, minValue, maxValue, step))
    {
        GetDlgItem(IDC_LABEL_AWB_MODE)->EnableWindow(FALSE);
        GetDlgItem(IDC_COMBO_AWB_MODE)->EnableWindow(FALSE);

        return;
    }

    m_awbModes.ResetContent();
    m_awbModes.InsertString(0, _T("Manual"));

    CString text = maxValue > 1 ? _T("AWB Continue") : _T("AWB Once");
    m_awbModes.InsertString(1, text);

    m_awbModes.SetCurSel(0);
}

void CPanelColor::UpdateColorTemperatureRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update color temperature range
    if (m_helperCamera->GetPropRange(TUIDP_CLRTEMPERATURE, minValue, maxValue, step))
    {
        m_colorTemperature.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_COLOR_TEMPERATURE)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_COLOR_TEMPERATURE)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_COLOR_TEMPERATURE)->EnableWindow(FALSE);
}

void CPanelColor::UpdateHueRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update hue value range in the HSL color sapce
    if (m_helperCamera->GetPropRange(TUIDP_HUE, minValue, maxValue, step))
    {
        m_hue.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_HUE)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_HUE)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_HUE)->EnableWindow(FALSE);
}

void CPanelColor::UpdateLightRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update light value range in the HSL color sapce
    if (m_helperCamera->GetPropRange(TUIDP_LIGHT, minValue, maxValue, step))
    {
        m_light.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_LIGHT)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_LIGHT)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_LIGHT)->EnableWindow(FALSE);
}

void CPanelColor::UpdateSaturationRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update saturtaion value range in the HSL color sapce
    if (m_helperCamera->GetPropRange(TUIDP_SATURATION, minValue, maxValue, step))
    {
        m_saturation.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_SATURATION)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_SATURATION)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_SATURATION)->EnableWindow(FALSE);
}

void CPanelColor::UpdataColorTemperature()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int gainRed = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    int gainBlue = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    int gainGreen = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);

    int value = m_helperCamera->GetColorTemperatureByChannelGain(gainRed, gainGreen, gainBlue);

    // Not support
    if (value < 0)
    {
        return;
    }
    
    std::string color = "";
    m_helperCamera->GetPropValueText(TUIDP_CLRTEMPERATURE, color, value);

    std::wstring wColor(color.begin(), color.end());
    CString textColor(wColor.c_str());
    GetDlgItem(IDC_EDIT_COLOR_TEMPERATURE)->SetWindowText(textColor);

    m_colorTemperature.SetPos(value);
}

void CPanelColor::EnableAutoWhiteBalance(BOOL isAuto /*= FALSE*/)
{
    BOOL enabled = m_isColor && !isAuto;

    GetDlgItem(IDC_EDIT_RED)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_RED)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_RED)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_GREEN)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_GREEN)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_GREEN)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_BLUE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_BLUE)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_BLUE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_COLOR_TEMPERATURE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_COLOR_TEMPERATURE)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_COLOR_TEMPERATURE)->EnableWindow(enabled);
}

