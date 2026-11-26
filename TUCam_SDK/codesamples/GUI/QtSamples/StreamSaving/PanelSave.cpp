#include "PanelSave.h"
#include "ui_PanelSave.h"
#include <QDir>
#include <QFileDialog>
#include <QRegExp>
#include <QRegExpValidator>
#include <QString>
#include <QValidator>
#include <QMessageBox>
#include "HelperRam.h"

#include <QDebug>

#define TUIMG_RAWHEADER 0x58
#define TUIMG_SAVE_RAWHEADER 0x400

CPanelSave::CPanelSave(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelSave)
{
    ui->setupUi(this);
}

CPanelSave::~CPanelSave()
{
    delete ui;

    m_helperSave = nullptr;
    m_helperCamera = nullptr;
}

void CPanelSave::ResetFps()
{
    m_helperFps.Reset();
}

double CPanelSave::GetGrabingFrameRate()
{
    return m_helperFps.GetFps();
}

void CPanelSave::EnablePanel()
{
    auto enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    ui->pushButtonSave->setEnabled(enabled);

    ui->lineEditPath->setEnabled(enabled);
    ui->pushButtonGetDir->setEnabled(enabled);

    ui->lineEditName->setEnabled(enabled);
    ui->comboBoxFormat->setEnabled(enabled);

    ui->spinBoxFrames->setEnabled(enabled);

    ui->spinBoxStacks->setEnabled(enabled);

    ui->spinBoxBuffers->setEnabled(enabled);
}

void CPanelSave::UpdateValue()
{
    if (nullptr != m_helperCamera)
    {
        TUCAM_TRIGGER_ATTR triIn;
        m_helperCamera->GetTrigger(triIn);
        m_buffers = triIn.nBufFrames;
    }

    if (nullptr != m_helperSave)
    {
        auto format = m_helperSave->GetFormat();
        ui->comboBoxFormat->setCurrentIndex(format == TUFMT_TIF ? 0 : 1);

        m_frames = m_helperSave->GetFrames();
        m_stacks = m_helperSave->GetStacks();

        m_name = QString::fromStdString(m_helperSave->GetName());

        m_path = QString::fromStdString(m_helperSave->GetPath());
    }

    UpdateData(FALSE);
}

void CPanelSave::UpdateSaveFormat()
{
    ui->comboBoxFormat->clear();

    ui->comboBoxFormat->addItem("Tiff");
    ui->comboBoxFormat->addItem("Raw");

    // Set default format is tiff
    ui->comboBoxFormat->setCurrentIndex(0);
}

void CPanelSave::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperStreamSave>(opCam);

        connect(m_helperSave.get(), &CHelperStreamSave::SaveStop, this, &CPanelSave::on_message_saveStop);

        // Register raw data callback function
        // Stream saving must use this call back function
        helper->RegisterCallbackRawData(OnCallbackRawData, this);

        // Set default buffer numbers
        TUCAM_TRIGGER_ATTR triIn;
        helper->GetTrigger(triIn);
        triIn.nBufFrames = 3;
        helper->SetTrigger(triIn);
    }

    m_helperCamera = helper;
}

void CPanelSave::OnCallbackRawData(void *contex)
{
    auto pIn = (CPanelSave *)contex;

    if (nullptr == pIn || nullptr == pIn->m_helperCamera || nullptr == pIn->m_helperSave)
    {
        return;
    }

    // 1.Get the frame from sdk
    TUCAM_RAWIMG_HEADER frame;
    if (!pIn->m_helperCamera->GetCallbackRawData(&frame))
    {
        pIn->m_helperFps.UpdateFrameRate(false);
        return;
    }

    // 2.Update the frame rate
    pIn->m_helperFps.UpdateFrameRate();

    // 3.Determine whether to save or not
    if (!pIn->m_helperSave->IsSaving())
    {
        return;
    }

    // 4.Get the buffer from the input queue
    auto block = pIn->m_helperQueue.GetBlockFromQueueInput();
    if (nullptr == block || nullptr == block->getDataPtr())
    {
        // Underrun frame
        ++pIn->m_numUnderrun;
        return;
    }
/*
    CString text;
    text.Format(_T("OnCallbackRawData====input:%d id:%d underrun:%d\n"), pIn->m_helperQueue.GetNumsQueueOutput(), block->getID(), pIn->m_numUnderrun);
    OutputDebugString(text);
*/
    // 5.Put the copied frame buffer into the output queue
    pIn->CopyFrame(block, &frame);

    // 6.Delivery block to queue output
    pIn->m_helperQueue.DeliveryBlockToQueueOutput(block);
}

void CPanelSave::SetImageSavePath(const QString &dir)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
    m_helperSave->SetPath(dir.toStdString());
}

void CPanelSave::SetImageSaveName(const QString &name)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
    m_helperSave->SetName(name.toStdString());
}

