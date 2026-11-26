#ifndef PANELCONTROL_H
#define PANELCONTROL_H

#include <QTimer>
#include <QWidget>
#include "HelperCamera.h"

#define INTERVAL_UPDATE_AE	1000	// Trigger the timer once per second

namespace Ui {
class CPanelControl;
}

class CPanelControl : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelControl(QWidget *parent = 0);
    ~CPanelControl();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();
    void SetHelperCameraPointer(CHelperCamera *helper);

signals:
    void SignalStartLive(bool isLive);
    void UpdatePanelDraw();

private slots:
    void on_pushButtonExp_clicked();  //click the ok button to trigger the slot function

    void on_pushButtonLive_clicked();  //click the live button to trigger the slot function

    void on_comboBoxAeMode_currentIndexChanged(int index);

    void on_comboBoxResolution_currentIndexChanged(int index);

    void on_horizontalSliderGain_valueChanged(int value);  //drag the gain slot function triggered after the GAIN slider is released

    void on_timer();

private:
    void UpdateLiveButtonText();
    void UpdateResolutionRange();
    void UpdateGlobalGainRange();
    void UpdateAutoExposureMode();
    void UpdateExposureTimeRange();
    void UpdateExposureTime(unsigned long exposure);
    void EnableAutoExposure(bool isAuto = FALSE);

private:
    Ui::CPanelControl *ui;
    CHelperCamera *m_helperCamera = nullptr;

    QTimer *timer;
};

#endif // PANELCONTROL_H
