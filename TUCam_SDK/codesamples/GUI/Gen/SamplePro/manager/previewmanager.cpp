#include "previewmanager.h"
#include "cameramanager.h"
#include "globalsubjectapi.h"
#include "framemanager.h"
#include "framecountcalculatemanager.h"
#include <QTime>
#include <chrono>
PreviewManager *PreviewManager::instance = NULL;

PreviewManager *PreviewManager::GetInstance()
{
    if (NULL == instance)
    {
        instance = new PreviewManager;
    }
    return instance;
}

PreviewManager::PreviewManager()
{
    previewFlag = false;
    drawFlag    = true;
    pImageData = NULL;
    frameDataMoveBits = 0;
    frameDataMoveBitsFlag = false;
    fitFlag = false;
    callbackDraw = false;
    timeDraw.start();
    FrameManager::GetInstance()->SetCurrentFrame(&frame);
}

PreviewManager::~PreviewManager()
{
    Release();
    qDebug("PreviewManager::~PreviewManager()");
}

//ch:回调函数 | en:Callback fuction
void PreviewManager::OnCallbackBuffer(void *userContext)
{
    FrameManager::GetInstance()->GetRawData();
}

void PreviewManager::SetThread(bool enable)
{
    if (enable)
    {
        start();
    }
    else
    {
        CameraInterfaceManager::GetInstance()->WaitAbort();
        quit();
        wait();
    }
}

void PreviewManager::SetCallBackDraw(bool enable)
{
    if (!CameraInterfaceManager::GetInstance()->IsSupportCallBackRawImage())
    {
        return;
    }

    callbackDraw = enable;
    CameraInterfaceManager::GetInstance()->SetCallBackRawImageEnable(callbackDraw);
    CameraManager::GetInstance()->Notify(MESSAGE_IMAGEADJUST_VISIBLE, NULL);
}

void PreviewManager::SetDraw(bool draw)
{
    if (!previewFlag)
    {
        return;
    }

    drawFlag = draw;
    SetThread(draw);
}

//ch:开始预览 | en:Start preview
void PreviewManager::StartPreview()
{
    if (previewFlag)
    {
        return;
    }

    frame.pBuffer = NULL;
    frame.ucFormatGet = TUFRM_FMT_USUAl;
    frame.uiRsdSize = 1;

    frameDataMoveBitsFlag = CameraInterfaceManager::GetInstance()->IsFrameDataActualBits();
    if (CameraInterfaceManager::GetInstance()->IsFrameDataActualBits())
    {
        frameDataMoveBits = CameraInterfaceManager::GetInstance()->GetFrameDataActualBits() - 8;
    }

    CameraInterfaceManager::GetInstance()->AllocBuffer(&frame);
    if (!CameraInterfaceManager::GetInstance()->SetGetDataCallBack(OnCallbackBuffer, this))
    {
        qDebug("Failed to call callback!");
    }
    ///CameraInterfaceManager::GetInstance()->SetTriggerBufFrames();
    CameraInterfaceManager::GetInstance()->StartCapture(TUCCM_SEQUENCE);
    FrameCountCalculateManager::GetInstance()->ResetFrameCount();
    FrameManager::GetInstance()->SetDrawCount(CameraInterfaceManager::GetInstance()->GetTriggerBufFrames());

    previewFlag = true;
    fitFlag  = true;
    timeDraw.restart();

    if (drawFlag)
    {
        SetThread(true);
    }

}

//ch:停止预览 | en:Stop preview
void PreviewManager::StopPreview()
{
    if (!previewFlag)
    {
        return;
    }
    previewFlag = false;

    FrameManager::GetInstance()->StopCapture();

    if (FrameManager::GetInstance()->IsReocrding())
    {
        FrameManager::GetInstance()->Record();
    }

    if (drawFlag)
    {
        SetThread(false);
    }
    CameraInterfaceManager::GetInstance()->StopCapture();
    CameraInterfaceManager::GetInstance()->ReleaseBuffer();
    FrameManager::GetInstance()->ReleaseDrawQueue();
}

//ch:释放资源 | en:Release
void PreviewManager::Release()
{
    StopPreview();
    TUCAM_DELOBJ(pImageData);
    qDebug("PreviewManager::release()");
}

//ch:采集按钮使能 | en:Capture enable
bool PreviewManager::IsCaptureEnable()
{
    return previewFlag && !FrameManager::GetInstance()->IsSaving();
}

//ch:跑预览线程 | en:Run preview thread
void PreviewManager::run()
{
    while (previewFlag)
    {
        if (!drawFlag)
        {
            break;
        }
        Preview();
    }
}

