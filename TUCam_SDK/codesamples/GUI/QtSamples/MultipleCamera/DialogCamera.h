#ifndef DIALOGCAMERA_H
#define DIALOGCAMERA_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CDialogCamera;
}

class CDialogCamera : public QWidget
{
    Q_OBJECT

public:
    explicit CDialogCamera(QWidget *parent = 0);
    ~CDialogCamera();

    void UpdateTitle();
    void OnClickSave();

    void Init();

    inline void SetCameraIndex(int index = 0) { m_index = index; }
    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

signals:
    void SignalUpdatePanelMain(int index);

protected:
    virtual void timerEvent(QTimerEvent* event);

    void UpdateFPS();


private slots:
    void SlotStartLive(bool isCapturing);
    void SlotUpdatePanelDraw();

private:
    Ui::CDialogCamera *ui;

    int m_updateFrameRateTimerId;
    int m_index = 0;                        // the camera index
    QString m_titleText;                // the dialog title text

    CHelperCamera *m_helperCamera = nullptr;      // camera helper object pointer
};

#endif // DIALOGCAMERA_H
