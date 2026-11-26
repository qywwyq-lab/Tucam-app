#include "PanelTriggerOutput.h"
#include "ui_PanelTriggerOutput.h"

CPanelTriggerOutput::CPanelTriggerOutput(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelTriggerOutput)
{
    ui->setupUi(this);
}

CPanelTriggerOutput::~CPanelTriggerOutput()
{
    delete ui;
}

void CPanelTriggerOutput::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->comboBoxPort->setEnabled(enabled);

    ui->checkBoxPort->setEnabled(enabled);

    ui->comboBoxKind->setEnabled(enabled);

    ui->comboBoxEdgeMode->setEnabled(enabled);

    ui->pushButtonDelayOK->setEnabled(enabled);

    ui->spinBoxDelaySec->setEnabled(enabled);
    ui->spinBoxDelayMs->setEnabled(enabled);
    ui->spinBoxDelayUs->setEnabled(enabled);
    ui->spinBoxWidthSec->setEnabled(enabled);
    ui->spinBoxWidthMs->setEnabled(enabled);
    ui->spinBoxWidthUs->setEnabled(enabled);

    ui->pushButtonWidthOK->setEnabled(enabled);
}

void CPanelTriggerOutput::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // Get the current trigger output enable value
    int value = m_helperCamera->GetCapaValue(TUIDC_ENABLETRIOUT);
    ui->checkBoxPort->setChecked(value);

    auto trigOut = m_helperTrigger->GetTriggerOutput();

    ui->comboBoxPort->setCurrentIndex(trigOut.nTgrOutPort);
    ui->comboBoxKind->setCurrentIndex(m_helperTrigger->GetTriggerKindIndex());
    ui->comboBoxEdgeMode->setCurrentIndex(trigOut.nEdgeMode);

    UpdateWidthTime(trigOut.nWidth);
    UpdateDelayTime(trigOut.nDelayTm);

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledWidthTime();
}

void CPanelTriggerOutput::UpdateParameterRange()
{
    UpdatePortRange();
    UpdateKindRange();
    UpdateEdgeModeRange();

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledWidthTime();
}

void CPanelTriggerOutput::UpdatePortRange()
{
    StringList ports;
    m_helperTrigger->GetTriggerOutputPortList(ports);

    auto count = (int)ports.size();

    ui->comboBoxPort->clear();

    for (int i = 0; i < count; ++i)
    {
        ui->comboBoxPort->insertItem(i, QString::fromStdString(ports.at(i)));
    }

    ui->comboBoxPort->setCurrentIndex(0);
}

void CPanelTriggerOutput::UpdateKindRange()
{
    StringList kinds;
    m_helperTrigger->GetTriggerOutputKindList(kinds);

    auto count = (int)kinds.size();

    ui->comboBoxKind->clear();

    for (int i = 0; i < count; ++i)
    {
        ui->comboBoxKind->insertItem(i, QString::fromStdString(kinds.at(i)));
    }

    ui->comboBoxKind->setCurrentIndex(0);
}

void CPanelTriggerOutput::UpdateEdgeModeRange()
{
    ui->comboBoxEdgeMode->clear();
    ui->comboBoxEdgeMode->addItem("Falling");
    ui->comboBoxEdgeMode->addItem("Rising");
    ui->comboBoxEdgeMode->setCurrentIndex(1);
}

void CPanelTriggerOutput::EnabledEdgeMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputEdgeMode() ? TRUE : FALSE);
    ui->comboBoxEdgeMode->setEnabled(enabled);
}

void CPanelTriggerOutput::EnabledDelayTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputDelayTime() ? TRUE : FALSE);

    ui->spinBoxDelaySec->setEnabled(enabled);
    ui->spinBoxDelayMs->setEnabled(enabled);
    ui->spinBoxDelayUs->setEnabled(enabled);
    ui->pushButtonDelayOK->setEnabled(enabled);
}

void CPanelTriggerOutput::EnabledWidthTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledTriggerOutputWidthTime() ? TRUE : FALSE);

    ui->spinBoxWidthSec->setEnabled(enabled);
    ui->spinBoxWidthMs->setEnabled(enabled);
    ui->spinBoxWidthUs->setEnabled(enabled);
    ui->pushButtonWidthOK->setEnabled(enabled);
}

