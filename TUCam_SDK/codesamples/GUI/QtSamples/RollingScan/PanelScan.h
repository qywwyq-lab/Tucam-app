#ifndef PANELSCAN_H
#define PANELSCAN_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperRollingScan.h"

namespace Ui {
class PanelScan;
}

class CPanelScan : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelScan(QWidget *parent = nullptr);
    ~CPanelScan();

signals:
    void SignalStartLive(bool isLive);

public:
    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }
    inline void SetHelperRollingScanPointer(CHelperRollingScan *helper) { m_helperScan = helper; }

private:
    void UpdateLiveButtonText();

    void UpdateScanModeRange();
    void UpdateDirectionRange();
    void UpdateSlitHeightRange();
    void UpdateLineTimeDelyaRange();
    void UpdateDirectionResetRange();

    void EnableRollingScan();

private slots:
    void on_pushButtonLive_clicked();
    void on_comboBoxStatus_currentIndexChanged(int index);
    void on_horizontalSliderLineTimeDelay_valueChanged(int value);
    void on_horizontalSliderSlitHeight_valueChanged(int value);
    void on_comboBoxReadoutDirection_currentIndexChanged(int index);
    void on_comboBoxReadoutDirReset_currentIndexChanged(int index);


private:
    Ui::PanelScan *ui;

private:
    CHelperCamera *m_helperCamera;      // camera helper object pointer
    CHelperRollingScan *m_helperScan;   // camera helper object pointer
};

#endif // PANELSCAN_H