void PreviewManager::Preview()
{
    if (!previewFlag)
    {
        return;
    }

    frame.ucFormatGet = callbackDraw ? TUFRM_FMT_RAW : TUFRM_FMT_USUAl;

    if (!callbackDraw)
    {
        if (!CameraInterfaceManager::GetInstance()->WaitForFrame(&frame))
        {
            ///qDebug("WaitForFrame failed.");
            return;
        }
    }

    Draw(frame);

    FrameManager::GetInstance()->AppendFrames(&frame);
    FrameManager::GetInstance()->CaptureFrames(&frame);

    if (frame.usHeight > 1)
    {
        if (1 == frame.ucChannels && TUFRM_FMT_RAW != frame.ucFormatGet)
        {
            frame.ucFormatGet = TUFRM_FMT_RAW;
            CameraInterfaceManager::GetInstance()->CopyFrame(&frame);
        }
        imageInfoManager.CalculateImageInfo(frame);
    }
}

//ch:图像帧预览 | en:Frame preview
void PreviewManager::Draw(TUCAM_FRAME &frame)
{
    int drawTime = callbackDraw ? 100 : 40;  ///Preview 10HZ, 25HZ
    if (timeDraw.elapsed() <= drawTime)
    {
        return;
    }

    timeDraw.restart();

    int width = frame.usWidth;
    int height = frame.usHeight;
    int pixelCount = width * height;
    int channel = frame.ucChannels;
    int imgSize = width * height * channel;

    if (callbackDraw)
    {
        uchar *pBuf = (uchar *)frame.pBuffer + frame.usHeader;
        if(!FrameManager::GetInstance()->GetDrawData(pBuf, frame.uiImgSize))
        {
            return;
        }
    }

    pmtxDraw.lock();
    if (NULL != pImageData)
    {
        if (pImageData->byteCount() != imgSize || pImageData->width() != width || pImageData->height() != height)
        {
            TUCAM_DELOBJ(pImageData);
            qDebug("TUCAM_DELOBJ(pImageData) width = %d, height = %d", width, height);
        }
    }

    if (NULL == pImageData)
    {
        if (3 == frame.ucChannels)
        {
            pImageData = new QImage(frame.usWidth, frame.usHeight, QImage::Format_RGB888);
        }
        else
        {
            pImageData = new QImage(frame.usWidth, frame.usHeight, QImage::Format_Grayscale8);
        }
    }

    uchar *srcData = (uchar *)frame.pBuffer + frame.usHeader;
    uchar *dstData = (uchar *)pImageData->bits();

    int offset = frame.ucElemBytes;

    srcData += offset / 2;

    if (3 == channel)
    {
        if (frameDataMoveBitsFlag)
        {
            int offset1 = 1 * offset;
            int offset2 = 2 * offset;
            int offset3 = 3 * offset;

            for (int i = 0; i < pixelCount; ++i)
            {
                *dstData++ = *((ushort *)(srcData + offset2 - 1)) >> frameDataMoveBits;
                *dstData++ = *((ushort *)(srcData + offset1 - 1)) >> frameDataMoveBits;
                *dstData++ = *((ushort *)(srcData - 1)) >> frameDataMoveBits;

                srcData += offset3;
            }
        }
        else
        {
            int offset1 = 1 * offset;
            int offset2 = 2 * offset;
            int offset3 = 3 * offset;

            for (int i = 0; i < pixelCount; ++i)
            {
                *dstData++ = *(srcData + offset2);
                *dstData++ = *(srcData + offset1);
                *dstData++ = *srcData;

                srcData += offset3;
            }
        }
    }
    else
    {
        if (2 == offset)
        {
            if (frameDataMoveBitsFlag)
            {
                for (int i = 0; i < pixelCount; ++i)
                {
                    *dstData++ = *((ushort *)(srcData - 1)) >> frameDataMoveBits;
                    srcData += offset;
                }
            }
            else
            {
                for (int i = 0; i < pixelCount; ++i)
                {
                    *dstData++ = *srcData;
                    srcData += offset;
                }
            }
        }
        else
        {
            memcpy(dstData, srcData, frame.uiImgSize);
        }
    }

    m_bkPixmap = QPixmap::fromImage(*pImageData, Qt::NoFormatConversion);
    previewBrush.setTexture(m_bkPixmap);

    emit signalPaintPreview();

    if(fitFlag)
    {
        fitFlag = false;
        CameraManager::GetInstance()->Notify(MESSAGE_PREVIEW_FIT, NULL);
    }

    pmtxDraw.unlock();
}

// ch: 绘图互斥锁 | en: draw Lock
void PreviewManager::DoPreviewLock()
{
    if (!previewFlag)
        return;

    pmtxDraw.lock();
}

void PreviewManager::DoPreviewUnlock()
{
    if (!previewFlag)
        return;

    pmtxDraw.unlock();
}
