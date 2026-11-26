#ifndef PANELCOLOR_H
#define PANELCOLOR_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CPanelColor;
}

class CPanelColor : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelColor(QWidget *parent = 0);
    ~CPanelColor();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

signals:
    void SignalStartLive(bool isLive);

private:
    void UpdateLiveButtonText();
    void UpdateGainRedRange();
    void UpdateGainBlueRange();
    void UpdateGainGreenRange();
    void UpdateAutoWhiteBalanceMode();
    void UpdateColorTemperatureRange();

    void UpdateHueRange();
    void UpdateLightRange();
    void UpdateSaturationRange();
    void UpdataColorTemperature();

    void EnableAutoWhiteBalance(bool isAuto = false);

private slots:
    void on_pushButtonLive_clicked();
    void on_pushButtonDefaultAll_clicked();
    void on_comboBoxAWBMode_currentIndexChanged(int index);
    void on_horizontalSliderRed_valueChanged(int value);
    void on_horizontalSliderGreen_valueChanged(int value);
    void on_horizontalSliderBlue_valueChanged(int value);
    void on_horizontalSliderColorTemp_valueChanged(int value);
    void on_horizontalSliderSaturation_valueChanged(int value);
    void on_horizontalSliderHue_valueChanged(int value);
    void on_horizontalSliderLight_valueChanged(int value);

private:
    Ui::CPanelColor *ui;

private:
    BOOL m_isColor = false;
    CHelperCamera *m_helperCamera = nullptr;
};

#endif // PANELCOLOR_H
