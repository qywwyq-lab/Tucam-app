#include "videoconfigdialog.h"
#include "ui_videoconfigdialog.h"
#include "framemanager.h"

VideoConfigDialog::VideoConfigDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::VideoConfigDialog)
{
    ui->setupUi(this);
    setFixedWidth(240);
    setFixedHeight(140);

    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    SetBlockSignals(true);
    ui->comboBoxEncoder->addItems(FrameManager::GetInstance()->GetEncoderList());
    float minValue, maxValue;
    FrameManager::GetInstance()->GetPlayFpsRange(minValue, maxValue);
    ui->spinBoxPlayFPS->setRange(minValue, maxValue);
    UpdateUI();
}

void VideoConfigDialog::SetBlockSignals(bool block)
{
    ui->comboBoxEncoder->blockSignals(block);
    ui->spinBoxPlayFPS->blockSignals(block);
}

VideoConfigDialog::~VideoConfigDialog()
{
    delete ui;
}

//ch:更新录像配置界面 | en:Update the video config ui
void VideoConfigDialog::UpdateUI()
{
    SetBlockSignals(true);
    ui->comboBoxEncoder->setCurrentIndex(FrameManager::GetInstance()->GetEncoderIndex());
    ui->checkBoxPlayFPS->setChecked(FrameManager::GetInstance()->IsPlayFpsChecked());
    ui->spinBoxPlayFPS->setValue(FrameManager::GetInstance()->GetPlayFps());
    ui->spinBoxPlayFPS->setEnabled(ui->checkBoxPlayFPS->isChecked());
    SetBlockSignals(false);
}

//ch:选择编码器 | en:Select encoder value
void VideoConfigDialog::on_comboBoxEncoder_currentIndexChanged(int index)
{
    FrameManager::GetInstance()->SetEncoderIndex(index);
}

//ch:打开播放帧率 | en:Click play fps
void VideoConfigDialog::on_checkBoxPlayFPS_clicked(bool checked)
{
    FrameManager::GetInstance()->SetPlayFpsChecked(checked);
    UpdateUI();
}

//ch:关闭配置界面 | en:Close config ui
void VideoConfigDialog::on_pushButtonOK_clicked()
{
    close();
}

//ch:设置播放帧率 | en:Set play fps
void VideoConfigDialog::on_spinBoxPlayFPS_valueChanged(double arg1)
{
    FrameManager::GetInstance()->SetPlayFps((float)arg1);
}
