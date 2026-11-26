#include "imageadjustment.h"
#include "ui_imageadjustment.h"
#include "camerainterfacemanager.h"

ImageAdjustment::ImageAdjustment(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::ImageAdjustment)
{
    ui->setupUi(this);

    GlobalAttachObserver(this);
    timeID = 0;
    timeIDDefault = 0;
    percent = 0;
    InitUI();
}

ImageAdjustment::~ImageAdjustment()
{
    GlobalDetachObserver(this);
    killTimer(timeID);
    qDebug("ImageAdjustment::~ImageAdjustment()");
    delete ui;
}

void ImageAdjustment::SetVisible(bool visible, QLabel *label, QSlider *slider, QLabel *value)
{
    label->setVisible(visible);
    slider->setVisible(visible);
    value->setVisible(visible);
}

void ImageAdjustment::SetEnable(bool enable, QLabel *label, QSlider *slider, QLabel *value)
{
    label->setEnabled(enable);
    slider->setEnabled(enable);
    value->setEnabled(enable);
}

void ImageAdjustment::SetSliderRange(double minvalue, double maxvalue, QSlider *slider)
{
    slider->blockSignals(true);
    slider->setRange(minvalue, maxvalue);
    slider->blockSignals(false);
}

void ImageAdjustment::SetSliderValue(int value, QSlider *slider, QLabel *label)
{
    slider->blockSignals(true);
    slider->setValue(value);
    slider->blockSignals(false);
    label->setText(QString::number(value));
}

void ImageAdjustment::timerEvent( QTimerEvent *event)
{
    if (timeID != event->timerId())
    {
        return;
    }

    UpdateLevelUI();
}

//ch:初始化图像调节界面 | en:Initialize the image adjustment ui
void ImageAdjustment::InitUI()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    ui->doubleSpinBoxPercentage->setSingleStep(0.1);
    ui->doubleSpinBoxPercentage->setSuffix(" %");

    SetVisible(CameraInterfaceManager::GetInstance()->IsSupportLeftLevel(), ui->labelValueLevelL, ui->horizontalSliderLevelL, ui->labelLevelLText);
    SetVisible(CameraInterfaceManager::GetInstance()->IsSupportRightLevel(), ui->labelValueLevelR, ui->horizontalSliderLevelR, ui->labelLevelRText);
    SetVisible(CameraInterfaceManager::GetInstance()->IsSupportContrast(), ui->labelContrastText, ui->horizontalSliderContrast, ui->labelContrast);
    SetVisible(CameraInterfaceManager::GetInstance()->IsSupportGamma(), ui->labelValueGamma, ui->horizontalSliderGamma, ui->labelGammaText);
    ui->checkBoxAutoLeft->setVisible(CameraInterfaceManager::GetInstance()->IsSupportAutoLevel());
    ui->checkBoxAutoRight->setVisible(CameraInterfaceManager::GetInstance()->IsSupportAutoLevel());
    ui->labelPercentage->setVisible(CameraInterfaceManager::GetInstance()->IsSupportAutoLevelPercent());
    ui->doubleSpinBoxPercentage->setVisible(CameraInterfaceManager::GetInstance()->IsSupportAutoLevelPercent());

    double minValue, maxValue;

    CameraInterfaceManager::GetInstance()->GetAutoLevelPercentRange(minValue, maxValue);
    ui->doubleSpinBoxPercentage->setRange(minValue / 100.0, maxValue / 100.0);

    CameraInterfaceManager::GetInstance()->GetLeftLevelRange(minValue, maxValue);
    SetSliderRange(minValue, maxValue, ui->horizontalSliderLevelL);

    CameraInterfaceManager::GetInstance()->GetRightLevelRange(minValue, maxValue);
    SetSliderRange(minValue, maxValue, ui->horizontalSliderLevelR);

    CameraInterfaceManager::GetInstance()->GetContrastRange(minValue, maxValue);
    SetSliderRange(minValue, maxValue, ui->horizontalSliderContrast);

    CameraInterfaceManager::GetInstance()->GetGammaRange(minValue, maxValue);
    SetSliderRange(minValue, maxValue, ui->horizontalSliderGamma);

    UpdateUI();
    this->setVisible(!CameraInterfaceManager::GetInstance()->GetCallBackRawImageEnable());
}

