#ifndef MULTIPLECAMERA_H
#define MULTIPLECAMERA_H

#include <QMainWindow>
#include "DialogCamera.h"
#include "HelperCamera.h"
#include "PanelMain.h"

using DialogCameraPtr = std::unique_ptr<CDialogCamera>;
using DialogCameraPtrs = std::vector<DialogCameraPtr>;

namespace Ui {
class CMultipleCamera;
}

class CMultipleCamera : public QMainWindow
{
    Q_OBJECT

public:
    explicit CMultipleCamera(QWidget *parent = 0);
    ~CMultipleCamera();

private:
    void Init();

    void UpdateFPS();
    void InitDialogCameras();
    void DestroyDialogCameras();
    void DestroyHelperCameras();
    void CloseCameraDialog(int index);
    void OpenNewCameraDialog(int index);

private slots:
    void on_saveAll();
    void on_cameraOpen(int index);
    void on_cameraClose(int index);
    void on_updatePanelMain(int index);

private:
    Ui::CMultipleCamera *ui;

    HelperCameraPtrs m_helperCameras;   // list of camera helper object pointer
    DialogCameraPtrs m_dialogCameras;   // list of camera dialog object pointer
};

#endif // MULTIPLECAMERA_H
