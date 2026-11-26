#include "PanelInformation.h"
#include "ui_PanelInformation.h"
#include <QMessageBox>

CPanelInformation::CPanelInformation(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelInformation)
{
    ui->setupUi(this);
}

CPanelInformation::~CPanelInformation()
{
    delete ui;
}

void CPanelInformation::EnablePanel()
{
    BOOL enabled = (0 == ui->comboBoxDevices->count() || nullptr == m_helperCamera) ? FALSE : TRUE;

    ui->pushButtonOpen->setEnabled(enabled);

    auto index = ui->comboBoxDevices->currentIndex();
    enabled = m_helperCamera->IsOpened() ? TRUE : FALSE;

    ui->labelFvName->setEnabled(enabled);
    ui->labelSnName->setEnabled(enabled);
    ui->labelFvValue->setEnabled(enabled);
    ui->labelSnValue->setEnabled(enabled);
    ui->labelUsbName->setEnabled(enabled);
    ui->labelUsbValue->setEnabled(enabled);
}

void CPanelInformation::UpdateValues()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (!m_helperCamera->IsOpened())
    {
        ui->labelSnValue->setText("");
        ui->labelFvValue->setText("");
        ui->labelUsbValue->setText("");

        return;
    }

    // Get the serial number
    std::string value;
    m_helperCamera->ReadSN(value);
    ui->labelSnValue->setText(QString::fromStdString(value));

    // Get the camera firmware version
    m_helperCamera->GetInfo(TUIDI_VERSION_FRMW, value);

    ui->labelFvValue->setText(QString::fromStdString(value));

    // Get the camera interface type
    std::string type;
    m_helperCamera->GetInterfaceType(type, value);
    ui->labelUsbName->setText(QString::fromStdString(type));
    ui->labelUsbValue->setText(QString::fromStdString(value));
}

void CPanelInformation::EnumerateCameras()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    ui->comboBoxDevices->clear();

    auto count = m_helperCamera->GetNumberCameras();

    // Get cmaera name string insert combobox
    for (int i = 0; i < count; ++i)
    {
        std::string name;
        m_helperCamera->GetInfoEx(i, TUIDI_CAMERA_MODEL, name);

        ui->comboBoxDevices->addItem(QString::fromStdString(name));
    }

    ui->comboBoxDevices->setCurrentIndex(0);

    EnablePanel();
}

void CPanelInformation::on_pushButtonOpen_clicked()
{
    if (0 == ui->comboBoxDevices->count() || nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsOpened())
    {
        // Close the camera by selected index
        m_helperCamera->Close();
        ui->comboBoxDevices->setEnabled(true);
        ui->pushButtonOpen->setText("Open");
        EnablePanel();
        UpdateValues();

        emit SignalCameraStatus(false);

        return;
    }

    // Open the camera by selected index
    auto index = ui->comboBoxDevices->currentIndex();
    if (m_helperCamera->OpenByIndex(index))
    {
        ui->comboBoxDevices->setEnabled(false);
        ui->pushButtonOpen->setText("Close");
        EnablePanel();
        UpdateValues();

        emit SignalCameraStatus(true);

        return;
    }

    QMessageBox::warning(this, "Warning", "Open camera failed!");
}


