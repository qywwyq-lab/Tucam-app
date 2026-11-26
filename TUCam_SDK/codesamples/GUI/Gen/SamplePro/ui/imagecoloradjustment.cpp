#include "imagecoloradjustment.h"
#include "ui_imagecoloradjustment.h"
#include "camerainterfacemanager.h"
#include "genicammanager.h"
ImageColorAdjustment::ImageColorAdjustment(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ImageColorAdjustment)
{
    ui->setupUi(this);

    InitUI();
    GlobalAttachObserver(this);
}

ImageColorAdjustment::~ImageColorAdjustment()
{
    GlobalDetachObserver(this);
    delete ui;
}

//ch:观察相应的状态刷新 | en:Observer the status refresh
void ImageColorAdjustment::UpdateObserver(int message, void *param)
{
    switch (message)
    {
    case MESSAGE_UPDATE_UI:
        InitUI();
        break;
    default:
        break;
    }
}

//ch:初始化图像彩色调节界面 | en:Initialize the image color adjustment ui
void ImageColorAdjustment::InitUI()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    ui->checkBoxAWB->setVisible(CameraInterfaceManager::GetInstance()->IsSupportWhiteBalanceType());
    ui->groupBoxColor->setVisible(CameraInterfaceManager::GetInstance()->IsSupportWhiteBalanceType());

    UpdateUI();
}

//ch:更新图像彩色调节界面 | en:Update the image color adjustment ui
void ImageColorAdjustment::UpdateUI()
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    ui->checkBoxAWB->setChecked(CameraInterfaceManager::GetInstance()->GetAutoWhiteBalance());
}

void ImageColorAdjustment::on_checkBoxAWB_clicked(bool checked)
{
    if (NULL == CameraInterfaceManager::GetInstance())
    {
        return;
    }
    CameraInterfaceManager::GetInstance()->SetAutoWhiteBalance(checked);
    GenicamManager::GetInstance()->UpdateUI();
    UpdateUI();
}
