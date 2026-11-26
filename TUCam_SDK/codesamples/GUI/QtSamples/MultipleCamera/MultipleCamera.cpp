#include "MultipleCamera.h"
#include "ui_MultipleCamera.h"
#include <QDateTime>
#include <QFileDialog>
#include <QRegExp>
#include <QRegExpValidator>
#include <QString>
#include <QValidator>
#include <QMessageBox>

CMultipleCamera::CMultipleCamera(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::CMultipleCamera)
{
    ui->setupUi(this);
    this->setWindowTitle(tr("MultipleCamera"));

    CHelperCamera::InitApi(QCoreApplication::applicationDirPath().toUtf8().data());

    Init();
}

CMultipleCamera::~CMultipleCamera()
{
    delete ui;

    DestroyDialogCameras();
    DestroyHelperCameras();

    CHelperCamera::UninitApi();
}

void CMultipleCamera::Init()
{
    ui->widgetMain->SetHelperCameraPtrs(&m_helperCameras);
    ui->widgetMain->EnumerateCameras();

    auto count = CHelperCamera::GetNumberCameras();

    // After call InitPanelLayout function
    // Init the dialog camera object pointer list
    for (int i = 0; i < count; ++i)
    {
        m_dialogCameras.emplace_back(nullptr);
    }

    connect(ui->widgetMain, &CPanelMain::SaveAll, this, &CMultipleCamera::on_saveAll);
    connect(ui->widgetMain, &CPanelMain::CameraOpen, this, &CMultipleCamera::on_cameraOpen);
    connect(ui->widgetMain, &CPanelMain::CameraClose, this, &CMultipleCamera::on_cameraClose);
}

void CMultipleCamera::UpdateFPS()
{

}

void CMultipleCamera::InitDialogCameras()
{
    auto count = CHelperCamera::GetNumberCameras();

    // After call InitPanelLayout function
    // Init the dialog camera object pointer list
    for (int i = 0; i < count; ++i)
    {
        m_dialogCameras.emplace_back(nullptr);
    }
}

void CMultipleCamera::DestroyDialogCameras()
{
    int count = m_dialogCameras.size();

    for (int i = 0; i < count; ++i)
    {
        m_dialogCameras.at(i) = nullptr;
    }
}

void CMultipleCamera::DestroyHelperCameras()
{
    int count = m_helperCameras.size();

    for (int i = 0; i < count; ++i)
    {
        m_helperCameras.at(i) = nullptr;
    }
}

void CMultipleCamera::CloseCameraDialog(int index)
{
    if (nullptr == m_dialogCameras.at(index))
    {
        return;
    }

    // Close the camera dialog
    m_dialogCameras.at(index).reset();
}

void CMultipleCamera::OpenNewCameraDialog(int index)
{
    if (nullptr != m_dialogCameras.at(index))
    {
        return;
    }

    // Create modeless dialog box
    auto dialogCamera = std::make_unique<CDialogCamera>();

    // Find the helper camera object pointer by index
    dialogCamera->SetCameraIndex(index);
    dialogCamera->SetHelperCameraPointer(m_helperCameras.at(index).get());

    dialogCamera->show();
    dialogCamera->setWindowModality(Qt::WindowModality::NonModal);
    dialogCamera->UpdateTitle();
    dialogCamera->Init();

    m_dialogCameras.at(index) = std::move(dialogCamera);

    connect(m_dialogCameras.at(index).get(), &CDialogCamera::SignalUpdatePanelMain, this, &CMultipleCamera::on_updatePanelMain);
}

void CMultipleCamera::on_saveAll()
{
    auto count = m_dialogCameras.size();

    for (size_t i = 0; i < count; ++i)
    {

        m_dialogCameras.at(i)->OnClickSave();
    }
}

void CMultipleCamera::on_cameraOpen(int index)
{
    OpenNewCameraDialog(index);
    ui->widgetMain->EnablePanel();
}

void CMultipleCamera::on_cameraClose(int index)
{
    CloseCameraDialog(index);
    ui->widgetMain->EnablePanel();
}

void CMultipleCamera::on_updatePanelMain(int index)
{
    m_dialogCameras.at(index) = nullptr;
    m_helperCameras.at(index) = nullptr;
    ui->widgetMain->EnablePanel();
}