void CPanelSave::SetImageSaveFrames(const int &frames)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
    m_helperSave->SetFrames(frames);
}

void CPanelSave::SetImageSaveStacks(const int &stacks)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // 1.Calculate if the remaining memory is sufficient
    CHelperRam ram;
    auto framesBytes = m_helperCamera->GetFrameBytes();
    auto keepBytes = ram.GetNeedRamBytes(framesBytes, m_buffers);
    auto frames4GB = (int)ram.GetFrames(4294967296, framesBytes);   // 4GB
    auto framesMax = (int)ram.GetToBeSavedFramesMax(framesBytes, (m_helperCamera->IsCapturing() ? keepBytes : (keepBytes << 1)));

    m_stacks = min(stacks, frames4GB);
    m_stacks = min(m_stacks, (framesMax >> 1));

    ui->spinBoxStacks->blockSignals(true);
    ui->spinBoxStacks->setValue(m_stacks);
    ui->spinBoxStacks->blockSignals(false);

    m_helperSave->SetStacks(m_stacks);
}

void CPanelSave::SetImageSaveFormat(const int &format)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }
    int savedFmt = (0 == format) ? TUFMT_TIF : TUFMT_RAW;

    m_helperSave->SetFormat(savedFmt);
}

void CPanelSave::StopSaving()
{
    if (nullptr == m_helperSave || !m_helperSave->IsSaving())
    {
        return;
    }

    m_helperSave->StopSaving();
    m_helperQueue.RevokeBuffer();
}

void CPanelSave::StartSaving()
{
    if (nullptr == m_helperSave || nullptr == m_helperCamera)
    {
        return;
    }

    UpdateData();

    // Set saving parameter
    SetImageSaveName(m_name);
    SetImageSaveStacks(m_stacks);
    SetImageSaveFrames(m_frames);
    SetImageSaveFormat(ui->comboBoxFormat->currentIndex());

    std::string path = m_helperSave->GetPath();

    // Whether the folder exists, create if it does not exist
    QDir dir(QString::fromStdString(path));
    if(!dir.exists())
    {
        dir.mkdir(QString::fromStdString(path));
    }

    // Create helper queue buffer
    auto frameBytes = m_helperCamera->GetFrameBytes();
    m_helperQueue.RevokeBuffer();
    if (!m_helperQueue.AllocAndAnnounceBuffer(frameBytes, m_buffers))
    {

        QMessageBox::warning(this, tr("StreamSaving"), tr("Create memory buffer failed!"));
        return;
    }

    m_numUnderrun = 0;

    m_helperSave->SetHelperQueuePointer(&m_helperQueue);
    m_helperSave->SetFrameInfo(m_helperCamera->GetFrameWidth(), m_helperCamera->GetFrameHeight(), m_helperCamera->GetFrameChannels(), m_helperCamera->GetFrameElemBytes());
    m_helperSave->StartSaving();
    EnablePanel();
}

void CPanelSave::SetBufferNumbers(const int &frames)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // 1.Data acquisition must be stopped before changing the buffer
    bool isLiving = m_helperCamera->IsCapturing();
    if (isLiving)
    {
        m_helperCamera->StopCapturing();
    }

    // 2.Calculate if the remaining memory is sufficient
    CHelperRam ram;
    auto framesBytes = m_helperCamera->GetFrameBytes();
    auto keepBytes = ram.GetNeedRamBytes(framesBytes, m_stacks);
    auto framesMax = (int)ram.GetToBeSavedFramesMax(framesBytes, keepBytes);

    m_buffers = max(frames, 3);
    m_buffers = min(m_buffers, (framesMax >> 1)); // SDK need buffers and application need buffers

    ui->spinBoxBuffers->blockSignals(true);
    ui->spinBoxBuffers->setValue(m_buffers);
    ui->spinBoxBuffers->blockSignals(false);

    // 3.Set the buffer numbers into sdk
    TUCAM_TRIGGER_ATTR triAttr;
    m_helperCamera->GetTrigger(triAttr);
    triAttr.nBufFrames = m_buffers;
    m_helperCamera->SetTrigger(triAttr);

    // 4.Restore the acquisition status before the change
    if (isLiving)
    {
        m_helperCamera->StartCapturing();
    }
}

