#include "StreamSaving.h"
#include "ui_StreamSaving.h"
#include <QMessageBox>
#include <sstream>
#include <iomanip>

StreamSaving::StreamSaving(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::StreamSaving)
{
    ui->setupUi(this);
    m_title = tr("StreamSaving");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("StreamSaving"), tr("TUCAM_Dev_Open failed"));
    }

    Init();
    UpdateTitle();
}

StreamSaving::~StreamSaving()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void StreamSaving::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        UpdateFPS();
    }
}

void StreamSaving::UpdateFPS()
{
    std::ostringstream ostream;
    ostream << std::fixed << std::setprecision(2) << ui->widgetSave->GetGrabingFrameRate();

    std::string fps = ostream.str();

    QString titleText = m_title + "  " + QString::fromStdString(fps) + "fps";

    this->setWindowTitle(titleText);
}

void StreamSaving::Init()
{
    ui->widgetControl->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetControl->EnablePanel();
    ui->widgetControl->UpdateValue();

    ui->widgetSave->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetSave->EnablePanel();
    ui->widgetSave->UpdateValue();
    ui->widgetSave->UpdateSaveFormat();

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);

    connect(ui->widgetControl, &CPanelControl::SignalStartLive, this, &StreamSaving::SlotStartLive);
}

void StreamSaving::UpdateTitle()
{
    // Get the camera model
    std::string name;
    m_helperCamera.GetInfo(TUIDI_CAMERA_MODEL, name);

    // Get the serial number
    std::string value;
    m_helperCamera.ReadSN(value);
    value = value.empty() ? "" : " [" + value + "]";

    std::string title = name + value;
    m_title = QString::fromStdString(title);

    this->setWindowTitle(m_title);
}

void StreamSaving::SlotStartLive(bool isLive)
{
    ui->widgetDraw->SlotOpenCamera(true);

    if (isLive)
    {
        if (0 == m_updateFrameRateTimerId)
        {
            ui->widgetSave->ResetFps();
            m_updateFrameRateTimerId = this->startTimer(1000);
        }
    }
    else
    {
        killTimer(m_updateFrameRateTimerId);
        m_updateFrameRateTimerId = 0;
        UpdateTitle();
    }
}
