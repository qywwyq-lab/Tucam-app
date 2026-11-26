#include "PanelControl.h"
#include "ui_PanelControl.h"
#include <QMessageBox>

CPanelControl::CPanelControl(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelControl)
{
    ui->setupUi(this);
}

CPanelControl::~CPanelControl()
{
    delete ui;
}

void CPanelControl::SetHelperCameraPointer(CHelperCamera *helper)
{
    m_helperCamera = helper;
}

void CPanelControl::SlotOpenCamera(bool isOpen)
{
    ui->pushButtonLive->setEnabled(isOpen);
}

void CPanelControl::on_pushButtonLive_clicked()
{
    if (ui->pushButtonLive->text() == "Stop")
    {
        m_helperCamera->StopCapturing();
        ui->pushButtonLive->setText("Live");
        emit SignalStartLive(false);
    }
    else
    {
        if(!m_helperCamera->StartCapturing())
        {
            QMessageBox::warning(this, "GenICamAttribute", "TUCAM_Cap_Start failed!");
            return;
        }
        ui->pushButtonLive->setText("Stop");
        emit SignalStartLive(true);
    }
}
