//#include "stdafx.h"
#include "HelperRollingScan.h"


CHelperRollingScan::CHelperRollingScan(const TUCAM_OPEN &opCam)
    : m_opCam(opCam)
    , m_supportedScan(false)
{
    InitRollingScan();
}

CHelperRollingScan::~CHelperRollingScan()
{
    
}

void CHelperRollingScan::GetRollingScanModeList(StringList &list)
{
    GetCapaTextList(TUIDC_ROLLINGSCANMODE, list);
}

void CHelperRollingScan::GetReadoutDirectionList(StringList &list)
{
    GetCapaTextList(TUIDC_ROLLINGSCANDIR, list);
}

void CHelperRollingScan::GetReadoutDirectionResetList(StringList &list)
{
    GetCapaTextList(TUIDC_ROLLINGSCANRESET, list);
}

void CHelperRollingScan::SetRollingScanMode(int value /*= 0*/)
{
    m_rollingScanMode = value;
    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANMODE, value);
    
    switch (value)
    {
    case ROLLING_SCAN_MODE::OFF:
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, 0);
        m_lineTimeDelay = 0;
        m_slitHeight = 1;
        break;

    case ROLLING_SCAN_MODE::LINE_TIME_DELAY:
        SetLineTimeDelay(m_lineTimeDelay);
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);

        m_slitHeight = ConvertLineTimeDelayToSlitHeight(m_lineTimeDelay);
        m_slitHeight = min(max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
        break;

    case ROLLING_SCAN_MODE::SLIT_HEIGHT:
        UpdateSlitHeightRange();
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANSLIT, m_slitHeight);

        m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight);
        m_lineTimeDelay = min(max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);
        break;

    default:
        break;
    }

    m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);  
}

void CHelperRollingScan::SetSlitHeight(int value)
{
    if (ROLLING_SCAN_MODE::OFF == m_rollingScanMode || m_slitHeight == value)
    {
        return;
    }

    m_slitHeight = value;

    if (0x02 == m_slitHeight)
    {
        m_slitHeight = ((value + 1) >> 1) << 1;
    }

    m_slitHeight = min(max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANSLIT, m_slitHeight);

    m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight / m_slitHeightAttr.nValStep);
    m_lineTimeDelay = min(max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);
    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);

    m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
}

void CHelperRollingScan::SetLineTimeDelay(int value)
{
    if (value == 0 && ROLLING_SCAN_MODE::OFF != m_rollingScanMode)
    {
        value = 1;
    }

    if (value == m_lineTimeDelay)
    {
        return;
    }

    m_lineTimeDelay = value;
    m_lineTimeDelay = min(max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);

    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);
    
    m_slitHeight = ConvertLineTimeDelayToSlitHeight(m_lineTimeDelay);
    m_slitHeight = min(max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);

    m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
}

void CHelperRollingScan::SetReadoutDirection(int dir)
{
    if (dir == m_readoutDirection)
    {
        return;
    }

    m_readoutDirection = dir;
    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANDIR, m_readoutDirection);
}

void CHelperRollingScan::SetReadoutDirectionReset(int value)
{
    if (value == m_readoutDirectionReset)
    {
        return;
    }

    m_readoutDirectionReset = value;
    TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANRESET, m_readoutDirectionReset);
}

void  CHelperRollingScan::SetDefaultRollingScan()
{
    if (!SupportedRollingScan())
    {
        return;
    }

    int scanMode = GetCapaDefaultValue(TUIDC_ROLLINGSCANMODE);
    m_lineTimeDelay = GetCapaDefaultValue(TUIDC_ROLLINGSCANLTD);
    m_slitHeight = GetCapaDefaultValue(TUIDC_ROLLINGSCANSLIT);

    m_rollingScanMode = -1;
    SetRollingScanMode(scanMode);

    if (ROLLING_SCAN_MODE::OFF == scanMode)
    {
        m_lineTimeDelay = GetCapaDefaultValue(TUIDC_ROLLINGSCANLTD);
        m_slitHeight = GetCapaDefaultValue(TUIDC_ROLLINGSCANSLIT);
    }

    SetReadoutDirection(GetCapaDefaultValue(TUIDC_ROLLINGSCANDIR));
    SetReadoutDirectionReset(GetCapaDefaultValue(TUIDC_ROLLINGSCANRESET));
}

