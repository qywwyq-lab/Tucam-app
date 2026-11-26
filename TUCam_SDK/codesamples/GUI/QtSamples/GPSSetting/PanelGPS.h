#ifndef PANELGPS_H
#define PANELGPS_H

#include <QWidget>
#include "HelperCamera.h"

#define INTERVAL_UPDATE_GPS	1000	// Trigger the timer once per second

namespace Ui {
class CPanelGPS;
}

class CPanelGPS : public QWidget
{
    Q_OBJECT

    using ULONGLONG = unsigned long long;

public:
    explicit CPanelGPS(QWidget *parent = nullptr);
    ~CPanelGPS();

signals:
    void SignalStartLive(bool isLive);

protected:
    virtual void timerEvent(QTimerEvent* event);

public:
    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

private:
    void UpdateLiveButtonText();
    void UpdateGPSStartButtonText();

    void EnableGPSPanel(bool enabled);

    void UpdateStartTime();
    void UpdateFrameNumber();
    void UpdateIntervalTime();

    void RefreshIntervalTime();

    QString GetUTCTime();
    void GetLongitudeLatitude(QString &longitude, QString &latitude);

    void UpdateData(bool bSaveAndValidate = true);

    bool ExtractSubString(QString &result, const QString &source, int index, const QChar& delimiter);

private slots:
    void on_pushButtonLive_clicked();
    void on_pushButtonGPSStart_clicked();
    void on_pushButtonApply_clicked();

private:
    Ui::CPanelGPS *ui;
    int m_updateGPSTimerId; // The gps value update timer id

    int m_sec;
    int m_min;
    int m_hour;

    bool m_gpsStart;
    bool m_canIntervalChange;

    ULONGLONG m_frames;
    ULONGLONG m_interval;
    ULONGLONG m_intervalMin;

    CHelperCamera *m_helperCamera;  // Camera helper object pointer
};

#endif // PANELGPS_H
