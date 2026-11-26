#include "PanelControl.h"
#include "ui_PanelControl.h"
#include <QMessageBox>

CPanelControl::CPanelControl(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelControl)
{
    ui->setupUi(this);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &CPanelControl::on_timer);
}

CPanelControl::~CPanelControl()
{
    delete ui;
}

void CPanelControl::EnablePanel()
{
    BOOL isOpened = FALSE;
    BOOL isLiving = FALSE;

    if (nullptr != m_helperCamera)
    {
        if (m_helperCamera->IsOpened())
        {
            isOpened = TRUE;
        }

        if (m_helperCamera->IsCapturing())
        {
            isLiving = TRUE;
        }
    }

    ui->pushButtonLive->setEnabled(isOpened);

    ui->comboBoxResolution->setEnabled(isOpened);

    ui->comboBoxAeMode->setEnabled(isOpened);

    ui->lineEditGain->setEnabled(isOpened);
    ui->horizontalSliderGain->setEnabled(isOpened);

    ui->spinBoxMs->setEnabled(isOpened);
    ui->spinBoxUs->setEnabled(isOpened);
    ui->spinBoxSec->setEnabled(isOpened);

    ui->pushButtonExp->setEnabled(isOpened);
}

void CPanelControl::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    // Get current resolution
    int resolution = m_helperCamera->GetCapaValue(TUIDC_RESOLUTION);
    ui->comboBoxResolution->setCurrentIndex(resolution);

    // Get current global gain value
    double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
    ui->horizontalSliderGain->setValue(gain);

    // Get current exposure time
    double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
    UpdateExposureTime((unsigned long)(exposure * 1000));

    // Get current auto exposure mode
    if (0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
    {
        ui->comboBoxAeMode->blockSignals(true);
        ui->comboBoxAeMode->setCurrentIndex(0);
        ui->comboBoxAeMode->blockSignals(false);
        EnableAutoExposure(FALSE);
    }
    else
    {
        ui->comboBoxAeMode->blockSignals(true);
        ui->comboBoxAeMode->setCurrentIndex(1);
        ui->comboBoxAeMode->blockSignals(false);
        EnableAutoExposure(TRUE);
        timer->start(INTERVAL_UPDATE_AE);
    }
}

void CPanelControl::UpdateParameterRange()
{
    UpdateResolutionRange();
    UpdateGlobalGainRange();
    UpdateAutoExposureMode();
    UpdateExposureTimeRange();
}

void CPanelControl::SetHelperCameraPointer(CHelperCamera *helper)
{
    m_helperCamera = helper;
}

void CPanelControl::UpdateResolutionRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    if (!m_helperCamera->GetCapaRange(TUIDC_RESOLUTION, minValue, maxValue, step))
    {
        ui->comboBoxAeMode->setEnabled(false);
        ui->comboBoxResolution->setEnabled(false);

        return;
    }

    int count = maxValue - minValue + 1;

    ui->comboBoxResolution->clear();

    for (int i = 0; i < count; ++i)
    {
        std::string itemName;
        m_helperCamera->GetCapaValueText(TUIDC_RESOLUTION, itemName, i);

        ui->comboBoxResolution->addItem(QString::fromStdString(itemName));
    }

    ui->comboBoxResolution->setCurrentIndex(0);
}

void CPanelControl::UpdateGlobalGainRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    if (!m_helperCamera->GetPropRange(TUIDP_GLOBALGAIN, minValue, maxValue, step))
    {
        ui->horizontalSliderGain->setRange((int)minValue, (int)maxValue);
        return;
    }
    ui->horizontalSliderGain->setRange((int)minValue, (int)maxValue);
    ui->horizontalSliderGain->setValue((int)minValue);
    ui->lineEditGain->setText(QString::number((int)minValue));
}

void CPanelControl::UpdateAutoExposureMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Update auto exposure mode
    if (!m_helperCamera->GetCapaRange(TUIDC_ATEXPOSURE, minValue, maxValue, step))
    {
        ui->comboBoxAeMode->setEnabled(false);
        return;
    }

    ui->comboBoxAeMode->blockSignals(true);
    ui->comboBoxAeMode->clear();
    ui->comboBoxAeMode->addItem("Manual");

    QString text = maxValue > 1 ? "AE Once" : "AE Continue";
    ui->comboBoxAeMode->addItem(text);

    ui->comboBoxAeMode->setCurrentIndex(0);

    ui->comboBoxAeMode->blockSignals(false);
}

