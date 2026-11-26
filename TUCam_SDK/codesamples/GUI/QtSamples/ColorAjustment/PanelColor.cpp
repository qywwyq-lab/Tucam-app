#include "PanelColor.h"
#include "ui_PanelColor.h"

CPanelColor::CPanelColor(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelColor)
{
    ui->setupUi(this);
}

CPanelColor::~CPanelColor()
{
    delete ui;
}

void CPanelColor::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->pushButtonLive->setEnabled(enabled);
    ui->pushButtonDefaultAll->setEnabled(enabled);

    ui->comboBoxAWBMode->setEnabled(enabled);

    ui->horizontalSliderRed->setEnabled(enabled);

    ui->horizontalSliderGreen->setEnabled(enabled);

    ui->horizontalSliderBlue->setEnabled(enabled);

    ui->horizontalSliderColorTemp->setEnabled(enabled);

    ui->horizontalSliderSaturation->setEnabled(enabled);

    ui->horizontalSliderHue->setEnabled(enabled);

    ui->horizontalSliderLight->setEnabled(enabled);
}

void CPanelColor::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    // Get current gain red value
    double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    ui->horizontalSliderRed->setValue(gainRed);
    ui->lineEditRed->setText(QString::number(gainRed, 'f', 1));

    // Get current gain green value
    double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
    ui->horizontalSliderGreen->setValue(gainGreen);
    ui->lineEditGreen->setText(QString::number(gainGreen, 'f', 1));

    // Get current gain blue value
    double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    ui->horizontalSliderBlue->setValue(gainBlue);
    ui->lineEditBlue->setText(QString::number(gainBlue, 'f', 1));

    // Get current hue value
    double hue = m_helperCamera->GetPropValue(TUIDP_HUE);
    ui->horizontalSliderHue->setValue(hue);
    ui->lineEditHue->setText(QString::number(hue));

    // Get current light value
    double light = m_helperCamera->GetPropValue(TUIDP_LIGHT);
    ui->horizontalSliderLight->setValue(light);
    ui->lineEditLight->setText(QString::number(light));

    // Get current saturation value
    double saturation = m_helperCamera->GetPropValue(TUIDP_SATURATION);
    ui->horizontalSliderSaturation->setValue(saturation);
    ui->lineEditSaturation->setText(QString::number(saturation));

    // Get current auto exposure mode
    if (0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        ui->comboBoxAWBMode->setCurrentIndex(0);
        EnableAutoWhiteBalance(FALSE);
    }
    else
    {
        ui->comboBoxAWBMode->setCurrentIndex(1);
        EnableAutoWhiteBalance(TRUE);
    }

    UpdataColorTemperature();
}

void CPanelColor::UpdateParameterRange()
{
    UpdateGainRedRange();
    UpdateGainBlueRange();
    UpdateGainGreenRange();
    UpdateAutoWhiteBalanceMode();
    UpdateColorTemperatureRange();

    UpdateHueRange();
    UpdateLightRange();
    UpdateSaturationRange();
}

void CPanelColor::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    QString text;
    text = m_helperCamera->IsCapturing() ? tr("Stop") : tr("Live");
    ui->pushButtonLive->setText(text);
}

void CPanelColor::UpdateGainRedRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain red range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 1))
    {
        // Is color camera
        m_isColor = TRUE;
        ui->horizontalSliderRed->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderRed->setEnabled(false);
}

void CPanelColor::UpdateGainBlueRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain red range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 3))
    {
        // Is color camera
        ui->horizontalSliderBlue->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderBlue->setEnabled(false);
}

void CPanelColor::UpdateGainGreenRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update global gain red range
    if (m_helperCamera->GetPropRange(TUIDP_CHNLGAIN, minValue, maxValue, step, 2))
    {
        // Is color camera
        ui->horizontalSliderGreen->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderGreen->setEnabled(false);
}

void CPanelColor::UpdateAutoWhiteBalanceMode()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Update auto whitebalance mode
    if (!m_helperCamera->GetCapaRange(TUIDC_ATWBALANCE, minValue, maxValue, step))
    {
        ui->comboBoxAWBMode->setEnabled(false);
        return;
    }
    ui->comboBoxAWBMode->clear();
    ui->comboBoxAWBMode->insertItem(0, tr("Manual"));
    QString text = maxValue > 1 ? tr("AWB Continue") : tr("AWB Once");
    ui->comboBoxAWBMode->insertItem(1, text);
    ui->comboBoxAWBMode->setCurrentIndex(0);
}

void CPanelColor::UpdateColorTemperatureRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update color temperature range
    if (m_helperCamera->GetPropRange(TUIDP_CLRTEMPERATURE, minValue, maxValue, step))
    {
        ui->horizontalSliderColorTemp->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderColorTemp->setEnabled(false);
}

void CPanelColor::UpdateHueRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update color temperature range
    if (m_helperCamera->GetPropRange(TUIDP_HUE, minValue, maxValue, step))
    {
        ui->horizontalSliderHue->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderHue->setEnabled(false);
}

void CPanelColor::UpdateLightRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update color temperature range
    if (m_helperCamera->GetPropRange(TUIDP_LIGHT, minValue, maxValue, step))
    {
        ui->horizontalSliderLight->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderLight->setEnabled(false);
}

void CPanelColor::UpdateSaturationRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update color temperature range
    if (m_helperCamera->GetPropRange(TUIDP_SATURATION, minValue, maxValue, step))
    {
        ui->horizontalSliderSaturation->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderSaturation->setEnabled(false);
}

