#include "PanelScan.h"
#include "ui_PanelScan.h"

CPanelScan::CPanelScan(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelScan),
    m_helperCamera(nullptr),
    m_helperScan(nullptr)

{
    ui->setupUi(this);
}

CPanelScan::~CPanelScan()
{
    delete ui;
}

void CPanelScan::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;

    ui->pushButtonLive->setEnabled(enabled);

    enabled = enabled && ((nullptr == m_helperScan || !m_helperScan->SupportedRollingScan()) ? FALSE : TRUE);

    ui->labelStatus->setEnabled(enabled);
    ui->comboBoxStatus->setEnabled(enabled);

    ui->lineEditLineTimeDelay->setEnabled(enabled);
    ui->labelLineTimeDelay->setEnabled(enabled);
    ui->horizontalSliderLineTimeDelay->setEnabled(enabled);

    ui->lineEditSlitHeight->setEnabled(enabled);
    ui->labelSlitHeight->setEnabled(enabled);
    ui->horizontalSliderSlitHeight->setEnabled(enabled);

    ui->lineEditRollingSpeed->setEnabled(enabled);
    ui->labelRollingSpeed->setEnabled(enabled);

    ui->labelReadoutDirection->setEnabled(enabled);
    ui->comboBoxReadoutDirection->setEnabled(enabled);

    ui->labelReadoutDirReset->setEnabled(enabled);
    ui->comboBoxReadoutDirReset->setEnabled(enabled);
}

void CPanelScan::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    if (nullptr == m_helperScan)
    {
        return;
    }

    // Get the current rolling scan mode
    ui->comboBoxStatus->setCurrentIndex(m_helperScan->GetRollingScanMode());

    // Get the current line time delay value
    auto lineTime = (int)m_helperScan->GetLineIntervalTime();
    ui->horizontalSliderLineTimeDelay->setValue(lineTime);

    ui->lineEditLineTimeDelay->setText(QString("%1").arg(lineTime));

    // Get the current slit height value
    auto slitHeight = m_helperScan->GetSlitHeight();
    ui->horizontalSliderSlitHeight->setValue(slitHeight);

    ui->lineEditSlitHeight->setText(QString("%1").arg(slitHeight));

    // Get the rolling speed
    ui->lineEditRollingSpeed->setText(QString("%1").arg(m_helperScan->GetLineIntervalTime(), 0, 'f', 2));

    ui->comboBoxReadoutDirection->setCurrentIndex(m_helperScan->GetReadoutDirection());
    ui->comboBoxReadoutDirReset->setCurrentIndex(m_helperScan->GetReadoutDirectionReset());

    EnableRollingScan();
}

void CPanelScan::UpdateParameterRange()
{
    UpdateScanModeRange();
    UpdateDirectionRange();
    UpdateSlitHeightRange();
    UpdateLineTimeDelyaRange();
    UpdateDirectionResetRange();
}

void CPanelScan::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    QString text = m_helperCamera->IsCapturing() ? "Stop" : "Live";
    ui->pushButtonLive->setText(text);
}

void CPanelScan::UpdateScanModeRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList modes;
    m_helperScan->GetRollingScanModeList(modes);

    auto count = (int)modes.size();

    ui->comboBoxStatus->clear();

    for (int i = 0; i < count; ++i)
    {
        std::string name = modes.at(i);
        ui->comboBoxStatus->addItem(QString::fromStdString(name));
    }

    ui->comboBoxStatus->setCurrentIndex(0);
}

void CPanelScan::UpdateDirectionRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList directions;
    m_helperScan->GetReadoutDirectionList(directions);

    auto count = (int)directions.size();

    ui->comboBoxReadoutDirection->clear();

    for (int i = 0; i < count; ++i)
    {
        std::string name = directions.at(i);
        ui->comboBoxReadoutDirection->addItem(QString::fromStdString(name));
    }

    ui->comboBoxReadoutDirection->setCurrentIndex(0);
}

