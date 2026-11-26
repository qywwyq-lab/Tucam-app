#ifndef CGPSSETTING_H
#define CGPSSETTING_H

#include <QMainWindow>
#include "HelperCamera.h"

QT_BEGIN_NAMESPACE
namespace Ui { class CGPSSetting; }
QT_END_NAMESPACE

class CGPSSetting : public QMainWindow
{
    Q_OBJECT

public:
    CGPSSetting(QWidget *parent = nullptr);
    ~CGPSSetting();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();
    void Init();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CGPSSetting *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    CHelperCamera m_helperCamera;       // Camera helper object
};
#endif // CGPSSETTING_H
