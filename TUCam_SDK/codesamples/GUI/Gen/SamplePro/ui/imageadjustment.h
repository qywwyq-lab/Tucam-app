#ifndef IMAGEADJUSTMENT_H
#define IMAGEADJUSTMENT_H

#include <QFrame>
#include <QSlider>
#include <QLabel>
#include "globalsubjectapi.h"

namespace Ui {
class ImageAdjustment;
}

class ImageAdjustment : public QFrame, public TSObserver
{
    Q_OBJECT

public:
    explicit ImageAdjustment(QWidget *parent = nullptr);
    ~ImageAdjustment();

    void UpdateObserver(int message, void *param);

private slots:
    void on_pushButtonDefault_clicked();

    void on_checkBoxAutoLeft_clicked(bool checked);

    void on_checkBoxAutoRight_clicked(bool checked);

    void on_horizontalSliderLevelL_valueChanged(int value);

    void on_horizontalSliderLevelR_valueChanged(int value);

    void on_horizontalSliderGamma_valueChanged(int value);

    void on_horizontalSliderContrast_valueChanged(int value);

    void on_doubleSpinBoxPercentage_valueChanged(double arg1);

private:
    Ui::ImageAdjustment *ui;

    void SetVisible(bool visible, QLabel *label, QSlider *slider, QLabel *value);
    void SetEnable(bool enable, QLabel *label, QSlider *slider, QLabel *value);
    void SetSliderRange(double minvalue, double maxvalue, QSlider *slider);
    void SetSliderValue(int value, QSlider *slider, QLabel *label);
    void timerEvent( QTimerEvent *event);
    void InitUI();
    void UpdateUI();
    void UpdateLevelUI();
    void RefreshTimeID();
    void UpdateAutoLevelPercent();
    void UpdateLevelsRange();

    int  timeID;
    int  timeIDDefault;
    double percent;
};

#endif // IMAGEADJUSTMENT_H
