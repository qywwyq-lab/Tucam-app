#ifndef TRIGGER_H
#define TRIGGER_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperTrigger.h"

namespace Ui {
class CTrigger;
}

class CTrigger : public QWidget
{
    Q_OBJECT

public:
    explicit CTrigger(QWidget *parent = 0);
    ~CTrigger();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void Init();
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CTrigger *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    CHelperCamera m_helperCamera;
    HelperTriggerPtr m_helperTrigger;   // Trigger helper object
};

#endif // TRIGGER_H
