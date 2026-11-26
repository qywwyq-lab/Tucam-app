// PanelROI.cpp : implementation file
//

#include "stdafx.h"
#include "ROISetting.h"
#include "PanelROI.h"
#include "afxdialogex.h"
#include "ROISettingDlg.h"


// CPanelROI dialog

IMPLEMENT_DYNAMIC(CPanelROI, CDialogEx)

CPanelROI::CPanelROI(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_ROI, pParent)
    , m_startX(0)
    , m_startY(0)
    , m_width(100)
    , m_height(100)
{
    m_lastROI.bEnable = FALSE;
    m_lastROI.nWidth = m_width;
    m_lastROI.nHeight = m_height;
    m_lastROI.nHOffset = m_startX;
    m_lastROI.nVOffset = m_startY;
}

CPanelROI::~CPanelROI()
{
}

void CPanelROI::UpdateValue()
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

    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);

    if (roiAttr.bEnable)
    {
        m_width = roiAttr.nWidth;
        m_height = roiAttr.nHeight;
        m_startX = roiAttr.nHOffset;
        m_startY = roiAttr.nVOffset;

        GetDlgItem(IDC_BUTTON_ROI)->SetWindowText(_T("Set Full"));
    }
    else
    {
        m_width = m_lastROI.nWidth;
        m_height = m_lastROI.nHeight;
        m_startX = m_lastROI.nHOffset;
        m_startY = m_lastROI.nVOffset;

        GetDlgItem(IDC_BUTTON_ROI)->SetWindowText(_T("Set ROI"));
    }

    UpdateData(FALSE);
}

void CPanelROI::EnablePanelROI(BOOL isROI /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : !isROI;

    GetDlgItem(IDC_EDIT_STARTX)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_STARTX)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_STARTY)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_STARTY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_HEIGHT)->EnableWindow(enabled);
}

void CPanelROI::EnablePanel(BOOL forceEnabled /*= FALSE*/, BOOL forced /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    enabled = forced ? forceEnabled : enabled;

    GetDlgItem(IDC_BUTTON_ROI)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_STARTX)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_STARTX)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_STARTY)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_STARTY)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_WIDTH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_WIDTH)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_HEIGHT)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_HEIGHT)->EnableWindow(enabled);
}

void CPanelROI::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_STARTX, m_startX);
    DDX_Text(pDX, IDC_EDIT_STARTY, m_startY);
    DDX_Text(pDX, IDC_EDIT_WIDTH, m_width);
    DDX_Text(pDX, IDC_EDIT_HEIGHT, m_height);
}


BEGIN_MESSAGE_MAP(CPanelROI, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelROI::OnBnClickedButtonLive)
    ON_BN_CLICKED(IDC_BUTTON_ROI, &CPanelROI::OnBnClickedButtonRoi)
END_MESSAGE_MAP()


// CPanelROI message handlers

void CPanelROI::OnBnClickedButtonRoi()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    EnablePanel(FALSE, TRUE);

    bool isLiving = m_helperCamera->IsCapturing();

    if (isLiving)
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }

    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);

    if (roiAttr.bEnable)
    {
        roiAttr.bEnable = FALSE;
        m_helperCamera->SetROI(roiAttr);
    }
    else
    {
        UpdateData();
        roiAttr.bEnable = TRUE;
        roiAttr.nWidth = m_width;
        roiAttr.nHeight = m_height;
        roiAttr.nHOffset = m_startX;
        roiAttr.nVOffset = m_startY;

        m_helperCamera->SetROI(roiAttr);
        m_helperCamera->GetROI(m_lastROI);
    }

    if (isLiving)
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

    UpdateValue();
    EnablePanel(TRUE, TRUE);
    EnablePanelROI(roiAttr.bEnable);
}

void CPanelROI::OnBnClickedButtonLive()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    EnablePanel(FALSE, TRUE);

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

    UpdateValue();
    EnablePanel(TRUE, TRUE);

    // Get current roi attribute
    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);
    EnablePanelROI(roiAttr.bEnable);
}

