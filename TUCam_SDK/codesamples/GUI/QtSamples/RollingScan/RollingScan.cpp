#include "RollingScan.h"
#include "ui_RollingScan.h"

#include <QMessageBox>

CRollingScan::CRollingScan(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CRollingScan)
{
    ui->setupUi(this);
    m_title = tr("RollingScan");
    this->setWindowTitle(m_title);
    this->setFixedSize(900, 600);

    //start find camera
    m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("RollingScan"), tr("TUCAM_Dev_Open failed"));
    }

    Init();
    UpdateTitle();
}

CRollingScan::~CRollingScan()
{
    delete ui;

    m_helperCamera.Close();
    m_helperCamera.UninitApi();
}

void CRollingScan::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CRollingScan::UpdateTitle()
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

void CRollingScan::Init()
{
    m_helperScan = std::make_unique<CHelperRollingScan>(m_helperCamera.GetHandleParameter());

    ui->widgetScan->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetScan->SetHelperRollingScanPointer(m_helperScan.get());
    ui->widgetScan->EnablePanel();
    ui->widgetScan->UpdateParameterRange();
    ui->widgetScan->UpdateValue();

    connect(ui->widgetScan, &CPanelScan::SignalStartLive, this, &CRollingScan::SlotStartLive);

    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
}

void CRollingScan::SlotStartLive(bool isLive)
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

