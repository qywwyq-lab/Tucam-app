#include "imageinfowidget.h"
#include "ui_imageinfowidget.h"
#include "previewmanager.h"
#include "imageinfomanager.h"

ImageInfoWidget::ImageInfoWidget(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::ImageInfoWidget)
{
    ui->setupUi(this);
    setMouseTracking(true);
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    UpdateUI();

    GlobalAttachObserver(this);
}

//ch:更新图像信息界面 | en:Update the image info ui
void ImageInfoWidget::UpdateUI()
{
    ui->labelMousePosition->setVisible(ImageInfoManager::IsMousePositionVisible());
    ui->labelMousePositionValue->setVisible(ImageInfoManager::IsMousePositionVisible());
    ui->labelImageSize->setVisible(ImageInfoManager::IsImageSizeVisible());
    ui->labelImageSizeValue->setVisible(ImageInfoManager::IsImageSizeVisible());
    ui->labelZoomPercentage->setVisible(ImageInfoManager::IsZoomPercentageVisible());
    ui->labelZoomPercentageValue->setVisible(ImageInfoManager::IsZoomPercentageVisible());

    ui->labelGray->setVisible(ImageInfoManager::IsRGBValueVisible());
    ui->labelGrayValue->setVisible(ImageInfoManager::IsRGBValueVisible());
    ui->labelRGB->setVisible(ImageInfoManager::IsRGBValueVisible());
    ui->labelRGBValue->setVisible(ImageInfoManager::IsRGBValueVisible());

    if (PreviewManager::GetInstance()->GetImageInfoManager()->GetIsColorCamera())
    {
        ui->labelGray->hide();
        ui->labelGrayValue->hide();
    }
    else
    {
        ui->labelRGB->hide();
        ui->labelRGBValue->hide();
    }

    int count = 1;
    count += ImageInfoManager::IsMousePositionVisible();
    count += ImageInfoManager::IsRGBValueVisible();
    count += ImageInfoManager::IsImageSizeVisible();
    count += ImageInfoManager::IsZoomPercentageVisible();
    setFixedHeight(count * 20);
}

ImageInfoWidget::~ImageInfoWidget()
{
    GlobalDetachObserver(this);
    qDebug("ImageInfoWidget::~ImageInfoWidget()");
    delete ui;
}

void ImageInfoWidget::UpdateObserver(int message, void *param)
{
    switch (message)
    {
    case MESSAGE_UPDATE_IMAGE_INFO_UI:
    case MESSAGE_UPDATE_UI:
        UpdateUI();
        break;
    default:
        break;
    }
}

void ImageInfoWidget::ConnectWithImageDrawView(QObject *view)
{
    connect(view, SIGNAL(signalUpdateMousePosition(QPointF)), this, SLOT(slotUpdateMousePosition(QPointF)));
    connect(view, SIGNAL(signalUpdateImageGrayValueInfo()), this, SLOT(slotUpdateImageGrayValueInfo()));
    connect(view, SIGNAL(signalUpdateImageSize(QSize)), this, SLOT(slotUpdateImageSize(QSize)));
    connect(view, SIGNAL(signalUpdateZoomPercentage(double)), this, SLOT(slotUpdateZoomPercentage(double)));
}

//ch:显示鼠标位置 | en:Display mose position
void ImageInfoWidget::slotUpdateMousePosition(const QPointF &pos)
{
    if (ImageInfoManager::IsMousePositionVisible())
    {
        ui->labelMousePositionValue->setText(QString::number(pos.x(), 'f', 0) + ", " + QString::number(pos.y(), 'f', 0));
    }
}

//ch:显示图像灰度值 | en:Display gray value
void ImageInfoWidget::slotUpdateImageGrayValueInfo()
{
    UpdatePixelRGBValue();
}

//ch:更新图像灰度值 | en:Update gray value
void ImageInfoWidget::UpdatePixelRGBValue()
{
    if (!ImageInfoManager::IsRGBValueVisible())
    {
        return;
    }
    int red, green, blue;
    PreviewManager::GetInstance()->GetImageInfoManager()->GetPixelRGBValue(red, green, blue);

    if (PreviewManager::GetInstance()->GetImageInfoManager()->IsColorCamera())
    {
        ui->labelRGBValue->setText(QString::number(red) + ", " + QString::number(green) + ", " + QString::number(blue));
    }
    else
    {
        ui->labelGrayValue->setText(QString::number(red));
    }
}

//ch:显示图像大小 | en:Display image size
void ImageInfoWidget::slotUpdateImageSize(const QSize &size)
{
    if (ImageInfoManager::IsImageSizeVisible())
    {
        ui->labelImageSizeValue->setText(QString::number(size.width()) + " x " + QString::number(size.height()));
    }
}

//ch:显示图像缩放比例 | en:Display image zoom percentage
void ImageInfoWidget::slotUpdateZoomPercentage(double percentage)
{
    if (ImageInfoManager::IsZoomPercentageVisible())
    {
        ui->labelZoomPercentageValue->setText(QString::number(percentage * 100, 'f', 2) + " %");
    }
}
