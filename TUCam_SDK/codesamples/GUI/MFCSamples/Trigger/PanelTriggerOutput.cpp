// PanelTriggerOutput.cpp : implementation file
//

#include "stdafx.h"
#include "Trigger.h"
#include "PanelTriggerOutput.h"
#include "afxdialogex.h"


// CPanelTriggerOutput dialog

IMPLEMENT_DYNAMIC(CPanelTriggerOutput, CDialogEx)

CPanelTriggerOutput::CPanelTriggerOutput(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_TRIGGER_OUTPUT, pParent)
    , m_helperCamera(nullptr)
    , m_helperTrigger(nullptr)
    , m_delaySec(0)
    , m_delayMs(0)
    , m_delayUs(0)
    , m_widthSec(0)
    , m_widthMs(0)
    , m_widthUs(0)
{

}

CPanelTriggerOutput::~CPanelTriggerOutput()
{
}

void CPanelTriggerOutput::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_LABEL_PORT)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_PORT)->EnableWindow(enabled);

    GetDlgItem(IDC_CHECK_ENABLED)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_KIND)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_KIND)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_EDGE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_EDGE_MODE)->EnableWindow(enabled);

    GetDlgItem(IDC_BUTTON_DELAY_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_US)->EnableWindow(enabled);

    GetDlgItem(IDC_BUTTON_WIDTH_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_US)->EnableWindow(enabled);
}

void CPanelTriggerOutput::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // Get the current trigger output enable value
    int value = m_helperCamera->GetCapaValue(TUIDC_ENABLETRIOUT);
    m_trigOutEnabled.SetCheck(value);

    auto trigOut = m_helperTrigger->GetTriggerOutput();
    
    m_ports.SetCurSel(trigOut.nTgrOutPort);
    m_kinds.SetCurSel(m_helperTrigger->GetTriggerKindIndex());
    m_edgeMode.SetCurSel(trigOut.nEdgeMode);

    UpdateWidthTime(trigOut.nWidth);
    UpdateDelayTime(trigOut.nDelayTm);

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledWidthTime();

    UpdateData(FALSE);
}

void CPanelTriggerOutput::UpdateParameterRange()
{
    UpdatePortRange();
    UpdateKindRange();
    UpdateEdgeModeRange();

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledWidthTime();
}

void CPanelTriggerOutput::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_EDGE_MODE, m_edgeMode);
    DDX_Control(pDX, IDC_COMBO_KIND, m_kinds);
    DDX_Control(pDX, IDC_COMBO_PORT, m_ports);
    DDX_Control(pDX, IDC_CHECK_ENABLED, m_trigOutEnabled);
    DDX_Text(pDX, IDC_EDIT_DELAY_SEC, m_delaySec);
    DDX_Text(pDX, IDC_EDIT_DELAY_MS, m_delayMs);
    DDX_Text(pDX, IDC_EDIT_DELAY_US, m_delayUs);
    DDX_Text(pDX, IDC_EDIT_WIDTH_SEC, m_widthSec);
    DDX_Text(pDX, IDC_EDIT_WIDTH_MS, m_widthMs);
    DDX_Text(pDX, IDC_EDIT_WIDTH_US, m_widthUs);
}

BOOL CPanelTriggerOutput::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
    {
        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelTriggerOutput, CDialogEx)
    ON_BN_CLICKED(IDC_CHECK_ENABLED, &CPanelTriggerOutput::OnBnClickedCheckEnabled)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DELAY_SEC, &CPanelTriggerOutput::OnDeltaposSpinDelaySec)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DELAY_MS, &CPanelTriggerOutput::OnDeltaposSpinDelayMs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DELAY_US, &CPanelTriggerOutput::OnDeltaposSpinDelayUs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_WIDTH_SEC, &CPanelTriggerOutput::OnDeltaposSpinWidthSec)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_WIDTH_MS, &CPanelTriggerOutput::OnDeltaposSpinWidthMs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_WIDTH_US, &CPanelTriggerOutput::OnDeltaposSpinWidthUs)
    ON_BN_CLICKED(IDC_BUTTON_DELAY_OK, &CPanelTriggerOutput::OnBnClickedButtonDelayOk)
    ON_BN_CLICKED(IDC_BUTTON_WIDTH_OK, &CPanelTriggerOutput::OnBnClickedButtonWidthOk)
    ON_CBN_SELCHANGE(IDC_COMBO_PORT, &CPanelTriggerOutput::OnCbnSelchangeComboPort)
    ON_CBN_SELCHANGE(IDC_COMBO_KIND, &CPanelTriggerOutput::OnCbnSelchangeComboKind)
