// FrameDraw.cpp : implementation file
//

#include "stdafx.h"
#include "afxdialogex.h"

#include "PanelDraw.h"
#include "ImageProcessingAdjustment.h"

// CPanelDraw dialog

IMPLEMENT_DYNAMIC(CPanelDraw, CDialogEx)

CPanelDraw::CPanelDraw(CWnd* pParent /*=NULL*/)
    : CDialogEx(IDD_PANEL_DRAW, pParent)
    , m_helperCamera(nullptr)
    , m_helperDraw(nullptr)
{

}

CPanelDraw::~CPanelDraw()
{
    m_helperDraw = nullptr;
}

void CPanelDraw::UpdateDrawingParameter()
{
    if (nullptr == m_helperDraw)
    {
        return;
    }

    // Set drawing rect
    CRect viewRect;
    GetDlgItem(IDC_FRAME)->GetWindowRect(&viewRect);

    DrawRect drawRect;
    drawRect.offsetX = 0;
    drawRect.offsetY = 0;
    drawRect.width = (int)viewRect.Width();
    drawRect.height = (int)viewRect.Height();
    m_helperDraw->SetDrawWindowRect(drawRect);
}

void CPanelDraw::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperDraw = std::make_unique<CHelperDraw>(GetDlgItem(IDC_FRAME)->GetSafeHwnd(), opCam);
        m_helperDraw->InitDrawParameter(2048, 2048);
        UpdateDrawingParameter();

        helper->SetHelperDrawPointer(m_helperDraw.get());
    }

    m_helperCamera = helper;
}

void CPanelDraw::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CPanelDraw, CDialogEx)
    ON_WM_SIZE()
END_MESSAGE_MAP()


// CFrameDraw message handlers

void CPanelDraw::OnSize(UINT nType, int cx, int cy)
{
    CDialogEx::OnSize(nType, cx, cy);

    auto frawWnd = GetDlgItem(IDC_FRAME);
    if (nullptr == frawWnd)
    {
        return;
    }

    int border1 = 2;
    int border2 = (border1 << 1);

    DrawRect rect;
    rect.offsetX = 0;
    rect.offsetY = 0;
    rect.width = cx - border2;
    rect.height = cy - border2;

    // Resize drawing area
    frawWnd->MoveWindow(border1, border1, rect.width, rect.height);

    if (nullptr == m_helperDraw)
    {
        return;
    }

    m_helperDraw->SetDrawWindowRect(rect);
}
