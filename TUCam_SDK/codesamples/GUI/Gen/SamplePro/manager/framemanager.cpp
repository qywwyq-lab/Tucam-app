#include "framemanager.h"
#include "globalsubjectapi.h"
#include "fpscalculatemanager.h"
#include "framecountcalculatemanager.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include "3rdParty/PFNC.h"
#include <QMessageBox>
#include <QStorageInfo>

#define MAKETAG(a, b, c, d) (a | (b << 8) | (c << 16) | (d << 24))

FrameManager *FrameManager::instance = nullptr;

FrameManager *FrameManager::GetInstance()
{
    if (nullptr == instance)
    {
        instance = new FrameManager();
    }
    return instance;
}

FrameManager::FrameManager()
{
    Init();
}

void FrameManager::Init()
{
    totalFrames = 1;
    bufferFrames= 16;
    stackFrames = 1;
    stackCount  = 0;
    saveAsVideoFlag = false;
    savingFlag  = false;
    captureFlag = false;
    dialogPath = QDir::currentPath();
    saveName = "TS";
    savePath = dialogPath + "/img";

    playFpsFlag = false;
    playFps = 25;
    encoderIndex = 0;
    captureCount = 0;
    captureNumber= 0;
    captureFormat= TUFMT_TIF;

    nodesCount = 0;
    drawCount  = 4;
    currentNodes = nullptr;
    processNodes.clear();
    threadSave   = nullptr;
    encoderList.push_back(MAKETAG('D', 'I', 'B', ' '));
    encoderList.push_back(MAKETAG('M', 'P', 'G', '4'));
}

QString FrameManager::GetSavePath()
{
    QDir dir(savePath);
    if (!dir.exists())
    {
        dir.mkdir(savePath);
    }

    return savePath;
}

void FrameManager::SetTotalFrames(const int frames)
{
    totalFrames = max(frames, 1);
    ///LimitTotalFrames();
}

QStringList FrameManager::GetEncoderList()
{
    QStringList list;
    list << tr("Full Frame(No Compression)") << tr("MPEG-4");
    return list;
}

void FrameManager::SetEncoderIndex(int index)
{
    encoderIndex = index;
}

void FrameManager::SetPlayFpsChecked(bool checked)
{
    playFpsFlag = checked;
}

void FrameManager::GetPlayFpsRange(float &minValue, float &maxValue)
{
    minValue = 1;
    maxValue = 1000;
}

void FrameManager::SetPlayFps(float value)
{
    playFps = value;
}

void FrameManager::Record()
{
    if (saveAsVideoFlag)
    {
        StopRecord();
    }
    else
    {
        StartRecord();
    }
}

void FrameManager::StartRecord()
{
    if (!IsEnoughDiskSpace())
    {
        return;
    }

    saveAsVideoFlag = true;
    float recordFps = playFps;
    QString time = QDateTime::currentDateTime().toString("hhmmss");
    QString filePath = GetSavePath() + "//" + saveName + "_" + time + ".avi";
    if (!playFpsFlag)
    {
        recordFps = FpsCalculateManager::GetInstance()-> GetFps();
    }
    CameraInterfaceManager::GetInstance()->StartRecord(recordFps, GetEncoder(), filePath.toLocal8Bit().data());
}

void FrameManager::AppendFrames(PTUCAM_FRAME pFrame)
{
    if (!saveAsVideoFlag || nullptr == pFrame)
        return;

    CameraInterfaceManager::GetInstance()->AppendRecordFrame(pFrame);
}

void FrameManager::CaptureFrames(PTUCAM_FRAME pFrame)
{
    return;

    if (!captureFlag || nullptr == pFrame)
        return;

    if (captureCount >= totalFrames)
    {
         StopCapture();
         return;
    }

    SaveFrames(pFrame);
}

void FrameManager::StopRecord()
{
    saveAsVideoFlag = false;
    CameraInterfaceManager::GetInstance()->StopRecord();
}

