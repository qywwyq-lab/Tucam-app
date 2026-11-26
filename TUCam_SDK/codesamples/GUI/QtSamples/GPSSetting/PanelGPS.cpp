#include "PanelGPS.h"
#include "ui_PanelGPS.h"

CPanelGPS::CPanelGPS(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CPanelGPS)
    , m_hour(0)
    , m_min(0)
    , m_sec(0)
    , m_frames(0)
    , m_interval(0)
    , m_intervalMin(0)
    , m_gpsStart(false)
    , m_canIntervalChange(true)
{
    ui->setupUi(this);

    QIntValidator *validator = new QIntValidator(this);
    ui->lineEditFrameNumber->setValidator(validator);
    ui->lineEditIntervalTime->setValidator(validator);
}

CPanelGPS::~CPanelGPS()
{
    killTimer(m_updateGPSTimerId);
    delete ui;
}

void CPanelGPS::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateGPSTimerId)
    {
        QString utcTime = GetUTCTime();
        ui->lineEditUTC->setText(utcTime);

        QString latitude;
        QString longituede;
        GetLongitudeLatitude(longituede, latitude);

        ui->lineEditLatitude->setText(latitude);
        ui->lineEditLongitude->setText(longituede);
    }

    QWidget::timerEvent(event);
}

void CPanelGPS::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->pushButtonLive->setEnabled(enabled);
    ui->pushButtonGPSStart->setEnabled(enabled);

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

void CPanelGPS::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    QString text = m_helperCamera->IsCapturing() ? "Stop" : "Live";
    ui->pushButtonLive->setText(text);
}

void CPanelGPS::UpdateGPSStartButtonText()
{
    QString text;
    text = m_gpsStart ? "GPS Stop" : "GPS Start";
    ui->pushButtonGPSStart->setText(text);
}

void CPanelGPS::EnableGPSPanel(bool enabled)
{
    ui->lineEditUTC->setEnabled(enabled);

    ui->lineEditAltitude->setEnabled(enabled);

    ui->lineEditLongitude->setEnabled(enabled);

    ui->lineEditLatitude->setEnabled(enabled);

    ui->spinBoxHour->setEnabled(enabled);

    ui->spinBoxMin->setEnabled(enabled);

    ui->spinBoxSec->setEnabled(enabled);

    ui->lineEditFrameNumber->setEnabled(enabled);

    ui->lineEditIntervalTime->setEnabled(enabled);

    ui->pushButtonApply->setEnabled(enabled);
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

        ui->lineEditIntervalTime->setText(QString::number(m_interval));

        m_canIntervalChange = true;
    }
}

QString CPanelGPS::GetUTCTime()
{
    if (nullptr == m_helperCamera)
    {
        return "";
    }

    // Get camera UTC time string value
    std::string utc;
    m_helperCamera->GetInfo(TUIDI_UTCTIME, utc);

    if (utc.empty())
    {
        return "";
    }

    QString utcTime = QString::fromStdString(utc);

    // Set the display format
    utcTime.insert(2, "-");
    utcTime.insert(5, "-");
    utcTime.insert(8, "-");
    utcTime.insert(11, ":");
    utcTime.insert(14, ":");

    return utcTime;
}

void CPanelGPS::GetLongitudeLatitude(QString &longitude, QString &latitude)
{
    latitude = "";
    longitude = "";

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

    QString lngAndLat = QString::fromStdString(value);

    QString latitudeUnit;
    QString longitudeUnit;

    ExtractSubString(latitude, lngAndLat, 0, ',');
    ExtractSubString(longitude, lngAndLat, 2, ',');
    ExtractSubString(latitudeUnit, lngAndLat, 1, ',');

    longitudeUnit = lngAndLat.right(1);

    double valLattitude = latitude.toDouble();
    double valLongitude = longitude.toDouble();

    // Parse the lattitude value
    auto tempValue = (int)valLattitude;
    valLattitude = (valLattitude - tempValue) * 60;

    char latitudeTmp[128]{};
    sprintf_s(latitudeTmp, "%d°%d′%.3f″ ", (int)(tempValue / 100), (int)(tempValue % 100), valLattitude);
    latitude = QString(latitudeTmp);
    latitude += latitudeUnit;

    // Parse the longitude value
    tempValue = (int)valLongitude;
    valLongitude = (valLongitude - tempValue) * 60;

    char longitudeTmp[128]{};
    sprintf_s(longitudeTmp, "%d°%d′%.3f″ ", (int)(tempValue / 100), (int)(tempValue % 100), valLongitude);
    longitude = QString(longitudeTmp);
    longitude += longitudeUnit;
}

void CPanelGPS::UpdateData(bool bSaveAndValidate /*= true*/)
{
    if (bSaveAndValidate)
    {
        m_hour = ui->spinBoxHour->value();
        m_min = ui->spinBoxMin->value();
        m_sec = ui->spinBoxSec->value();
        m_frames = ui->lineEditFrameNumber->text().toUInt();
        m_interval = ui->lineEditIntervalTime->text().toUInt();
    }
}

bool CPanelGPS::ExtractSubString(QString &result, const QString &source, int index, const QChar &delimiter)
{
   QStringList substrings = source.split(delimiter);

   if (index >= 0 && index < substrings.size()) {
       result = substrings.at(index);
       return true;
   } else {
       result.clear();
       return false;
   }
}

void CPanelGPS::on_pushButtonLive_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        emit SignalStartLive(false);
    }
    else
    {
        m_helperCamera->StartCapturing();
        emit SignalStartLive(true);
    }

    UpdateLiveButtonText();
}

void CPanelGPS::on_pushButtonGPSStart_clicked()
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

        m_updateGPSTimerId = this->startTimer(INTERVAL_UPDATE_GPS);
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

        killTimer(m_updateGPSTimerId);
        m_updateGPSTimerId = 0;
        EnableGPSPanel(FALSE);
    }

    if (isLiving)
    {
        m_helperCamera->StartCapturing();
    }
}

void CPanelGPS::on_pushButtonApply_clicked()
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

    m_canIntervalChange = false;

    ui->lineEditIntervalTime->setText(QString::number(m_interval));

    m_canIntervalChange = true;

    UpdateFrameNumber();
    UpdateStartTime();
    UpdateIntervalTime();
    RefreshIntervalTime();

    m_helperCamera->SetPropValue(TUIDP_GPS_APPLY, 0x00);
}
