#include "PanelTriggerInput.h"
#include "ui_PanelTriggerInput.h"
#include <QMessageBox>

CPanelTriggerInput::CPanelTriggerInput(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelTriggerInput)
{
    ui->setupUi(this);
}

CPanelTriggerInput::~CPanelTriggerInput()
{
    delete ui;
}

void CPanelTriggerInput::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->pushButtonLive->setEnabled(enabled);

    ui->comboBoxTriggerMode->setEnabled(enabled);

    ui->comboBoxEdgeMode->setEnabled(enabled);

    ui->comboBoxExposureMode->setEnabled(enabled);

    ui->spinBoxSignalFilter->setEnabled(enabled);

    ui->spinBoxFramePerSignal->setEnabled(enabled);

    ui->pushButtonStop->setEnabled(enabled);

    ui->pushButtonOK->setEnabled(enabled);

    ui->spinBoxSec->setEnabled(enabled);

    ui->spinBoxMs->setEnabled(enabled);

    ui->spinBoxUs->setEnabled(enabled);
}

void CPanelTriggerInput::UpdateValue()
{
    if (nullptr == m_helperCamera || nullptr == m_helperTrigger)
    {
        return;
    }

    UpdateLiveButtonText();

    auto trigIn = m_helperTrigger->GetTriggerInput();
    ui->pushButtonSnap->setEnabled(TUCCM_TRIGGER_SOFTWARE == trigIn.nTgrMode ? TRUE : FALSE);

    ui->comboBoxTriggerMode->blockSignals(true);
    ui->comboBoxEdgeMode->blockSignals(true);
    ui->comboBoxExposureMode->blockSignals(true);
    ui->spinBoxFramePerSignal->blockSignals(true);
    ui->spinBoxSignalFilter->blockSignals(true);

    ui->comboBoxTriggerMode->setCurrentIndex(m_helperTrigger->GetTriggerModeIndex());

    ui->comboBoxEdgeMode->setCurrentIndex(trigIn.nEdgeMode);
    ui->comboBoxExposureMode->setCurrentIndex(trigIn.nExpMode);
    UpdateDelayTime(trigIn.nDelayTm);

    ui->spinBoxFramePerSignal->setValue(trigIn.nFrames);
    ui->spinBoxSignalFilter->setValue(m_helperCamera->GetCapaValue(TUIDC_SIGNALFILTER));

    ui->comboBoxTriggerMode->blockSignals(false);
    ui->comboBoxEdgeMode->blockSignals(false);
    ui->comboBoxExposureMode->blockSignals(false);
    ui->spinBoxFramePerSignal->blockSignals(false);
    ui->spinBoxSignalFilter->blockSignals(false);

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledExposureMode();
    EnabledSignalFilter();
    EnabledFramesPerSignal();

    //UpdateData(FALSE);
}

void CPanelTriggerInput::UpdateParameterRange()
{
    UpdateEdgeModeRange();
    UpdateTriggerModeRange();
    UpdateExposureModeRange();

    EnabledEdgeMode();
    EnabledDelayTime();
    EnabledExposureMode();
    EnabledSignalFilter();
    EnabledFramesPerSignal();
}

void CPanelTriggerInput::ApplyTrigger()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        on_pushButtonLive_clicked();
    }

    on_pushButtonLive_clicked();
}

void CPanelTriggerInput::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    ui->pushButtonLive->setText(m_helperCamera->IsCapturing() ? "Stop" : "Live");
}

void CPanelTriggerInput::UpdateTriggerModeRange()
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    StringList modes;
    m_helperTrigger->GetTriggerModeList(modes);

    auto count = (int)modes.size();

    ui->comboBoxTriggerMode->blockSignals(true);

    ui->comboBoxTriggerMode->clear();

    for (int i = 0; i < count; ++i)
    {
        ui->comboBoxTriggerMode->insertItem(i, QString::fromStdString(modes.at(i)));
    }

    ui->comboBoxTriggerMode->setCurrentIndex(0);

    ui->comboBoxTriggerMode->blockSignals(false);
}

void CPanelTriggerInput::UpdateExposureModeRange()
{
    ui->comboBoxExposureMode->blockSignals(true);
    ui->comboBoxExposureMode->clear();
    ui->comboBoxExposureMode->addItem("Timed");
    ui->comboBoxExposureMode->addItem("Width");
    ui->comboBoxExposureMode->setCurrentIndex(0);
    ui->comboBoxExposureMode->blockSignals(false);
}

