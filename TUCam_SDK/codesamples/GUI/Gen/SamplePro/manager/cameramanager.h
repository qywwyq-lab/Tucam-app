#ifndef CAMERAMANAGER_H
#define CAMERAMANAGER_H

#include <QString>
#include <QThread>
#include "TUDefine.h"

#include "camerainterfacemanager.h"
#include <QTimer>

class CameraManager : public QThread
{
    Q_OBJECT
public:
    static CameraManager *GetInstance();

    void SetWidget(QWidget *object) { ui = object; }

    bool OpenCamera();
    void InitCamera();
    void CloseCamera();

    bool IsInitCamera();

    void ShowHint(const QString &text);    

    void Notify(int message, void *param = NULL);

    bool IsContinue() { return continueFlag; }
    void SetTitleBarHint(const QString &hint) { emit signalSetTitleBarHint(hint); }

    void Lock() { mutex.lock(); }
    void Unlock() { mutex.unlock(); }
    bool TryLock() { return mutex.tryLock(); }

signals:
    void signalNotify(int message, void *param);
    void signalMessageBox(const QString &text);
    void signalInit(bool);
    void signalSetTitleBarHint(const QString &hint);
    void signalFinishCameraInit();
    void signalUpdateRunHint(const QString &text);

private slots:
    void slotNotify(int message, void *param);
    void slotMessageBox(const QString &text);
    void slotUpdateTime();
    void run();
    void slotFinishCameraInit();

private:
    static CameraManager *instance;

    CameraManager();

    bool continueFlag;
    QTimer timer;
    int count;
    QMutex mutex;
    bool stopFlag;
    QWidget *ui;
};

#endif // CAMERAMANAGER_H
