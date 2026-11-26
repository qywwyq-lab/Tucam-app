// PanelControl.cpp : implementation file
//

#include "stdafx.h"
#include "MultipleCamera.h"
#include "PanelControl.h"
#include "afxdialogex.h"
#include "DialogCamera.h"

// CPanelControl1 dialog

IMPLEMENT_DYNAMIC(CPanelControl, CDialogEx)

CPanelControl::CPanelControl(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_CONTROL, pParent)
    , m_expUS(0)
    , m_expMS(0)
    , m_expSec(0)
    , m_path(_T(""))
    , m_name(_T(""))
    , m_frames(1)
    , m_helperSave(nullptr)
{

}

CPanelControl::~CPanelControl()
{
    m_helperSave = nullptr;
}

void CPanelControl::EnablePanel()
{
    auto enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_BROWSE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_NAME)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_NAME)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);
}

void CPanelControl::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
    
    UpdateLiveButtonText();

    // Get current resolution
    int resolution = m_helperCamera->GetCapaValue(TUIDC_RESOLUTION);
    m_resolutions.SetCurSel(resolution);

    // Get current global gain value
    double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
    m_globalGain.SetPos((int)gain);

    // Get current exposure time
    double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
    UpdateExposureTime((unsigned long)(exposure * 1000));

    // Get current auto exposure mode
    if (0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
    {
        m_aeModes.SetCurSel(0);
        EnableAutoExposure(FALSE);
    }
    else
    {
        m_aeModes.SetCurSel(1);
        EnableAutoExposure(TRUE);
        SetTimer(ID_TIMER_UPDATE_AE, INTERVAL_UPDATE_AE, NULL);
    }

    if (nullptr == m_helperSave)
    {
        return;
    }

    m_frames = m_helperSave->GetFrames();

    auto name = m_helperSave->GetName();
    std::wstring wName(name.begin(), name.end());
    m_name = wName.c_str();

    auto path = m_helperSave->GetPath();
    std::wstring wPath(path.begin(), path.end());
    m_path = wPath.c_str();

    UpdateData(FALSE);
}

void CPanelControl::UpdateParameterRange()
{
    UpdateResolutionRange();
    UpdateGlobalGainRange();
    UpdateAutoExposureMode();
    UpdateExposureTimeRange();
}

void CPanelControl::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperImageSave>(this, opCam);
        helper->SetHelperSavePointer(m_helperSave.get());
    }

    m_helperCamera = helper;
}

void CPanelControl::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_RESOLUTION, m_resolutions);
    DDX_Text(pDX, IDC_EDIT_SEC, m_expSec);
    DDX_Text(pDX, IDC_EDIT_MS, m_expMS);
    DDX_Text(pDX, IDC_EDIT_US, m_expUS);
    DDX_Text(pDX, IDC_EDIT_PATH, m_path);
    DDX_Text(pDX, IDC_EDIT_NAME, m_name);
    DDX_Text(pDX, IDC_EDIT_FRAMES, m_frames);
    DDX_Control(pDX, IDC_COMBO_AE_MODE, m_aeModes);
    DDX_Control(pDX, IDC_SLIDER_GLOBAL_GAIN, m_globalGain);
}

BOOL CPanelControl::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->wParam == VK_ESCAPE)
    {
        return TRUE;
    }

    if (pMsg->wParam == VK_RETURN)
    {
        switch (GetFocus()->GetDlgCtrlID())
        {
        case IDC_EDIT_NAME:
            UpdateData();
            SetImageSaveName(m_name);
            break;

        case IDC_EDIT_FRAMES:
            UpdateData();
            SetImageSaveFrames(m_frames);
            break;

        default:
            break;
        }

        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelControl, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelControl::OnBnClickedButtonLive)
    ON_BN_CLICKED(IDC_BUTTON_SAVE, &CPanelControl::OnBnClickedButtonSave)
    ON_CBN_SELCHANGE(IDC_COMBO_RESOLUTION, &CPanelControl::OnCbnSelchangeComboResolution)
    ON_BN_CLICKED(IDC_BUTTON_EXP, &CPanelControl::OnBnClickedButtonExp)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SEC, &CPanelControl::OnDeltaposSpinSec)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MS, &CPanelControl::OnDeltaposSpinMs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_US, &CPanelControl::OnDeltaposSpinUs)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FRAMES, &CPanelControl::OnDeltaposSpinFrames)
    ON_CBN_SELCHANGE(IDC_COMBO_AE_MODE, &CPanelControl::OnCbnSelchangeComboAeMode)
    ON_NOTIFY(NM_CUSTOMDRAW, IDC_SLIDER_GLOBAL_GAIN, &CPanelControl::OnNMCustomdrawSliderGlobalGain)
    ON_WM_TIMER()    
    ON_MESSAGE(WM_MSG_SAVE_STOP, &CPanelControl::OnMessageSaveStop)
