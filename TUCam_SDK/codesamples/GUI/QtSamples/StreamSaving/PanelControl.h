#ifndef PANELCONTROL_H
#define PANELCONTROL_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CPanelControl;
}

class CPanelControl : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelControl(QWidget *parent = 0);
    ~CPanelControl();

    void UpdateValue();
    void EnablePanel(BOOL forceEnabled = FALSE, BOOL forced = FALSE);

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

signals:
    void SignalStartLive(bool isLive);

private:
    void UpdateLiveButtonText();

private slots:
    void on_pushButtonLive_clicked();  //click the live button to trigger the slot function

private:
    Ui::CPanelControl *ui;
    CHelperCamera *m_helperCamera = nullptr;
};

#endif // PANELCONTROL_H