void CPanelSave::CopyFrame(DataBlock *block, PTUCAM_RAWIMG_HEADER src)
{
    auto data = block->getDataPtr();
    auto dst = (PTUCAM_FRAME)data;

    // Raw data channel value is 1
    dst->ucChannels = 1;
    dst->usHeader = 1024;
    dst->ucDepth = src->ucDepth;
    dst->usWidth = src->usWidth;
    dst->usHeight = src->usHeight;
    dst->ucElemBytes = src->ucElemBytes;
    dst->uiWidthStep = dst->usWidth * dst->ucElemBytes * dst->ucChannels;
    dst->uiImgSize = dst->uiWidthStep * dst->usHeight;
    dst->pBuffer = (PUCHAR)data;

    int fixSrcPos = (dst->uiWidthStep << 1) + TUIMG_SAVE_RAWHEADER;
    int fixDstPos = TUIMG_SAVE_RAWHEADER;

    // Flip and Copy
    fixSrcPos = (src->usHeight - 3) * dst->uiWidthStep + TUIMG_SAVE_RAWHEADER;
    fixDstPos = fixSrcPos + (dst->uiWidthStep << 1);
    memcpy(dst->pBuffer + dst->usHeader, src->pImgData, src->uiImgSize);

    // fix header
    if (dst->uiWidthStep > TUIMG_RAWHEADER)
    {
        memcpy(dst->pBuffer + dst->usHeader, src->pImgData + fixSrcPos, TUIMG_RAWHEADER);
    }
/*
    FlipVertically(dst, src, dst->uiWidthStep);

    auto data = block->getDataPtr();
    auto dst = (PTUCAM_RAWIMG_HEADER)data;

    memcpy(data, src, sizeof(TUCAM_RAWIMG_HEADER));

    dst->ucChannels = 1;
    dst->pImgData = (PUCHAR)data;

    int widthStep = dst->usWidth * dst->ucElemBytes * dst->ucChannels;

    int fixSrcPos = (widthStep << 1) + TUIMG_SAVE_RAWHEADER;
    int fixDstPos = TUIMG_SAVE_RAWHEADER;

    // Flip and Copy
    fixSrcPos = (src->usHeight - 3) * widthStep + TUIMG_SAVE_RAWHEADER;
    fixDstPos = fixSrcPos + (widthStep << 1);
    FlipVertically(dst, src, widthStep, TUIMG_SAVE_RAWHEADER);

    // fix header
    if (widthStep > TUIMG_RAWHEADER)
    {
        memcpy(dst->pImgData + fixDstPos, dst->pImgData + fixSrcPos, TUIMG_RAWHEADER);
    }
 */
}

bool CPanelSave::FlipVertically(PTUCAM_FRAME dst, PTUCAM_RAWIMG_HEADER src, const int &widthStep)
{
    if (NULL == dst || NULL == dst->pBuffer || NULL == src || NULL == src->pImgData)
    {
        return false;
    }

    auto i = 0;
    auto height = src->usHeight;

    unsigned char *head = nullptr;
    unsigned char *tail = nullptr;

    head = dst->pBuffer + dst->usHeader;
    tail = src->pImgData + (height - 1) * widthStep;

    for (i = 0; i < height; ++i)
    {
        memcpy(head, tail, widthStep);

        head += widthStep;
        tail -= widthStep;
    }

    return true;
}

void CPanelSave::UpdateData(bool bSaveAndValidate)
{
    if (bSaveAndValidate)
    {
        m_path = ui->lineEditPath->text();
        m_name = ui->lineEditName->text();
        m_frames = ui->spinBoxFrames->value();
        m_stacks = ui->spinBoxStacks->value();
        m_buffers = ui->spinBoxBuffers->value();
    }
    else
    {
        ui->lineEditPath->setText(m_path);
        ui->lineEditName->setText(m_name);
        ui->spinBoxFrames->setValue(m_frames);
        ui->spinBoxStacks->setValue(m_stacks);
        ui->spinBoxBuffers->setValue(m_buffers);
    }
}

void CPanelSave::on_pushButtonSave_clicked()
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    if (m_helperSave->IsSaving())
    {
        StopSaving();
    }
    else
    {
        StartSaving();
    }
}

void CPanelSave::on_pushButtonGetDir_clicked()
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

void CPanelSave::on_comboBoxFormat_currentIndexChanged(int index)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    if (1 == index)
    {
        m_helperSave->SetFormat(TUFMT_RAW);
    }
    else
    {
        m_helperSave->SetFormat(TUFMT_TIF);
    }
}

void CPanelSave::on_lineEditName_editingFinished()
{
    m_name = ui->lineEditName->text();
    SetImageSaveName(m_name);
}

void CPanelSave::on_spinBoxFrames_valueChanged(int arg1)
{
    m_frames = arg1;
    SetImageSaveFrames(m_frames);
}

void CPanelSave::on_spinBoxStacks_valueChanged(int arg1)
{
    m_stacks = arg1;
    SetImageSaveStacks(m_stacks);
}

void CPanelSave::on_spinBoxBuffers_valueChanged(int arg1)
{
    m_buffers = arg1;
    SetBufferNumbers(m_buffers);
}

void CPanelSave::on_message_saveStop()
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->StopSaving();
    }

    EnablePanel();
}
