#include "PanelControl.h"
#include "ui_PanelControl.h"
#include <QMessageBox>

CPanelControl::CPanelControl(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelControl)
{
    ui->setupUi(this);
}

CPanelControl::~CPanelControl()
{
    delete ui;
}

void CPanelControl::SetHelperCameraPointer(CHelperCamera *helper)
{
    m_helperCamera = helper;
}

void CPanelControl::SlotOpenCamera(bool isOpen)
{
    ui->pushButtonLive->setEnabled(isOpen);
}

void CPanelControl::on_pushButtonLive_clicked()
{
}
