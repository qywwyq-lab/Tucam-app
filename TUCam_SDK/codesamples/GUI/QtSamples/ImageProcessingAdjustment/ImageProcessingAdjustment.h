#ifndef ImageProcessingAjustment_H
#define ImageProcessingAjustment_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CImageProcessingAdjustment;
}

class CImageProcessingAdjustment : public QWidget
{
    Q_OBJECT

public:
    explicit CImageProcessingAdjustment(QWidget *parent = 0);
    ~CImageProcessingAdjustment();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void Init();
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::CImageProcessingAdjustment *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    CHelperCamera m_helperCamera;
};

#endif // ImageProcessingAjustment_H
