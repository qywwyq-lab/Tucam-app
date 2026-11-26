// PanelGPS.cpp : implementation file
//

#include "stdafx.h"
#include "GPSSetting.h"
#include "PanelGPS.h"
#include "afxdialogex.h"
#include "GPSSettingDlg.h"


// CPanelGPS dialog

IMPLEMENT_DYNAMIC(CPanelGPS, CDialogEx)

CPanelGPS::CPanelGPS(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_GPS, pParent)
    , m_hour(0)
    , m_min(0)
    , m_sec(0)
    , m_frames(0)
    , m_interval(0)
    , m_intervalMin(0)
    , m_gpsStart(false)
    , m_canIntervalChange(true)
{

}

CPanelGPS::~CPanelGPS()
{
}

void CPanelGPS::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_HOUR, m_hour);
    DDX_Text(pDX, IDC_EDIT_MIN, m_min);
    DDX_Text(pDX, IDC_EDIT_SEC, m_sec);
    DDX_Text(pDX, IDC_EDIT_FRAMES, m_frames);
    DDX_Text(pDX, IDC_EDIT_INTERVAL, m_interval);
}

BOOL CPanelGPS::PreTranslateMessage(MSG* pMsg)
{
    if ((pMsg->wParam == VK_ESCAPE) || (pMsg->wParam == VK_RETURN))
    {
        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

void CPanelGPS::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_START)->EnableWindow(enabled);
    
    EnableGPSPanel(FALSE);
}

void CPanelGPS::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

   
}

void CPanelGPS::UpdateParameterRange()
{

}

BEGIN_MESSAGE_MAP(CPanelGPS, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelGPS::OnBnClickedButtonLive)
    ON_BN_CLICKED(IDC_BUTTON_APPLY, &CPanelGPS::OnBnClickedButtonApply)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_HOUR, &CPanelGPS::OnDeltaposSpinHour)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MIN, &CPanelGPS::OnDeltaposSpinMin)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SEC, &CPanelGPS::OnDeltaposSpinSec)
    ON_BN_CLICKED(IDC_BUTTON_START, &CPanelGPS::OnBnClickedButtonStart)
END_MESSAGE_MAP()


// CPanelGPS message handlers


void CPanelGPS::OnBnClickedButtonLive()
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

void CPanelGPS::OnBnClickedButtonStart()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_gpsStart = !m_gpsStart;
    UpdateGPSStartButtonText();

    bool isLiving = m_helperCamera->IsCapturing();

    if (isLiving)
    {
        m_helperCamera->StopCapturing();
    }

    if (m_gpsStart)
    {
        // Set GPS trigger mode
        // Must support TUCCM_TRIGGER_GPS mode, otherwise, it will be set back TUCCM_SEQUENCE mode
        TUCAM_TRIGGER_ATTR trigAttr;
        m_helperCamera->GetTrigger(trigAttr);
        trigAttr.nTgrMode = TUCCM_TRIGGER_GPS;
        m_helperCamera->SetTrigger(trigAttr);

        SetTimer(ID_TIMER_UPDATE_GPS, INTERVAL_UPDATE_GPS, NULL);
        EnableGPSPanel(TRUE);
        RefreshIntervalTime();
    }
    else
    {
        // Set sequence mode
        TUCAM_TRIGGER_ATTR trigAttr;
        m_helperCamera->GetTrigger(trigAttr);
        trigAttr.nTgrMode = TUCCM_SEQUENCE;
        m_helperCamera->SetTrigger(trigAttr);

        KillTimer(ID_TIMER_UPDATE_GPS);
        EnableGPSPanel(FALSE);
    }

    if (isLiving)
    {
        m_helperCamera->StartCapturing();
    }
}


void CPanelGPS::OnBnClickedButtonApply()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateData();

    if (m_interval < m_intervalMin)
    {
        m_interval = m_intervalMin;
    }

    CString text;
    m_canIntervalChange = false;
    text.Format(_T("%ull"), m_interval);
    GetDlgItem(IDC_EDIT_INTERVAL)->SetWindowText(text);
    m_canIntervalChange = true;

    UpdateFrameNumber();
    UpdateStartTime();
    UpdateIntervalTime();
    RefreshIntervalTime();

    m_helperCamera->SetPropValue(TUIDP_GPS_APPLY, 0x00);
}

void CPanelGPS::OnTimer(UINT_PTR nIDEvent)
{
    if (ID_TIMER_UPDATE_GPS == nIDEvent)
    {
        CString utcTime = GetUTCTime();
        GetDlgItem(IDC_EDIT_UTC)->SetWindowText(utcTime);

        CString latitude;
        CString longituede;
        GetLongitudeLatitude(longituede, latitude);

        GetDlgItem(IDC_LABEL_LATITUDE)->SetWindowText(latitude);
        GetDlgItem(IDC_LABEL_LONGITUDE)->SetWindowText(longituede);
    }

    CDialog::OnTimer(nIDEvent);
}

void CPanelGPS::OnDestroy()
{
    CDialogEx::OnDestroy();

    KillTimer(ID_TIMER_UPDATE_GPS);
}

void CPanelGPS::OnDeltaposSpinHour(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_hour = GetDlgItemInt(IDC_EDIT_HOUR);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_hour >= 23)
        {
            return;
        }

        m_hour++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_hour <= 0)
        {
            return;
        }

        m_hour--;
    }

    CString text;
    text.Format(_T("%d"), m_hour);
    GetDlgItem(IDC_EDIT_HOUR)->SetWindowText(text);

    *pResult = 0;
}


