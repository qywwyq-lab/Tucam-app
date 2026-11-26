#pragma once

#include <vector>
#include <memory>
#include <string>

// Import camera api defined header file
#include "../sdk/inc/TUCamApi.h"

using StringList = std::vector<std::string>;

class CHelperRollingScan
{
public:

    enum ROLLING_SCAN_MODE
    {
        OFF = 0,
        LINE_TIME_DELAY = 1,
        SLIT_HEIGHT = 2,
    };

    CHelperRollingScan(const TUCAM_OPEN &opCam);
    ~CHelperRollingScan();

    void GetRollingScanModeList(StringList &list);
    void GetReadoutDirectionList(StringList &list);
    void GetReadoutDirectionResetList(StringList &list);

    void SetRollingScanMode(int value = 0);

    void SetSlitHeight(int value);
    void SetLineTimeDelay(int value);
    void SetReadoutDirection(int dir);
    void SetReadoutDirectionReset(int value);

    void SetDefaultRollingScan();
   
    inline int GetSlitHeight() { return m_slitHeight; }
    inline int GetLineTimeDelay() { return m_lineTimeDelay; }
    inline int GetRollingScanMode() { return m_rollingScanMode; }
    inline int GetReadoutDirection() { return m_readoutDirection; }
    inline int GetReadoutDirectionReset() { return m_readoutDirectionReset; }

    inline double GetLineIntervalTime() { return m_lineIntervalTime; }

    inline bool SupportedRollingScan() { return m_supportedScan; }

    inline TUCAM_CAPA_ATTR GetSlitHeightAttr() { return m_slitHeightAttr; }
    inline TUCAM_CAPA_ATTR GetLineTimeDelayAttr() { return m_lineTimeAttr; }

protected:

    void InitRollingScan();
    void GetCapaTextList(const int &capaId, StringList &list);
    int GetCapaDefaultValue(const int &capaId);

    void UpdateSlitHeightRange();
    void UpdateLineTimeDelayRange();

    double CalculateLineIntervalTime(int delay);
    int ConvertLineTimeDelayToSlitHeight(int value);
   
    bool m_supportedScan;

    int m_slitHeight;
    int m_lineTimeDelay;
    int m_rollingScanMode;
    int m_readoutDirection;
    int m_readoutDirectionReset;

    double m_lineIntervalTime;   

    TUCAM_CAPA_ATTR m_lineTimeAttr;
    TUCAM_CAPA_ATTR m_slitHeightAttr;

    TUCAM_OPEN m_opCam;         // The opened camera handle parameter
};

using HelperRollingScanPtr = std::unique_ptr<CHelperRollingScan>;
