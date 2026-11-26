#include "Trigger.h"
#include "ui_Trigger.h"
#include <QMessageBox>

CTrigger::CTrigger(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CTrigger)
{
    ui->setupUi(this);
    m_title = tr("Trigger");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("Trigger"), tr("TUCAM_Dev_Open failed"));
    }

    Init();
    UpdateTitle();
}

CTrigger::~CTrigger()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CTrigger::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CTrigger::Init()
{
    m_helperTrigger = std::make_unique<CHelperTrigger>(m_helperCamera.GetHandleParameter());

    ui->widgetInput->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetInput->SetHelperTriggerPointer(m_helperTrigger.get());
    ui->widgetInput->EnablePanel();
    ui->widgetInput->UpdateParameterRange();
    ui->widgetInput->UpdateValue();

    ui->widgetOutput->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetOutput->SetHelperTriggerPointer(m_helperTrigger.get());
    ui->widgetOutput->EnablePanel();
    ui->widgetOutput->UpdateParameterRange();
    ui->widgetOutput->UpdateValue();

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
    connect(ui->widgetInput, &CPanelTriggerInput::SignalStartLive, this, &CTrigger::SlotStartLive);

}

void CTrigger::UpdateTitle()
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

void CTrigger::SlotStartLive(bool isLive)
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
