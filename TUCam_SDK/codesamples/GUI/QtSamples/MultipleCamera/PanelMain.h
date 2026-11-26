#ifndef PANELMAIN_H
#define PANELMAIN_H

#include <QWidget>
#include "DialogCamera.h"

namespace Ui {
class CPanelMain;
}

class CPanelMain : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelMain(QWidget *parent = 0);
    ~CPanelMain();

    void EnablePanel();
    void UpdateValue();
    void EnumerateCameras();

    inline void SetHelperCameraPtrs(HelperCameraPtrs *cameras) { m_helperCameras = cameras; }

signals:
    void CameraOpen(int index);
    void CameraClose(int index);
    void SaveAll();

private slots:
    void on_pushButtonOpen_clicked();
    void on_pushButtonSaveAll_clicked();
    void on_comboBoxDevices_currentIndexChanged(int index);

private:
    Ui::CPanelMain *ui;

private:
        HelperCameraPtrs *m_helperCameras;  // List of camera helper objects pointer
};

#endif // PANELMAIN_H
