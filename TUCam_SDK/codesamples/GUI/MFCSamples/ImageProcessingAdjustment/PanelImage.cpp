// PanelImage.cpp : implementation file
//

#include "stdafx.h"
#include "ImageProcessingAdjustment.h"
#include "PanelImage.h"
#include "afxdialogex.h"
#include "ImageProcessingAdjustmentDlg.h"

// CPanelImage dialog

IMPLEMENT_DYNAMIC(CPanelImage, CDialogEx)

CPanelImage::CPanelImage(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_IMAGE, pParent)
    , m_percentageValue(0)
{

}

CPanelImage::~CPanelImage()
{
}

void CPanelImage::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_DEFAULT)->EnableWindow(enabled);

    GetDlgItem(IDC_SPIN_PERCENTAGE)->EnableWindow(enabled);
    GetDlgItem(IDC_EDIT_PERCENTAGE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PERCENTAGE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_IGNORE_PERCENTAGE)->EnableWindow(enabled);    

    GetDlgItem(IDC_CHECK_ATLEVEL_LEFT)->EnableWindow(enabled);
    GetDlgItem(IDC_CHECK_ATLEVEL_RIGHT)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LEVEL_LEFT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LEVEL_LEFT)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_LEVEL_LEFT)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LEVEL_RIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LEVEL_RIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_LEVEL_RIGHT)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_GAMMA)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_GAMMA)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_GAMMA)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_CONTRAST)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_CONTRAST)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_CONTRAST)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_SHARPEN)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SHARPEN)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_SHARPEN)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_OFFSET)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_OFFSET)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_OFFSET)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_PERMEABILITY)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PERMEABILITY)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_PERMEABILITY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DPC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DPC)->EnableWindow(enabled);
    GetDlgItem(IDC_SLIDER_DPC)->EnableWindow(enabled);
}

void CPanelImage::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();
    UpdateIgnorePercentage();

    // Get current left level value
    double levelLeft = m_helperCamera->GetPropValue(TUIDP_LFTLEVELS);
    m_levelLeft.SetPos((int)levelLeft);

    // Get current right level value
    double levelRight = m_helperCamera->GetPropValue(TUIDP_RGTLEVELS);
    m_levelRight.SetPos((int)levelRight);

    // Get current gamma value
    double gamma = m_helperCamera->GetPropValue(TUIDP_GAMMA);
    m_gamma.SetPos((int)gamma);

    // Get current contrast value
    double contrast = m_helperCamera->GetPropValue(TUIDP_CONTRAST);
    m_contrast.SetPos((int)contrast);

    // Get current sharpen value
    double sharpen = m_helperCamera->GetPropValue(TUIDP_SHARPNESS);
    m_sharpen.SetPos((int)sharpen);

    // Get current offset value
    double offset = m_helperCamera->GetPropValue(TUIDP_BLACKLEVEL);
    m_offset.SetPos((int)offset);

    // Get current permeability value
    double permeability = m_helperCamera->GetPropValue(TUIDP_ENHANCE_STRENGTH);
    m_permeability.SetPos((int)permeability);

    // Get current dpc value
    double dpc = m_helperCamera->GetPropValue(TUIDP_DPCLEVEL);
    m_dpc.SetPos((int)dpc);

    // Get current auto levels status
    int atLevels = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    m_atLevelLeft.SetCheck(atLevels & 0x01);
    m_atLevelRight.SetCheck(atLevels & 0x02);

    UpdateAutoLevelsLeft();
    UpdateAutoLevelsRight();
}

void CPanelImage::UpdateParameterRange()
{
    UpdateLevelLeftRange();
    UpdateLevelRightRange();
    UpdateGammaRange();
    UpdateContrastRange();
    UpdateShaprenRange();
    UpdateOffsetRange();
    UpdatePermeabilityRange();
    UpdateDPCRange();
    UpdateIgnorePercentageStep();
}