END_MESSAGE_MAP()


// CPanelControl1 message handlers


void CPanelControl::OnBnClickedButtonExp()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateData();

    if (m_expSec > 3600)
    {
        m_expSec = 3600;
    }

    // Calculate exposure time in microseconds
    unsigned long time = m_expSec * 1000 * 1000 + m_expMS * 1000 + m_expUS;

    // Convert to millisecond units
    double exposure = time / 1000.0f;

    m_helperCamera->SetPropValue(TUIDP_EXPOSURETM, exposure);
    exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);

    UpdateExposureTime((unsigned long)(exposure * 1000));
}

void CPanelControl::OnBnClickedButtonLive()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->SendMessage(WM_MSG_CAPTURE_STOP);
    }
    else
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_START);

        // Different resolutions have different display areas, 
        //  and it is necessary to refresh the drawing area to avoid residual local images
        this->GetParent()->PostMessage(WM_MSG_UPDATE_PANEL_DRAW);
    }

    UpdateLiveButtonText();
}

void CPanelControl::OnBnClickedButtonSave()
{
    if (nullptr == m_helperSave || m_helperSave->IsSaving())
    {
        return;
    }

    UpdateData();
    SetImageSaveName(m_name);
    SetImageSaveFrames(m_frames);

    auto path = m_helperSave->GetPath();
    std::wstring wPath(path.begin(), path.end());
    CString filePath(wPath.c_str());

    // Whether the folder exists, create if it does not exist
    if (!PathIsDirectory(filePath))
    {
        CreateDirectory(filePath, NULL);
    }

    m_helperSave->StartSaving();
    EnablePanel();
}

void CPanelControl::OnBnClickedButtonBrowse()
{
    BROWSEINFO bi;
    ITEMIDLIST *pidl;
    TCHAR dir[MAX_PATH];

    bi.hwndOwner = NULL;
    bi.pidlRoot = NULL;
    bi.pszDisplayName = dir;
    bi.lpszTitle = _T("Select a directory");
    bi.ulFlags = 80; /*BIF_RETURNONLYFSDIRS*/
    bi.lpfn = NULL;
    bi.lParam = 0;
    bi.iImage = 0;

    pidl = (ITEMIDLIST *)SHBrowseForFolder(&bi);

    if (pidl && SHGetPathFromIDList(pidl, dir))
    {
        if (dir[3])
        {
            _tcscat_s(dir, _T("\\"));
        }

        GetDlgItem(IDC_EDIT_PATH)->SetWindowText(dir);

        SetImageSavePath(dir);
    }
}

void CPanelControl::OnTimer(UINT_PTR nIDEvent)
{
    if (nullptr == m_helperCamera)
    {
        CDialogEx::OnTimer(nIDEvent);

        return;
    }

    if (ID_TIMER_UPDATE_AE == nIDEvent)
    {
        // Get current auto exposure mode
        if (0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
        {
            // Turn off the automatic exposure timer 
            KillTimer(ID_TIMER_UPDATE_AE);
        }

        // Update global gain value
        double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
        m_globalGain.SetPos((int)gain);
           
        // Update the exposure time value
        double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
        UpdateExposureTime((unsigned long)(exposure * 1000));
    }

    CDialogEx::OnTimer(nIDEvent);
}

void CPanelControl::OnCbnSelchangeComboAeMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int index = m_aeModes.GetCurSel();

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Determine whether it is a continuous auto exposure or a single auto exposure
    if (0 != index && m_helperCamera->GetCapaRange(TUIDC_ATEXPOSURE, minValue, maxValue, step))
    {
        index = (maxValue > 1) ? 2 : 1;
    }

    // Enable auto exposure before turning on the timer
    m_helperCamera->SetCapaValue(TUIDC_ATEXPOSURE, index);
    EnableAutoExposure((0 == index ? FALSE : TRUE));

    if (0 != index)
    {
        SetTimer(ID_TIMER_UPDATE_AE, INTERVAL_UPDATE_AE, NULL);
    }
    else
    {
        // Update global gain value
        double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
        m_globalGain.SetPos((int)gain);

        // Update the exposure time value
        double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
        UpdateExposureTime((unsigned long)(exposure * 1000));
    }
}

