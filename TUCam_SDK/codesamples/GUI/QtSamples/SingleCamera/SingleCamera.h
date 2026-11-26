#ifndef SINGLECAMERA_H
#define SINGLECAMERA_H

#include <QMainWindow>
#include "HelperCamera.h"

namespace Ui {
class CSingleCamera;
}

class CSingleCamera : public QMainWindow
{
    Q_OBJECT

public:
    explicit CSingleCamera(QWidget *parent = 0);
    ~CSingleCamera();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);
    void SlotCameraOpen(bool isOpened);
    void SlotUpdatePanelDraw();

private:
    Ui::CSingleCamera *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;
    CHelperCamera m_helperCamera;
};

#endif // SINGLECAMERA_H