void FrameManager::StartCapture()
{
    if (captureFlag)
        return;

    if (nullptr != threadSave)
    {
        if (threadSave->isRunning())
        {
            return;
        }
    }

    LimitTotalFrames();

    if (!IsEnoughDiskSpace())
    {
        return;
    }

    captureCount= 0;
    ++captureNumber;

    int maxFrames = GetMaxFrames();
    int count = max(min(maxFrames, bufferFrames), 2);
    CreateProcessNodes(count);   
    bufferFrames= count;

    stackFrames = GetMaxStack();

    captureFlag = true;

    CreateMultiFile();

    start();

    if (nullptr == threadSave)
    {
        threadSave = new QThread();
        moveToThread(threadSave);
        connect(threadSave, SIGNAL(started()), this, SLOT(slotSaveToDisk()));
    }

    if (!threadSave->isRunning())
    {
        threadSave->start();
    }
}

void FrameManager::StopCapture()
{
    if (!captureFlag)
        return;

    savingFlag = true;
    captureFlag = false;
    captureCount= 0;

    processSemaphore.release();
    quit();
    wait();

    if (nullptr != threadSave)
    {
        saveSemaphore.release();
        threadSave->quit();
    }

    DestroyProcessNodes();
}

void FrameManager::Capture()
{
    if (captureFlag)
    {
        StopCapture();
    }
    else
    {
        StartCapture();
    }
}

void FrameManager::GetRawData()
{
    FpsCalculateManager::GetInstance()->UpdateFps();
    FrameCountCalculateManager::GetInstance()->UpdateFrameCount();
    TUCAM_RAWIMG_HEADER frame;
    if (CameraInterfaceManager::GetInstance()->GetRAWData(&frame))
    {
        AcqProcessedImg(&frame);
        AcqDrawImg(&frame);
    }
}

void FrameManager::AcqDrawImg(PTUCAM_RAWIMG_HEADER pFrame)
{
    int count = 0;
    mutexDraw.lock();
    count = queueDrawFrames.size();
    if (count >= drawCount)
    {
        queueDrawFrames.pop();
    }
    queueDrawFrames.push(*pFrame);
    mutexDraw.unlock();
}

bool FrameManager::GetDrawData(uchar *pBuf, int imgSize)
{
    int size = 0;
    mutexDraw.lock();
    size = queueDrawFrames.size();
    mutexDraw.unlock();

    if (0 == size)
    {
        return false;
    }

    TUCAM_RAWIMG_HEADER frame;
    mutexDraw.lock();
    frame = queueDrawFrames.back();
    memcpy(pBuf, frame.pImgData, imgSize);
    mutexDraw.unlock();
    return true;
}

void FrameManager::ReleaseDrawQueue()
{
    while (!queueDrawFrames.empty())
    {
        queueDrawFrames.pop();
    }
}

void FrameManager::AcqProcessedImg(PTUCAM_RAWIMG_HEADER pFrame)
{
    if (!captureFlag)
        return;

    int count = 0;
    mutexProcess.lock();
    count = queueProcessFrames.size();
    mutexProcess.unlock();

    if (count < drawCount)
    {
        mutexProcess.lock();
        queueProcessFrames.push(*pFrame);
        mutexProcess.unlock();
        processSemaphore.release();
    }
}

// ch:帧图片写内存线程 | en:Frame write ram thread
void FrameManager::run()
{
    while(captureFlag)
    {
        processSemaphore.acquire();
        ObtainingToRam();
    }
}

