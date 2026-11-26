#pragma once

#include <vector>
#include <memory>
#include <string>

// Import camera api defined header file
#include "../sdk/inc/TUCamApi.h"

// the camera triggerout attribute
struct ParameterOutput
{
    int kind;
    int edgeMode;
    int delayTime;
    int widthTime;
};

using IntegerList = std::vector<int>;
using StringList = std::vector<std::string>;
using OutputPorts = std::vector<ParameterOutput>;

class CHelperTrigger
{
public:
    CHelperTrigger(const TUCAM_OPEN &opCam);
    ~CHelperTrigger();

    int GetTriggerModeIndex();
    int GetTriggerKindIndex();

    void SetTriggerMode(int index = 0);
    void SetDelayTime(int delayTime = 0);
    void SetFramesPerSignal(int frames = 1);
    void SetEdgeMode(int value = TUCTD_RISING);
    void SetExposureMode(int value = TUCTE_EXPTM);

    bool EnabledEdgeMode();
    bool EnabledDelayTime();
    bool EnabledExposureMode();
    bool EnabledSignalFilter();
    bool EnabledFramesPerSignal();

    void DoSoftwareTrigger();

    void SetPort(int value = 0);
    void SetKind(int index = 0);
    void SetOutputDelayTime(int delayTime = 0);
    void SetOutputWidthTime(int widthTime = 0);
    void SetTriggerOutEdgeMode(int value = TUCTD_RISING);

    bool EnabledTriggerOutputEdgeMode();
    bool EnabledTriggerOutputDelayTime();
    bool EnabledTriggerOutputWidthTime();

    inline int GetTriggerModeValueByIndex(int index = 0);
    inline int GetTriggerKindValueByIndex(int index = 0);

    inline bool SupportedTriggerInput() { return m_supportedTrigIn; }
    inline bool SupportedTriggerOutput() { return m_supportedTrigOut; }

    inline void GetTriggerModeList(StringList &list) { list = m_modeNames; }
    inline void GetTriggerOutputPortList(StringList &list) { list = m_portNames; }
    inline void GetTriggerOutputKindList(StringList &list) { list = m_kindNames; }

    inline TUCAM_TRIGGER_ATTR GetTriggerInput() { return m_trigIn; }
    inline TUCAM_TRGOUT_ATTR GetTriggerOutput() { return m_trigOut; }

protected:

    inline bool IsFL20BW();
    inline bool IsAries16();
    inline bool IsDhyana95V2();
    inline bool IsDhyana201D();
    inline bool IsDhyana401D();
    inline bool IsDhyana95V2New();
    inline bool IsDhyana201DNew();
    inline bool IsDhyana401DNew();
    inline bool IsDhyana400BSIV2();
    inline bool IsDhyana400BSIV3();
    inline bool IsDhyana400BSIV3New();

    inline bool IsMIchromeSeries();

    void UpdateCameraIdValue();

    void InitTriggerInput();
    void InitTriggerOutput();

    void InitTriggerModeList();
    void InitTriggerOutputPortList();
    void InitTriggerOutputKindList();
    
    int m_vid;  // The camera vendor id
    int m_pid;  // The camera product id
    int m_bcd;  // The camera bcd value

    bool m_supportedTrigIn;     // Is support trigger input
    bool m_supportedTrigOut;    // Is support trigger output

    StringList m_modeNames;     // Trigger input mode name list
    IntegerList m_modeValues;   // Trigger input mode value list

    StringList m_portNames;     // Trigger output port name list

    StringList m_kindNames;     // Trigger output kind name list
    IntegerList m_kindValues;   // Trigger output kind value list

    OutputPorts m_outputPorts;  // Trigger output port paramter group list
    
    TUCAM_OPEN m_opCam;         // The opened camera handle parameter

    TUCAM_TRGOUT_ATTR m_trigOut;
    TUCAM_TRIGGER_ATTR m_trigIn;
};

using HelperTriggerPtr = std::unique_ptr<CHelperTrigger>;