END_MESSAGE_MAP()


// CPanelTriggerOutput message handlers

void CPanelTriggerOutput::OnBnClickedCheckEnabled()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_helperCamera->SetCapaValue(TUIDC_ENABLETRIOUT, m_trigOutEnabled.GetCheck());
}

void CPanelTriggerOutput::OnBnClickedButtonDelayOk()
{
    UpdateData();
    SetDelayTime();
}


void CPanelTriggerOutput::OnBnClickedButtonWidthOk()
{
    UpdateData();
    SetWidthTime();
}


void CPanelTriggerOutput::OnCbnSelchangeComboPort()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetPort(m_ports.GetCurSel());
    UpdateValue();
}

void CPanelTriggerOutput::OnCbnSelchangeComboKind()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetKind(m_kinds.GetCurSel());
    UpdateValue();
}

void CPanelTriggerOutput::OnDeltaposSpinDelaySec(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_delaySec = GetDlgItemInt(IDC_EDIT_DELAY_SEC);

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
    GetDlgItem(IDC_EDIT_DELAY_SEC)->SetWindowText(text);

    SetDelayTime();

    *pResult = 0;
}


void CPanelTriggerOutput::OnDeltaposSpinDelayMs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_delayMs = GetDlgItemInt(IDC_EDIT_DELAY_MS);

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
    GetDlgItem(IDC_EDIT_DELAY_MS)->SetWindowText(text);

    SetDelayTime();

    *pResult = 0;
}


void CPanelTriggerOutput::OnDeltaposSpinDelayUs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_delayUs = GetDlgItemInt(IDC_EDIT_DELAY_US);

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
            m_delayUs = 0;
        }
        else
        {
            m_delayUs -= 1;
        }
    }    

    CString text;
    text.Format(_T("%d"), m_delayUs);
    GetDlgItem(IDC_EDIT_DELAY_US)->SetWindowText(text);

    SetDelayTime();

    *pResult = 0;
}


void CPanelTriggerOutput::OnDeltaposSpinWidthSec(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_widthSec = GetDlgItemInt(IDC_EDIT_WIDTH_SEC);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_widthSec >= 59)
        {
            return;
        }

        m_widthSec++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_widthSec <= 0)
        {
            return;
        }

        m_widthSec--;
    }


    CString text;
    text.Format(_T("%d"), m_widthSec);
    GetDlgItem(IDC_EDIT_WIDTH_SEC)->SetWindowText(text);

    SetWidthTime();

    *pResult = 0;
}


void CPanelTriggerOutput::OnDeltaposSpinWidthMs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_delayMs = GetDlgItemInt(IDC_EDIT_WIDTH_MS);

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
    GetDlgItem(IDC_EDIT_WIDTH_MS)->SetWindowText(text);

    SetWidthTime();

    *pResult = 0;
}


void CPanelTriggerOutput::OnDeltaposSpinWidthUs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_widthUs = GetDlgItemInt(IDC_EDIT_WIDTH_US);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_widthUs >= 999)
        {
            return;
        }

        m_widthUs += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_widthUs == 0)
        {
            return;
        }

        if (m_widthUs < 1)
        {
            m_widthUs = 0;
        }
        else
        {
            m_widthUs -= 1;
        }
    }

    CString text;
    text.Format(_T("%d"), m_widthUs);
    GetDlgItem(IDC_EDIT_WIDTH_US)->SetWindowText(text);

    SetWidthTime();

    *pResult = 0;
}