void CPanelControl::OnCbnSelchangeComboResolution()
{
    bool isLiving = m_helperCamera->IsCapturing();

    if (isLiving)
    {
        // If in living state, stop living first
        OnBnClickedButtonLive();
    }

    // Set the camera resolution
    int index = m_resolutions.GetCurSel();
    m_helperCamera->SetCapaValue(TUIDC_RESOLUTION, index);

    if (isLiving)
    {
        // Start capture
        OnBnClickedButtonLive();
    }
}


void CPanelControl::OnDeltaposSpinUs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
   
    // Add your control notification handler code here
    m_expUS = GetDlgItemInt(IDC_EDIT_US);

    if (pNMUpDown->iDelta < 0)
	{
		m_expUS += m_expStep;
	}
	else if (pNMUpDown->iDelta > 0)
	{
		if (m_expUS >= 0)
		{
            m_expUS -= m_expStep;
		}
				
		if (m_expSec <= 0 && m_expMS <= 0 && m_expUS < 0)
		{
            m_expUS = 0;
		}
	}

    CString textUs;
    textUs.Format(_T("%d"), m_expUS);
    GetDlgItem(IDC_EDIT_US)->SetWindowText(textUs);

    OnBnClickedButtonExp();

    *pResult = 0;
}

void CPanelControl::OnDeltaposSpinMs(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    // Add your control notification handler code here
    m_expMS = GetDlgItemInt(IDC_EDIT_MS);

    if (pNMUpDown->iDelta < 0)
    {
        m_expMS++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_expMS >= 0)
        {
            m_expMS--;
        }

        if (m_expSec <= 0 && m_expMS < 0)
        {
            m_expMS = 0;
        }
    }

    CString textMS;
    textMS.Format(_T("%d"), m_expMS);
    GetDlgItem(IDC_EDIT_MS)->SetWindowText(textMS);

    OnBnClickedButtonExp();

    *pResult = 0;
}

void CPanelControl::OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    // TODO: Add your control notification handler code here
    m_expSec = GetDlgItemInt(IDC_EDIT_SEC);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_expSec >= 3600)
        {
            return;
        }

        m_expSec++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_expSec <= 0)
        {
            return;
        }

        m_expSec--;
    }

    CString textSec;
    textSec.Format(_T("%d"), m_expSec);
    GetDlgItem(IDC_EDIT_SEC)->SetWindowText(textSec);

    OnBnClickedButtonExp();

    *pResult = 0;
}

void CPanelControl::OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_frames = GetDlgItemInt(IDC_EDIT_FRAMES);

    if (pNMUpDown->iDelta < 0)
    {
        m_frames += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_frames <= 1)
        {
            return;
        }

        m_frames -= 1;
    }

    CString text;
    text.Format(_T("%d"), m_frames);
    GetDlgItem(IDC_EDIT_FRAMES)->SetWindowText(text);

    SetImageSaveFrames(m_frames);

    *pResult = 0;
}

void CPanelControl::OnNMCustomdrawSliderGlobalGain(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
    
    // Add your control notification handler code here
    int nPos = m_globalGain.GetPos();

    CString szText = _T("");
    szText.Format(_T("%d"), nPos);
    GetDlgItem(IDC_EDIT_GLOBAL_GAIN)->SetWindowText(szText);

    // Can only be set during manual exposure
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
    {
        m_helperCamera->SetPropValue(TUIDP_GLOBALGAIN, (double)nPos);
    }    

    *pResult = 0;
}

LRESULT CPanelControl::OnMessageSaveStop(WPARAM wparam, LPARAM lparam)
{
    EnablePanel();

    return 0L;
}

void CPanelControl::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelControl::UpdateResolutionRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Update resolution range
    if (!m_helperCamera->GetCapaRange(TUIDC_RESOLUTION, minValue, maxValue, step))
    {
        GetDlgItem(IDC_LABEL_RESOLUTION)->EnableWindow(FALSE);
        GetDlgItem(IDC_COMBO_RESOLUTION)->EnableWindow(FALSE);

        return;
    }

    int count = maxValue - minValue + 1;

    m_resolutions.ResetContent();

    for (int i = 0; i < count; ++i)
    {
        std::string itemName;
        m_helperCamera->GetCapaValueText(TUIDC_RESOLUTION, itemName, i);

        std::wstring wName(itemName.begin(), itemName.end());
        CString text(wName.c_str());
        m_resolutions.InsertString(i, text);
    }

    m_resolutions.SetCurSel(0);
}

