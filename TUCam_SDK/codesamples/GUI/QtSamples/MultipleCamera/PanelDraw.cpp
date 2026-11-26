#include "PanelDraw.h"
#include "ui_PanelDraw.h"
#include <QMessageBox>

CPanelDraw::CPanelDraw(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CPanelDraw)
{
    ui->setupUi(this);
}

CPanelDraw::~CPanelDraw()
{
    delete ui;
}

void CPanelDraw::SetHelperCameraPointer(CHelperCamera *helper)
{
    m_helperCamera = helper;
}

void CPanelDraw::SlotOpenCamera(bool isOpen)
{
    if (isOpen)
    {
        if (m_helperDraw == nullptr)
        {
            m_helperDraw = new CHelperDraw((HWND)this->winId(), m_helperCamera->GetHandleParameter());
            m_helperDraw->InitDrawParameter(2048, 2048);

            DrawRect drawRect;
            drawRect.offsetX = 0;
            drawRect.offsetY = 0;
            drawRect.width = this->width();
            drawRect.height = this->height();
            m_helperDraw->SetDrawWindowRect(drawRect);
            m_helperCamera->SetHelperDrawPointer(m_helperDraw);
        }
    }
    else
    {
        if (m_helperDraw != nullptr)
        {
            m_helperDraw->UninitDrawParameter();
            delete m_helperDraw;
            m_helperDraw = nullptr;
        }
    }
}