void FrameManager::ObtainingToRam()
{
    if (!captureFlag)
        return;

    int size = 0;
    mutexProcess.lock();
    size = queueProcessFrames.size();
    mutexProcess.unlock();

    if (0 == size)
        return;

    TUCAM_RAWIMG_HEADER frame;
    mutexProcess.lock();
    frame = queueProcessFrames.front();
    queueProcessFrames.pop();
    mutexProcess.unlock();

    int savedCnt = 0;
    mutexSave.lock();
    savedCnt = queueSaveFrames.size();
    mutexSave.unlock();

    if (savedCnt >= bufferFrames)
    {
        return;
    }

    PTUCAM_RAWIMG_HEADER rawHeader = (PTUCAM_RAWIMG_HEADER)(currentNodes->pBuf);
    rawHeader->pImgData = currentNodes->pBuf;

    m_decoder.doDecoding(rawHeader, &frame, false);

    //  DecodePackedData(rawHeader->pImgData + GetHeaderSize(), frame.pImgData, frame.uiImgSize, frame.uiPixelFormat);
    //  memcpy(rawHeader->pImgData + GetHeaderSize(), frame.pImgData, frame.uiImgSize);

    currentNodes = currentNodes->pBufNodeNext;

    mutexSave.lock();
    queueSaveFrames.push(*rawHeader);
    mutexSave.unlock();
    saveSemaphore.release();
}

// ch:帧图片写硬盘线程 | en:Frame write hard disk thread
void FrameManager::slotSaveToDisk()
{
    while(captureFlag)
    {
        saveSemaphore.acquire();
        ObtainingToDisk();
    }

    savingFlag = true;
    emit sglSaving();
    CloseMultiFile();
    savingFlag = false;
    emit sglSaving();
}

void FrameManager::ObtainingToDisk()
{
    if (captureCount >= totalFrames)
    {
        return;
    }

    if (!captureFlag)
        return;

    int size = 0;

    mutexSave.lock();
    size = queueSaveFrames.size();
    mutexSave.unlock();

    if (0 == size)
        return;

    TUCAM_RAWIMG_HEADER frame;
    mutexSave.lock();
    frame = queueSaveFrames.front();
    queueSaveFrames.pop();
    mutexSave.unlock();

    TUCAM_FRAME tuframe;
    memcpy(&tuframe, frame.pImgData, sizeof (TUCAM_FRAME));
    tuframe.pBuffer = frame.pImgData;

    SaveFrames(&tuframe);

    if (captureCount >= totalFrames)
    {
        emit sglCaptureFinish();
    }
}

// ch:存图 | en:Save frames
bool FrameManager::CreateMultiFile(bool init)
{
    QString captureName;
    QString filePath;

    stackCount = 0;

    auto channels = GetChannels();

    if (TUFMT_TIF & captureFormat)
    {
        captureName.sprintf("%02d_%02d.tif", captureNumber, captureCount);
    }
    else if ((TUFMT_RAW & captureFormat) && (stackFrames > 1))
    {
        channels = 1;
        oldCaptureCount = captureCount;
        captureName.sprintf("%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", captureNumber, captureCount, stackFrames, GetWidth(), GetHeight(), 2 == GetElemBytes() ? 16 : 8);
    }
    else
    {
        channels = 1;
        captureName.sprintf("%02d_%02d-w_%d-h_%d-Mono%d.raw", captureNumber, captureCount, GetWidth(), GetHeight(), 2 == GetElemBytes() ? 16 : 8);
    }

    filePath = GetSavePath() + "//" + saveName + "_" + captureName;

    if (init)
    {
        Init_MultiFile(filePath.toLocal8Bit().data(), GetWidth(), GetHeight(), channels/*GetChannels()*/, 2 == GetElemBytes() ? 16 : 8, stackFrames);
    }
    else
    {
        Open_MultiFile(filePath.toLocal8Bit().data());
    }

    return true;
}