void CPanelGPS::OnDeltaposSpinMin(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_min = GetDlgItemInt(IDC_EDIT_MIN);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_min >= 59)
        {
            return;
        }

        m_min++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_min <= 0)
        {
            return;
        }

        m_min--;
    }

    CString text;
    text.Format(_T("%d"), m_min);
    GetDlgItem(IDC_EDIT_MIN)->SetWindowText(text);

    *pResult = 0;
}


void CPanelGPS::OnDeltaposSpinSec(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_sec = GetDlgItemInt(IDC_EDIT_SEC);

    if (pNMUpDown->iDelta < 0)
    {
        if (m_sec >= 59)
        {
            return;
        }

        m_sec++;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_sec <= 0)
        {
            return;
        }

        m_sec--;
    }

    CString text;
    text.Format(_T("%d"), m_sec);
    GetDlgItem(IDC_EDIT_SEC)->SetWindowText(text);

    *pResult = 0;
}


void CPanelGPS::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelGPS::UpdateGPSStartButtonText()
{
    CString text;
    text = m_gpsStart ? _T("GPS Stop") : _T("GPS Start");
    GetDlgItem(IDC_BUTTON_START)->SetWindowText(text);
}

void CPanelGPS::EnableGPSPanel(BOOL enabled)
{
    GetDlgItem(IDC_EDIT_UTC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_UTC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_ALTITUDE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_ALTITUDE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LONGITUDE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LONGITUDE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_LATITUDE)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_LATITUDE)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_START_TIME)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_HOUR)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_HOUR)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_HOUR)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_MIN)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_MIN)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_MIN)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_SEC)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_SEC)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_INTERVAL)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_INTERVAL)->EnableWindow(enabled);

    GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(enabled);
}

void CPanelGPS::UpdateStartTime()
{
    UpdateData();

    DWORD dwTime = (m_hour << 16) + (m_min << 8) + m_sec;

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_START_TIME, dwTime);
    }
}

void CPanelGPS::UpdateFrameNumber()
{
    UpdateData();

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_FRAME_NUMBER, (double)m_frames);
    }
}

void CPanelGPS::UpdateIntervalTime()
{
    UpdateData();

    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_interval < m_intervalMin)
    {
        m_interval = m_intervalMin;
    }

    m_helperCamera->SetPropValue(TUIDP_INTERVAL_TIME, (double)m_interval);
}

void CPanelGPS::RefreshIntervalTime()
{
    if (!m_gpsStart)
    {
        return;
    }

    if (nullptr == m_helperCamera)
    {
        return;
    }
   
    double rate = m_helperCamera->GetPropValue(TUIDP_FRAME_RATE);
    if (rate < 0.001)
    {
        return;
    }

    double time = 1000000 / rate;
    m_intervalMin = (UINT)ceil(time * 1.002) + 60;

    if (m_interval < m_intervalMin)
    {
        m_canIntervalChange = false;
        m_interval = m_intervalMin;

        CString text;
        text.Format(_T("%ull"), m_interval);
        GetDlgItem(IDC_EDIT_INTERVAL)->SetWindowText(text);

        m_canIntervalChange = true;
    }
}

CString CPanelGPS::GetUTCTime()
{
    if (nullptr == m_helperCamera)
    {
        return _T("");
    }

    // Get camera UTC time string value
    std::string utc;
    m_helperCamera->GetInfo(TUIDI_UTCTIME, utc);

    if (utc.empty())
    {
        return _T("");
    }

    std::wstring wUTC(utc.begin(), utc.end());
    CString utcTime(wUTC.c_str());

    // Set the display format
    utcTime.Insert(2, _T("-"));
    utcTime.Insert(5, _T("-"));
    utcTime.Insert(8, _T("-"));
    utcTime.Insert(11, _T(":"));
    utcTime.Insert(14, _T(":"));

    return utcTime;
}

void CPanelGPS::GetLongitudeLatitude(CString &longitude, CString &latitude)
{
    latitude = _T("");
    longitude = _T("");

    if (nullptr == m_helperCamera)
    {
        return;
    }

    // Get camera longitude and latitude string value
    std::string value;
    m_helperCamera->GetInfo(TUIDI_LONGITUDE_LATITUDE, value);

    if (value.empty())
    {
        return;
    }

    std::wstring wValue(value.begin(), value.end());
    CString lngAndLat(wValue.c_str());

    CString latitudeUnit;
    CString longitudeUnit;

    AfxExtractSubString(latitude, lngAndLat, 0, _T(','));
    AfxExtractSubString(longitude, lngAndLat, 2, _T(','));
    AfxExtractSubString(latitudeUnit, lngAndLat, 1, _T(','));

    longitudeUnit = lngAndLat.Right(1);

    TCHAR *end;
    double valLattitude = _tcstod(latitude.GetString(), &end);
    double valLongitude = _tcstod(longitude.GetString(), &end);

    // Parse the lattitude value
    auto tempValue = (int)valLattitude;
    valLattitude = (valLattitude - tempValue) * 60;
    latitude.Format(_T("%d¡ã%d¡ä%.3f¡å "), (int)(tempValue / 100), (int)(tempValue % 100), valLattitude);
    latitude += latitudeUnit;

    // Parse the longitude value
    tempValue = (int)valLongitude;
    valLongitude = (valLongitude - tempValue) * 60;
    longitude.Format(_T("%d¡ã%d¡ä%.3f¡å "), (int)(tempValue / 100), (int)(tempValue % 100), valLongitude);
    longitude += longitudeUnit;
}




