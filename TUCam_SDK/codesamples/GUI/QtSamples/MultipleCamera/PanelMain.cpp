#include "PanelMain.h"
#include "ui_PanelMain.h"
#include <QCoreApplication>
#include <QMessageBox>

CPanelMain::CPanelMain(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelMain)
{
    ui->setupUi(this);
}

CPanelMain::~CPanelMain()
{
    delete ui;
}

void CPanelMain::EnablePanel()
{
    if (0 == ui->comboBoxDevices->count())
    {
        ui->pushButtonOpen->setEnabled(false);
        ui->pushButtonSaveAll->setEnabled(false);

        return;
    }

    auto index = ui->comboBoxDevices->currentIndex();
    auto helperCamera = m_helperCameras->at(index).get();

    auto enabled = (nullptr != helperCamera) ? TRUE : FALSE;

    ui->pushButtonOpen->setEnabled(true);
    ui->pushButtonSaveAll->setEnabled(enabled);
}

void CPanelMain::UpdateValue()
{
    auto index = ui->comboBoxDevices->currentIndex();
    auto helperCamera = m_helperCameras->at(index).get();

    if (nullptr == helperCamera || !helperCamera->IsOpened())
    {
        ui->pushButtonOpen->setText("Open");
    }
    else
    {
        ui->pushButtonOpen->setText("Close");
    }
}

void CPanelMain::EnumerateCameras()
{
    if (nullptr == m_helperCameras)
    {
        return;
    }

    ui->comboBoxDevices->clear();
    m_helperCameras->clear();

    auto count = CHelperCamera::GetNumberCameras();

    // Get cmaera name string insert combobox
    for (int i = 0; i < count; ++i)
    {
        std::string name;
        CHelperCamera::GetInfoEx(i, TUIDI_CAMERA_MODEL, name);

        ui->comboBoxDevices->blockSignals(true);
        ui->comboBoxDevices->addItem(QString::fromStdString(name));
        ui->comboBoxDevices->blockSignals(false);

        m_helperCameras->emplace_back(nullptr);
    }

    ui->comboBoxDevices->setCurrentIndex(0);

    EnablePanel();
}

void CPanelMain::on_pushButtonOpen_clicked()
{
    if (0 == ui->comboBoxDevices->count())
    {
        return;
    }

    int index = ui->comboBoxDevices->currentIndex();
    auto camera = m_helperCameras->at(index).get();

    if (nullptr != camera)
    {
        // Close the camera by selected index
        emit CameraClose(index);
        UpdateValue();

        return;
    }

    auto helperCamera = std::make_unique<CHelperCamera>();
    if (helperCamera->OpenByIndex(index))
    {
        m_helperCameras->at(index) = std::move(helperCamera);

        UpdateValue();
        emit CameraOpen(index);

        return;
    }

    QMessageBox::warning(this, "Warning", "Open camera failed!");
}

void CPanelMain::on_pushButtonSaveAll_clicked()
{
    emit SaveAll();
}

void CPanelMain::on_comboBoxDevices_currentIndexChanged(int index)
{
    EnablePanel();
    UpdateValue();
}
