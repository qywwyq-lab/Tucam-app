// PanelTriggerInput.cpp : implementation file
//

#include "stdafx.h"
#include "Trigger.h"
#include "PanelTriggerInput.h"
#include "afxdialogex.h"
#include "TriggerDlg.h"

// CPanelTriggerInput dialog

IMPLEMENT_DYNAMIC(CPanelTriggerInput, CDialogEx)

CPanelTriggerInput::CPanelTriggerInput(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_TRIGGER_INPUT, pParent)
    , m_helperCamera(nullptr)
    , m_helperTrigger(nullptr)
    , m_filter(0)
    , m_frames(0)
    , m_delaySec(0)
    , m_delayMs(0)
    , m_delayUs(0)
{

}

CPanelTriggerInput::~CPanelTriggerInput()
{
}

void CPanelTriggerInput::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);

    GetDlgItem(IDC_COMBO_TRIGGER_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_TRIGGER_MODE)->EnableWindow(enabled);

    GetDlgItem(IDC_COMBO_EDGE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_EDGE_MODE)->EnableWindow(enabled);

    GetDlgItem(IDC_COMBO_EXPOSURE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_EXPOSURE_MODE)->EnableWindow(enabled);
  
    GetDlgItem(IDC_EDIT_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FILTER_US)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_STOP)->EnableWindow(enabled);

    GetDlgItem(IDC_BUTTON_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_US)->EnableWindow(enabled);
}

void CPanelTriggerInput::UpdateValue()
{
    if (nullptr == m_helperCamera || nullptr == m_helperTrigger)
    {
        return;
    }

    UpdateLiveButtonText();

    auto trigIn = m_helperTrigger->GetTriggerInput();
    GetDlgItem(IDC_BUTTON_SNAP)->EnableWindow(TUCCM_TRIGGER_SOFTWARE == trigIn.nTgrMode ? TRUE : FALSE);
    
    m_modes.SetCurSel(m_helperTrigger->GetTriggerModeIndex());
    
    m_edgeMode.SetCurSel(trigIn.nEdgeMode);
    m_exposureMode.SetCurSel(trigIn.nExpMode);

    UpdateDelayTime(trigIn.nDelayTm);

    m_frames = trigIn.nFrames;
    m_filter = m_helperCamera->GetCapaValue(TUIDC_SIGNALFILTER);

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledExposureMode();
    EnabledSignalFilter();
    EnabledFramesPerSignal();

    UpdateData(FALSE);
}

void CPanelTriggerInput::UpdateParameterRange()
{
    UpdateEdgeModeRange();
    UpdateTriggerModeRange();
    UpdateExposureModeRange();
    
    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledExposureMode();
    EnabledSignalFilter();
    EnabledFramesPerSignal();
}

void CPanelTriggerInput::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_TRIGGER_MODE, m_modes);
    DDX_Control(pDX, IDC_COMBO_EXPOSURE_MODE, m_exposureMode);
    DDX_Control(pDX, IDC_COMBO_EDGE_MODE, m_edgeMode);
    DDX_Text(pDX, IDC_EDIT_FILTER, m_filter);
    DDX_Text(pDX, IDC_EDIT_FRAMES, m_frames);
    DDX_Text(pDX, IDC_EDIT_SEC, m_delaySec);
    DDX_Text(pDX, IDC_EDIT_MS, m_delayMs);
    DDX_Text(pDX, IDC_EDIT_US, m_delayUs);
}

