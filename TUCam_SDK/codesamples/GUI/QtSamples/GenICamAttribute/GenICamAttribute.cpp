#include "GenICamAttribute.h"
#include "ui_GenICamAttribute.h"
#include <QMessageBox>

CGenICamAttribute::CGenICamAttribute(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CGenICamAttribute)
{
    ui->setupUi(this);
    m_title = tr("GenICamAttribute");
    this->setWindowTitle(m_title);

    //start find camera
    m_cameraCount = m_helperCamera.InitApi(QCoreApplication::applicationDirPath().toUtf8().data());
    if (m_cameraCount <= 0)
    {
        QMessageBox::warning(this, tr("GenICamAttribute"), tr("can not find camera!"));
        return;
    }

    if(!m_helperCamera.OpenByIndex(0))
    {
        QMessageBox::warning(this, tr("GenICamAttribute"), tr("TUCAM_Dev_Open failed"));
        return;
    }
    UpdateTitle();
    ui->comboBoxVisibility->blockSignals(true);
    ui->comboBoxVisibility->addItem(tr("Beginner"));
    ui->comboBoxVisibility->addItem(tr("Expert"));
    ui->comboBoxVisibility->addItem(tr("Guru"));
    ui->comboBoxVisibility->setCurrentIndex(2);
    ui->comboBoxVisibility->blockSignals(false);
    ui->widgetControl->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetDraw->SetHelperCameraPointer(&m_helperCamera);
    ui->widgetControl->SlotOpenCamera(true);
    connect(ui->widgetControl, &CPanelControl::SignalStartLive, this, &CGenICamAttribute::SlotStartLive);

    InitAttributeWidget();
}

CGenICamAttribute::~CGenICamAttribute()
{
    delete ui;
}

void CGenICamAttribute::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateFrameRateTimerId)
    {
        this->setWindowTitle(QString("%1  %2fps").arg(m_title).arg(m_helperCamera.GetDrawingFrameRate(), 2, 'f', 2));
    }
}

void CGenICamAttribute::InitAttributeWidget()
{
    TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();
    m_panelAttributeDevice = new CPanelAttributeDevice(opCam, ui->tabWidget);
    m_panelAttributeDevice->show();
    m_panelAttributeDevice->SetParent((void *)this);
    m_panelAttributeDevice->SetOperatorMode((TU_VISIBILITY)(ui->comboBoxVisibility->currentIndex()));
    m_panelAttributeDevice->RefreshValue();
    //m_panelAttributeDevice->SetSlaveItemDisable();

    m_panelAttributeStream = new CPanelAttributeStream(opCam, ui->tabWidget);
    m_panelAttributeStream->show();
    m_panelAttributeStream->SetParent((void *)this);
    m_panelAttributeStream->RefreshValue();
    //m_panelAttributeStream->SetSlaveItemDisable();

    ui->tabWidget->addTab(m_panelAttributeDevice, tr("Device Properties"));
    ui->tabWidget->addTab(m_panelAttributeStream, tr("Stream Properties"));
}

void CGenICamAttribute::UpdateTitle()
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

void CGenICamAttribute::SlotStartLive(bool isLive)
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

void CGenICamAttribute::on_comboBoxVisibility_currentIndexChanged(int index)
{
    m_panelAttributeDevice->SetOperatorMode((TU_VISIBILITY)(index));
    m_panelAttributeDevice->RefreshValue();
}

void CGenICamAttribute::on_tabWidget_currentChanged(int index)
{
    ui->comboBoxVisibility->setEnabled(index == 0);
}
