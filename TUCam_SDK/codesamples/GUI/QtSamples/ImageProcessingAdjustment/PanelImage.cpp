#include "PanelImage.h"
#include "ui_PanelImage.h"

CPanelImage::CPanelImage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelImage)
{
    ui->setupUi(this);
}

CPanelImage::~CPanelImage()
{
    delete ui;
}

void CPanelImage::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->pushButtonLive->setEnabled(enabled);
    ui->pushButtonDefaultAll->setEnabled(enabled);

     ui->spinBoxAutoLevelIgnore->setEnabled(enabled);

     ui->checkBoxLevelL->setEnabled(enabled);
     ui->checkBoxLevelR->setEnabled(enabled);

     ui->horizontalSliderLevelL->setEnabled(enabled);

     ui->horizontalSliderLevelR->setEnabled(enabled);

     ui->horizontalSliderGamma->setEnabled(enabled);

     ui->horizontalSliderContrast->setEnabled(enabled);

     ui->horizontalSliderSharpen->setEnabled(enabled);

     ui->horizontalSliderOffset->setEnabled(enabled);

     ui->horizontalSliderPermeability->setEnabled(enabled);

     ui->horizontalSliderDPC->setEnabled(enabled);
}

void CPanelImage::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();
    UpdateIgnorePercentage();

    // Get current left level value
    double levelLeft = m_helperCamera->GetPropValue(TUIDP_LFTLEVELS);
    ui->horizontalSliderLevelL->setValue(levelLeft);

    // Get current right level value
    double levelRight = m_helperCamera->GetPropValue(TUIDP_RGTLEVELS);
    ui->horizontalSliderLevelR->setValue(levelRight);

    // Get current gamma value
    double gamma = m_helperCamera->GetPropValue(TUIDP_GAMMA);
    ui->horizontalSliderGamma->setValue(gamma);

    // Get current contrast value
    double contrast = m_helperCamera->GetPropValue(TUIDP_CONTRAST);
    ui->horizontalSliderContrast->setValue(contrast);

    // Get current sharpen value
    double sharpen = m_helperCamera->GetPropValue(TUIDP_SHARPNESS);
    ui->horizontalSliderSharpen->setValue(sharpen);

    // Get current offset value
    double offset = m_helperCamera->GetPropValue(TUIDP_BLACKLEVEL);
    ui->horizontalSliderOffset->setValue(offset);

    // Get current permeability value
    double permeability = m_helperCamera->GetPropValue(TUIDP_ENHANCE_STRENGTH);
    ui->horizontalSliderPermeability->setValue(permeability);

    // Get current dpc value
    double dpc = m_helperCamera->GetPropValue(TUIDP_DPCLEVEL);
    ui->horizontalSliderDPC->setValue(dpc);

    // Get current auto levels status
    int atLevels = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    ui->checkBoxLevelL->setChecked(atLevels & 0x01);
    ui->checkBoxLevelR->setChecked(atLevels & 0x02);

    UpdateAutoLevelsLeft();
    UpdateAutoLevelsRight();
}

void CPanelImage::UpdateParameterRange()
{
    UpdateLevelLeftRange();
    UpdateLevelRightRange();
    UpdateGammaRange();
    UpdateContrastRange();
    UpdateShaprenRange();
    UpdateOffsetRange();
    UpdatePermeabilityRange();
    UpdateDPCRange();
    UpdateIgnorePercentageStep();
}

void CPanelImage::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_updateLevelLeftTimerId)
    {
        // Get current left level value
        auto value = m_helperCamera->GetPropValue(TUIDP_LFTLEVELS);
        ui->horizontalSliderLevelL->setValue((int)value);
    }
    else if (event->timerId() == m_updateLevelRightTimerId)
    {
        // Get current right level value
        auto value = m_helperCamera->GetPropValue(TUIDP_RGTLEVELS);
        ui->horizontalSliderLevelR->setValue((int)value);
    }
}

void CPanelImage::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    QString text;
    text = m_helperCamera->IsCapturing() ? tr("Stop") : tr("Live");
    ui->pushButtonLive->setText(text);
}

void CPanelImage::UpdateLevelLeftRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_LFTLEVELS, minValue, maxValue, step))
    {
        ui->horizontalSliderLevelL->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderLevelL->setEnabled(false);
}

void CPanelImage::UpdateLevelRightRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_RGTLEVELS, minValue, maxValue, step))
    {
        ui->horizontalSliderLevelR->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderLevelR->setEnabled(false);
}

void CPanelImage::UpdateGammaRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_GAMMA, minValue, maxValue, step))
    {
        ui->horizontalSliderGamma->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderGamma->setEnabled(false);
}

