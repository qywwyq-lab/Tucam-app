#ifndef GEINCAMINTEFACE_H
#define GEINCAMINTEFACE_H

#include <QFrame>
#include <QTabWidget>
#include "cameraproperty.h"
#include "commonproperty.h"
#include "globalsubjectapi.h"

namespace Ui {
class GenicamInteface;
}

class GenicamInteface: public QFrame, public TSObserver
{
    Q_OBJECT

public:
    explicit GenicamInteface(QWidget *parent = 0);
    ~GenicamInteface();

    void UpdateObserver(int message, void *param);

protected:
    virtual void timerEvent(QTimerEvent *event);

signals:
    void sglCameraStatus(int);
    void sglUpdateCount(uint);

private slots:
    void sltUpdate();
    void sltUpdateCount(uint count);
    void sltUpdateFps(float fps);
    void slotCameraStatus(int status);

    void on_comboBoxVisibility_currentIndexChanged(int index);

    void on_checkBoxVisibility_clicked(bool checked);

    void on_pushButtonPreview_clicked(bool checked);

    void on_comboBoxCamera_currentIndexChanged(int index);

    void on_checkBoxPreview_clicked(bool checked);

    void on_spinBoxBufferNumber_valueChanged(int arg1);

    void on_checkBoxCallBack_clicked(bool checked);

private:
    Ui::GenicamInteface *ui;
    void StartConnectTime();
    void KillConnectTime();
    bool IsSupport();
    void InitUI();
    void InitTabUI();
    void UpdateUI();
    void RefreshUI();
    void ConnectCamera();
    void bindConnections();

    CameraProperty         *m_cameraGroup;
    CameraProperty         *m_cameralinkGroup;
    CommonProperty         *m_commonGrop;
    QTabWidget             *tabWidgetGenicam;

    bool  isPreview;
    bool  isConnect;
    int   timeConnect;          // 检测连接定时器
};

#endif // GEINCAMINTEFACE_H