//ch:更新图像调节界面 | en:Update the image adjustment ui
void ImageAdjustment::UpdateUI()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    SetSliderValue(CameraInterfaceManager::GetInstance()->GetLeftLevel(), ui->horizontalSliderLevelL, ui->labelValueLevelL);
    SetSliderValue(CameraInterfaceManager::GetInstance()->GetRightLevel(), ui->horizontalSliderLevelR, ui->labelValueLevelR);
    SetSliderValue(CameraInterfaceManager::GetInstance()->GetContrast(), ui->horizontalSliderContrast, ui->labelContrast);
    UpdateAutoLevelPercent();

    int value = CameraInterfaceManager::GetInstance()->GetGamma();
    ui->horizontalSliderGamma->blockSignals(true);
    ui->horizontalSliderGamma->setValue(value);
    ui->horizontalSliderGamma->blockSignals(false);
    ui->labelValueGamma->setText(QString::number(value / 100.0, 'f', 2));

    ui->checkBoxAutoLeft->setChecked(CameraInterfaceManager::GetInstance()->IsAutoLeftLevel());
    ui->checkBoxAutoRight->setChecked(CameraInterfaceManager::GetInstance()->IsAutoRightLevel());

    SetEnable(!CameraInterfaceManager::GetInstance()->IsAutoLeftLevel(), ui->labelValueLevelL, ui->horizontalSliderLevelL, ui->labelLevelLText);
    SetEnable(!CameraInterfaceManager::GetInstance()->IsAutoRightLevel(), ui->labelValueLevelR, ui->horizontalSliderLevelR, ui->labelLevelRText);
    RefreshTimeID();
}

//ch:刷出左右色阶界面 | en:Update level ui
void ImageAdjustment::UpdateLevelUI()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    if (CameraInterfaceManager::GetInstance()->IsAutoLeftLevel())
    {
        SetSliderValue(CameraInterfaceManager::GetInstance()->GetLeftLevel(), ui->horizontalSliderLevelL, ui->labelValueLevelL);
    }

    if (CameraInterfaceManager::GetInstance()->IsAutoRightLevel())
    {
        SetSliderValue(CameraInterfaceManager::GetInstance()->GetRightLevel(), ui->horizontalSliderLevelR, ui->labelValueLevelR);
    }
}

//ch:自动色阶定时器刷新 | en:Autolevel timer refresh
void ImageAdjustment::RefreshTimeID()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

   int autoLevel = CameraInterfaceManager::GetInstance()->GetAutoLevel();

   if (0 == autoLevel)
   {
       killTimer(timeID);
       timeID = 0;
   }
   else
   {
       timeID = this->startTimer(1000);
   }
}

//ch:更新自动色阶忽略百分比值界面值 | en:Update the auto level ignore percentage value UI
void ImageAdjustment::UpdateAutoLevelPercent()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    percent = CameraInterfaceManager::GetInstance()->GetAutoLevelPercent() / 100.0;
    ui->doubleSpinBoxPercentage->blockSignals(true);
    ui->doubleSpinBoxPercentage->setValue(percent);
    ui->doubleSpinBoxPercentage->blockSignals(false);
}

//ch:更新色阶的范围值 | en:Update the level range
void ImageAdjustment::UpdateLevelsRange()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    double minValue, maxValue;
    CameraInterfaceManager::GetInstance()->GetLeftLevelRange(minValue, maxValue);
    if (ui->horizontalSliderLevelL->minimum() != minValue || ui->horizontalSliderLevelL->maximum() != maxValue)
    {
        SetSliderRange(minValue, maxValue, ui->horizontalSliderLevelL);
    }

    CameraInterfaceManager::GetInstance()->GetRightLevelRange(minValue, maxValue);
    if (ui->horizontalSliderLevelR->minimum() != minValue || ui->horizontalSliderLevelR->maximum() != maxValue)
    {
        SetSliderRange(minValue, maxValue, ui->horizontalSliderLevelR);
    }

    SetSliderValue(CameraInterfaceManager::GetInstance()->GetLeftLevel(), ui->horizontalSliderLevelL, ui->labelValueLevelL);
    SetSliderValue(CameraInterfaceManager::GetInstance()->GetRightLevel(), ui->horizontalSliderLevelR, ui->labelValueLevelR);
}