void CPanelTriggerOutput::SetDelayTime()
{
    int delaySec = ui->spinBoxDelaySec->value();
    int delayMs = ui->spinBoxDelayMs->value();
    int delayUs = ui->spinBoxDelayUs->value();

    int delayTime = delaySec * 1000 * 1000 + delayMs * 1000 + delayUs;

    if (delayTime > 10000000)
    {
        delayTime = 10000000;
        delaySec = 10;
        delayMs = 0;
        delayUs = 0;

        ui->spinBoxDelaySec->setValue(delaySec);
        ui->spinBoxDelayMs->setValue(delayMs);
        ui->spinBoxDelayUs->setValue(delayUs);
    }

    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetOutputDelayTime(delayTime);
}

void CPanelTriggerOutput::SetWidthTime()
{
    int widthSec = ui->spinBoxWidthSec->value();
    int widthMs = ui->spinBoxWidthMs->value();
    int widthUs = ui->spinBoxWidthUs->value();

    int widthTime = widthSec * 1000 * 1000 + widthMs * 1000 + widthUs;

    if (widthTime > 10000000)
    {
        widthTime = 10000000;
        widthSec = 10;
        widthMs = 0;
        widthUs = 0;

        ui->spinBoxWidthSec->setValue(widthSec);
        ui->spinBoxWidthMs->setValue(widthMs);
        ui->spinBoxWidthUs->setValue(widthUs);
    }

    if (widthTime < 1)
    {
        widthTime = 1;
        widthSec = 0;
        widthMs = 0;
        widthUs = 1;

        ui->spinBoxWidthSec->setValue(widthSec);
        ui->spinBoxWidthMs->setValue(widthMs);
        ui->spinBoxWidthUs->setValue(widthUs);
    }

    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetOutputWidthTime(widthTime);
}

void CPanelTriggerOutput::UpdateDelayTime(long time)
{
    int delaySec = (time / (1000 * 1000)) % 60;
    int delayMs = (time / 1000) % 1000;
    int delayUs = time % 1000;
    ui->spinBoxDelaySec->setValue(delaySec);
    ui->spinBoxDelayMs->setValue(delayMs);
    ui->spinBoxDelayUs->setValue(delayUs);
}

void CPanelTriggerOutput::UpdateWidthTime(long time)
{
    int widthSec = (time / (1000 * 1000)) % 60;
    int widthMs = (time / 1000) % 1000;
    int widthUs = time % 1000;
    ui->spinBoxWidthSec->setValue(widthSec);
    ui->spinBoxWidthMs->setValue(widthMs);
    ui->spinBoxWidthUs->setValue(widthUs);
}

void CPanelTriggerOutput::on_comboBoxPort_currentIndexChanged(int index)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetPort(index);
    UpdateValue();
}

void CPanelTriggerOutput::on_comboBoxKind_currentIndexChanged(int index)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetKind(index);
    UpdateValue();
}

void CPanelTriggerOutput::on_spinBoxDelaySec_valueChanged(int value)
{
    SetDelayTime();
}

void CPanelTriggerOutput::on_spinBoxDelayMs_valueChanged(int value)
{
    SetDelayTime();
}

void CPanelTriggerOutput::on_spinBoxDelayUs_valueChanged(int value)
{
    SetDelayTime();
}

void CPanelTriggerOutput::on_spinBoxWidthSec_valueChanged(int value)
{
    SetWidthTime();
}

void CPanelTriggerOutput::on_spinBoxWidthMs_valueChanged(int value)
{
    SetWidthTime();
}

void CPanelTriggerOutput::on_spinBoxWidthUs_valueChanged(int value)
{
    SetWidthTime();
}

void CPanelTriggerOutput::on_checkBoxPort_stateChanged(int state)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_helperCamera->SetCapaValue(TUIDC_ENABLETRIOUT, state == Qt::Checked);
}

void CPanelTriggerOutput::on_pushButtonDelayOK_clicked()
{
    SetDelayTime();
}

void CPanelTriggerOutput::on_pushButtonWidthOK_clicked()
{
    SetWidthTime();
}
