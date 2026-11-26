#include "ImageSaving.h"
#include "ui_ImageSaving.h"

#include <QMessageBox>

CImageSaving::CImageSaving(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ImageSaving)
{
    ui->setupUi(this);
    m_title = tr("ImageSaving");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("ImageSaving"), tr("Open camera failed!"));
    }

    Init();
    UpdateTitle();
}

CImageSaving::~CImageSaving()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CImageSaving::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CImageSaving::UpdateTitle()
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

void CImageSaving::Init()
{
    ui->widgetSave->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetSave->EnablePanel();
    ui->widgetSave->UpdateParameterRange();
    ui->widgetSave->UpdateValue();
    connect(ui->widgetSave, &CPanelSave::SignalStartLive, this, &CImageSaving::SlotStartLive);

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
}

void CImageSaving::SlotStartLive(bool isLive)
{
    ui->widgetDraw->SlotOpenCamera(true);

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

