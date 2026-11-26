#include "ImageProcessingAdjustment.h"
#include "ui_ImageProcessingAdjustment.h"
#include <QMessageBox>

CImageProcessingAdjustment::CImageProcessingAdjustment(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CImageProcessingAdjustment)
{
    ui->setupUi(this);
    m_title = tr("ImageProcessingAjustment");
    this->setWindowTitle(m_title);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("ImageProcessingAjustment"), tr("TUCAM_Dev_Open failed"));
    }

    Init();
    UpdateTitle();
}

CImageProcessingAdjustment::~CImageProcessingAdjustment()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CImageProcessingAdjustment::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CImageProcessingAdjustment::Init()
{
    ui->widgetImage->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetImage->EnablePanel();
    ui->widgetImage->UpdateParameterRange();
    ui->widgetImage->UpdateValue();

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
    connect(ui->widgetImage, &CPanelImage::SignalStartLive, this, &CImageProcessingAdjustment::SlotStartLive);
}

void CImageProcessingAdjustment::UpdateTitle()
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

void CImageProcessingAdjustment::SlotStartLive(bool isLive)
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