BOOL CPanelTriggerInput::PreTranslateMessage(MSG* pMsg)
{
    if ((pMsg->wParam == VK_ESCAPE))
    {
        return TRUE;
    }

    if (pMsg->wParam == VK_RETURN)
    {
        UpdateData();
        switch (GetFocus()->GetDlgCtrlID())
        {
        case IDC_EDIT_FRAMES:
            SetFramesPerSignal();
            ApplyTrigger();
            break;

        case IDC_EDIT_FILTER:
            SetSignalFilter();
            break;
        default:
            break;
        }
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelTriggerInput, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelTriggerInput::OnBnClickedButtonLive)
    ON_CBN_SELCHANGE(IDC_COMBO_TRIGGER_MODE, &CPanelTriggerInput::OnCbnSelchangeComboMode)
    ON_CBN_SELCHANGE(IDC_COMBO_EXPOSURE_MODE, &CPanelTriggerInput::OnCbnSelchangeComboExposureMode)
    ON_CBN_SELCHANGE(IDC_COMBO_EDGE_MODE, &CPanelTriggerInput::OnCbnSelchangeComboEdgeMode)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FRAMES, &CPanelTriggerInput::OnDeltaposSpinFrames)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FILTER, &CPanelTriggerInput::OnDeltaposSpinFilter)
    ON_BN_CLICKED(IDC_BUTTON_STOP, &CPanelTriggerInput::OnBnClickedButtonStop)
    ON_BN_CLICKED(IDC_BUTTON_SNAP, &CPanelTriggerInput::OnBnClickedButtonSnap)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SEC, &CPanelTriggerInput::OnDeltaposSpinSec)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MS, &CPanelTriggerInput::OnDeltaposSpinMs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_US, &CPanelTriggerInput::OnDeltaposSpinUs)
    ON_BN_CLICKED(IDC_BUTTON_OK, &CPanelTriggerInput::OnBnClickedButtonOK)
END_MESSAGE_MAP()


// CPanelTriggerInput message handlers

void CPanelTriggerInput::OnBnClickedButtonLive()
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

void CPanelTriggerInput::OnBnClickedButtonSnap()
{
    if (nullptr != m_helperTrigger)
    {
        m_helperTrigger->DoSoftwareTrigger();
    }
}

void CPanelTriggerInput::OnBnClickedButtonStop()
{
    ApplyTrigger();
}

void CPanelTriggerInput::OnCbnSelchangeComboMode()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetTriggerMode(m_modes.GetCurSel());

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::OnCbnSelchangeComboExposureMode()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetExposureMode(m_exposureMode.GetCurSel());

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::OnCbnSelchangeComboEdgeMode()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetEdgeMode(m_edgeMode.GetCurSel());

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_frames = GetDlgItemInt(IDC_EDIT_FRAMES);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_frames > 0xFFFF)
        {
            m_frames = 0xFFFF;
        }
        else
        {
            m_frames++;
        }
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_frames <= 0)
        {
            m_frames = 0;
        }
        else
        {
            m_frames--;
        }
    }

    SetFramesPerSignal();

    *pResult = 0;
}


void CPanelTriggerInput::OnDeltaposSpinFilter(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_filter = GetDlgItemInt(IDC_EDIT_FILTER);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_filter > 1000000)
        {
            m_filter = 1000000;
        }
        else
        {
            m_filter++;
        }
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_filter <= 0)
        {
            m_filter = 0;
        }
        else
        {
            m_filter--;
        }
    }

    SetSignalFilter();

    *pResult = 0;
}


void CPanelTriggerInput::OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_delaySec = GetDlgItemInt(IDC_EDIT_SEC);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_delaySec >= 59)
        {
            return;
        }

        m_delaySec++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_delaySec <= 0)
        {
            return;
        }

        m_delaySec--;
    }
    
    CString text;
    text.Format(_T("%d"), m_delaySec);
    GetDlgItem(IDC_EDIT_SEC)->SetWindowText(text);

    *pResult = 0;
}


void CPanelTriggerInput::OnDeltaposSpinMs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_delayMs = GetDlgItemInt(IDC_EDIT_MS);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_delayMs >= 999)
        {
            return;
        }

        m_delayMs++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_delayMs <= 0)
        {
            return;
        }

        m_delayMs--;
    }

    CString text;
    text.Format(_T("%d"), m_delayMs);
    GetDlgItem(IDC_EDIT_MS)->SetWindowText(text);

    *pResult = 0;
}


void CPanelTriggerInput::OnDeltaposSpinUs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_delayUs = GetDlgItemInt(IDC_EDIT_US);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_delayUs >= 999)
        {
            return;
        }

        m_delayUs += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_delayUs == 0)
        {
            return;
        }

        if (m_delayUs < 1)
        {
            m_delayUs = 1;
        }
        else
        {
            m_delayUs -= 1;
        }
    }

    CString text;
    text.Format(_T("%d"), m_delayUs);
    GetDlgItem(IDC_EDIT_US)->SetWindowText(text);

    *pResult = 0;
}