//ch:观察相应的状态刷新 | en:Observer the status refresh
void ImageAdjustment::UpdateObserver(int message, void *param)
{
    switch (message)
    {
    case MESSAGE_UPDATE_UI:
        InitUI();
        break;
    case MESSAGE_UPDATE_LEVELS_RANGE:
        UpdateLevelsRange();
        break;
    case MESSAGE_CAMERA_CONNECT:
        if (0 != timeIDDefault)
        {
            timeID = this->startTimer(1000);
        }
        break;
    case MESSAGE_CAMERA_DISCONNECT:
        timeIDDefault = timeID;
        if (0 != timeID)
        {
            killTimer(timeID);
            timeID = 0;
        }
        break;
    case MESSAGE_IMAGEADJUST_VISIBLE:
        this->setVisible(!CameraInterfaceManager::GetInstance()->GetCallBackRawImageEnable());
        break;
    default:
        break;
    }
}

//ch:默认值 | en:Default
void ImageAdjustment::on_pushButtonDefault_clicked()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetDefaultAutoLevel();
    CameraInterfaceManager::GetInstance()->SetDefaultLeftLevel();
    CameraInterfaceManager::GetInstance()->SetDefaultRightLevel();
    CameraInterfaceManager::GetInstance()->SetDefaultAutoLevelPercent();

    CameraInterfaceManager::GetInstance()->SetDefaultGamma();
    CameraInterfaceManager::GetInstance()->SetDefaultContrast();

    UpdateUI();
}

//ch:自动左色阶使能 | en:Auto left level enable
void ImageAdjustment::on_checkBoxAutoLeft_clicked(bool checked)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetAutoLeftLevel(checked);

    if (!checked)
    {
        CameraInterfaceManager::GetInstance()->SetDefaultLeftLevel();
    }

    UpdateUI();
}

//ch:自动右色阶使能 | en:Auto right level enable
void ImageAdjustment::on_checkBoxAutoRight_clicked(bool checked)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetAutoRightLevel(checked);

    if (!checked)
    {
        CameraInterfaceManager::GetInstance()->SetDefaultRightLevel();
    }

    UpdateUI();
}

//ch:左色阶调整 | en:Left level value change
void ImageAdjustment::on_horizontalSliderLevelL_valueChanged(int value)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    int leftLevel = value;
    int rightLevel = ui->horizontalSliderLevelR->value();

    if (leftLevel >= rightLevel)
    {
        rightLevel = leftLevel + 1;
        CameraInterfaceManager::GetInstance()->SetRightLevel(rightLevel);
    }

    CameraInterfaceManager::GetInstance()->SetLeftLevel(value);
    UpdateUI();
}

//ch:右色阶调整 | en:Right level value change
void ImageAdjustment::on_horizontalSliderLevelR_valueChanged(int value)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    int leftLevel = ui->horizontalSliderLevelL->value();
    int rightLevel = value;

    if (leftLevel >= rightLevel)
    {
        leftLevel = max(rightLevel - 1, 0);
        CameraInterfaceManager::GetInstance()->SetLeftLevel(leftLevel);
    }

    CameraInterfaceManager::GetInstance()->SetRightLevel(value);
    UpdateUI();
}

//ch:伽马调整 | en:Gamma value change
void ImageAdjustment::on_horizontalSliderGamma_valueChanged(int value)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetGamma(value);
    UpdateUI();
}

//ch:对比度调整 | en:Contrast value change
void ImageAdjustment::on_horizontalSliderContrast_valueChanged(int value)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetContrast(value);
    UpdateUI();
}

//ch:自动色阶忽略百分比调整 | en:Auto ignore percentage value change
void ImageAdjustment::on_doubleSpinBoxPercentage_valueChanged(double arg1)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }

    int value = (int)(arg1 * 100);
    if (value >= 5 && percent < arg1)
    {
        value = (int)((arg1 + 0.02) * 100);
    }
    CameraInterfaceManager::GetInstance()->SetAutoLevelPercent(value);
    UpdateAutoLevelPercent();
}
