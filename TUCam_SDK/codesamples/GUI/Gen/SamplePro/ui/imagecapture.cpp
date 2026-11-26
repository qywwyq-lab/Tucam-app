#include "imagecapture.h"
#include "ui_imagecapture.h"
#include "framemanager.h"
#include "videoconfigdialog.h"
#include "previewmanager.h"
#include <QFileDialog>
#include <QToolTip>

ImageCapture::ImageCapture(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::ImageCapture)
{
    ui->setupUi(this);
    GlobalAttachObserver(this);
    recordTimeCnt = 0;
    recordTime = 0;
    captureTime = 0;
    bindConnections();
    InitUI();
}

ImageCapture::~ImageCapture()
{
    GlobalDetachObserver(this);
    killTimer(recordTime);
    qDebug("ImageCapture::~ImageCapture()");
    delete ui;
}

void ImageCapture::timerEvent( QTimerEvent *event)
{
    if (recordTime == event->timerId())
    {
        ++recordTimeCnt;
        showRecordTime();
    }

    if (captureTime == event->timerId())
    {
        bool capturing = FrameManager::GetInstance()->IsCapturing();
        int count = FrameManager::GetInstance()->GetCaptureCount();
        int totalFrames = FrameManager::GetInstance()->GetTotalFrames();
        QString captureTxt;
        ui->labelCaptureStatus->setText(captureTxt.sprintf("Capture %d/%d success", count, totalFrames));
        if (!capturing)
        {
            UpdateCaptureUI();
        }
    }
}

//ch:观察相应的状态刷新 | en:Observe the status refresh
void ImageCapture::UpdateObserver(int message, void *param)
{
    switch (message)
    {
    case MESSAGE_PREVIEW_UPDATE:
        UpdateUI();
        break;
    default:
        break;
    }
}

//ch:录像时间显示 | en:Video time display
void ImageCapture::showRecordTime()
{
    QString recordTxt;
    ui->labelRecordTime->setText(recordTxt.sprintf("%02d : %02d", recordTimeCnt / 60, recordTimeCnt % 60));
}

//ch:绑定链接 | en:Bind connections
void ImageCapture::bindConnections()
{
    connect(FrameManager::GetInstance(), SIGNAL(sglCaptureFinish()), this, SLOT(slotCaptureFinish()));
    connect(FrameManager::GetInstance(), SIGNAL(sglSaving()), this, SLOT(slotSaving()));
}

void ImageCapture::InitUI()
{
    UpdateUI();
}

void ImageCapture::UpdateUI()
{
    ui->lineEditPath->setText(FrameManager::GetInstance()->GetSavePath());
    ui->lineEditImageName->setText(FrameManager::GetInstance()->GetSaveName());
    ui->spinBoxTotalFrames->setValue(FrameManager::GetInstance()->GetTotalFrames());
    ui->spinBoxImageStack->setValue(FrameManager::GetInstance()->GetStackFrames());

    ui->spinBoxBufferFrames->blockSignals(true);
    ui->spinBoxBufferFrames->setValue(FrameManager::GetInstance()->GetBufferFrames());
    ui->spinBoxBufferFrames->blockSignals(false);

    ui->checkBoxRaw->setChecked(TUFMT_RAW == FrameManager::GetInstance()->GetCaptureFormat());
    ui->checkBoxTif->setChecked(TUFMT_TIF == FrameManager::GetInstance()->GetCaptureFormat());

    UpdateRecordUI();
    UpdateCaptureUI();
}

//ch:更新录像状态 | en:Update video status
void ImageCapture::UpdateRecordUI()
{
#ifdef Q_OS_LINUX
    ui->pushButtonRecord->setDisabled(true);
    ui->pushButtonSetup->setDisabled(true);
    ui->groupBoxRecord->hide();
    return;
#endif

    if (FrameManager::GetInstance()->IsReocrding())
    {
        ui->pushButtonRecord->setText(tr("Stop Record"));
        if (0 == recordTime)
        {
            recordTimeCnt = 0;
            showRecordTime();
            recordTime = this->startTimer(1000);
        }
    }
    else
    {
        ui->pushButtonRecord->setText(tr("Record"));
        if (0 != recordTime)
        {
            killTimer(recordTime);
            recordTime = 0;
        }
    }

    ui->pushButtonRecord->setEnabled(PreviewManager::GetInstance()->IsPreview() && PreviewManager::GetInstance()->IsDraw());
    ui->labelRecordTime->setVisible(FrameManager::GetInstance()->IsReocrding());
    ui->pushButtonSetup->setEnabled(!FrameManager::GetInstance()->IsReocrding());
}

