#include "stdafx.h"
#include "HelperDraw.h"

#pragma comment(lib, "vfw32.lib")

CHelperDraw::CHelperDraw(HWND hDraw, const TUCAM_OPEN &opCam)
    : m_hWnd(hDraw)
    , m_opCam(opCam)
    , m_hDC(nullptr)
    , m_hDIB(nullptr)
    , m_enabledDrawing(true)
{

}

CHelperDraw::~CHelperDraw()
{
    DestroyResources();
    UninitDrawParameter();
}

bool CHelperDraw::InitDrawParameter(const int &width /*= 2048*/, const int &height /*= 2048*/, const int &channels /*= 1*/)
{
    if (nullptr == m_hWnd || nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    m_itDraw.hWnd = m_hWnd;
    m_itDraw.nWidth = width;
    m_itDraw.nHeight = height;
    m_itDraw.ucChannels = channels;

    auto ret = TUCAM_Draw_Init(m_opCam.hIdxTUCam, m_itDraw);

    return (TUCAMRET_SUCCESS == ret) ? true : false;
}

void CHelperDraw::UninitDrawParameter()
{
    if (nullptr != m_opCam.hIdxTUCam)
    {
        TUCAM_Draw_Uninit(m_opCam.hIdxTUCam);
    }    
}

void CHelperDraw::DrawingFrame(TUCAM_FRAME &frame)
{
    if (!m_enabledDrawing)
    {
        return;
    }

    m_drawing.pFrame = &frame;

    DrawRect rect;
    GetDrawRect(rect, frame.usWidth, frame.usHeight);

    m_drawing.nDstX = rect.offsetX;
    m_drawing.nDstY = rect.offsetY;
    m_drawing.nDstWidth = rect.width;
    m_drawing.nDstHeight = rect.height;

    m_drawing.nSrcX = 0;
    m_drawing.nSrcY = 0;
    m_drawing.nSrcWidth = frame.usWidth;
    m_drawing.nSrcHeight = frame.usHeight;

    TUCAM_Draw_Frame(m_opCam.hIdxTUCam, &m_drawing);
}

void CHelperDraw::GetDrawRect(DrawRect &rect, const int &width, const int &height)
{
    float scaleX = m_winRect.width * 1.0f / width;
    float scaleY = m_winRect.height * 1.0f / height;

    float scale = scaleX > scaleY ? scaleY : scaleX;
    scale = (float)((int)(scale * 100) / 100.0f);

    if (scale < 1)
    {
        rect.width = (int)(scale * width);
        rect.height = (int)(scale * height);
    }
    else
    {
        rect.width = width;
        rect.height = height;
    }

    rect.width = max(4, (rect.width >> 2) << 2);
    rect.height = max(4, (rect.height >> 2) << 2);

    rect.offsetX = (m_winRect.width - rect.width) >> 1;
    rect.offsetY = (m_winRect.height - rect.height) >> 1;
}

bool CHelperDraw::CreateResources(HWND hDraw)
{
    m_hWnd = hDraw;
    m_hDC = ::GetDC(m_hWnd);
    m_hDIB = ::DrawDibOpen();

    if (nullptr == m_hWnd || nullptr == m_hDC || nullptr == m_hDIB)
    {
        DestroyResources();

        return false;
    }

    int size = sizeof(BITMAPINFOHEADER);

    memset(&m_bmpInfo, 0, size);
    m_bmpInfo.biSize = size;
    m_bmpInfo.biPlanes = 1;
    m_bmpInfo.biBitCount = 24;
    m_bmpInfo.biCompression = BI_RGB;

    return true;
}

void CHelperDraw::DestroyResources()
{
    if (nullptr != m_hDIB)
    {
        ::DrawDibClose(m_hDIB);
        m_hDIB = nullptr;
    }

    if (nullptr != m_hDC && nullptr != m_hWnd)
    {
        ::ReleaseDC(m_hWnd, m_hDC);
        m_hDC = nullptr;
    }

    m_hWnd = nullptr;
}
