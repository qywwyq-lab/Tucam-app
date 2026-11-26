/*
 * Note: Before getting started, Tucsen recommends reading the "Programmer's Guide" topic
 * in the C/C++ API documentation.
 *   
 * This class simply encapsulates some API interfaces for reference only.You can also directly 
 * call the camera interface to access the camera.
*/
#pragma once

// Import camera api defined header file
#include "../sdk/inc/TUCamApi.h"

#include "HelperFps.h"
#include "HelperDraw.h"
#include "HelperImageSave.h"

#include <thread>
#include <string>
#include <vector>
#include <memory>

using HDTUCAMS = std::vector<HDTUCAM>;
using ThreadPtr = std::unique_ptr<std::thread>;

class CHelperCamera
{
public:
    CHelperCamera();
    ~CHelperCamera();

    static void UninitApi();
    static int GetNumberCameras() { return (int)s_handles.size(); }
    static int InitApi(const char *path, const int &timeout = 1000);
    static void GetInfoEx(const int &index, const int &infoId, std::string &info);

    void Close();
    bool IsOpened();
    bool OpenByIndex(const int &index = 0, bool usedStreamSave = false);

    void ReadSN(std::string &value);
    void GetInfo(const int &infoId, std::string &info);
    void GetInterfaceType(std::string &type, std::string &model);

    int GetInfoValue(const int &infoId);

    int GetCapaValue(const int &capaId);
    bool SetCapaValue(const int &capaId, const int &value);
    bool GetCapaDefaultValue(const int &capaId, int &value);
    bool GetCapaRange(const int &capaId, int &minValue, int &maxValue, int &step);
    bool GetCapaValueText(const int &capaId, std::string &text, const int &index = 0);

    double GetPropValue(const int &propId, const int &channel = 0);
    bool SetPropValue(const int &propId, const double &value, const int &channel = 0);
    bool GetPropDefaultValue(const int &capaId, double &value, const int &channel = 0);
    bool GetPropRange(const int &propId, double &minValue, double &maxValue, double &step, const int &channel = 0);
    bool GetPropValueText(const int &propId, std::string &text, const int &index = 0, const int &channel = 0);

    int GetColorTemperatureByChannelGain(const int &red, const int &green, const int &blue);

    void GetROI(TUCAM_ROI_ATTR &roiAttr);
    void SetROI(const TUCAM_ROI_ATTR &roiAttr);

    void GetTrigger(TUCAM_TRIGGER_ATTR &trigIn);
    void SetTrigger(const TUCAM_TRIGGER_ATTR trigIn);

    void StopCapturing();
    bool StartCapturing();

    bool GetCallbackRawData(PTUCAM_RAWIMG_HEADER pFrame);
    void RegisterCallbackRawData(BUFFER_CALLBACK cbBuffer, void *contex);

    int GetFrameWidth();
    int GetFrameHeight();
    int GetFrameElemBytes();
    int GetFrameChannels();
    int GetFrameBytes();

    inline bool IsCapturing() { return m_isCapturing; }
    inline TUCAM_OPEN GetHandleParameter() { return m_opCam; }
    inline double GetDrawingFrameRate() { return m_helperFps.GetFps(); }
    inline void SetHelperDrawPointer(CHelperDraw *helperDraw) { m_helperDraw = helperDraw; }
    inline void SetHelperSavePointer(CHelperImageSave *helperSave) { m_helperSave = helperSave; }

public:

    static void __cdecl runWatting(void *param);

    static bool s_initialized;  // has it been initialized
    static HDTUCAMS s_handles;  // the camera handle list
    static TUCAM_INIT s_itApi;  // initialized camera api object

protected:  

    void SaveImage(TUCAM_FRAME &frame);
   
    TUCAM_OPEN m_opCam;     // the opened camera handle parameter
    TUCAM_FRAME m_frame;    // the camera frame data object

    bool m_isCapturing;     // is waitting for frame data
    ThreadPtr m_threadWait; // the wait for frame thread pointer

    CHelperFps m_helperFps; // the fps helper object

    CHelperDraw *m_helperDraw;      // the draw helper object pointer
    CHelperImageSave *m_helperSave; // the image save helper object pointer
};

using HelperCameraPtr = std::unique_ptr<CHelperCamera>;
using HelperCameraPtrs = std::vector<HelperCameraPtr>;