void CPanelScan::UpdateSlitHeightRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto slitHeightAttr = m_helperScan->GetSlitHeightAttr();

    ui->horizontalSliderSlitHeight->setTickInterval(1);
    ui->horizontalSliderSlitHeight->setSingleStep(slitHeightAttr.nValStep);
    ui->horizontalSliderSlitHeight->setRange(slitHeightAttr.nValMin, slitHeightAttr.nValMax);
}

void CPanelScan::UpdateLineTimeDelyaRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto lineTimeAttr = m_helperScan->GetLineTimeDelayAttr();

    ui->horizontalSliderLineTimeDelay->setTickInterval(1);
    ui->horizontalSliderLineTimeDelay->setRange(lineTimeAttr.nValMin, lineTimeAttr.nValMax);

    auto linetimedelay = m_helperScan->GetLineTimeDelay();
    ui->horizontalSliderLineTimeDelay->setValue(linetimedelay);
}

void CPanelScan::UpdateDirectionResetRange()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    StringList resets;
    m_helperScan->GetReadoutDirectionList(resets);

    auto count = (int)resets.size();

    ui->comboBoxReadoutDirReset->clear();

    for (int i = 0; i < count; ++i)
    {
        std::string name = resets.at(i);
        ui->comboBoxReadoutDirReset->addItem(QString::fromStdString(name));
    }

    ui->comboBoxReadoutDirReset->setCurrentIndex(0);
}

void CPanelScan::EnableRollingScan()
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    auto scanMode = m_helperScan->GetRollingScanMode();

    BOOL isDelayMode = (CHelperRollingScan::LINE_TIME_DELAY == scanMode ? TRUE : FALSE);
    ui->lineEditLineTimeDelay->setEnabled(isDelayMode);
    ui->labelLineTimeDelay->setEnabled(isDelayMode);
    ui->horizontalSliderLineTimeDelay->setEnabled(isDelayMode);

    BOOL isSlitHeightMode = (CHelperRollingScan::SLIT_HEIGHT == scanMode ? TRUE : FALSE);
    ui->lineEditSlitHeight->setEnabled(isSlitHeightMode);
    ui->labelSlitHeight->setEnabled(isSlitHeightMode);
    ui->horizontalSliderSlitHeight->setEnabled(isSlitHeightMode);


    int imgMode = m_helperCamera->GetCapaValue(TUIDC_IMGMODESELECT);
    bool isNonOffMode = (0x05 == imgMode) ? false : true;

    ui->lineEditRollingSpeed->setEnabled(isNonOffMode);
    ui->labelRollingSpeed->setEnabled(isNonOffMode);


    ui->comboBoxReadoutDirection->setEnabled(isNonOffMode);
    ui->comboBoxReadoutDirReset->setEnabled(isNonOffMode);

    if (m_helperScan->GetReadoutDirection() != TUCTD_DOWNUPCYC)
    {
        ui->comboBoxReadoutDirReset->setEnabled(false);
    }
}

void CPanelScan::on_pushButtonLive_clicked()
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

void CPanelScan::on_comboBoxStatus_currentIndexChanged(int index)
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetRollingScanMode(index);
    UpdateValue();
}

void CPanelScan::on_horizontalSliderLineTimeDelay_valueChanged(int value)
{
    ui->lineEditLineTimeDelay->setText(QString::number(value));
    if (nullptr != m_helperScan)
    {
        m_helperScan->SetLineTimeDelay(value);
        UpdateValue();
    }
}

void CPanelScan::on_horizontalSliderSlitHeight_valueChanged(int value)
{
    ui->lineEditSlitHeight->setText(QString::number(value));
    if (nullptr != m_helperScan)
    {
        m_helperScan->SetSlitHeight(value);
        UpdateValue();
    }
}

void CPanelScan::on_comboBoxReadoutDirection_currentIndexChanged(int index)
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetReadoutDirection(index);
    UpdateValue();
}

void CPanelScan::on_comboBoxReadoutDirReset_currentIndexChanged(int index)
{
    if (nullptr == m_helperScan)
    {
        return;
    }

    m_helperScan->SetReadoutDirectionReset(index);
    UpdateValue();
}
