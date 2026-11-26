#pragma once

#include <vfw.h>
#include <memory>

// Import camera api defined header file
#include "../sdk/inc/TUCamApi.h"

struct DrawRect
{
    int offsetX;    // the top left corner is the origin of the coordinates, the horizontal offset position
    int offsetY;    // the top left corner is the origin of the coordinates, the vertical offset position
    int width;      // the width of drawing rect
    int height;     // the height of drawing rect
};

class CHelperDraw
{
public:
    CHelperDraw(HWND hDraw, const TUCAM_OPEN &opCam);
    ~CHelperDraw();

    bool InitDrawParameter(const int &width = 2048, const int &height = 2048, const int &channels = 1);
    void UninitDrawParameter();

    void DrawingFrame(TUCAM_FRAME &frame);

    inline bool IsEnabledDrawing() { return m_enabledDrawing; }
    inline void SetDrawWindowRect(const DrawRect &rect) { m_winRect = rect; }
    inline void SetEnabledDrawing(bool enabled) { m_enabledDrawing = enabled; }

protected:

    void GetDrawRect(DrawRect &rect, const int &width, const int &height);

    bool CreateResources(HWND hDraw);
    void DestroyResources();

    HDC	m_hDC;                  // draw bitmap DC handle
    HWND m_hWnd;                // draw window handle
    HDRAWDIB m_hDIB;            // draw bitmap DIB handle 
    TUCAM_OPEN m_opCam;         // the opened camera handle parameter
    TUCAM_DRAW m_drawing;       // the drawing parameter 
    TUCAM_DRAW_INIT m_itDraw;   // draw initialization parameters
    BITMAPINFOHEADER m_bmpInfo; // bitmap header information

    bool m_enabledDrawing;      // whether is enabled drawing
    DrawRect m_winRect;         // the rect of drawing area
};

using HelperDrawPtr = std::unique_ptr<CHelperDraw>;