void CPanelControl::UpdateGlobalGainRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain range
    if (!m_helperCamera->GetPropRange(TUIDP_GLOBALGAIN, minValue, maxValue, step))
    {
        m_globalGain.SetRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    GetDlgItem(IDC_EDIT_GLOBAL_GAIN)->EnableWindow(FALSE);
    GetDlgItem(IDC_LABEL_GLOBAL_GAIN)->EnableWindow(FALSE);
    GetDlgItem(IDC_SLIDER_GLOBAL_GAIN)->EnableWindow(FALSE);
}

void CPanelControl::UpdateAutoExposureMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Update auto exposure mode
    if (!m_helperCamera->GetCapaRange(TUIDC_ATEXPOSURE, minValue, maxValue, step))
    {
        GetDlgItem(IDC_COMBO_AE_MODE)->EnableWindow(FALSE);

        return;
    }

    m_aeModes.ResetContent();
    m_aeModes.InsertString(0, _T("Manual"));

    CString text = maxValue > 1 ? _T("AE Once") : _T("AE Continue");
    m_aeModes.InsertString(1, text);

    m_aeModes.SetCurSel(0);
}

void CPanelControl::UpdateExposureTimeRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update exposure time range
    if (!m_helperCamera->GetPropRange(TUIDP_EXPOSURETM, minValue, maxValue, step))
    {
        return;
    }

    m_expStep = (int)(step * 1000 + 0.5f);
}

void CPanelControl::UpdateExposureTime(unsigned long exposure)
{
    // Exposure time converted to seconds, milliseconds, and microseconds
    m_expUS = exposure % 1000;
    m_expMS = (exposure / 1000) % 1000;
    m_expSec = (exposure / (1000 * 1000));

    // Update edit control text
    CString text;
    text.Format(_T("%d"), m_expUS);
    GetDlgItem(IDC_EDIT_US)->SetWindowText(text);
    text.Format(_T("%d"), m_expMS);
    GetDlgItem(IDC_EDIT_MS)->SetWindowText(text);
    text.Format(_T("%d"), m_expSec);
    GetDlgItem(IDC_EDIT_SEC)->SetWindowText(text);
}

void CPanelControl::EnableAutoExposure(BOOL isAuto /*= FALSE*/)
{
    GetDlgItem(IDC_EDIT_US)->EnableWindow(!isAuto);
    GetDlgItem(IDC_SPIN_US)->EnableWindow(!isAuto);
    GetDlgItem(IDC_LABEL_US)->EnableWindow(!isAuto);

    GetDlgItem(IDC_EDIT_MS)->EnableWindow(!isAuto);
    GetDlgItem(IDC_SPIN_MS)->EnableWindow(!isAuto);
    GetDlgItem(IDC_LABEL_MS)->EnableWindow(!isAuto);

    GetDlgItem(IDC_EDIT_SEC)->EnableWindow(!isAuto);
    GetDlgItem(IDC_SPIN_SEC)->EnableWindow(!isAuto);
    GetDlgItem(IDC_LABEL_SEC)->EnableWindow(!isAuto);

    GetDlgItem(IDC_EDIT_GLOBAL_GAIN)->EnableWindow(!isAuto);
    GetDlgItem(IDC_LABEL_GLOBAL_GAIN)->EnableWindow(!isAuto);
    GetDlgItem(IDC_SLIDER_GLOBAL_GAIN)->EnableWindow(!isAuto);

    GetDlgItem(IDC_BUTTON_EXP)->EnableWindow(!isAuto);
}

void CPanelControl::SetImageSavePath(const CString &dir)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    std::wstring wPath(dir.GetString());

    std::string path(wPath.begin(), wPath.end());
    m_helperSave->SetPath(path);
}

void CPanelControl::SetImageSaveName(const CString &name)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    std::wstring wName(name.GetString());

    std::string imgName(wName.begin(), wName.end());
    m_helperSave->SetName(imgName);
}

void CPanelControl::SetImageSaveFrames(const int &frames)
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->SetFrames(frames);
    }
}