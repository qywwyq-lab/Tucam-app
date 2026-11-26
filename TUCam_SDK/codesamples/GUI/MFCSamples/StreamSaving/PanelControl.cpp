// PanelControl.cpp : implementation file
//

#include "stdafx.h"
#include "StreamSaving.h"
#include "PanelControl.h"
#include "afxdialogex.h"
#include "StreamSavingDlg.h"

// CPanelControl1 dialog

IMPLEMENT_DYNAMIC(CPanelControl, CDialogEx)

CPanelControl::CPanelControl(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_CONTROL, pParent)
{

}

CPanelControl::~CPanelControl()
{
}

void CPanelControl::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

void CPanelControl::UpdateValue()
{
    UpdateLiveButtonText();
}

void CPanelControl::EnablePanel(BOOL forceEnabled /*= FALSE*/, BOOL forced /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    enabled = forced ? forceEnabled : enabled;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);
}

BEGIN_MESSAGE_MAP(CPanelControl, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelControl::OnBnClickedButtonLive)
END_MESSAGE_MAP()


// CPanelControl1 message handlers


void CPanelControl::OnBnClickedButtonLive()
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

void CPanelControl::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(_T("Stop"));
    }
    else
    {
        GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(_T("Live"));
    }
}