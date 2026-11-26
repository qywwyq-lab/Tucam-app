#include "cameramanager.h"
#include "previewmanager.h"
#include "globalsubjectapi.h"
#include <QDebug>
#include <QMessageBox>
#include <QDir>
#include <QThread>
#include <QDateTime>

CameraManager *CameraManager::instance = NULL;

CameraManager *CameraManager::GetInstance()
{
    if (NULL == instance)
    {
        instance = new CameraManager();
    }
    return instance;
}

CameraManager::CameraManager() :
    ui(NULL)
{
    connect(this, SIGNAL(signalNotify(int,void*)), this, SLOT(slotNotify(int,void*)));
    connect(this, SIGNAL(signalMessageBox(QString)), this, SLOT(slotMessageBox(QString)));
    connect(&timer, SIGNAL(timeout()), this, SLOT(slotUpdateTime()));
    connect(this, SIGNAL(signalFinishCameraInit()), this, SLOT(slotFinishCameraInit()));
}

void CameraManager::Notify(int message, void *param)
{
    if (MESSAGE_CAMERA_DISCONNECT == message)
    {
        SetTitleBarHint(tr("Camera Disconnect..."));
    }
    emit signalNotify(message, param);
}

void CameraManager::slotNotify(int message, void *param)
{
    GlobalNotifyObserver(message, param);
}

void CameraManager::InitCamera()
{
    count = 0;
    timer.start(1000);
    start();
    SetTitleBarHint(tr("Find Camera..."));
}

bool CameraManager::IsInitCamera()
{
    int cameraCount = CameraInterfaceManager::GetInstance()->GetCameraCount();
    if (cameraCount > 0)
    {
        return true;
    }

    return false;
}

void CameraManager::run()
{
    bool isOpen = OpenCamera();
    emit signalInit(isOpen);
}

bool CameraManager::OpenCamera()
{
    QString configPath = "./";
    QDir dir(configPath);

    if (!CameraInterfaceManager::GetInstance()->OpenCameraList(configPath.toLocal8Bit().data()))
    {
        emit signalFinishCameraInit();
        return false;
    }

    CameraInterfaceManager::GetInstance()->SetVerticalCorrect(false);

    emit signalFinishCameraInit();

    return true;
}

void CameraManager::CloseCamera()
{
    PreviewManager::GetInstance()->Release();
    CameraInterfaceManager::GetInstance()->CloseCameraList();
}

void CameraManager::slotFinishCameraInit()
{
    timer.stop();
    SetTitleBarHint(CameraInterfaceManager::GetInstance() ? CameraInterfaceManager::GetInstance()->GetCameraName() : tr("No Camera"));
    if (!CameraInterfaceManager::GetInstance())
    {
        QMessageBox::about(ui, "SamplePro", tr("No Camera"));
    }
}

void CameraManager::slotUpdateTime()
{
    ++count;
    SetTitleBarHint(tr("Find Camera...") + QString::number(count) + "s");
}

void CameraManager::ShowHint(const QString &text)
{    
    emit signalUpdateRunHint(QDateTime::currentDateTime().toString("hh:mm:ss ") + text);
    qDebug(qPrintable(text));
}

void CameraManager::slotMessageBox(const QString &text)
{
    QMessageBox::about(ui, "SamplePro", text);
    continueFlag = true;
}

