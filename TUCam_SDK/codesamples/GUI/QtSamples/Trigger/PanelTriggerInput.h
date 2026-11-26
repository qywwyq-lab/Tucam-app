#ifndef PANELTRIGGERINPUT_H
#define PANELTRIGGERINPUT_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperTrigger.h"

namespace Ui {
class CPanelTriggerInput;
}

class CPanelTriggerInput : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelTriggerInput(QWidget *parent = 0);
    ~CPanelTriggerInput();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperTriggerPointer(CHelperTrigger *helper) { m_helperTrigger = helper; }

signals:
    void SignalStartLive(bool isLive);

private:
    void ApplyTrigger();

    void UpdateLiveButtonText();

    void EnabledEdgeMode();
    void EnabledDelayTime();
    void EnabledExposureMode();
    void EnabledSignalFilter();
    void EnabledFramesPerSignal();

    void UpdateEdgeModeRange();
    void UpdateTriggerModeRange();
    void UpdateExposureModeRange();

    void UpdateDelayTime(long time);

    void SetDelayTime();
    void SetSignalFilter();

private slots:
    void on_pushButtonLive_clicked();

    void on_pushButtonStop_clicked();

    void on_pushButtonSnap_clicked();

    void on_pushButtonOK_clicked();

    void on_comboBoxTriggerMode_currentIndexChanged(int index);

    void on_comboBoxExposureMode_currentIndexChanged(int index);

    void on_comboBoxEdgeMode_currentIndexChanged(int index);

    void on_spinBoxFramePerSignal_valueChanged(int value);

    void on_spinBoxSignalFilter_valueChanged(int value);

private:
    Ui::CPanelTriggerInput *ui;

private:

    CHelperCamera *m_helperCamera = nullptr;
    CHelperTrigger *m_helperTrigger = nullptr;    // Trigger helper object pointer
};

#endif // PANELTRIGGERINPUT_H