//ch:更新拍照状态 | en:Update capture status
void ImageCapture::UpdateCaptureUI()
{
    if (FrameManager::GetInstance()->IsCapturing())
    {
        ui->pushButtonCapture->setText(tr("Stop Capture"));
        if (0 == captureTime)
        {
            ui->labelCaptureStatus->setText("");
            captureTime = this->startTimer(10);
        }
    }
    else
    {
        ui->pushButtonCapture->setText(tr("Capture"));
        if (0 != captureTime)
        {
            killTimer(captureTime);
            captureTime = 0;
        }
    }

    ui->pushButtonCapture->setEnabled(PreviewManager::GetInstance()->IsCaptureEnable());
    ui->labelCaptureStatus->setVisible(FrameManager::GetInstance()->IsCapturing());

    ui->pushButtonBrowse->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->lineEditImageName->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->checkBoxRaw->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->checkBoxTif->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->spinBoxTotalFrames->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->spinBoxImageStack->setEnabled(!FrameManager::GetInstance()->IsCapturing());
    ui->spinBoxBufferFrames->setEnabled(!FrameManager::GetInstance()->IsCapturing());
}

//ch:保存图片 | en:Save images
void ImageCapture::on_pushButtonCapture_clicked()
{
    FrameManager::GetInstance()->Capture();
    UpdateUI();
}

//ch:文件路径 | en:File path
void ImageCapture::on_pushButtonBrowse_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Choose capture path"), FrameManager::GetInstance()->GetSavePath(), QFileDialog::ShowDirsOnly| QFileDialog::DontResolveSymlinks);
    if (!dir.isEmpty())
    {
        FrameManager::GetInstance()->SetSavePath(dir);
        UpdateUI();
    }
}

//ch:编辑文件名称 | en:Edit file name
void ImageCapture::on_lineEditImageName_textChanged(const QString &arg1)
{
    QString prefix = arg1;
    if (prefix.size() > 64)
    {
        prefix = prefix.left(64);
    }
    QRegExp regExp = QRegExp("[\\\\/:*\?\"<>\|]");
    if (-1 != regExp.indexIn(arg1))
    {
        QString tips = tr("The file name cannot contain any\nof the following characters:\\/:*?\"<>|");
        QToolTip::showText(ui->lineEditImageName->mapToGlobal(QPoint(0, 10)), tips);
    }
    else
    {
        QToolTip::hideText();
        FrameManager::GetInstance()->SetSaveName(prefix);
    }
}

//ch:编辑采集总帧数 | en:Edit total frames
void ImageCapture::on_spinBoxTotalFrames_valueChanged(int arg1)
{
    int value = max(arg1, 1);
    FrameManager::GetInstance()->SetTotalFrames(value);
    UpdateUI();
}

//ch:编辑采集堆栈总帧数 | en:Edit total stack frames
void ImageCapture::on_spinBoxImageStack_valueChanged(int arg1)
{
    int value = max(arg1, 1);
    FrameManager::GetInstance()->SetStackFrames(value);
    UpdateUI();
}

//ch:编辑采集缓存总帧数 | en:Edit total buffer frames
void ImageCapture::on_spinBoxBufferFrames_valueChanged(int arg1)
{
    int value = max(arg1, 2);
    FrameManager::GetInstance()->SetBufferFrames(value);
    UpdateUI();
}

//ch:录像按钮 | en:Video button
void ImageCapture::on_pushButtonRecord_clicked()
{
    FrameManager::GetInstance()->Record();
    UpdateUI();
}

//ch:录像配置 | en:Video config
void ImageCapture::on_pushButtonSetup_clicked()
{
    VideoConfigDialog dialog(this);
    dialog.exec();
}

//ch:设置拍照RAW格式 | en:Set RAW capture format
void ImageCapture::on_checkBoxRaw_clicked()
{
    FrameManager::GetInstance()->SetCaptureFormat(TUFMT_RAW);
    UpdateUI();
}

//ch:设置拍照TIF格式 | en:Set TIF capture format
void ImageCapture::on_checkBoxTif_clicked()
{
    FrameManager::GetInstance()->SetCaptureFormat(TUFMT_TIF);
    UpdateUI();
}

//ch:结束拍照 | en:Finish capture
void ImageCapture::slotCaptureFinish()
{
    FrameManager::GetInstance()->StopCapture();
    UpdateUI();
}

//ch:提示正在保存图片到硬盘上 | en:Hint saving image to hard disk
void ImageCapture::slotSaving()
{
    UpdateUI();
}