void CPanelTriggerInput::OnBnClickedButtonOK()
{
    UpdateData();
    SetDelayTime();

    ApplyTrigger();
}

void CPanelTriggerInput::ApplyTrigger()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        OnBnClickedButtonLive();
    }

    OnBnClickedButtonLive();
}

void CPanelTriggerInput::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelTriggerInput::EnabledDelayTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledDelayTime() ? TRUE : FALSE);

    GetDlgItem(IDC_BUTTON_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY)->EnableWindow(enabled);   

    GetDlgItem(IDC_EDIT_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_US)->EnableWindow(enabled);
}

void CPanelTriggerInput::EnabledEdgeMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledEdgeMode() ? TRUE : FALSE);

    GetDlgItem(IDC_COMBO_EDGE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_EDGE_MODE)->EnableWindow(enabled);

    return;
}

void CPanelTriggerInput::EnabledExposureMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledExposureMode() ? TRUE : FALSE);

    GetDlgItem(IDC_COMBO_EXPOSURE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_EXPOSURE_MODE)->EnableWindow(enabled);

    return;
}

void CPanelTriggerInput::EnabledSignalFilter()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledFramesPerSignal() ? TRUE : FALSE);

    GetDlgItem(IDC_EDIT_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FILTER)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FILTER_US)->EnableWindow(enabled);
        
    return;
}

void CPanelTriggerInput::EnabledFramesPerSignal()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledFramesPerSignal() ? TRUE : FALSE);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_STOP)->EnableWindow(enabled);

    return;
}

void CPanelTriggerInput::UpdateEdgeModeRange()
{
    m_edgeMode.ResetContent();
    m_edgeMode.InsertString(0, _T("Falling"));
    m_edgeMode.InsertString(1, _T("Rising"));
    m_edgeMode.SetCurSel(1);
}

void CPanelTriggerInput::UpdateTriggerModeRange()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    StringList modes;
    m_helperTrigger->GetTriggerModeList(modes);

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

void CPanelTriggerInput::UpdateExposureModeRange()
{
    m_exposureMode.ResetContent();
    m_exposureMode.InsertString(0, _T("Timed"));
    m_exposureMode.InsertString(1, _T("Width"));
    m_exposureMode.SetCurSel(0);
}

void CPanelTriggerInput::UpdateDelayTime(long time)
{
    m_delaySec = (time / (1000 * 1000)) % 60;
    m_delayMs = (time / 1000) % 1000;
    m_delayUs = time % 1000;

    CString text;
    text.Format(_T("%d"), m_delaySec);
    GetDlgItem(IDC_EDIT_SEC)->SetWindowText(text);
    text.Format(_T("%d"), m_delayMs);
    GetDlgItem(IDC_EDIT_MS)->SetWindowText(text);
    text.Format(_T("%d"), m_delayUs);
    GetDlgItem(IDC_EDIT_US)->SetWindowText(text);
}

void CPanelTriggerInput::SetDelayTime()
{
    UpdateData();

    int delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;

    if (delayTime > 10000000)
    {
        delayTime = 10000000;
        m_delaySec = 10;
        m_delayMs = 0;
        m_delayUs = 0;

        UpdateData(FALSE);
    }

    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetDelayTime(delayTime);
}

void CPanelTriggerInput::SetSignalFilter()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;
    if (!m_helperCamera->GetCapaRange(TUIDC_SIGNALFILTER, minValue, maxValue, step))
    {
        return;
    }

    m_filter = min(max(m_filter, minValue), maxValue);
    m_helperCamera->SetCapaValue(TUIDC_SIGNALFILTER, m_filter);

    CString text;
    text.Format(_T("%d"), m_filter);
    GetDlgItem(IDC_EDIT_FILTER)->SetWindowText(text);
}

void CPanelTriggerInput::SetFramesPerSignal()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    if (m_frames > 0xFFFF)
    {
        m_frames = 0xFFFF;
    }

    m_frames = max(m_frames, 1);


    CString text;
    text.Format(_T("%d"), m_frames);
    GetDlgItem(IDC_EDIT_FRAMES)->SetWindowText(text);

    m_helperTrigger->SetFramesPerSignal(m_frames);
}