void CPanelControl::UpdateExposureTimeRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update exposure time range
    if (!m_helperCamera->GetPropRange(TUIDP_EXPOSURETM, minValue, maxValue, step))
    {
        return;
    }

    int expStep = (int)(step * 1000 + 0.5f);
    ui->spinBoxUs->setSingleStep(expStep);
}

void CPanelControl::UpdateExposureTime(unsigned long exposure)
{
    // Exposure time converted to seconds, milliseconds, and microseconds
    int expUS = exposure % 1000;
    int expMS = (exposure / 1000) % 1000;
    int expSec = (exposure / (1000 * 1000));

    // Update edit control text
    ui->spinBoxUs->setValue(expUS);
    ui->spinBoxMs->setValue(expMS);
    ui->spinBoxSec->setValue(expSec);
}

void CPanelControl::EnableAutoExposure(bool isAuto)
{
    ui->spinBoxUs->setEnabled(!isAuto);

    ui->spinBoxMs->setEnabled(!isAuto);

    ui->spinBoxSec->setEnabled(!isAuto);

    ui->lineEditGain->setEnabled(!isAuto);
    ui->horizontalSliderGain->setEnabled(!isAuto);

    ui->pushButtonExp->setEnabled(!isAuto);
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

        // Different resolutions have different display areas,
        //  and it is necessary to refresh the drawing area to avoid residual local images
        emit UpdatePanelDraw();
    }

    UpdateLiveButtonText();
}

void CPanelControl::on_comboBoxAeMode_currentIndexChanged(int index)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Determine whether it is a continuous auto exposure or a single auto exposure
    if (0 != index && m_helperCamera->GetCapaRange(TUIDC_ATEXPOSURE, minValue, maxValue, step))
    {
        index = (maxValue > 1) ? 2 : 1;
    }

    // Enable auto exposure before turning on the timer
    m_helperCamera->SetCapaValue(TUIDC_ATEXPOSURE, index);
    EnableAutoExposure((0 == index ? FALSE : TRUE));

    if (0 != index)
    {
        timer->start(INTERVAL_UPDATE_AE);
    }
    else
    {
        // Update global gain value
        double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
        ui->horizontalSliderGain->setValue(gain);

        // Update the exposure time value
        double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
        UpdateExposureTime((unsigned long)(exposure * 1000));
    }
}

void CPanelControl::on_comboBoxResolution_currentIndexChanged(int index)
{
    bool isLiving = m_helperCamera->IsCapturing();

    if (isLiving)
    {
        // If in living state, stop living first
        on_pushButtonLive_clicked();
    }

    // Set the camera resolution
    m_helperCamera->SetCapaValue(TUIDC_RESOLUTION, index);

    if (isLiving)
    {
        // Start capture
        on_pushButtonLive_clicked();
    }
}

void CPanelControl::on_timer()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // Get current auto exposure mode
    if (0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
    {
        // Turn off the automatic exposure timer
        timer->stop();
    }

    // Update global gain value
    double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
    ui->horizontalSliderGain->setValue(gain);

    // Update the exposure time value
    double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
    UpdateExposureTime((unsigned long)(exposure * 1000));
}

void CPanelControl::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    ui->pushButtonLive->setText(m_helperCamera->IsCapturing() ? "Stop" : "Live");
}

void CPanelControl::on_horizontalSliderGain_valueChanged(int value)
{
    ui->lineEditGain->setText(QString::number(value));

    // Can only be set during manual exposure
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
    {
        m_helperCamera->SetPropValue(TUIDP_GLOBALGAIN, (double)value);
    }
}

void CPanelControl::on_pushButtonExp_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int expSec = ui->spinBoxSec->value();
    int expMS = ui->spinBoxMs->value();
    int expUS = ui->spinBoxUs->value();

    if (expSec > 3600)
    {
        expSec = 3600;
    }

    // Calculate exposure time in microseconds
    unsigned long time = expSec * 1000 * 1000 + expMS * 1000 + expUS;

    // Convert to millisecond units
    double exposure = time / 1000.0f;

    m_helperCamera->SetPropValue(TUIDP_EXPOSURETM, exposure);
    exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);

    UpdateExposureTime((unsigned long)(exposure * 1000));
}
