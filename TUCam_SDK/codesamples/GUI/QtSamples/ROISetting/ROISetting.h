#ifndef ROISETTING_H
#define ROISETTING_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CROISetting;
}

class CROISetting : public QWidget
{
    Q_OBJECT

public:
    explicit CROISetting(QWidget *parent = 0);
    ~CROISetting();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CROISetting *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    QString m_curExePath;        //path of the current exe file
    CHelperCamera m_helperCamera;
};

#endif // ROISETTING_H
