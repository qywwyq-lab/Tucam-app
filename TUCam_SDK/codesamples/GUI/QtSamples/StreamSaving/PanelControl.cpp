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

void CPanelControl::UpdateValue()
{
    UpdateLiveButtonText();
}

void CPanelControl::EnablePanel(BOOL forceEnabled /*= FALSE*/, BOOL forced /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    enabled = forced ? forceEnabled : enabled;

    ui->pushButtonLive->setEnabled(enabled);
}

void CPanelControl::on_pushButtonLive_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        emit SignalStartLive(false);
    }
    else
    {
        m_helperCamera->StartCapturing();
        emit SignalStartLive(true);
    }

    UpdateLiveButtonText();
}

void CPanelControl::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        ui->pushButtonLive->setText("Stop");
    }
    else
    {
         ui->pushButtonLive->setText("Live");
    }
}