void FrameManager::CloseMultiFile(bool unInit)
{
    QString path = GetSavePath(); ///存图前再确认下路径是否存在
    if (unInit)
    {
        Uninit_MultiFile();
    }
    else
    {
        Close_MultiFile();
    }

    if ((TUFMT_RAW & captureFormat) && stackCount > 1 && (stackCount != stackFrames))
    {
        QString newName;
        QString oldName;
        oldName.sprintf("%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", captureNumber, oldCaptureCount, stackFrames, GetWidth(), GetHeight(), 2 == GetElemBytes() ? 16 : 8);
        newName.sprintf("%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", captureNumber, oldCaptureCount, stackCount, GetWidth(), GetHeight(), 2 == GetElemBytes() ? 16 : 8);
        QString oldPath = path + "//" + saveName + "_" + oldName;
        QString newPath = path + "//" + saveName + "_" + newName;
        rename(oldPath.toLocal8Bit().data(), newPath.toLocal8Bit().data());
    }
}

void FrameManager::SaveFrames(PTUCAM_FRAME pFrame)
{
    if (nullptr == pFrame)
        return;

    ++captureCount;
    ++stackCount;

    Append_FileBuffer(pFrame->pBuffer + pFrame->usHeader, pFrame->uiImgSize);

    if (stackFrames == stackCount)
    {
        CloseMultiFile(false);
        CreateMultiFile(false);
    }

    /*int format =  captureFormat;
    QString captureName;
    captureName.sprintf("%02d_%02d", captureNumber, captureCount);
    QString filePath = GetSavePath() + "//" + saveName + "_" + captureName;
    CameraInterfaceManager::GetInstance()->SaveImage(*pFrame, filePath.toLocal8Bit().data(), format);*/
}

// ch:创建缓存 | en:Create buffer
int FrameManager::CreateProcessNodes(int count)
{
    TUCAM_FRAME saveFrame;
    memcpy(&saveFrame, currentFrame, sizeof(TUCAM_FRAME));
    m_decoder.setDecodedRaw(true);

    if (TUFMT_RAW & captureFormat)
    {
        saveFrame.ucChannels = 1;
        saveFrame.uiWidthStep = saveFrame.usWidth * saveFrame.ucElemBytes * saveFrame.ucChannels;
        saveFrame.uiImgSize = saveFrame.uiWidthStep * saveFrame.usHeight;
        m_decoder.setDecodedRaw(false);
    }

    m_decoder.allocWidthStepBuffer(saveFrame.uiWidthStep);
    m_decoder.allocBayerUnpackedBuffer(saveFrame.uiImgSize);

    for (int i = 0; i < count; ++i)
    {
        PBUFFER_NODE pBufNode = new BUFFER_NODE();

        if (nullptr != pBufNode)
        {
            pBufNode->nID = i;
            pBufNode->nBufSize = GetImageFileSize() + sizeof(TUCAM_RAWIMG_HEADER);
            pBufNode->pBuf = new(std::nothrow) unsigned char[pBufNode->nBufSize];

            if (nullptr == pBufNode->pBuf)
            {
                break;
            }

            memset(pBufNode->pBuf, 0, pBufNode->nBufSize);
            ///memcpy(pBufNode->pBuf, GetFrameBuffer(), GetHeaderSize());
            ///memcpy(pBufNode->pBuf, currentFrame, sizeof(TUCAM_FRAME));
            memcpy(pBufNode->pBuf, &saveFrame, sizeof(TUCAM_FRAME));
            processNodes.push_back(pBufNode);
        }
    }

    int nNodes = (int)processNodes.size() - 1;

    for (int i = 0; i < nNodes; ++i)
    {
        processNodes.at(i)->pBufNodeNext = processNodes.at(i + 1);                      // next nodes pointer
        processNodes.at(nNodes - 1)->pBufNodePrev = processNodes.at(nNodes - i - 1);    // prev nodes pointer
    }

    processNodes.at(nNodes)->pBufNodeNext = processNodes.at(0);
    processNodes.at(0)->pBufNodePrev = processNodes.at(nNodes);

    currentNodes = processNodes.at(0);

    return (int)processNodes.size();
}

