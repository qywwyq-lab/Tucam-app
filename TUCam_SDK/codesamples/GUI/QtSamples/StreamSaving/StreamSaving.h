#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "HelperCamera.h"

namespace Ui {
class StreamSaving;
}

class StreamSaving : public QMainWindow
{
    Q_OBJECT

public:
    explicit StreamSaving(QWidget *parent = 0);
    ~StreamSaving();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateFPS();
    void Init();
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::StreamSaving *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;
    int m_cameraCount = 0;    //camera amount
    QString m_curExePath;        //path of the current exe file
    CHelperCamera m_helperCamera;
};

#endif // MAINWINDOW_H
