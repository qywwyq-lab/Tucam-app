/*
 * Note: Before getting started, Tucsen recommends reading the "Programmer's Guide" topic
 * in the C/C++ API documentation.
 *   
 * This class simply encapsulates some API interfaces for reference only.You can also directly 
 * call the camera interface to access the camera.
*/
#include "stdafx.h"
#include "HelperCamera.h"

// Import camera dynamic library
#ifndef _WIN64
#pragma comment(lib, "../sdk/lib/x86/TUCam.lib")
#else
#pragma comment(lib, "../sdk/lib/x64/TUCam.lib")
#endif

bool CHelperCamera::s_initialized = false;
TUCAM_INIT CHelperCamera::s_itApi;  
HDTUCAMS CHelperCamera::s_handles;

CHelperCamera::CHelperCamera()
    : m_isCapturing(false)
    , m_threadWait(nullptr)
    , m_helperDraw(nullptr)
    , m_helperSave(nullptr)
{
    m_opCam.uiIdxOpen = 0;
    m_opCam.hIdxTUCam = nullptr;
}


CHelperCamera::~CHelperCamera()
{
}

void CHelperCamera::UninitApi()
{
    if (s_initialized)
    {
        TUCAM_Api_Uninit();
        s_initialized = false;
    }
}

/**
 * The camera interface initialization
 *
 * @param path      Camera parameters save file path. If NULL, it will be saved in the current path of the application program.
 * @param timeout   Waiting time for initialization, unit ms.USB Camera can be set 0, CameraLink Camera can use default values.
 * 
 * @return          Number of connected cameras
 *
 */
int CHelperCamera::InitApi(const char *path, const int &timeout /*= 1000*/)
{
    if (s_initialized)
    {
        return (int)s_itApi.uiCamCount;
    }

    s_itApi.pstrConfigPath = (char *)path;
    s_itApi.uiCamCount = 0;

    if (TUCAMRET_SUCCESS == TUCAM_Api_Init(&s_itApi, timeout))
    {
        // Initialize camera object handle list
        s_handles.clear();
        for (UINT32 i = 0; i < s_itApi.uiCamCount; ++i)
        {
            s_handles.emplace_back(nullptr);
        }

        s_initialized = true;
    }

    return (int)s_itApi.uiCamCount;
}

/**
* Get he camera information by ID without open camera
*
* @param index     The selected camera index number, default value is 0..
*
* @param infoId    TUIDI_VERSION_API、TUIDI_CAMERA_MODEL、TUIDI_DEVICE_ADDRESS
*
* @param info      Returned string value
*
*/
void CHelperCamera::GetInfoEx(const int &index, const int &infoId, std::string &info)
{
    info = "";

    // The camera index number exceeds the number of cameras currently connected
    if (index < 0 || index >= (int)s_itApi.uiCamCount)
    {
        return;
    }

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = infoId;

    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfoEx(index, &valInfo))
    {
        info = valInfo.pText;
    }
}

/**
 * Close the camera
 */
void CHelperCamera::Close()
{
    StopCapturing();

    TUCAM_Dev_Close(m_opCam.hIdxTUCam);
    
    m_opCam.uiIdxOpen = 0;
    m_opCam.hIdxTUCam = nullptr;

    m_helperDraw = nullptr;
    m_helperSave = nullptr;
}

/**
 * Has the camera opened
 *
 * @return ture or false
 *
 */
bool CHelperCamera::IsOpened()
{
    return ((nullptr == m_opCam.hIdxTUCam) ? false : true);
}

/**
 * Open the camera based on the index number of the camera connection
 *
 * @param index             Camera index number, default value is 0.
 * @param usedStreamSave    Use stream save mode to avoid frame loss, default value is false.
 *
 * @return  The opened camera handle parameter
 *
 */
bool CHelperCamera::OpenByIndex(const int &index /*= 0*/, bool usedStreamSave /*= false*/)
{
    // The camera is already opened, unable to open again
    if (nullptr != m_opCam.hIdxTUCam)
    {
        return false;
    }

    // The camera index number exceeds the number of cameras currently connected
    if (index < 0 || index >= (int)s_itApi.uiCamCount)
    {
        return false;
    }

    m_opCam.uiIdxOpen = index;
    auto ret = TUCAM_Dev_Open(&m_opCam);

    return (TUCAMRET_SUCCESS == ret) ? true : false;
}

