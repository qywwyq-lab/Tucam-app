#ifndef IMAGEINFOMANAGER_H
#define IMAGEINFOMANAGER_H

#include "TUDefine.h"

class ImageInfoManager
{

public:
    ImageInfoManager();

    static bool IsMousePositionVisible() { return mousePositionVisibleFlag; }
    static void SetMousePositionVisible(bool visible);
    static bool IsRGBValueVisible() { return rgbValueVisibleFlag; }
    static void SetRGBValueVisible(bool visible);
    static bool IsImageSizeVisible() { return imageSizeVisibleFlag; }
    static void SetImageSizeVisible(bool visible);
    static bool IsZoomPercentageVisible() { return zoomPercentageVisibleFlag; }
    static void SetZoomPercentageVisible(bool visible);

    bool GetIsColorCamera();
    bool IsColorCamera() {return isColorCam; }

    void CalculateImageInfo(const TUCAM_FRAME &frame);
    void SetMousePosition(int x, int y);
    void GetPixelRGBValue(int &red, int &green, int &blue);

private:

    void GetPixelRGBValue(const TUCAM_FRAME &frame, int x, int y, int &red, int &green, int &blue);

    static bool mousePositionVisibleFlag;
    static bool rgbValueVisibleFlag;
    static bool imageSizeVisibleFlag;
    static bool zoomPercentageVisibleFlag;

    int mousePositionX;
    int mousePositionY;

    int red;
    int green;
    int blue;

    bool isColorCam;
};

#endif // IMAGEINFOMANAGER_H