void CPanelTriggerOutput::UpdatePortRange()
{
    StringList ports;
    m_helperTrigger->GetTriggerOutputPortList(ports);

    auto count = (int)ports.size();

    m_ports.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string name = ports.at(i);
        std::wstring wName(name.begin(), name.end());

        CString modeName = wName.c_str();
        m_ports.InsertString(i, modeName);
    }

    m_ports.SetCurSel(0);
}

void CPanelTriggerOutput::UpdateKindRange()
{
    StringList kinds;
    m_helperTrigger->GetTriggerOutputKindList(kinds);

    auto count = (int)kinds.size();

    m_kinds.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string name = kinds.at(i);
        std::wstring wName(name.begin(), name.end());

        CString modeName = wName.c_str();
        m_kinds.InsertString(i, modeName);
    }

    m_kinds.SetCurSel(0);
}

void CPanelTriggerOutput::UpdateEdgeModeRange()
{
    m_edgeMode.ResetContent();
    m_edgeMode.InsertString(0, _T("Falling"));
    m_edgeMode.InsertString(1, _T("Rising"));
    m_edgeMode.SetCurSel(1);
}

void CPanelTriggerOutput::EnabledEdgeMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputEdgeMode() ? TRUE : FALSE);

    GetDlgItem(IDC_COMBO_EDGE_MODE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_EDGE_MODE)->EnableWindow(enabled);

    return;
}

void CPanelTriggerOutput::EnabledDelayTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputDelayTime() ? TRUE : FALSE);

    GetDlgItem(IDC_BUTTON_DELAY_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_DELAY_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_DELAY_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_DELAY_US)->EnableWindow(enabled);
}

void CPanelTriggerOutput::EnabledWidthTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputWidthTime() ? TRUE : FALSE);

    GetDlgItem(IDC_BUTTON_WIDTH_OK)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_MS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_MS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH_US)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_WIDTH_US)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH_US)->EnableWindow(enabled);
}

void CPanelTriggerOutput::SetDelayTime()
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

    m_helperTrigger->SetOutputDelayTime(delayTime);
}

void CPanelTriggerOutput::SetWidthTime()
{
    UpdateData();

    int widthTime = m_widthSec * 1000 * 1000 + m_widthMs * 1000 + m_widthUs;

    if (widthTime > 10000000)
    {
        widthTime = 10000000;
        m_widthSec = 10;
        m_widthMs = 0;
        m_widthUs = 0;

        UpdateData(FALSE);
    }

    if (widthTime < 1)
    {
        widthTime = 1;
        m_widthSec = 0;
        m_widthMs = 0;
        m_widthUs = 1;

        UpdateData(FALSE);
    }

    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetOutputWidthTime(widthTime);
}

void CPanelTriggerOutput::UpdateDelayTime(long time)
{
    m_delaySec = (time / (1000 * 1000)) % 60;
    m_delayMs = (time / 1000) % 1000;
    m_delayUs = time % 1000;

    CString text;
    text.Format(_T("%d"), m_delaySec);
    GetDlgItem(IDC_EDIT_DELAY_SEC)->SetWindowText(text);
    text.Format(_T("%d"), m_delayMs);
    GetDlgItem(IDC_EDIT_DELAY_MS)->SetWindowText(text);
    text.Format(_T("%d"), m_delayUs);
    GetDlgItem(IDC_EDIT_DELAY_US)->SetWindowText(text);
}

void CPanelTriggerOutput::UpdateWidthTime(long time)
{
    m_widthSec = (time / (1000 * 1000)) % 60;
    m_widthMs = (time / 1000) % 1000;
    m_widthUs = time % 1000;

    CString text;
    text.Format(_T("%d"), m_delaySec);
    GetDlgItem(IDC_EDIT_WIDTH_SEC)->SetWindowText(text);
    text.Format(_T("%d"), m_delayMs);
    GetDlgItem(IDC_EDIT_WIDTH_MS)->SetWindowText(text);
    text.Format(_T("%d"), m_delayUs);
    GetDlgItem(IDC_EDIT_WIDTH_US)->SetWindowText(text);
}









