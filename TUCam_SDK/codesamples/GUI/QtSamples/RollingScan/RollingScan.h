#ifndef CROLLINGSCAN_H
#define CROLLINGSCAN_H

#include <QMainWindow>
#include "HelperCamera.h"
#include "HelperRollingScan.h"


QT_BEGIN_NAMESPACE
namespace Ui { class CRollingScan; }
QT_END_NAMESPACE

class CRollingScan : public QMainWindow
{
    Q_OBJECT

public:
    explicit CRollingScan(QWidget *parent = nullptr);
    ~CRollingScan();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();
    void Init();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CRollingScan *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    CHelperCamera m_helperCamera;       // Camera helper object
    HelperRollingScanPtr m_helperScan;  // Trigger helper object
};
#endif // CROLLINGSCAN_H
