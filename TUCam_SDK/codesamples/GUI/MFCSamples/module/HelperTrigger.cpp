#include "stdafx.h"
#include "HelperTrigger.h"

#include <string>

#define PID_FL_20BW    0xE40D

#define PID_MICHROME_5  0xEC07					 
#define PID_MICHROME_6  0xEC09					
#define PID_MICHROME_16 0xEC0E					 
#define PID_MICHROME_20 0xEC0B	

#define PID_ARIES_16   0xE425
#define PID_ARIES_16LT 0xE424		 

#define PID_DHYANA_95V2  0xE40F
#define PID_DHYANA_201D  0xE007
#define PID_DHYANA_401D  0xE005
#define PID_DHYANA_400DC 0xEC03
#define PID_DHYANA_D4040 0xE40E     

#define PID_DHYANA_400BSIV2   0xE402
#define PID_DHYANA_400BSIV3_1 0xE419
#define PID_DHYANA_400BSIV3_2 0xE420

CHelperTrigger::CHelperTrigger(const TUCAM_OPEN &opCam)
    : m_opCam(opCam)
    , m_pid(0)
    , m_vid(0)
    , m_bcd(0)
    , m_supportedTrigIn(false)
    , m_supportedTrigOut(false)
{
    UpdateCameraIdValue();

    InitTriggerInput();
    InitTriggerOutput();
}

CHelperTrigger::~CHelperTrigger()
{
    
}

int CHelperTrigger::GetTriggerModeIndex()
{
    int count = (int)m_modeValues.size();

    for (int i = 0; i < count; ++i)
    {
        if (m_trigIn.nTgrMode == m_modeValues.at(i))
        {
            return i;
        }
    }

    return 0;
}

int CHelperTrigger::GetTriggerKindIndex()
{
    int count = (int)m_kindValues.size();

    for (int i = 0; i < count; ++i)
    {
        if (m_trigOut.nTgrOutMode == m_kindValues.at(i))
        {
            return i;
        }
    }

    return 0;
}

void CHelperTrigger::SetTriggerMode(int index /*= 0*/)
{
    if (index < 0 || index >= m_modeValues.size())
    {
        return;
    }

    m_trigIn.nTgrMode = m_modeValues.at(index);
    if (TUCCM_TRIGGER_SYNCHRONOUS == m_trigIn.nTgrMode)
    {
        m_trigIn.nExpMode = TUCTE_WIDTH;
    }

    if (IsAries16())
    {
        int value = 0;
        TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_SHUTTER, &value);
        m_trigIn.nExpMode = (0 == value) ? TUCTE_EXPTM : m_trigIn.nExpMode;
    }

    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
}

void CHelperTrigger::SetDelayTime(int delayTime /*= 0*/)
{
    m_trigIn.nDelayTm = delayTime;
    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
}

void CHelperTrigger::SetFramesPerSignal(int frames /*= 1*/)
{
    m_trigIn.nFrames = frames;
    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
}

void CHelperTrigger::SetEdgeMode(int value /*= TUCTD_RISING*/)
{
    m_trigIn.nEdgeMode = value;
    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
}

void CHelperTrigger::SetExposureMode(int value /*= TUCTE_EXPTM*/)
{
    m_trigIn.nExpMode = value;
    TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
}

