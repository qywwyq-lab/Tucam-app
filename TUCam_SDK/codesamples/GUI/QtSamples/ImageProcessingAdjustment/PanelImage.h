#ifndef PanelImage_H
#define PanelImage_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CPanelImage;
}

class CPanelImage : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelImage(QWidget *parent = 0);
    ~CPanelImage();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

signals:
    void SignalStartLive(bool isLive);

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateLiveButtonText();
    void UpdateLevelLeftRange();
    void UpdateLevelRightRange();
    void UpdateGammaRange();
    void UpdateContrastRange();
    void UpdateShaprenRange();
    void UpdateOffsetRange();
    void UpdatePermeabilityRange();
    void UpdateDPCRange();

    void UpdateIgnorePercentage();
    void UpdateIgnorePercentageStep();
    void SetIgnorePercentage(const double &value);

    void UpdateAutoLevelsLeft();
    void UpdateAutoLevelsRight();

private slots:
    void on_pushButtonLive_clicked();

    void on_pushButtonDefaultAll_clicked();

    void on_checkBoxLevelL_toggled(bool checked);

    void on_checkBoxLevelR_toggled(bool checked);

    void on_horizontalSliderLevelL_valueChanged(int value);

    void on_horizontalSliderLevelR_valueChanged(int value);

    void on_horizontalSliderGamma_valueChanged(int value);

    void on_horizontalSliderContrast_valueChanged(int value);

    void on_horizontalSliderSharpen_valueChanged(int value);

    void on_horizontalSliderOffset_valueChanged(int value);

    void on_horizontalSliderPermeability_valueChanged(int value);

    void on_horizontalSliderDPC_valueChanged(int value);

    void on_spinBoxAutoLevelIgnore_valueChanged(double percentageValue);

private:
    Ui::CPanelImage *ui;

private:
    int m_updateLevelLeftTimerId = 0;
    int m_updateLevelRightTimerId = 0;
    double m_percentageStep;
    double m_lastPercentageValue = 0;
    CHelperCamera *m_helperCamera = nullptr;
};

#endif // PanelImage_H