void CPanelImage::UpdateContrastRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_CONTRAST, minValue, maxValue, step))
    {
        ui->horizontalSliderContrast->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderContrast->setEnabled(false);
}

void CPanelImage::UpdateShaprenRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_SHARPNESS, minValue, maxValue, step))
    {
        ui->horizontalSliderSharpen->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderSharpen->setEnabled(false);
}

void CPanelImage::UpdateOffsetRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_BLACKLEVEL, minValue, maxValue, step))
    {
        ui->horizontalSliderOffset->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderOffset->setEnabled(false);
}

void CPanelImage::UpdatePermeabilityRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_ENHANCE_STRENGTH, minValue, maxValue, step))
    {
        ui->horizontalSliderPermeability->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderPermeability->setEnabled(false);
}

void CPanelImage::UpdateDPCRange()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update left level value range
    if (m_helperCamera->GetPropRange(TUIDP_DPCLEVEL, minValue, maxValue, step))
    {
        ui->horizontalSliderDPC->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderDPC->setEnabled(false);
}

void CPanelImage::UpdateIgnorePercentage()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double percentage = m_helperCamera->GetPropValue(TUIDP_ATLEVEL_PERCENTAGE);

    ui->spinBoxAutoLevelIgnore->blockSignals(true);

    QString text;
    if (percentage < 1)
    {
        text = (tr("0%"));
    }
    else if (percentage < 10)
    {
        text = QString::number(percentage / 100.0, 'f', 2);
        ui->spinBoxAutoLevelIgnore->setDecimals(2);
    }
    else
    {
        text = QString::number(percentage / 100.0, 'f', 1);
        ui->spinBoxAutoLevelIgnore->setDecimals(1);
    }

    ui->spinBoxAutoLevelIgnore->setValue(text.toDouble());

    ui->spinBoxAutoLevelIgnore->blockSignals(false);

    m_lastPercentageValue = text.toDouble();
}

void CPanelImage::UpdateIgnorePercentageStep()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double step = 0;
    double minValue = 0;
    double maxValue = 0;

    // Update ignore percentage value range
    if (m_helperCamera->GetPropRange(TUIDP_ATLEVEL_PERCENTAGE, minValue, maxValue, step))
    {
        m_percentageStep = step;
        return;
    }

    // Not support
    ui->spinBoxAutoLevelIgnore->setEnabled(false);
}

void CPanelImage::SetIgnorePercentage(const double &value)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, (value * 100 + 0.005));
    UpdateIgnorePercentage();
}

void CPanelImage::UpdateAutoLevelsLeft()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    auto atLevles = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    auto enabledLeft = (atLevles & 0x01) ? FALSE : TRUE;

    ui->horizontalSliderLevelL->setEnabled(enabledLeft);

    if (ui->checkBoxLevelL->isChecked())
    {
        if (0 == m_updateLevelLeftTimerId)
        {
            m_updateLevelLeftTimerId = this->startTimer(1000);
        }
    }
    else
    {
        killTimer(m_updateLevelLeftTimerId);
        m_updateLevelLeftTimerId = 0;

        double propValue;
        m_helperCamera->GetPropDefaultValue(TUIDP_LFTLEVELS, propValue);
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, propValue);
        ui->horizontalSliderLevelL->setValue((int)propValue);
        ui->lineEditLevelL->setText(QString::number((int)propValue));
    }
}

void CPanelImage::UpdateAutoLevelsRight()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    auto atLevles = m_helperCamera->GetCapaValue(TUIDC_ATLEVELS);
    auto enabledLeft = (atLevles & 0x02) ? FALSE : TRUE;

    ui->horizontalSliderLevelR->setEnabled(enabledLeft);

    if (ui->checkBoxLevelR->isChecked())
    {
        if (0 == m_updateLevelLeftTimerId)
        {
            m_updateLevelRightTimerId = this->startTimer(1000);
        }
    }
    else
    {
        killTimer(m_updateLevelRightTimerId);
        m_updateLevelRightTimerId = 0;

        double propValue;
        m_helperCamera->GetPropDefaultValue(TUIDP_RGTLEVELS, propValue);
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, propValue);
        ui->horizontalSliderLevelR->setValue((int)propValue);
        ui->lineEditLevelR->setText(QString::number((int)propValue));
    }
}

void CPanelImage::on_pushButtonLive_clicked()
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

