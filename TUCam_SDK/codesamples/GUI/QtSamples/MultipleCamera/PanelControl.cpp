#include "PanelControl.h"
#include "ui_PanelControl.h"
#include <QFileDialog>
#include <QRegExp>
#include <QRegExpValidator>
#include <QString>
#include <QValidator>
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

void CPanelControl::EnablePanel()
{
    auto enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    ui->pushButtonSave->setEnabled(enabled);

    ui->lineEditPath->setEnabled(enabled);
    ui->pushButtonGetDir->setEnabled(enabled);

    ui->lineEditName->setEnabled(enabled);

    ui->spinBoxFrames->setEnabled(enabled);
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
        ui->comboBoxAeMode->setCurrentIndex(0);
        EnableAutoExposure(FALSE);
    }
    else
    {
        ui->comboBoxAeMode->setCurrentIndex(1);
        EnableAutoExposure(TRUE);
        m_TimerId = this->startTimer(1000);
    }

    if (nullptr == m_helperSave)
    {
        return;
    }

    ui->spinBoxFrames->setValue(m_helperSave->GetFrames());

    auto name = m_helperSave->GetName();
    m_name = QString::fromStdString(name);
    ui->lineEditName->setText(m_name);

    auto path = m_helperSave->GetPath();
    m_path = QString::fromStdString(path);
    ui->lineEditPath->setText(m_path);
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
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperImageSave>(opCam);
        helper->SetHelperSavePointer(m_helperSave.get());

        connect(m_helperSave.get(), &CHelperImageSave::SaveStop, this, &CPanelControl::on_saveStop);
    }

    m_helperCamera = helper;
}

void CPanelControl::timerEvent(QTimerEvent *event)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (event->timerId() == m_TimerId)
    {
        // Get current auto exposure mode
        if (0 == m_helperCamera->GetCapaValue(TUIDC_ATEXPOSURE))
        {
            // Turn off the automatic exposure timer
            killTimer(m_TimerId);
        }

        // Update global gain value
        double gain = m_helperCamera->GetPropValue(TUIDP_GLOBALGAIN);
        ui->horizontalSliderGain->blockSignals(true);
        ui->horizontalSliderGain->setValue(gain);
        ui->horizontalSliderGain->blockSignals(false);

        // Update the exposure time value
        double exposure = m_helperCamera->GetPropValue(TUIDP_EXPOSURETM);
        UpdateExposureTime((unsigned long)(exposure * 1000));
    }
}

void CPanelControl::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    ui->pushButtonLive->setText(m_helperCamera->IsCapturing() ? "Stop" : "Live");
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

    // Update resolution range
    if (!m_helperCamera->GetCapaRange(TUIDC_RESOLUTION, minValue, maxValue, step))
    {
        ui->comboBoxResolution->setEnabled(false);
        return;
    }

    int count = maxValue - minValue + 1;

    ui->comboBoxResolution->clear();

    for (int i = 0; i < count; ++i)
    {
        std::string itemName;
        m_helperCamera->GetCapaValueText(TUIDC_RESOLUTION, itemName, i);

        ui->comboBoxResolution->insertItem(i, QString::fromStdString(itemName));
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

    // Update global gain range
    if (!m_helperCamera->GetPropRange(TUIDP_GLOBALGAIN, minValue, maxValue, step))
    {
        ui->horizontalSliderGain->setRange((int)minValue, (int)maxValue);
        return;
    }

    // Not support
    ui->horizontalSliderGain->setEnabled(false);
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

    ui->comboBoxAeMode->clear();
    ui->comboBoxAeMode->addItem("Manual");

    QString text = maxValue > 1 ? "AE Once" : "AE Continue";
    ui->comboBoxAeMode->addItem(text);

    ui->comboBoxAeMode->setCurrentIndex(0);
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

    ui->spinBoxUs->setSingleStep((int)(step * 1000 + 0.5f));
}

void CPanelControl::UpdateExposureTime(unsigned long exposure)
{
    // Exposure time converted to seconds, milliseconds, and microseconds
    int expUS = exposure % 1000;
    int expMS = (exposure / 1000) % 1000;
    int expSec = (exposure / (1000 * 1000));

    // Update edit control text
    ui->spinBoxSec->setValue(expSec);
    ui->spinBoxMs->setValue(expMS);
    ui->spinBoxUs->setValue(expUS);
}

void CPanelControl::EnableAutoExposure(bool isAuto)
{
    ui->spinBoxUs->setEnabled(!isAuto);

    ui->spinBoxMs->setEnabled(!isAuto);

    ui->spinBoxSec->setEnabled(!isAuto);

    ui->horizontalSliderGain->setEnabled(!isAuto);

    ui->pushButtonOk->setEnabled(!isAuto);
}

void CPanelControl::SetImageSavePath(const QString &dir)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    m_helperSave->SetPath(dir.toStdString());
}

void CPanelControl::SetImageSaveName(const QString &name)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    m_helperSave->SetName(name.toStdString());
}

void CPanelControl::SetImageSaveFrames(const int &frames)
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->SetFrames(frames);
    }
}

void CPanelControl::on_pushButtonOk_clicked()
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
        emit SignalUpdatePanelDraw();
    }

    UpdateLiveButtonText();
}

void CPanelControl::on_pushButtonSave_clicked()
{
    if (nullptr == m_helperSave || m_helperSave->IsSaving())
    {
        return;
    }

    m_name = ui->lineEditName->text();

    SetImageSaveName(m_name);
    SetImageSaveFrames(ui->spinBoxFrames->value());

    auto path = m_helperSave->GetPath();
    QString filePath = QString::fromStdString(path);

    // Whether the folder exists, create if it does not exist
    QDir dir(filePath);
    if (!dir.exists())
    {
        dir.mkdir(filePath);
    }

    m_helperSave->StartSaving();
    EnablePanel();
}

void CPanelControl::on_pushButtonGetDir_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(
                nullptr,
                "Select path",
                QString(),
                QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks );

    if (!dir.isEmpty())
    {
        ui->lineEditPath->setText(dir);

        SetImageSavePath(dir); // Replace with your actual function
    }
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
        m_TimerId = startTimer(1000);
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

void CPanelControl::on_spinBoxFrames_valueChanged(int value)
{
    SetImageSaveFrames(value);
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

void CPanelControl::on_saveStop()
{
    EnablePanel();
}

void CPanelControl::on_lineEditName_editingFinished()
{
    SetImageSaveName(ui->lineEditName->text());
}
