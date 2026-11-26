#include "imageinfomanager.h"
#include <QStandardPaths>
#include "camerainterfacemanager.h"

bool ImageInfoManager::mousePositionVisibleFlag = true;
bool ImageInfoManager::rgbValueVisibleFlag = true;
bool ImageInfoManager::imageSizeVisibleFlag = true;
bool ImageInfoManager::zoomPercentageVisibleFlag = true;

ImageInfoManager::ImageInfoManager()
{
    mousePositionX = 0;
    mousePositionY = 0;
    red = 0;
    green = 0;
    blue = 0;
    isColorCam = false;
}

void ImageInfoManager::SetMousePositionVisible(bool visible)
{
    mousePositionVisibleFlag = visible;
}

void ImageInfoManager::SetRGBValueVisible(bool visible)
{
    rgbValueVisibleFlag = visible;
}

void ImageInfoManager::SetImageSizeVisible(bool visible)
{
    imageSizeVisibleFlag = visible;
}

void ImageInfoManager::SetZoomPercentageVisible(bool visible)
{
    zoomPercentageVisibleFlag = visible;
}

void ImageInfoManager::GetPixelRGBValue(const TUCAM_FRAME &frame, int x, int y, int &red, int &green, int &blue)
{
    if (x < 0)
    {
        x = 0;
    }
    if (x >= frame.usWidth)
    {
        x = frame.usWidth - 1;
    }

    if (y < 0)
    {
        y = 0;
    }
    if (y >= frame.usHeight)
    {
        y = frame.usHeight - 1;
    }
    ///y = frame.usHeight -1 - y;
    int offset = y * frame.usWidth * frame.ucElemBytes * frame.ucChannels + x * frame.ucElemBytes * frame.ucChannels;

    if (1 == frame.ucChannels)
    {
        if (1 == frame.ucElemBytes)
        {
            UCHAR *data = frame.pBuffer + frame.usHeader + offset;
            red = *data;
        }
        else
        {
            USHORT *data = (USHORT *)(frame.pBuffer + frame.usHeader + offset);
            red = *data;
        }
    }
    else
    {
        if (1 == frame.ucElemBytes)
        {
            UCHAR *data = frame.pBuffer + frame.usHeader + offset;
            red = *(data + 2);
            green = *(data + 1);
            blue = *(data);
        }
        else
        {
            USHORT *data = (USHORT *)(frame.pBuffer + frame.usHeader + offset);
            red = *(data + 2);
            green = *(data + 1);
            blue = *(data);
        }
    }
}

bool ImageInfoManager::GetIsColorCamera()
{
    isColorCam = CameraInterfaceManager::GetInstance()->IsColorCamera();
    return  isColorCam;
}

void ImageInfoManager::CalculateImageInfo(const TUCAM_FRAME &frame)
{
    if (rgbValueVisibleFlag)
    {
        GetPixelRGBValue(frame, mousePositionX, mousePositionY, red, green, blue);
    }
}

void ImageInfoManager::SetMousePosition(int x, int y)
{
    mousePositionX = x;
    mousePositionY = y;
}

void ImageInfoManager::GetPixelRGBValue(int &red, int &green, int &blue)
{
    red = this->red;
    green = this->green;
    blue = this->blue;
}