BOOL CPanelImage::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->wParam == VK_ESCAPE)
    {
        return TRUE;
    }

    if (pMsg->wParam == VK_RETURN)
    {
        switch (GetFocus()->GetDlgCtrlID())
        {
        case IDC_EDIT_PERCENTAGE:
            UpdateData();
            SetIgnorePercentage(m_percentageValue);
            break;

        default:
            break;
        }

        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

void CPanelImage::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SLIDER_LEVEL_LEFT, m_levelLeft);
    DDX_Control(pDX, IDC_SLIDER_LEVEL_RIGHT, m_levelRight);
    DDX_Control(pDX, IDC_SLIDER_GAMMA, m_gamma);
    DDX_Control(pDX, IDC_SLIDER_CONTRAST, m_contrast);
    DDX_Control(pDX, IDC_SLIDER_SHARPEN, m_sharpen);
    DDX_Control(pDX, IDC_SLIDER_OFFSET, m_offset);
    DDX_Control(pDX, IDC_SLIDER_PERMEABILITY, m_permeability);
    DDX_Control(pDX, IDC_SLIDER_DPC, m_dpc);
    DDX_Text(pDX, IDC_EDIT_PERCENTAGE, m_percentageValue);
    DDX_Control(pDX, IDC_CHECK_ATLEVEL_LEFT, m_atLevelLeft);
    DDX_Control(pDX, IDC_CHECK_ATLEVEL_RIGHT, m_atLevelRight);
}


BEGIN_MESSAGE_MAP(CPanelImage, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelImage::OnBnClickedButtonLive)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_LEVEL_RIGHT, &CPanelImage::OnNMCustomdrawSliderLevelRight)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_LEVEL_LEFT, &CPanelImage::OnNMCustomdrawSliderLevelLeft)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_GAMMA, &CPanelImage::OnNMCustomdrawSliderGamma)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_CONTRAST, &CPanelImage::OnNMCustomdrawSliderContrast)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_SHARPEN, &CPanelImage::OnNMCustomdrawSliderSharpen)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_OFFSET, &CPanelImage::OnNMCustomdrawSliderOffset)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_PERMEABILITY, &CPanelImage::OnNMCustomdrawSliderPermeability)
    ON_BN_CLICKED(IDC_BUTTON_DEFAULT, &CPanelImage::OnBnClickedButtonDefault)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_DPC, &CPanelImage::OnNMCustomdrawSliderDpc)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PERCENTAGE, &CPanelImage::OnDeltaposSpinPercentage)
    ON_BN_CLICKED(IDC_CHECK_ATLEVEL_LEFT, &CPanelImage::OnBnClickedCheckAtlevelLeft)
    ON_BN_CLICKED(IDC_CHECK_ATLEVEL_RIGHT, &CPanelImage::OnBnClickedCheckAtlevelRight)
    ON_WM_TIMER()
END_MESSAGE_MAP()


// CPanelImage message handlers


void CPanelImage::OnBnClickedButtonLive()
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


void CPanelImage::OnBnClickedButtonDefault()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double propValue;

    // Set default 
    if (m_helperCamera->GetPropDefaultValue(TUIDP_ATLEVEL_PERCENTAGE, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, propValue);
    }

    // Set default left level value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LFTLEVELS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, propValue);
    }

    // Set default right level value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_RGTLEVELS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, propValue);
    }

    // Set default gamma value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_GAMMA, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_GAMMA, propValue);
    }

    // Set default contrast value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CONTRAST, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_CONTRAST, propValue);
    }

    // Set default sharpen value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SHARPNESS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SHARPNESS, propValue);
    }

    // Set default offset value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_BLACKLEVEL, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_BLACKLEVEL, propValue);
    }

    // Set default permeability value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_ENHANCE_STRENGTH, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_ENHANCE_STRENGTH, propValue);
    }

    // Set default dpc value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_DPCLEVEL, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_DPCLEVEL, propValue);
    }

    int capaValue = 0;

    // Set default dpc value
    if (m_helperCamera->GetCapaDefaultValue(TUIDC_ATLEVELS, capaValue))
    {
        m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, capaValue);
    }

    UpdateValue();
}

void CPanelImage::OnTimer(UINT_PTR nIDEvent)
{
    if (nullptr == m_helperCamera)
    {
        CDialogEx::OnTimer(nIDEvent);

        return;
    }

    if (ID_TIMER_UPDATE_ATLEFT == nIDEvent)
    {
        // Get current left level value
        auto value = m_helperCamera->GetPropValue(TUIDP_LFTLEVELS);
        m_levelLeft.SetPos((int)value);
    }
    else if (ID_TIMER_UPDATE_ATRIGHT == nIDEvent)
    {
        // Get current right level value
        auto value = m_helperCamera->GetPropValue(TUIDP_RGTLEVELS);
        m_levelRight.SetPos((int)value);
    }

    CDialogEx::OnTimer(nIDEvent);
}

void CPanelImage::OnBnClickedCheckAtlevelLeft()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int atLeft = m_atLevelLeft.GetCheck() ? 1 : 0;
    int atRight = m_atLevelRight.GetCheck() ? 1 : 0;
    int atLevels = (atRight << 1) | atLeft;

    if (0 != atLevels)
    {
        // If auto levles turn on, the histogram statistics must be enabled
        // Enabled real-time histogram statistics may reduce frame rates
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 1);
    }
    else
    {
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 0);
    }

    m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, atLevels);
    UpdateAutoLevelsLeft();
}


