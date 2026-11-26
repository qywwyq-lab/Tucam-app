#ifndef PANELCONTROL_H
#define PANELCONTROL_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperImageSave.h"

namespace Ui {
class CPanelControl;
}

class CPanelControl : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelControl(QWidget *parent = 0);
    ~CPanelControl();

    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();
    void SetHelperCameraPointer(CHelperCamera *helper);

public slots:
    void on_pushButtonSave_clicked();

protected:
    virtual void timerEvent(QTimerEvent* event);

signals:
    void SignalStartLive(bool isLive);
    void SignalUpdatePanelDraw();

private slots:
    void on_pushButtonOk_clicked();
    void on_pushButtonLive_clicked();  //click the live button to trigger the slot function
    void on_pushButtonGetDir_clicked();
    void on_comboBoxAeMode_currentIndexChanged(int index);
    void on_comboBoxResolution_currentIndexChanged(int index);
    void on_spinBoxFrames_valueChanged(int value);
    void on_horizontalSliderGain_valueChanged(int value);  //drag the gain slot function triggered after the GAIN slider is released
    void on_saveStop();
    void on_lineEditName_editingFinished();

private:
    void UpdateLiveButtonText();
    void UpdateResolutionRange();
    void UpdateGlobalGainRange();
    void UpdateAutoExposureMode();
    void UpdateExposureTimeRange();
    void UpdateExposureTime(unsigned long exposure);
    void EnableAutoExposure(bool isAuto = FALSE);

    void SetImageSavePath(const QString &dir);
    void SetImageSaveName(const QString &name);
    void SetImageSaveFrames(const int &frames);

private:
    Ui::CPanelControl *ui;

private:
    int m_TimerId;
    QString m_path;
    QString m_name;

    CHelperCamera *m_helperCamera;      // camera helper object pointer
    HelperImageSavePtr m_helperSave;    // image save helper object pointer};
};
#endif // PANELCONTROL_H
