#include "PanelSave.h"
#include "ui_PanelSave.h"

#include <QDir>
#include <QFileDialog>

CPanelSave::CPanelSave(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelSave),
    m_helperCamera(nullptr),
    m_helperSave(nullptr)
{
    ui->setupUi(this);
}

CPanelSave::~CPanelSave()
{
    delete ui;
}

void CPanelSave::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    ui->pushButtonLive->setEnabled(enabled);


    enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    ui->pushButtonSave->setEnabled(enabled);

    ui->lineEditPath->setEnabled(enabled);
    ui->labelPath->setEnabled(enabled);
    ui->pushButtonBrowse->setEnabled(enabled);


    ui->lineEditName->setEnabled(enabled);
    ui->labelName->setEnabled(enabled);

    ui->spinBoxFrames->setEnabled(enabled);
    ui->labelFrames->setEnabled(enabled);
}

void CPanelSave::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    if (nullptr == m_helperSave)
    {
        return;
    }

    m_frames = m_helperSave->GetFrames();

    m_name = m_helperSave->GetName();

    m_path = m_helperSave->GetPath();

    UpdateData(false);
}

void CPanelSave::UpdateParameterRange()
{
}

void CPanelSave::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperImageSave>(opCam);
        helper->SetHelperSavePointer(m_helperSave.get());
        connect(m_helperSave.get(), &CHelperImageSave::SaveStop, this, &CPanelSave::on_message_saveStop);
    }

    m_helperCamera = helper;
}

void CPanelSave::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    QString text = m_helperCamera->IsCapturing() ? "Stop" : "Live";
    ui->pushButtonLive->setText(text);
}

void CPanelSave::SetImageSavePath(const std::string &dir)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    m_helperSave->SetPath(dir);
}

void CPanelSave::SetImageSaveName(const std::string &name)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    m_helperSave->SetName(name);
}

void CPanelSave::SetImageSaveFrames(const int &frames)
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->SetFrames(frames);
    }
}

void CPanelSave::UpdateData(bool bSaveAndValidate)
{
    if (bSaveAndValidate)
    {
        m_path = ui->lineEditPath->text().toStdString();
        m_name = ui->lineEditName->text().toStdString();
        m_frames = ui->spinBoxFrames->value();
    }
    else
    {
        ui->lineEditPath->setText(QString::fromStdString(m_path));
        ui->lineEditName->setText(QString::fromStdString(m_name));
        ui->spinBoxFrames->setValue(m_frames);
    }
}

void CPanelSave::on_pushButtonLive_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        emit SignalStartLive(false);
    }
    else
    {
        m_helperCamera->StartCapturing();
        emit SignalStartLive(true);
    }

    UpdateLiveButtonText();
}

void CPanelSave::on_pushButtonSave_clicked()
{
    if (nullptr == m_helperSave || m_helperSave->IsSaving())
    {
        return;
    }

    UpdateData();
    SetImageSaveName(m_name);
    SetImageSaveFrames(m_frames);

    QString filePath(QString::fromStdString(m_helperSave->GetPath()));

    // Whether the folder exists, create if it does not exist
    QDir dir(filePath);
    if (!dir.exists())
    {
        dir.mkpath(filePath);
    }

    m_helperSave->StartSaving();
    EnablePanel();
}

void CPanelSave::on_pushButtonBrowse_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(
                nullptr,
                "Select a directory",
                QString(),
                QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks );

    if (!dir.isEmpty())
    {
        ui->lineEditPath->setText(dir);

        SetImageSavePath(dir.toStdString()); // Replace with your actual function
    }
}

void CPanelSave::on_spinBoxFrames_valueChanged(int value)
{
    m_frames = value;
    SetImageSaveFrames(m_frames);
}

void CPanelSave::on_message_saveStop()
{
    EnablePanel();
}