void CPanelTriggerInput::EnabledEdgeMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledEdgeMode() ? TRUE : FALSE);
    ui->comboBoxEdgeMode->setEnabled(enabled);
}

void CPanelTriggerInput::EnabledDelayTime()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledDelayTime() ? TRUE : FALSE);

    ui->pushButtonOK->setEnabled(enabled);

    ui->spinBoxMs->setEnabled(enabled);

    ui->spinBoxUs->setEnabled(enabled);

    ui->spinBoxSec->setEnabled(enabled);
}

void CPanelTriggerInput::EnabledExposureMode()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledExposureMode() ? TRUE : FALSE);
    ui->comboBoxExposureMode->setEnabled(enabled);
}

void CPanelTriggerInput::EnabledSignalFilter()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledFramesPerSignal() ? TRUE : FALSE);

    ui->spinBoxSignalFilter->setEnabled(enabled);
}

void CPanelTriggerInput::EnabledFramesPerSignal()
{
    BOOL enabled = (nullptr == m_helperTrigger ? FALSE : TRUE);
    enabled = enabled && (m_helperTrigger->EnabledFramesPerSignal() ? TRUE : FALSE);

    ui->spinBoxFramePerSignal->setEnabled(enabled);
    ui->pushButtonStop->setEnabled(enabled);
}

void CPanelTriggerInput::UpdateEdgeModeRange()
{
    ui->comboBoxEdgeMode->blockSignals(true);
    ui->comboBoxEdgeMode->clear();
    ui->comboBoxEdgeMode->addItem("Falling");
    ui->comboBoxEdgeMode->addItem("Rising");
    ui->comboBoxEdgeMode->setCurrentIndex(1);
    ui->comboBoxEdgeMode->blockSignals(false);
}

void CPanelTriggerInput::UpdateDelayTime(long time)
{
    int delaySec = (time / (1000 * 1000)) % 60;
    int delayMs = (time / 1000) % 1000;
    int delayUs = time % 1000;
    ui->spinBoxSec->setValue(delaySec);
    ui->spinBoxMs->setValue(delayMs);
    ui->spinBoxUs->setValue(delayUs);
}

void CPanelTriggerInput::SetDelayTime()
{
    int delaySec = ui->spinBoxSec->value();
    int delayMs = ui->spinBoxMs->value();
    int delayUs = ui->spinBoxUs->value();

    int delayTime = delaySec * 1000 * 1000 + delayMs * 1000 + delayUs;

    if (delayTime > 10000000)
    {
        delayTime = 10000000;
        delaySec = 10;
        delayMs = 0;
        delayUs = 0;
    }

    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetDelayTime(delayTime);
}

void CPanelTriggerInput::SetSignalFilter()
{
}

void CPanelTriggerInput::on_comboBoxTriggerMode_currentIndexChanged(int index)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetTriggerMode(index);

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::on_comboBoxExposureMode_currentIndexChanged(int index)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetExposureMode(index);

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::on_comboBoxEdgeMode_currentIndexChanged(int index)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetEdgeMode(index);

    UpdateValue();
    ApplyTrigger();
}

void CPanelTriggerInput::on_pushButtonSnap_clicked()
{
    if (nullptr != m_helperTrigger)
    {
        m_helperTrigger->DoSoftwareTrigger();
    }
}

void CPanelTriggerInput::on_pushButtonStop_clicked()
{
    ApplyTrigger();
}

void CPanelTriggerInput::on_spinBoxFramePerSignal_valueChanged(int value)
{
    if (nullptr == m_helperTrigger)
    {
        return;
    }

    m_helperTrigger->SetFramesPerSignal(value);
    ApplyTrigger();
}

void CPanelTriggerInput::on_spinBoxSignalFilter_valueChanged(int value)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;
    if (!m_helperCamera->GetCapaRange(TUIDC_SIGNALFILTER, minValue, maxValue, step))
    {
        return;
    }

    value = min(max(value, minValue), maxValue);
    m_helperCamera->SetCapaValue(TUIDC_SIGNALFILTER, value);
}

void CPanelTriggerInput::on_pushButtonOK_clicked()
{
    SetDelayTime();

    ApplyTrigger();
}

void CPanelTriggerInput::on_pushButtonLive_clicked()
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