void CHelperCamera::ReadSN(std::string &value)
{
    value = "";

    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return;
    }

    char sn[TUSN_SIZE] = { 0 };

    TUCAM_REG_RW regRW;
    regRW.nRegType = TUREG_SN;
    regRW.pBuf = &sn[0];
    regRW.nBufSize = TUSN_SIZE;

    if (TUCAMRET_SUCCESS == TUCAM_Reg_Read(m_opCam.hIdxTUCam, regRW))
    {
        value = sn;
    }
}

/**
 * Get he camera information by ID with open camera
 *
 * @param infoId    TUIDI_VERSION_API、TUIDI_VERSION_FRMW、TUIDI_CAMERA_MODEL、TUIDI_DEVICE_ADDRESS
 *
 * @param info      Returned string value
 *
 */
void CHelperCamera::GetInfo(const int &infoId, std::string &info)
{
    info = "";

    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return;
    }

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = infoId;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;

    if (TUCAMRET_SUCCESS != TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        return;
    }  

    if (TUIDI_VERSION_FRMW == valInfo.nID && 0 != valInfo.nValue)
    {
        char value[32] = { 0 };
        sprintf_s(value, "%x", valInfo.nValue);
        info = value;

        return;
    }

    info = (nullptr != valInfo.pText) ? valInfo.pText : "";   
}

/**
  * Get he camera information by ID without open camera
  *
  * @param type     return the camera hardware interface type, USB、CameraLink etc.
  *
  * @param model    return the interface model
  *
  */
void CHelperCamera::GetInterfaceType(std::string &type, std::string &model)
{
    type = "";
    model = "";

    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return;
    }

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = TUIDI_BUS;

    if (TUCAMRET_SUCCESS != TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        return;
    }

    if (0x03 == valInfo.nValue)
    {
        type = "CameraLink";
        model = "FireBird";
        
        return;
    }
    else if (0x04 == valInfo.nValue)
    {
        type = "CameraLink";
        model = "Euresys";

        return;
    }

    type = "USB";
    
    int maskValue = (valInfo.nValue >> 8);
    if (2 == maskValue)
    {
        model = "2.0";
    }
    else if (3 == maskValue)
    {
        model = "3.0";
    }
}

int CHelperCamera::GetInfoValue(const int &infoId)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return 0;
    }

    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = infoId;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;

    if (TUCAMRET_SUCCESS != TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        return 0;
    }

    return valInfo.nValue;
}

int CHelperCamera::GetCapaValue(const int &capaId)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return 0;
    }

    int value = 0;
    TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, capaId, &value);
  
    return value;    
}

bool CHelperCamera::SetCapaValue(const int &capaId, const int &value)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    auto ret = TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, capaId, value);

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetCapaDefaultValue(const int &capaId, int &value)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    TUCAM_CAPA_ATTR attrCapa;
    memset(&attrCapa, 0, sizeof(TUCAM_CAPA_ATTR));
    attrCapa.idCapa = capaId;

    auto ret = TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa);
    value = attrCapa.nValDft;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetCapaRange(const int &capaId, int &minValue, int &maxValue, int &step)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    TUCAM_CAPA_ATTR attrCapa;
    memset(&attrCapa, 0, sizeof(TUCAM_CAPA_ATTR));
    attrCapa.idCapa = capaId;

    auto ret = TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa);
    step = attrCapa.nValStep;
    minValue = attrCapa.nValMin;
    maxValue = attrCapa.nValMax;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetCapaValueText(const int &capaId, std::string &text, const int &index /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    char value[64] = { 0 };
    TUCAM_VALUE_TEXT valText;

    valText.nID = capaId;
    valText.nTextSize = 64;
    valText.dbValue = index;
    valText.pText = &value[0];    
    
    auto ret = TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, &valText);
    text = valText.pText;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

double CHelperCamera::GetPropValue(const int &propId, const int &channel /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return 0.0;
    }

    double value = 0.0;
    TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, propId, &value, channel);

    return value;
}

