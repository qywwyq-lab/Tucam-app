#include "ColorAjustment.h"
#include "ui_ColorAjustment.h"
#include <QMessageBox>

CColorAjustment::CColorAjustment(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CColorAjustment)
{
    ui->setupUi(this);
    m_title = tr("ColorAjustment");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
     m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("ColorAjustment"), tr("TUCAM_Dev_Open failed"));
    }

    UpdateTitle();
    ui->widgetColor->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetColor->EnablePanel();
    ui->widgetColor->UpdateParameterRange();
    ui->widgetColor->UpdateValue();

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);

    connect(ui->widgetColor, &CPanelColor::SignalStartLive, this, &CColorAjustment::SlotStartLive);
}

CColorAjustment::~CColorAjustment()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CColorAjustment::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CColorAjustment::UpdateTitle()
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

void CColorAjustment::SlotStartLive(bool isLive)
{
    ui->widgetDraw->SlotOpenCamera(true);

    if (isLive)
    {
        if (0 == m_updateFrameRateTimerId)
        {
            m_updateFrameRateTimerId = this->startTimer(1000);
        }
        update();
    }
    else
    {
        killTimer(m_updateFrameRateTimerId);
        m_updateFrameRateTimerId = 0;
        this->setWindowTitle(m_title);
    }
}
