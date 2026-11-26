#ifndef PREVIEWMANAGER_H
#define PREVIEWMANAGER_H

#include <QThread>
#include <QBrush>
#include "TUCamApi.h"
#include "imageinfomanager.h"
#include "camerainterfacemanager.h"
#include <QMutex>
#include <QTime>

class PreviewManager : public QThread
{
    Q_OBJECT
public:
    static PreviewManager *GetInstance();
    ~PreviewManager();

    bool IsPreview() { return previewFlag; }
    bool IsDraw() { return drawFlag; }
    bool IsCallBackDraw() { return callbackDraw; }
    void SetDraw(bool draw);

    void StartPreview();
    void StopPreview();

    const QBrush &GetPreviewBrush() { return previewBrush; }
    ImageInfoManager *GetImageInfoManager() { return &imageInfoManager; }

    int GetWidth() { return frame.usWidth; }
    int GetHeight() { return frame.usHeight; }

    void Release();

    bool IsCaptureEnable();
    void SetThread(bool enable);
    void SetCallBackDraw(bool enable);

    void DoPreviewLock();
    void DoPreviewUnlock();

signals:
    void signalPaintPreview();

protected:
    void run();

private:
    PreviewManager();
    static PreviewManager *instance;

    static void OnCallbackBuffer(void *userContext);

    bool previewFlag;
    bool drawFlag;

    TUCAM_FRAME frame;
    ///uchar *drawData;
    QBrush previewBrush;         // 背景画刷
    QPixmap  m_bkPixmap;         // 背景图像
    int frameDataMoveBits;
    bool frameDataMoveBitsFlag;

    ImageInfoManager imageInfoManager;

    void Preview();
    void Draw(TUCAM_FRAME &frame);

    QMutex mutex;

    bool fitFlag;
    bool callbackDraw;
    QTime timeDraw;
    QImage *pImageData;         // 预览图像
    QMutex pmtxDraw;            // 数据绘制互斥量
};

#endif // PREVIEWMANAGER_H