void CPanelColor::UpdataColorTemperature()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int gainRed = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    int gainBlue = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    int gainGreen = (int)m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);

    int value = m_helperCamera->GetColorTemperatureByChannelGain(gainRed, gainGreen, gainBlue);

    // Not support
    if (value < 0)
    {
        return;
    }

    std::string color = "";
    m_helperCamera->GetPropValueText(TUIDP_CLRTEMPERATURE, color, value);
    ui->horizontalSliderColorTemp->setValue(value);
    ui->lineEditColorTemp->setText(QString::fromStdString(color));
}

void CPanelColor::EnableAutoWhiteBalance(bool isAuto)
{
    BOOL enabled = m_isColor && !isAuto;

    ui->horizontalSliderRed->setEnabled(enabled);
    ui->horizontalSliderGreen->setEnabled(enabled);
    ui->horizontalSliderBlue->setEnabled(enabled);
    ui->horizontalSliderColorTemp->setEnabled(enabled);
}

void CPanelColor::on_pushButtonLive_clicked()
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

void CPanelColor::on_comboBoxAWBMode_currentIndexChanged(int index)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int step = 0;
    int minValue = 0;
    int maxValue = 0;

    // Determine whether it is a continuous auto white balance or a single auto white balance
    if (0 != index && m_helperCamera->GetCapaRange(TUIDC_ATWBALANCE, minValue, maxValue, step))
    {
        index = (maxValue > 1) ? 2 : 1;
    }

    // Enable auto white balance before turning on the timer
    m_helperCamera->SetCapaValue(TUIDC_ATWBALANCE, index);
    EnableAutoWhiteBalance((0 == index ? FALSE : TRUE));

    if (0 != index)
    {
        return;
    }

    // Get current gain red value
    double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
    ui->horizontalSliderRed->setValue(gainRed);
    ui->lineEditRed->setText(QString::number(gainRed, 'f', 1));

    // Get current gain green value
    double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
    ui->horizontalSliderGreen->setValue(gainGreen);
    ui->lineEditGreen->setText(QString::number(gainGreen, 'f', 1));

    // Get current gain blue value
    double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
    ui->horizontalSliderBlue->setValue(gainBlue);
    ui->lineEditBlue->setText(QString::number(gainBlue, 'f', 1));

    // Update the color temperature value
    UpdataColorTemperature();
}

void CPanelColor::on_pushButtonDefaultAll_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double propValue;

    // Set default gain red value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 1))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 1);
    }

    // Set default gain green value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 2))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 2);
    }

    // Set default gain blue value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CHNLGAIN, propValue, 3))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, propValue, 3);
    }

    // Set default light value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LIGHT, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, propValue);
    }

    // Set default saturation value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SATURATION, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, propValue);
    }

    // Set default hue value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_HUE, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_HUE, propValue);
    }

    // Set default light value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LIGHT, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, propValue);
    }

    // Set default saturation value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SATURATION, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, propValue);
    }

    int capaValue;

    // Set default white balance
    if (m_helperCamera->GetCapaDefaultValue(TUIDC_ATWBALANCE, capaValue))
    {
        m_helperCamera->SetCapaValue(TUIDC_ATWBALANCE, capaValue);
    }

    UpdateValue();
}

void CPanelColor::on_horizontalSliderRed_valueChanged(int value)
{
    ui->lineEditRed->setText(QString("%1").arg(value / 2.0, 2, 'f', 1));

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, value, 1);
        UpdataColorTemperature();
    }
}

void CPanelColor::on_horizontalSliderGreen_valueChanged(int value)
{
    ui->lineEditGreen->setText(QString("%1").arg(value / 2.0, 2, 'f', 1));

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, value, 2);
        UpdataColorTemperature();
    }
}

void CPanelColor::on_horizontalSliderBlue_valueChanged(int value)
{
    ui->lineEditBlue->setText(QString("%1").arg(value / 2.0, 2, 'f', 1));

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CHNLGAIN, value, 3);
        UpdataColorTemperature();
    }
}

void CPanelColor::on_horizontalSliderColorTemp_valueChanged(int value)
{
    ui->lineEditColorTemp->setText(QString::number(value));

    // Can only be set during manual white balance
    if (nullptr != m_helperCamera && 0 == m_helperCamera->GetCapaValue(TUIDC_ATWBALANCE))
    {
        m_helperCamera->SetPropValue(TUIDP_CLRTEMPERATURE, value);

        // Get current gain red value
        double gainRed = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 1);
        ui->horizontalSliderRed->setValue(gainRed);
        ui->lineEditRed->setText(QString::number(gainRed, 'f', 1));

        // Get current gain green value
        double gainGreen = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 2);
        ui->horizontalSliderGreen->setValue(gainGreen);
        ui->lineEditGreen->setText(QString::number(gainGreen, 'f', 1));

        // Get current gain blue value
        double gainBlue = m_helperCamera->GetPropValue(TUIDP_CHNLGAIN, 3);
        ui->horizontalSliderBlue->setValue(gainBlue);
        ui->lineEditBlue->setText(QString::number(gainBlue, 'f', 1));
    }
}

void CPanelColor::on_horizontalSliderSaturation_valueChanged(int value)
{
    ui->lineEditSaturation->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_SATURATION, (double)value);
    }
}

void CPanelColor::on_horizontalSliderHue_valueChanged(int value)
{
    ui->lineEditHue->setText(QString::number(value - 180));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_HUE, (double)value);
    }
}

void CPanelColor::on_horizontalSliderLight_valueChanged(int value)
{
    ui->lineEditLight->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_LIGHT, (double)value);
    }
}
