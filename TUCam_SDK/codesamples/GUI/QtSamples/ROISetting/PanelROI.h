#ifndef PANELROI_H
#define PANELROI_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CPanelROI;
}

class CPanelROI : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelROI(QWidget *parent = 0);
    ~CPanelROI();

    void UpdateValue();
    void EnablePanelROI(bool isROI = false);
    void EnablePanel(bool forceEnabled = false, bool forced = false);

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

signals:
    void SignalStartLive(bool isLive);

private slots:
    void on_pushButtonLive_clicked();  //click the live button to trigger the slot function

    void on_pushButtonSetFull_clicked();

private:
    void UpdateData(bool bSaveAndValidate = true);

private:
    int m_width;
    int m_height;
    int m_startX;
    int m_startY;

    Ui::CPanelROI *ui;
    TUCAM_ROI_ATTR m_lastROI;
    CHelperCamera *m_helperCamera = nullptr;
};

#endif // PANELROI_H
