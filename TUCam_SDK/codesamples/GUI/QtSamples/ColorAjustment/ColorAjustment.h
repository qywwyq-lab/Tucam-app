#ifndef COLORAJUSTMENT_H
#define COLORAJUSTMENT_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CColorAjustment;
}

class CColorAjustment : public QWidget
{
    Q_OBJECT

public:
    explicit CColorAjustment(QWidget *parent = 0);
    ~CColorAjustment();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CColorAjustment *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;
    int m_cameraCount = 0;    //camera amount
    QString m_curExePath;        //path of the current exe file
    CHelperCamera m_helperCamera;
};

#endif // COLORAJUSTMENT_H