// ch:释放缓存 | en:Release buffer
void FrameManager::DestroyProcessNodes()
{
    int i = 0;
    int size = processNodes.size();

    for (i = 0; i<size; ++i)
    {
        processNodes.at(i)->pBufNodeNext = nullptr;
        processNodes.at(i)->pBufNodePrev = nullptr;
        TUCAM_DELBUF(processNodes.at(i)->pBuf);

        PBUFFER_NODE pNode = processNodes.at(i);
        TUCAM_DELOBJ(pNode);
    }

    processNodes.clear();
    currentNodes = nullptr;

    while (!queueProcessFrames.empty())
    {
        queueProcessFrames.pop();
    }

    while (!queueSaveFrames.empty())
    {
        queueSaveFrames.pop();
    }

    m_decoder.destroyWidthStepBuffer();
    m_decoder.destroyBayerUnpackedBuffer();
}

int FrameManager::GetMaxFrames()
{
    int size = GetImageFileSize() + sizeof(TUCAM_RAWIMG_HEADER);
    return GetSystemFreeMemoryMB() * 0.7 / size * 1024.0 * 1024.0;
}

int FrameManager::GetMaxStack()
{
    int size = GetImageSize();
    int bufCount = GetSystemFreeMemoryMB() * 0.7 / size * 1024.0 * 1024.0;
    INT64 max4GB = 0x100000000;
    INT64 maxStack = max4GB / size;
    int maxCount = min((INT64)bufCount / 2L, maxStack) ;
    return max(min(maxCount, stackFrames), 1);
}

int FrameManager::GetSystemFreeMemoryMB()
{
#ifdef Q_OS_WIN32
    MEMORYSTATUSEX memoryStatus;
    memoryStatus.dwLength = sizeof(memoryStatus);
    if (!GlobalMemoryStatusEx(&memoryStatus))
    {
        return 0;
    }
    return memoryStatus.ullAvailPhys / 1024.0 / 1024.0;
#else
    return 8388608 * 10;
#endif
}

void FrameManager::LimitTotalFrames()
{
    int imageSize = max(GetImageSize(), 1024);
    int maxFrames = (GetDiskFreeSpaceMB(savePath) - 500.0) / imageSize * 1024.0 * 1024.0;

    if (totalFrames > maxFrames)
    {
        totalFrames = maxFrames;
    }

    if (totalFrames < 1)
    {
        totalFrames = 1;
    }
}

bool FrameManager::IsEnoughDiskSpace()
{
    if (GetDiskFreeSpaceMB(savePath) < 1024)  ///Limit 1GB
    {
        qDebug("Disk space not enough.");
        QMessageBox::about(nullptr, "SamplePro", tr("Disk space not enough."));
        return false;
    }
    return true;
}

int FrameManager::GetDiskFreeSpaceMB(const QString &path)
{
#ifdef Q_OS_WIN
    QString temp = path;
    while (!QFileInfo::exists(temp))
    {
        QDir dir= QDir(temp);
        dir.cdUp();
        temp = dir.path();
    }
    qDebug(qPrintable(temp));
    LPCWSTR driver = (LPCWSTR)temp.utf16();
    ULARGE_INTEGER lifreeBytesAvailable, totalBytes, totalFreeBytes;
    if (!GetDiskFreeSpaceEx(driver, &lifreeBytesAvailable, &totalBytes, &totalFreeBytes) )
    {
        qDebug("Call GetDiskFreeSpaceEx() failed!");
        return 0;
    }
    return totalFreeBytes.QuadPart / 1024 / 1024;
#elif defined(Q_OS_MAC) || defined(Q_OS_LINUX)
    QStorageInfo storage("/");

    QString storageName = storage.name();
    qint64 bytesAvailable = storage.bytesAvailable();
    qint64 bytesTotal = storage.bytesTotal();
    qint64 bytesFree = storage.bytesFree();

    //qDebug() << "Disk:" << storageName;
    //qDebug() << "Available space:" << bytesAvailable << "bytes";
    //qDebug() << "Total space:" << bytesTotal << "bytes";
    //qDebug() << "Free space:" << bytesFree << "bytes";
    return bytesAvailable / 1024 / 1024;
#endif
    return 0;
}