void CPanelImage::on_pushButtonDefaultAll_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    double propValue;

    // Set default
    if (m_helperCamera->GetPropDefaultValue(TUIDP_ATLEVEL_PERCENTAGE, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, propValue);
    }

    // Set default left level value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_LFTLEVELS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, propValue);
    }

    // Set default right level value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_RGTLEVELS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, propValue);
    }

    // Set default gamma value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_GAMMA, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_GAMMA, propValue);
    }

    // Set default contrast value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_CONTRAST, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_CONTRAST, propValue);
    }

    // Set default sharpen value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_SHARPNESS, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_SHARPNESS, propValue);
    }

    // Set default offset value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_BLACKLEVEL, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_BLACKLEVEL, propValue);
    }

    // Set default permeability value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_ENHANCE_STRENGTH, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_ENHANCE_STRENGTH, propValue);
    }

    // Set default dpc value
    if (m_helperCamera->GetPropDefaultValue(TUIDP_DPCLEVEL, propValue))
    {
        m_helperCamera->SetPropValue(TUIDP_DPCLEVEL, propValue);
    }

    int capaValue = 0;

    // Set default dpc value
    if (m_helperCamera->GetCapaDefaultValue(TUIDC_ATLEVELS, capaValue))
    {
        m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, capaValue);
    }

    UpdateValue();
}


void CPanelImage::on_spinBoxAutoLevelIgnore_valueChanged(double percentageValue)
{
    int value = (int)(m_lastPercentageValue * 100 + 0.005);

    if (percentageValue > m_lastPercentageValue)
    {
        if (2 == value)
        {
            value = 5;
        }
        else if (value <= 2)
        {
            value += 1;
        }
        else
        {
            value += (int)m_percentageStep;
        }
    }
    else if (percentageValue < m_lastPercentageValue)
    {
        if (10 == value)
        {
            value = 5;
        }
        else if (5 == value)
        {
            value = 2;
        }
        else if (value <= 2)
        {
            if (value <= 1)
            {
                value = 1;
            }
            else
            {
                value -= 1;
            }
        }
        else
        {
            value -= (int)m_percentageStep;
        }
    }

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_ATLEVEL_PERCENTAGE, value);
    }

    UpdateIgnorePercentage();
}

void CPanelImage::on_horizontalSliderLevelL_valueChanged(int value)
{
    ui->lineEditLevelL->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_LFTLEVELS, (double)value);
    }
}

void CPanelImage::on_horizontalSliderLevelR_valueChanged(int value)
{
    ui->lineEditLevelR->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_RGTLEVELS, (double)value);
    }
}

void CPanelImage::on_horizontalSliderGamma_valueChanged(int value)
{
    ui->lineEditGamma->setText(QString::number(value / 100.0, 'f', 2));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_GAMMA, (double)value);
    }
}

void CPanelImage::on_horizontalSliderContrast_valueChanged(int value)
{
    ui->lineEditContrast->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_CONTRAST, (double)value);
    }
}

void CPanelImage::on_horizontalSliderSharpen_valueChanged(int value)
{
    ui->lineEditSharpen->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_SHARPNESS, value);
    }
}

void CPanelImage::on_horizontalSliderOffset_valueChanged(int value)
{
    ui->lineEditOffset->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_BLACKLEVEL, value);
    }
}

void CPanelImage::on_horizontalSliderPermeability_valueChanged(int value)
{
    ui->lineEditPermeability->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_ENHANCE_STRENGTH, value);
    }
}

void CPanelImage::on_horizontalSliderDPC_valueChanged(int value)
{
    ui->lineEditDPC->setText(QString::number(value));

    if (nullptr != m_helperCamera)
    {
        m_helperCamera->SetPropValue(TUIDP_DPCLEVEL, value);
    }
}

void CPanelImage::on_checkBoxLevelL_toggled(bool checked)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int atLeft = checked ? 1 : 0;
    int atRight = ui->checkBoxLevelR->isChecked() ? 1 : 0;
    int atLevels = (atRight << 1) | atLeft;

    if (0 != atLevels)
    {
        // If auto levles turn on, the histogram statistics must be enabled
        // Enabled real-time histogram statistics may reduce frame rates
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 1);
    }
    else
    {
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 0);
    }

    m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, atLevels);
    UpdateAutoLevelsLeft();
}

void CPanelImage::on_checkBoxLevelR_toggled(bool checked)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    int atLeft = ui->checkBoxLevelL->isChecked() ? 1 : 0;
    int atRight = checked ? 1 : 0;
    int atLevels = (atRight << 1) | atLeft;

    if (0 != atLevels)
    {
        // If auto levles turn on, the histogram statistics must be enabled
        // Enabled real-time histogram statistics may reduce frame rates
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 1);
    }
    else
    {
        m_helperCamera->SetCapaValue(TUIDC_HISTC, 0);
    }

    m_helperCamera->SetCapaValue(TUIDC_ATLEVELS, atLevels);
    UpdateAutoLevelsRight();
}