bool CHelperTrigger::EnabledEdgeMode()
{
    if (!SupportedTriggerInput())
    {
        return false;
    }

    if (TUCCM_SEQUENCE == m_trigIn.nTgrMode || TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledDelayTime()
{
    if (!SupportedTriggerInput())
    {
        return false;
    }

    if (TUCCM_SEQUENCE == m_trigIn.nTgrMode || TUCCM_TRIGGER_GLOBAL == m_trigIn.nTgrMode)
    {
        return false;
    }

    if (TUCTS_TIMED != m_trigIn.nExpMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledExposureMode()
{
    if (!SupportedTriggerInput())
    {
        return false;
    }

    if (TUCCM_SEQUENCE == m_trigIn.nTgrMode || TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode || TUCCM_TRIGGER_SYNCHRONOUS == m_trigIn.nTgrMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledSignalFilter()
{
    if (!SupportedTriggerInput())
    {
        return false;
    }

    TUCAM_CAPA_ATTR attr;
    attr.idCapa = TUIDC_SIGNALFILTER;
    if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attr))
    {
        return false;
    }

    if (TUCCM_SEQUENCE == m_trigIn.nTgrMode || TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledFramesPerSignal()
{
    if (!SupportedTriggerInput())
    {
        return false;
    }

    if (!IsDhyana400BSIV3() && !IsDhyana95V2New() && !IsDhyana401DNew() && !IsDhyana201DNew())
    {
        return false;
    }

    if (TUCCM_SEQUENCE != m_trigIn.nTgrMode && TUCCM_TRIGGER_STANDARD != m_trigIn.nTgrMode && TUCCM_TRIGGER_STANDARD_NONOVERLAP != m_trigIn.nTgrMode)
    {
        return false;
    }

    if (TUCTS_TIMED != m_trigIn.nExpMode)
    {
        return false;
    }

    return true;
}

void CHelperTrigger::DoSoftwareTrigger()
{
    TUCAM_Cap_DoSoftwareTrigger(m_opCam.hIdxTUCam);
}

void CHelperTrigger::SetPort(int value /*= 0*/)
{
    if (value < 0 || value >= m_portNames.size())
    {
        return;
    }

    m_trigOut.nTgrOutPort = value;
    m_trigOut.nWidth = m_outputPorts.at(value).widthTime;
    m_trigOut.nTgrOutMode = m_outputPorts.at(value).kind;
    m_trigOut.nDelayTm = m_outputPorts.at(value).delayTime;
    m_trigOut.nEdgeMode = m_outputPorts.at(value).edgeMode;

    TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
}

void CHelperTrigger::SetKind(int index /*= 0*/)
{
    if (index < 0 || index >= m_kindValues.size())
    {
        return;
    }

    m_trigOut.nTgrOutMode = m_kindValues.at(index);
    m_outputPorts.at(m_trigOut.nTgrOutPort).kind = m_trigOut.nTgrOutMode;
    TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
}

void CHelperTrigger::SetOutputDelayTime(int delayTime /*= 0*/)
{
    m_trigOut.nDelayTm = delayTime;
    m_outputPorts.at(m_trigOut.nTgrOutPort).delayTime = delayTime;
    TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
}

void CHelperTrigger::SetOutputWidthTime(int widthTime /*= 0*/)
{
    m_trigOut.nWidth = widthTime;
    m_outputPorts.at(m_trigOut.nTgrOutPort).widthTime = widthTime;
    TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
}

void CHelperTrigger::SetTriggerOutEdgeMode(int value /*= TUCTD_RISING*/)
{
    m_trigOut.nEdgeMode = value;
    m_outputPorts.at(m_trigOut.nTgrOutPort).edgeMode = value;
    TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
}

bool CHelperTrigger::EnabledTriggerOutputEdgeMode()
{
    if (!SupportedTriggerOutput())
    {
        return false;
    }

    if (TUOPT_GND == m_trigOut.nTgrOutMode || TUOPT_VCC == m_trigOut.nTgrOutMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledTriggerOutputDelayTime()
{
    if (!SupportedTriggerOutput())
    {
        return false;
    }

    if (TUOPT_GND == m_trigOut.nTgrOutMode || TUOPT_VCC == m_trigOut.nTgrOutMode)
    {
        return false;
    }

    return true;
}

bool CHelperTrigger::EnabledTriggerOutputWidthTime()
{
    if (!SupportedTriggerOutput())
    {
        return false;
    }

    if (TUOPT_GND == m_trigOut.nTgrOutMode || TUOPT_VCC == m_trigOut.nTgrOutMode || TUOPT_EXPGLOBAL == m_trigOut.nTgrOutMode || TUOPT_TRIREADY == m_trigOut.nTgrOutMode)
    {
        return false;
    }

    return true;
}

int CHelperTrigger::GetTriggerModeValueByIndex(int index /*= 0*/)
{
    if (index > 0 && index < m_modeValues.size())
    {
        return m_modeValues.at(index);
    }

    return 0;
}

int CHelperTrigger::GetTriggerKindValueByIndex(int index /*= 0*/)
{
    if (index > 0 && index < m_kindValues.size())
    {
        return m_kindValues.at(index);
    }

    return 0;
}

bool CHelperTrigger::IsFL20BW()
{
    return (PID_FL_20BW == m_pid);
}

bool CHelperTrigger::IsAries16()
{
    return (PID_ARIES_16LT == m_pid || PID_ARIES_16 == m_pid);
}

bool CHelperTrigger::IsDhyana95V2()
{
    return (PID_DHYANA_95V2 == m_pid);
}

bool CHelperTrigger::IsDhyana201D()
{
    return (PID_DHYANA_201D == m_pid);
}

bool CHelperTrigger::IsDhyana401D()
{
    return (PID_DHYANA_401D == m_pid);
}

bool CHelperTrigger::IsDhyana95V2New()
{
    return (IsDhyana95V2() && m_bcd >= 0x2000);
}

bool CHelperTrigger::IsDhyana201DNew()
{
    return (IsDhyana201D() && m_bcd >= 0x2000);
}

bool CHelperTrigger::IsDhyana401DNew()
{
    return (IsDhyana401D() && m_bcd >= 0x2000);
}

bool CHelperTrigger::IsDhyana400BSIV3()
{
    return (PID_DHYANA_400BSIV3_1 == m_pid || PID_DHYANA_400BSIV3_2 == m_pid);
}

bool CHelperTrigger::IsDhyana400BSIV2() 
{
    return (PID_DHYANA_400BSIV2 == m_pid);
}

bool CHelperTrigger::IsDhyana400BSIV3New()
{
    return (IsDhyana400BSIV3() && m_bcd >= 0x2000);
}

bool CHelperTrigger::IsMIchromeSeries()
{
    return (PID_MICHROME_5 == m_pid || PID_MICHROME_6 == m_pid || PID_MICHROME_16 == m_pid || PID_MICHROME_20 == m_pid);
}

void CHelperTrigger::UpdateCameraIdValue()
{
    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = TUIDI_VENDOR;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;

    // Get current camera vendor id
    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        m_vid = valInfo.nValue;
    }

    valInfo.nID = TUIDI_PRODUCT;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;

    // Get current camera product id
    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        m_pid = valInfo.nValue;
    }

    valInfo.nID = TUIDI_BCDDEVICE;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;

    // Get current camera bcd device value
    if (TUCAMRET_SUCCESS == TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo))
    {
        m_pid = valInfo.nValue;
    }
}

void CHelperTrigger::InitTriggerInput()
{
    if (nullptr == m_opCam.hIdxTUCam)
    {
        m_supportedTrigIn = false;
    }

    auto ret = TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, &m_trigIn);
    m_supportedTrigIn = (TUCAMRET_SUCCESS == ret) ? true : false;

    InitTriggerModeList();
}

void CHelperTrigger::InitTriggerOutput()
{
    if (nullptr == m_opCam.hIdxTUCam)
    {
        m_supportedTrigOut = false;
    }

    auto ret = TUCAM_Cap_GetTriggerOut(m_opCam.hIdxTUCam, &m_trigOut);
    m_supportedTrigOut = (TUCAMRET_SUCCESS == ret) ? true : false;

    InitTriggerOutputPortList();
    InitTriggerOutputKindList();
}

void CHelperTrigger::InitTriggerModeList()
{
    if (!m_supportedTrigIn)
    {
        return;
    }

    m_modeNames.clear();
    m_modeValues.clear();

    // Support sequence mode
    m_modeNames.push_back("Off");
    m_modeValues.push_back(TUCCM_SEQUENCE);

    // Support software trigger mode
    m_modeNames.push_back("Software Trigger");
    m_modeValues.push_back(TUCCM_TRIGGER_SOFTWARE);

    // Support standard trigger mode
    m_modeNames.push_back("Standard");
    m_modeValues.push_back(TUCCM_TRIGGER_STANDARD);

    if (IsAries16() || IsDhyana400BSIV3New() || IsDhyana201DNew() || IsDhyana401DNew())
    {
        // Support standard(Non-Overlap) trigger mode
        m_modeNames.push_back("Standard(Non-Overlap)");
        m_modeValues.push_back(TUCCM_TRIGGER_STANDARD_NONOVERLAP);
    }

    if (IsDhyana95V2() || IsDhyana400BSIV3())
    {
        // Support synchronization trigger mode
        m_modeNames.push_back("Synchronization");
        m_modeValues.push_back(TUCCM_TRIGGER_SYNCHRONOUS);
    }

    if (IsDhyana95V2())
    {
        // Support global trigger mode
        m_modeNames.push_back("Global");
        m_modeValues.push_back(TUCCM_TRIGGER_GLOBAL);
    }
}

void CHelperTrigger::InitTriggerOutputPortList()
{
    if (!m_supportedTrigOut)
    {
        return;
    }

    int portCount = 3;
    m_portNames.clear();
    m_outputPorts.clear();

    if (IsDhyana201D() || IsDhyana401D() || IsFL20BW())
    {
        portCount = 2;
    }
    else if (IsMIchromeSeries())
    {
        portCount = 1;
    }

    for (int i = 0; i < portCount; ++i)
    {
        auto text = std::to_string(i+1);
        m_portNames.push_back(text);

        ParameterOutput param;
        param.kind = TUOPT_READEND;
        param.edgeMode = 0;
        param.delayTime = 0;
        param.widthTime = 5000;

        m_outputPorts.push_back(param);
    }

    if (portCount > 1)
    {
        m_outputPorts.at(1).kind = TUOPT_EXPGLOBAL;
    }

    if (portCount > 2)
    {
        m_outputPorts.at(2).kind = TUOPT_EXPSTART;
    }

    SetPort(0);
}

void CHelperTrigger::InitTriggerOutputKindList()
{
    if (!m_supportedTrigOut)
    {
        return;
    }
        
    m_kindNames.clear();
    m_kindValues.clear();

    if (IsFL20BW() && !IsDhyana201DNew() && !IsDhyana401DNew())
    {
        return;
    }

    // Support exposure start
    m_kindNames.push_back("Exposure Start");
    m_kindValues.push_back(TUOPT_EXPSTART);

    // Support readout end
    m_kindNames.push_back("Readout End");
    m_kindValues.push_back(TUOPT_READEND);

    // Support global exposure
    m_kindNames.push_back("Global Exposure");
    m_kindValues.push_back(TUOPT_EXPGLOBAL);

    // Support trigger ready
    m_kindNames.push_back("Trigger Ready");
    m_kindValues.push_back(TUOPT_TRIREADY);

    // Support low
    m_kindNames.push_back("Low");
    m_kindValues.push_back(TUOPT_GND);

    // Support high
    m_kindNames.push_back("High");
    m_kindValues.push_back(TUOPT_VCC);
}