void CPanelImage::OnBnClickedCheckAtlevelRight()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int atLeft = m_atLevelLeft.GetCheck() ? 1 : 0;
    int atRight = m_atLevelRight.GetCheck() ? 1 : 0;
    int atLevels = (atRight << 1) | atLeft;

    if (0 != atLevels)
    {
        // If auto levles turn on, the histogram statistics must be enabled
        // Enabled real-time histogram statistics may reduce frame rates
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 1);
    }
    else
    {
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 0);
    }

    m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, atLevels);
    UpdateAutoLevelsRight();
}


void CPanelImage::OnNMCustomdrawSliderLevelLeft(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_levelLeft.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_LEVEL_LEFT)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, (double)nPos);
    }

    *pResult = 0;
}

void CPanelImage::OnNMCustomdrawSliderLevelRight(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_levelRight.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_LEVEL_RIGHT)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, (double)nPos);
    }

    *pResult = 0;
}

void CPanelImage::OnNMCustomdrawSliderGamma(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_gamma.GetPos();

    CString szText = _T("");
    szText.Format(_T("%.2f"), nPos / 100.0);
    GetDlgItem(IDC_EDIT_GAMMA)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_GAMMA, (double)nPos);
    }

    *pResult = 0;
}


void CPanelImage::OnNMCustomdrawSliderContrast(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_contrast.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_CONTRAST)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_CONTRAST, (double)nPos);
    }

    *pResult = 0;
}


void CPanelImage::OnNMCustomdrawSliderSharpen(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_sharpen.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_SHARPEN)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_SHARPNESS, (double)nPos);
    }

    *pResult = 0;
}


void CPanelImage::OnNMCustomdrawSliderOffset(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_offset.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_OFFSET)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_BLACKLEVEL, (double)nPos);
    }

    *pResult = 0;
}

void CPanelImage::OnNMCustomdrawSliderPermeability(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_permeability.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_PERMEABILITY)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_ENHANCE_STRENGTH, (double)nPos);
    }

    *pResult = 0;
}

void CPanelImage::OnNMCustomdrawSliderDpc(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

    // Add your control notification handler code here
    int nPos = m_dpc.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_DPC)->SetWindowText(szText);

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_DPCLEVEL, (double)nPos);
    }

    *pResult = 0;
}

void CPanelImage::OnDeltaposSpinPercentage(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    // Add your control notification handler code here
    UpdateData();
    int value = (int)(m_percentageValue * 100 + 0.005);

    if (pNMUpDown->iDelta < 0)
    {
        if (2 == value)
        {
            value = 5;
        }
        else if (value <= 2)
        {
            value += 1;
        }
        else
        {
            value += (int)m_percentageStep;
        }
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (10 == value)
        {
            value = 5;
        }
        else if (5 == value)
        {
            value = 2;
        }
        else if (value <= 2)
        {
            if (value <= 1)
            {
                value = 1;
            }
            else
            {
                value -= 1;
            }           
        }
        else
        {
            value -= (int)m_percentageStep;
        }
    }

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, value);
    }

    UpdateIgnorePercentage();

    *pResult = 0;
}


void CPanelImage::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelImage::UpdateLevelLeftRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_LFTLEVELS, minValue, maxValue, step))
    {
        m_levelLeft.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_LEVEL_LEFT)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_LEVEL_LEFT)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_LEVEL_LEFT)->EnableWindow(FALSE);
}

void CPanelImage::UpdateLevelRightRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update right level value range
    if (m_helperCamera->GetPropRange(TUIDP_RGTLEVELS, minValue, maxValue, step))
    {
        m_levelRight.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_LEVEL_RIGHT)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_LEVEL_RIGHT)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_LEVEL_RIGHT)->EnableWindow(FALSE);
}

void CPanelImage::UpdateGammaRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update gamma value range
    if (m_helperCamera->GetPropRange(TUIDP_GAMMA, minValue, maxValue, step))
    {
        m_gamma.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_GAMMA)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_GAMMA)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_GAMMA)->EnableWindow(FALSE);
}

void CPanelImage::UpdateContrastRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update contrast value range
    if (m_helperCamera->GetPropRange(TUIDP_CONTRAST, minValue, maxValue, step))
    {
        m_contrast.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_CONTRAST)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_CONTRAST)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_CONTRAST)->EnableWindow(FALSE);
}