void CHelperRollingScan::InitRollingScan()
{
    if (nullptr == m_opCam.hIdxTUCam)
    {
        m_supportedScan = false;
    }

    int mode = 0;
    auto ret = TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANMODE, &mode);
    m_supportedScan = (TUCAMRET_SUCCESS == ret) ? true : false;

    m_lineTimeAttr.idCapa = TUIDC_ROLLINGSCANLTD;
    m_slitHeightAttr.idCapa = TUIDC_ROLLINGSCANSLIT;    

    SetDefaultRollingScan();
}

void CHelperRollingScan::GetCapaTextList(const int &capaId, StringList &list)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = capaId;

    if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &attrCapa))
    {
        return;
    }

    TUCAM_VALUE_TEXT valText;
    char szText[64] = { 0 };
    valText.nTextSize = 64;
    valText.pText = &szText[0];

    valText.nID = capaId;
    int count = attrCapa.nValMax - attrCapa.nValMin + 1;

    list.clear();
    for (int i = 0; i < count; ++i)
    {
        valText.dbValue = i;
        TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, &valText);

        std::string item = valText.pText;
        list.push_back(item);
    }
}

int CHelperRollingScan::GetCapaDefaultValue(const int &capaId)
{
    TUCAM_CAPA_ATTR capaAttr;
    capaAttr.idCapa = capaId;

    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &capaAttr))
    {
        return capaAttr.nValDft;
    }

    return 0;
}

void CHelperRollingScan::UpdateSlitHeightRange()
{
    int imgMode = 0;
    TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &m_slitHeightAttr);
    TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANSLIT, &m_slitHeight);
    TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_IMGMODESELECT, &imgMode);

    // HighSpeed Mode
    if ((0x03 == imgMode || 0x04 == imgMode) && ROLLING_SCAN_MODE::OFF != m_rollingScanMode)
    {
        m_slitHeightAttr.nValMin = 2;
        m_slitHeightAttr.nValStep = 2;

        m_slitHeight = ((m_slitHeight + 1) >> 1) << 1;
        m_slitHeight = min(max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
    }
    else
    {
        m_slitHeightAttr.nValMin = 1;
        m_slitHeightAttr.nValStep = 1;
    }

    if (ROLLING_SCAN_MODE::SLIT_HEIGHT == m_rollingScanMode)
    {
        m_slitHeight = min(max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANSLIT, m_slitHeight);

        m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight / m_slitHeightAttr.nValStep);
        m_lineTimeDelay = min(max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);

        TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);
        m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
    }
}

void CHelperRollingScan::UpdateLineTimeDelayRange()
{
    int imgMode = 0;
    TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, &m_slitHeightAttr);
    TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, TUIDC_ROLLINGSCANLTD, &m_lineTimeDelay);
    m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);

    UpdateSlitHeightRange();
}

double CHelperRollingScan::CalculateLineIntervalTime(int delay)
{
    TUCAM_PROP_ATTR propAttr;
    propAttr.nIdxChn = 0;
    propAttr.idProp = TUIDP_EXPOSURETM;
    TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &propAttr);

    return (1 + 1.0 * delay) * propAttr.dbValStep * 1000.0;
}

int CHelperRollingScan::ConvertLineTimeDelayToSlitHeight(int value)
{
    TUCAM_PROP_ATTR propAttr;
    propAttr.nIdxChn = 0;
    propAttr.idProp = TUIDP_EXPOSURETM;
    TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, &propAttr);

    double exposureTime = 0;
    TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, TUIDP_EXPOSURETM, &exposureTime);

    int result = 1;
    int lineTimeCount = (int)(exposureTime / propAttr.dbValStep);

    if (lineTimeCount > value)
    {
        result = (int)(lineTimeCount / value);
    }
    else
    {
        result = 1;
        lineTimeCount = value;
        exposureTime = lineTimeCount * propAttr.dbValStep;

        // Change the exposure time
        TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, TUIDP_EXPOSURETM, exposureTime);

//      exposureTime = exposureTime * 1000;
    }

    return result;
}
