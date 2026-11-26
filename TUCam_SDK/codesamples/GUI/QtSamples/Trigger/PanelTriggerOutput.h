#ifndef PANELTRIGGEROUTPUT_H
#define PANELTRIGGEROUTPUT_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperTrigger.h"

namespace Ui {
class CPanelTriggerOutput;
}

class CPanelTriggerOutput : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelTriggerOutput(QWidget *parent = 0);
    ~CPanelTriggerOutput();

public:
    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperTriggerPointer(CHelperTrigger *helper) { m_helperTrigger = helper; }

private:
    void UpdatePortRange();
    void UpdateKindRange();
    void UpdateEdgeModeRange();

    void EnabledEdgeMode();
    void EnabledDelayTime();
    void EnabledWidthTime();

    void SetDelayTime();
    void SetWidthTime();

    void UpdateDelayTime(long time);
    void UpdateWidthTime(long time);

private slots:
    void on_checkBoxPort_stateChanged(int state);
    void on_pushButtonDelayOK_clicked();
    void on_pushButtonWidthOK_clicked();
    void on_comboBoxPort_currentIndexChanged(int index);
    void on_comboBoxKind_currentIndexChanged(int index);
    void on_spinBoxDelaySec_valueChanged(int value);
    void on_spinBoxDelayMs_valueChanged(int value);
    void on_spinBoxDelayUs_valueChanged(int value);
    void on_spinBoxWidthSec_valueChanged(int value);
    void on_spinBoxWidthMs_valueChanged(int value);
    void on_spinBoxWidthUs_valueChanged(int value);

private:
    Ui::CPanelTriggerOutput *ui;

private:
    CHelperCamera *m_helperCamera = nullptr;
    CHelperTrigger *m_helperTrigger = nullptr;    // Trigger helper object pointer
};

#endif // PANELTRIGGEROUTPUT_H
