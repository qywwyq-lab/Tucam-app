#ifndef FRAMEMANAGER_H
#define FRAMEMANAGER_H

#include <QThread>
#include "TUCamApi.h"
#include "camerainterfacemanager.h"
#include "MultiFile.h"
#include <QTimer>
#include <queue>
#include <QSemaphore>
#include "DecoderCallbackRaw.h"

//  相机缓存节点信息
typedef struct _tagBUFFER_NODE
{
    int             nID;                        // node ID
    int             nBufSize;                   // buffer size
    unsigned char   *pBuf;                      // buffer pointer

    _tagBUFFER_NODE *pBufNodeNext;              // next node pointer
    _tagBUFFER_NODE *pBufNodePrev;              // prev node pointer

} BUFFER_NODE, *PBUFFER_NODE;

typedef std::vector<PBUFFER_NODE> TUCAM_VECNODES;

class FrameManager: public QThread
{
    Q_OBJECT
public:

    static FrameManager *GetInstance();

    void SetCurrentFrame(TUCAM_FRAME *frame) { currentFrame = frame; }

    void GetRawData();

    QString GetSavePath();
    QString GetSaveName() {return saveName; }

    void SetSavePath(const QString path) {savePath = path; }
    void SetSaveName(const QString name) {saveName = name; }

    int GetTotalFrames() {return totalFrames; }
    void SetTotalFrames(const int frames);

    int GetStackFrames() {return stackFrames; }
    void SetStackFrames(const int frames) {stackFrames = frames; }

    int GetBufferFrames() {return bufferFrames; }
    void SetBufferFrames(const int frames) {bufferFrames = frames; }

    QStringList GetEncoderList();
    int GetEncoderIndex() { return encoderIndex; }
    void SetEncoderIndex(int index);
    unsigned long GetEncoder() { return encoderList.at(encoderIndex); }
    unsigned long GetEncoder(int index) { return encoderList.at(index); }

    bool IsPlayFpsChecked() { return playFpsFlag; }
    void SetPlayFpsChecked(bool checked);

    void GetPlayFpsRange(float &minValue, float &maxValue);
    float GetPlayFps() { return playFps; }
    void SetPlayFps(float value);

    bool IsReocrding() {return saveAsVideoFlag; }
    void Record();
    void AppendFrames(PTUCAM_FRAME pFrame);
    void CaptureFrames(PTUCAM_FRAME pFrame);

    bool IsCapturing() {return captureFlag; }
    bool IsSaving() {return savingFlag; }
    int  GetCaptureCount() {return captureCount; }
    int  GetCaptureFormat() {return captureFormat; }
    void SetCaptureFormat(int format) {captureFormat = format; }
    void Capture();
    void StartCapture();
    void StopCapture();

    void ReleaseDrawQueue();
    void SetDrawCount(int value) { drawCount = value; }
    bool GetDrawData(uchar *pBuf, int imgSize);

protected:
    void run();

signals:
    void sglCaptureFinish();
    void sglSaving();

private slots:

    void slotSaveToDisk();

private:
    static FrameManager *instance;
    FrameManager();
    void Init();

    void StartRecord();
    void StopRecord();

    bool CreateMultiFile(bool init = true);
    void CloseMultiFile(bool unInit = true);
    void SaveFrames(PTUCAM_FRAME pFrame);

    void AcqProcessedImg(PTUCAM_RAWIMG_HEADER pFrame);
    void AcqDrawImg(PTUCAM_RAWIMG_HEADER pFrame);

    int GetWidth() { return currentFrame->usWidth; }
    int GetHeight() { return currentFrame->usHeight; }
    int GetElemBytes() { return currentFrame->ucElemBytes; }
    int GetChannels() { return currentFrame->ucChannels; }
    int GetImageSize() { return currentFrame->uiImgSize; }
    int GetHeaderSize() { return currentFrame->usHeader; }
    int GetPixelCount() { return currentFrame->usWidth * currentFrame->usHeight; }
    int GetImageFileSize() { return currentFrame->usHeader + currentFrame->uiImgSize + GetAiccSize(); }
    int GetAiccSize() {return 256 * 256; }

    uchar *GetFrameBuffer() { return 3 == currentFrame->ucChannels ? currentFrame->pBuffer : 0; }

//    bool FlipVertically(PUCHAR dst, PUCHAR src, const int &widthStep, int height);
//    int DecodePackedData(PUCHAR unpacked, PUCHAR packed, const int &length, const int &pixelFormat);

    void ObtainingToRam();
    void ObtainingToDisk();

    int CreateProcessNodes(int count = 16);
    void DestroyProcessNodes();

    int GetMaxFrames();
    int GetMaxStack();
    int GetSystemFreeMemoryMB();
    int GetDiskFreeSpaceMB(const QString &path);
    bool IsEnoughDiskSpace();
    void LimitTotalFrames();

    TUCAM_FRAME *currentFrame;

    int totalFrames;
    int stackFrames;
    int bufferFrames;
    int stackCount;

    QString dialogPath;
    QString savePath;
    QString saveName;

    vector<unsigned long> encoderList;
    int encoderIndex;
    bool playFpsFlag;
    float playFps;
    bool saveAsVideoFlag;

    bool savingFlag;
    bool captureFlag;
    int  captureCount;
    int  oldCaptureCount;
    int  captureNumber;
    int  captureFormat;

    QMutex mutexProcess;
    QMutex mutexSave;
    QMutex mutexDraw;

    QSemaphore processSemaphore;
    QSemaphore saveSemaphore;

    std::queue<TUCAM_RAWIMG_HEADER> queueProcessFrames;
    std::queue<TUCAM_RAWIMG_HEADER> queueSaveFrames;
    std::queue<TUCAM_RAWIMG_HEADER> queueDrawFrames;

    int nodesCount;
    PBUFFER_NODE currentNodes;
    TUCAM_VECNODES processNodes;

    DecoderCallbackRaw m_decoder;

    QThread *threadSave;
    int drawCount;
};

#endif // FRAMEMANAGER_H
