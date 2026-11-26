#include "SingleCamera.h"
#include "ui_SingleCamera.h"
#include <QRegExp>
#include <QRegExpValidator>
#include <QString>
#include <QValidator>
#include <QMessageBox>

CSingleCamera::CSingleCamera(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::CSingleCamera)
{
    ui->setupUi(this);
    m_title = tr("SingleCamera");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    connect(ui->widgetInformation, &CPanelInformation::SignalCameraStatus, this, &CSingleCamera::SlotCameraOpen);
    connect(ui->widgetControl, &CPanelControl::SignalStartLive, this, &CSingleCamera::SlotStartLive);
    connect(ui->widgetControl, &CPanelControl::SignalStartLive, this, &CSingleCamera::SlotStartLive);
    connect(ui->widgetControl, &CPanelControl::UpdatePanelDraw, this, &CSingleCamera::SlotUpdatePanelDraw);

    ui->widgetInformation->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetInformation->EnumerateCameras();

    ui->widgetControl->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetControl->EnablePanel();

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
}

CSingleCamera::~CSingleCamera()
{
    killTimer(m_updateFrameRateTimerId);
    m_helperCamera.Close();
    m_helperCamera.UninitApi();
    delete ui;
}

void CSingleCamera::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CSingleCamera::UpdateTitle()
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

void CSingleCamera::SlotStartLive(bool isLive)
{
    if (isLive)
    {
        if (0 == m_updateFrameRateTimerId)
        {
            m_updateFrameRateTimerId = this->startTimer(1000);
        }
    }
    else
    {
        killTimer(m_updateFrameRateTimerId);
        m_updateFrameRateTimerId = 0;
        this->setWindowTitle(m_title);
    }
}

void CSingleCamera::SlotCameraOpen(bool isOpened)
{
    if (isOpened)
    {
        // After open camera, refresh control status
        ui->widgetControl->EnablePanel();
        ui->widgetControl->UpdateParameterRange();
        ui->widgetControl->UpdateValue();

        ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
        ui->widgetDraw->SlotOpenCamera(true);
        ui->widgetDraw->update();

        UpdateTitle();
    }
    else
    {
        // After close camera, refresh control status
        ui->widgetControl->UpdateValue();
        ui->widgetControl->EnablePanel();
        ui->widgetDraw->SlotOpenCamera(false);

        m_title = "SingleCamera";
        UpdateTitle();
    }

}

void CSingleCamera::SlotUpdatePanelDraw()
{
    ui->widgetDraw->update();
}