void CPanelImage::UpdateShaprenRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update sharpen value range
    if (m_helperCamera->GetPropRange(TUIDP_SHARPNESS, minValue, maxValue, step))
    {
        m_sharpen.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_SHARPEN)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_SHARPEN)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_SHARPEN)->EnableWindow(FALSE);
}

void CPanelImage::UpdateOffsetRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update offset value range
    if (m_helperCamera->GetPropRange(TUIDP_BLACKLEVEL, minValue, maxValue, step))
    {
        m_offset.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_OFFSET)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_OFFSET)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_OFFSET)->EnableWindow(FALSE);
}

void CPanelImage::UpdatePermeabilityRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update permeability value range
    if (m_helperCamera->GetPropRange(TUIDP_ENHANCE_STRENGTH, minValue, maxValue, step))
    {
        m_permeability.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_PERMEABILITY)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_PERMEABILITY)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_PERMEABILITY)->EnableWindow(FALSE);
}

void CPanelImage::UpdateDPCRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update permeability value range
    if (m_helperCamera->GetPropRange(TUIDP_DPCLEVEL, minValue, maxValue, step))
    {
        m_dpc.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_DPC)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_DPC)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_DPC)->EnableWindow(FALSE);
}

void CPanelImage::UpdateIgnorePercentage()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
        
    double percentage = m_helperCamera->GetPropValue(TUIDP_ATLEVEL_PERCENTAGE);

    CString text;
    if (percentage < 1)
    {
        text.Format(_T("0"));
    }
    else if (percentage < 10)
    {
        text.Format(_T("%.2f"), percentage / 100);
    }
    else
    {
        text.Format(_T("%.1f"), percentage / 100);
    }

    GetDlgItem(IDC_EDIT_PERCENTAGE)->SetWindowText(text);
}

void CPanelImage::UpdateIgnorePercentageStep()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update ignore percentage value range
    if (m_helperCamera->GetPropRange(TUIDP_ATLEVEL_PERCENTAGE, minValue, maxValue, step))
    {
        m_percentageStep = step;
        return;
    }

    // Not support
    GetDlgItem(IDC_SPIN_PERCENTAGE)->EnableWindow(FALSE);
    GetDlgItem(IDC_EDIT_PERCENTAGE)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_PERCENTAGE)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_IGNORE_PERCENTAGE)->EnableWindow(FALSE);
}

void CPanelImage::SetIgnorePercentage(const double &value)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, (value * 100 + 0.005));
    UpdateIgnorePercentage();
}

void CPanelImage::UpdateAutoLevelsLeft()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    auto atLevles = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    auto enabledLeft = (atLevles & 0x01) ? FALSE : TRUE;

    GetDlgItem(IDC_EDIT_LEVEL_LEFT)->EnableWindow(enabledLeft);
    GetDlgItem(IDC_SLIDER_LEVEL_LEFT)->EnableWindow(enabledLeft);
    GetDlgItem(IDC_LABEL_LEVEL_LEFT)->EnableWindow(enabledLeft);

    if (m_atLevelLeft.GetCheck())
    {
        SetTimer(ID_TIMER_UPDATE_ATLEFT, INTERVAL_UPDATE_ATLEVELS, NULL);
    }
    else
    {
        KillTimer(ID_TIMER_UPDATE_ATLEFT);

        double propValue;
        m_helperCamera->GetPropDefaultValue(TUIDP_LFTLEVELS, propValue);
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, propValue);
        m_levelLeft.SetPos((int)propValue);
    }
}

void CPanelImage::UpdateAutoLevelsRight()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    auto atLevles = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    auto enabledRight = (atLevles & 0x02) ? FALSE : TRUE;
    
    GetDlgItem(IDC_EDIT_LEVEL_RIGHT)->EnableWindow(enabledRight);
    GetDlgItem(IDC_SLIDER_LEVEL_RIGHT)->EnableWindow(enabledRight);
    GetDlgItem(IDC_LABEL_LEVEL_RIGHT)->EnableWindow(enabledRight);
    
    if (m_atLevelRight.GetCheck())
    {
        SetTimer(ID_TIMER_UPDATE_ATRIGHT, INTERVAL_UPDATE_ATLEVELS, NULL);
    }
    else
    {
        KillTimer(ID_TIMER_UPDATE_ATRIGHT);

        double propValue;
        m_helperCamera->GetPropDefaultValue(TUIDP_RGTLEVELS, propValue);
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, propValue);
        m_levelRight.SetPos((int)propValue);
    }
}
