#include "DialogCamera.h"
#include "ui_DialogCamera.h"
#include <QMessageBox>
#include <sstream>
#include <iomanip>

CDialogCamera::CDialogCamera(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CDialogCamera)
{
    ui->setupUi(this);
    this->setFixedSize(900, 600);
}

CDialogCamera::~CDialogCamera()
{
    if (nullptr != m_helperCamera)
    {
        m_helperCamera->Close();
        m_helperCamera = nullptr;
    }

    emit SignalUpdatePanelMain(m_index);

    delete ui;
}

void CDialogCamera::UpdateTitle()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_titleText.isEmpty())
    {
        // Get the camera model
        std::string name;
        m_helperCamera->GetInfo(TUIDI_CAMERA_MODEL, name);

        // Get the serial number
        std::string value;
        m_helperCamera->ReadSN(value);
        value = value.empty() ? "" : " [" + value + "]";

        std::string title = name + value;
        m_titleText = QString::fromStdString(title);
    }

    this->setWindowTitle(m_titleText);
}

void CDialogCamera::OnClickSave()
{
    ui->widgetControl->on_pushButtonSave_clicked();
}

void CDialogCamera::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        UpdateFPS();
    }
}

void CDialogCamera::UpdateFPS()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    std::ostringstream ostream;
    ostream << std::fixed << std::setprecision(2) << m_helperCamera->GetDrawingFrameRate();

    QString titleFPS = QString::fromStdString(ostream.str());
    QString titleText = m_titleText + "  " + titleFPS + "fps";

    this->setWindowTitle(titleText);
}

void CDialogCamera::Init()
{
    ui->widgetControl->SetHelperCameraPointer(m_helperCamera);
    ui->widgetControl->UpdateParameterRange();
    ui->widgetControl->EnablePanel();
    ui->widgetControl->UpdateValue();

    ui->widgetDraw->SetHelperCameraPointer(m_helperCamera);
    ui->widgetDraw->SlotOpenCamera(true);

    connect(ui->widgetControl, &CPanelControl::SignalStartLive, this, &CDialogCamera::SlotStartLive);
    connect(ui->widgetControl, &CPanelControl::SignalUpdatePanelDraw, this, &CDialogCamera::SlotUpdatePanelDraw);

}

void CDialogCamera::SlotStartLive(bool isLive)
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
        UpdateTitle();
    }
}

void CDialogCamera::SlotUpdatePanelDraw()
{
    ui->widgetDraw->update();
}
