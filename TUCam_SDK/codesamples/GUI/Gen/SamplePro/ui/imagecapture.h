#ifndef IMAGECAPTURE_H
#define IMAGECAPTURE_H

#include <QFrame>
#include "globalsubjectapi.h"

namespace Ui {
class ImageCapture;
}

class ImageCapture : public QFrame, public TSObserver
{
    Q_OBJECT

public:
    explicit ImageCapture(QWidget *parent = nullptr);
    ~ImageCapture();

    void UpdateObserver(int message, void *param);

private slots:
    void on_pushButtonCapture_clicked();

    void on_pushButtonBrowse_clicked();

    void on_lineEditImageName_textChanged(const QString &arg1);

    void on_spinBoxTotalFrames_valueChanged(int arg1);

    void on_spinBoxImageStack_valueChanged(int arg1);

    void on_spinBoxBufferFrames_valueChanged(int arg1);

    void on_pushButtonRecord_clicked();

    void on_pushButtonSetup_clicked();

    void on_checkBoxRaw_clicked();

    void on_checkBoxTif_clicked();

    void slotCaptureFinish();

    void slotSaving();

private:
    Ui::ImageCapture *ui;
    void timerEvent( QTimerEvent *event);
    void showRecordTime();
    void bindConnections();
    void InitUI();
    void UpdateUI();
    void UpdateRecordUI();
    void UpdateCaptureUI();

    int recordTimeCnt;
    int recordTime;
    int captureTime;
};

#endif // IMAGECAPTURE_H
