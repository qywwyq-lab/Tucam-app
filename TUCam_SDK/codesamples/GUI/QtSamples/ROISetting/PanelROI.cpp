#include "PanelROI.h"
#include "ui_PanelROI.h"
#include <QMessageBox>
#include <QRegExpValidator>
#include <QRegExp>

CPanelROI::CPanelROI(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelROI),
    m_startX(0),
    m_startY(0),
    m_width(100),
    m_height(100)
{
    ui->setupUi(this);
    ui->lineEditStartX->setValidator(new QRegExpValidator(QRegExp("[0-9]+$")));
    ui->lineEditStartY->setValidator(new QRegExpValidator(QRegExp("[0-9]+$")));
    ui->lineEditWidth->setValidator(new QRegExpValidator(QRegExp("[0-9]+$")));
    ui->lineEditHeight->setValidator(new QRegExpValidator(QRegExp("[0-9]+$")));

    m_lastROI.bEnable = false;
    m_lastROI.nWidth = m_width;
    m_lastROI.nHeight = m_height;
    m_lastROI.nHOffset = m_startX;
    m_lastROI.nVOffset = m_startY;
}

CPanelROI::~CPanelROI()
{
    delete ui;
}

void CPanelROI::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        ui->pushButtonLive->setText("Stop");
    }
    else
    {
        ui->pushButtonLive->setText("Live");
    }

    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);

    if (roiAttr.bEnable)
    {
        m_width = roiAttr.nWidth;
        m_height = roiAttr.nHeight;
        m_startX = roiAttr.nHOffset;
        m_startY = roiAttr.nVOffset;

        ui->pushButtonSetFull->setText("Set Full");
    }
    else
    {
        m_width = m_lastROI.nWidth;
        m_height = m_lastROI.nHeight;
        m_startX = m_lastROI.nHOffset;
        m_startY = m_lastROI.nVOffset;

        ui->pushButtonSetFull->setText("Set ROI");
    }

    UpdateData(FALSE);
}

void CPanelROI::EnablePanelROI(bool isROI /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : !isROI;

    ui->lineEditWidth->setEnabled(enabled);
    ui->lineEditHeight->setEnabled(enabled);
    ui->lineEditStartX->setEnabled(enabled);
    ui->lineEditStartY->setEnabled(enabled);
}

void CPanelROI::EnablePanel(bool forceEnabled /*= FALSE*/, bool forced /*= FALSE*/)
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    enabled = forced ? forceEnabled : enabled;

    ui->pushButtonLive->setEnabled(enabled);
    ui->pushButtonSetFull->setEnabled(enabled);

    ui->lineEditWidth->setEnabled(enabled);
    ui->lineEditHeight->setEnabled(enabled);
    ui->lineEditStartX->setEnabled(enabled);
    ui->lineEditStartY->setEnabled(enabled);
}

void CPanelROI::on_pushButtonLive_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    EnablePanel(FALSE, TRUE);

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

    UpdateValue();
    EnablePanel(TRUE, TRUE);

    // Get current roi attribute
    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);
    EnablePanelROI(roiAttr.bEnable);
}

void CPanelROI::on_pushButtonSetFull_clicked()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    EnablePanel(FALSE, TRUE);

    bool isLiving = m_helperCamera->IsCapturing();

    if (isLiving)
    {
        m_helperCamera->StopCapturing();
        emit SignalStartLive(false);
    }

    TUCAM_ROI_ATTR roiAttr;
    m_helperCamera->GetROI(roiAttr);

    if (roiAttr.bEnable)
    {
        roiAttr.bEnable = FALSE;
        m_helperCamera->SetROI(roiAttr);
    }
    else
    {
        UpdateData();
        roiAttr.bEnable = TRUE;
        roiAttr.nWidth = m_width;
        roiAttr.nHeight = m_height;
        roiAttr.nHOffset = m_startX;
        roiAttr.nVOffset = m_startY;

        m_helperCamera->SetROI(roiAttr);
        m_helperCamera->GetROI(m_lastROI);
    }

    if (isLiving)
    {
        m_helperCamera->StartCapturing();
        emit SignalStartLive(true);
    }

    UpdateValue();
    EnablePanel(TRUE, TRUE);
    EnablePanelROI(roiAttr.bEnable);
}

void CPanelROI::UpdateData(bool bSaveAndValidate)
{
    if (bSaveAndValidate)
    {
        m_startX = ui->lineEditStartX->text().toUInt();
        m_startY = ui->lineEditStartY->text().toUInt();
        m_width  = ui->lineEditWidth->text().toUInt();
        m_height = ui->lineEditHeight->text().toUInt();
    }
    else
    {
        ui->lineEditStartX->setText(QString::number(m_startX));
        ui->lineEditStartY->setText(QString::number(m_startY));
        ui->lineEditWidth->setText(QString::number(m_width));
        ui->lineEditHeight->setText(QString::number(m_height));
    }
}