bool CHelperCamera::SetPropValue(const int &propId, const double &value, const int &channel /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    auto ret = TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, propId, value, channel);

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetPropDefaultValue(const int &propId, double &value, const int &channel /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    TUCAM_PROP_ATTR attrProp;
    memset(&attrProp, 0, sizeof(TUCAM_PROP_ATTR));
    attrProp.idProp = propId;
    attrProp.nIdxChn = channel;

    auto ret = TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp);
    value = attrProp.dbValDft;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetPropRange(const int &propId, double &minValue, double &maxValue, double &step, const int &channel /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    TUCAM_PROP_ATTR attrProp;
    memset(&attrProp, 0, sizeof(TUCAM_PROP_ATTR));
    attrProp.idProp = propId;
    attrProp.nIdxChn = channel;

    auto ret = TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &attrProp);
    step = attrProp.dbValStep;
    minValue = attrProp.dbValMin;
    maxValue = attrProp.dbValMax;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

bool CHelperCamera::GetPropValueText(const int &propId, std::string &text, const int &index /*= 0*/, const int &channel /*= 0*/)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    char value[64] = { 0 };
    TUCAM_VALUE_TEXT valText;

    valText.nID = propId;
    valText.nTextSize = 64;
    valText.dbValue = index;
    valText.pText = &value[0];

    auto ret = TUCAM_Prop_GetValueText(m_opCam.hIdxTUCam, &valText);
    text = valText.pText;

    return (TUCAMRET_SUCCESS == ret ? true : false);
}

int CHelperCamera::GetColorTemperatureByChannelGain(const int &red, const int &green, const int &blue)
{
    // The camera not opened, please open the camera first
    if (nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    UINT32 value = 0;
    if (TUCAMRET_SUCCESS == TUCAM_Index_GetColorTemperature(m_opCam.hIdxTUCam, red, green, blue, &value))
    {
        return (int)value;
    }

    return -1;
}

void CHelperCamera::GetROI(TUCAM_ROI_ATTR &roiAttr)
{
    TUCAM_Cap_GetROI(m_opCam.hIdxTUCam, &roiAttr);
}

void CHelperCamera::SetROI(const TUCAM_ROI_ATTR &roiAttr)
{
    TUCAM_Cap_SetROI(m_opCam.hIdxTUCam, roiAttr);
}

void CHelperCamera::GetTrigger(TUCAM_TRIGGER_ATTR &trigIn)
{
    TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, &trigIn);
}

void CHelperCamera::SetTrigger(const TUCAM_TRIGGER_ATTR trigIn)
{
    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, trigIn);
}

void CHelperCamera::StopCapturing()
{
    if (nullptr == m_threadWait || nullptr == m_opCam.hIdxTUCam || !m_isCapturing)
    {
        return;
    }

    // 1.Quit the capturing thread
    m_isCapturing = false;
    TUCAM_Buf_AbortWait(m_opCam.hIdxTUCam);

    m_threadWait->join();
    m_threadWait = nullptr;

    // 2.Stop the capture   
    TUCAM_Cap_Stop(m_opCam.hIdxTUCam);   

    // 3.Release the memory resources after stop the capture
    TUCAM_Buf_Release(m_opCam.hIdxTUCam);
}

bool CHelperCamera::StartCapturing()
{
    if (nullptr != m_threadWait || nullptr == m_opCam.hIdxTUCam)
    {
        return false;
    }

    // 1.Alloc buffer before start the capture
    m_frame.uiRsdSize = 1;
    m_frame.ucFormatGet = TUFRM_FMT_USUAl;
    if (TUCAMRET_SUCCESS != TUCAM_Buf_Alloc(m_opCam.hIdxTUCam, &m_frame))
    {
        return false;
    }

    // 2.Get current trigger mode
    TUCAM_TRIGGER_ATTR triAttr;
    if (TUCAMRET_SUCCESS != TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, &triAttr))
    {
        triAttr.nTgrMode = TUCCM_SEQUENCE;
    }

    // 3.Start capture by sequence mode
    if (TUCAMRET_SUCCESS != TUCAM_Cap_Start(m_opCam.hIdxTUCam, triAttr.nTgrMode))
    {
        TUCAM_Buf_Release(m_opCam.hIdxTUCam);
        return false;
    }    

    // 4.Start capturing thread
    m_isCapturing = true;
    m_helperFps.Reset();
    m_threadWait = std::make_unique<std::thread>(runWatting, this);

    return true;
}

