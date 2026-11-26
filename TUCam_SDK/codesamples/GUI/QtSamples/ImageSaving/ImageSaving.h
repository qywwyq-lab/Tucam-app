#ifndef IMAGESAVING_H
#define IMAGESAVING_H

#include <QMainWindow>
#include "HelperCamera.h"
#include "PanelDraw.h"
#include "PanelSave.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ImageSaving; }
QT_END_NAMESPACE

class CImageSaving : public QMainWindow
{
    Q_OBJECT

public:
    CImageSaving(QWidget *parent = nullptr);
    ~CImageSaving();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void UpdateTitle();
    void Init();

private slots:
    void SlotStartLive(bool isLive);

private:
    Ui::ImageSaving *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;

    CHelperCamera m_helperCamera;   // camera helper object
};
#endif // IMAGESAVING_H