bool CHelperCamera::GetCallbackRawData(PTUCAM_RAWIMG_HEADER pFrame)
{
    auto ret = TUCAM_Buf_GetData(m_opCam.hIdxTUCam, pFrame);

    return (TUCAMRET_SUCCESS == ret) ? true : false;
}

void CHelperCamera::RegisterCallbackRawData(BUFFER_CALLBACK cbBuffer, void *contex)
{
    TUCAM_Buf_DataCallBack(m_opCam.hIdxTUCam, cbBuffer, contex);
}

int CHelperCamera::GetFrameWidth()
{
    if (IsCapturing())
    {
        return m_frame.usWidth;
    }

    int width = GetInfoValue(TUIDI_CURRENT_WIDTH);

    TUCAM_ROI_ATTR roiAttr;
    GetROI(roiAttr);

    return roiAttr.bEnable ? roiAttr.nWidth : width;
}

int CHelperCamera::GetFrameHeight()
{
    if (IsCapturing())
    {
        return m_frame.usHeight;
    }

    int height = GetInfoValue(TUIDI_CURRENT_HEIGHT);

    TUCAM_ROI_ATTR roiAttr;
    GetROI(roiAttr);

    return roiAttr.bEnable ? roiAttr.nHeight : height;
}

int CHelperCamera::GetFrameElemBytes()
{
    if (IsCapturing())
    {
        return m_frame.ucElemBytes;
    }

    // Get the current depth
    int depth = 0;
    int elemByte = 2;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_BITOFDEPTH, &depth))
    {
        elemByte = (8 == depth) ? 1 : 2;
    }

    return elemByte;
}

int CHelperCamera::GetFrameChannels()
{
    if (IsCapturing())
    {
        return m_frame.ucChannels;
    }

    return GetInfoValue(TUIDI_CAMERA_CHANNELS);
}

int CHelperCamera::GetFrameBytes()
{
    if (IsCapturing())
    {
        return (m_frame.uiImgSize + m_frame.usHeader);
    }

    int width = GetInfoValue(TUIDI_CURRENT_WIDTH);
    int height = GetInfoValue(TUIDI_CURRENT_HEIGHT);
    int channels = GetInfoValue(TUIDI_CAMERA_CHANNELS);
    
    // Get the current depth
    int depth = 0;
    int elemByte = 1;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_BITOFDEPTH, &depth))
    {
        elemByte = (8 == depth) ? 1 : 2;
    }

    TUCAM_ROI_ATTR roiAttr;
    GetROI(roiAttr);

    int frameBytes = 0;
    if (roiAttr.bEnable)
    {
        // Calculate frame bytes based on ROI region
        frameBytes = roiAttr.nWidth * roiAttr.nHeight * elemByte * channels + 1024;
    }
    else
    {
        // Calculate frame bytes based on full region
        frameBytes = width * height * elemByte * channels + 1024;
    }

    return frameBytes;
}

void __cdecl CHelperCamera::runWatting(void *param)
{
    CHelperCamera *helper = (CHelperCamera *)param;
    if (nullptr == helper)
    {
        return;
    }

    while (helper->IsCapturing())
    {
        // Grab the frame data
        helper->m_frame.ucFormatGet = TUFRM_FMT_USUAl;
        if (TUCAMRET_SUCCESS != TUCAM_Buf_WaitForFrame(helper->m_opCam.hIdxTUCam, &helper->m_frame))
        {
            helper->m_helperFps.UpdateFrameRate(false);
            continue;
        }

        helper->m_helperFps.UpdateFrameRate();

        // Drawing the frame
        if (nullptr != helper->m_helperDraw)
        {
            helper->m_helperDraw->DrawingFrame(helper->m_frame);
        }

        // Saving the frame
        helper->SaveImage(helper->m_frame);
    }
}

void CHelperCamera::SaveImage(TUCAM_FRAME &frame)
{
    if (nullptr == m_helperSave || !m_helperSave->IsSaving())
    {
        return;
    }

    if (!m_helperSave->SavingFrame(frame))
    {
        return;
    }
}
