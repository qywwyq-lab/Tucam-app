#include "stdafx.h"
#include "RollingScanManager.h"
#include "../sdk/inc/globalsubjectapi.h"

#define TUDBG_PRINTF(format,...) {char dbgMsg[1024] = {0}; sprintf_s(dbgMsg, "" format"", ##__VA_ARGS__); OutputDebugStringA(dbgMsg);}
RollingScanManager *RollingScanManager::instance = NULL;
RollingScanManager::CGarbo RollingScanManager::Garbo;

RollingScanManager *RollingScanManager::GetInstance()
{
    if (instance == NULL)
    {
        instance = new RollingScanManager();
    }
    return instance;
}

RollingScanManager::RollingScanManager()
{
    cameraHandle = NULL;
    rollingScanMode = -1;
    lineTimeDelay = -1;
    slitHeight = -1;
	lineTimeDelayStep = 1;
	slitHeightStep = 1;
}

RollingScanManager::~RollingScanManager()
{
    map<int, vector<char *>>::iterator it = m_mapText.begin();

    while (it != m_mapText.end())
    {
        int nCnt = it->second.size();

        for (int i = 0; i < nCnt; ++i)
        {
            if (NULL != it->second.at(i))
            {
                delete[] it->second.at(i);
                it->second.at(i) = NULL;
            }
        }

        it->second.clear();
        ++it;
    }
}

void RollingScanManager::SetCameraHandle(HDTUCAM h)
{
	if (h != cameraHandle)
	{
		cameraHandle = h;
		Init();
	}
}

void RollingScanManager::Init()
{
    if (!IsSupportRollingScan())
    {
        return;
    }
    int mode;
    TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANMODE, &mode);
    TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, &lineTimeDelay);
    TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANSLIT, &slitHeight);

    GetCapaRange(TUIDC_ROLLINGSCANLTD, &lineTimeDelayMin, &lineTimeDelayMax);
    GetCapaRange(TUIDC_ROLLINGSCANSLIT, &slitHeightMin, &slitHeightMax);

    TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANDIR, &readoutDirection);
    TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANRESET, &readoutDirectionReset);

    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANDIR, readoutDirection);
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANRESET, readoutDirectionReset);
    SetRollingScanMode(mode);
	UpdateSlitHeightRange();
}

bool RollingScanManager::IsSupportRollingScan()
{
    if (cameraHandle == NULL)
    {
        TUDBG_PRINTF("RollingScanManager.dll cameraHandle = NULL, not support rollingscan.");
        return false;
    }

    int mode;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANMODE, &mode))
    {
        return true;
    }

    TUDBG_PRINTF("RollingScanManager.dll not support rollingscan.");
    return false;
}

void RollingScanManager::GetCapaRange(int capaID, int *minValue, int *maxValue)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = capaID;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(cameraHandle, &attrCapa))
    {
        *minValue = attrCapa.nValMin;
        *maxValue = attrCapa.nValMax;
    }
}

void RollingScanManager::GetRollingScanModeList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_ROLLINGSCANMODE);
}

void RollingScanManager::GetCapaTextList(vector<char *> &list, int capaID)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = capaID;
    if (TUCAMRET_SUCCESS != TUCAM_Capa_GetAttr(cameraHandle, &attrCapa))
    {
        return;
    }

    map<int, vector<char *>>::iterator it = m_mapText.find(capaID);

    if (it != m_mapText.end())
    {
        list.clear();

        int nCnt = it->second.size();
        
        for (int i = 0; i < nCnt; ++i)
        {
            list.push_back(it->second.at(i));
        }
    }
    else
    {
        TUCAM_VALUE_TEXT valText;
        char szText[64] = { 0 };
        valText.nTextSize = 64;
        valText.pText = &szText[0];

        valText.nID = capaID;
        int nCnt = attrCapa.nValMax - attrCapa.nValMin + 1;
        list.clear();

        vector<char *> listText;

        for (int i = 0; i < nCnt; ++i)
        {
            valText.dbValue = i;
            TUCAM_Capa_GetValueText(cameraHandle, &valText);
            char *text = new char[64];
            strcpy(text, valText.pText);
            list.push_back(text);
            listText.push_back(text);
        }

        m_mapText.insert(std::pair<int, vector<char *>>(capaID, listText));
    }
}

void RollingScanManager::SetRollingScanMode(int mode)
{
    if (rollingScanMode == mode)
    {
        return;
    }

    rollingScanMode = mode;
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANMODE, rollingScanMode);
    if (mode == OFF)
    {
        TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, 0);
        lineTimeDelay = 0;
        slitHeight = 1;
        ///readoutDirection = DOWN;
        ///TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANDIR, DOWN);
    }
    else if (mode == LINE_TIME_DELAY)
    {
        SetLineTimeDelay(lineTimeDelay);
        TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, lineTimeDelay);
		slitHeight = ConvertLineTimeDelaySlitHeight(lineTimeDelay);
        slitHeight = min(max(slitHeight, slitHeightMin), slitHeightMax);
    }
    else if (mode == SLIT_HEIGHT)
    {
		UpdateSlitHeightRange();
        TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANSLIT, slitHeight);
		lineTimeDelay = ConvertLineTimeDelaySlitHeight(slitHeight);
        lineTimeDelay = min(max(lineTimeDelay, lineTimeDelayMin), lineTimeDelayMax);
        TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, lineTimeDelay);
    }
    lineIntervalTime = CalculateLineIntervalTime(lineTimeDelay);
}

double RollingScanManager::CalculateLineIntervalTime(int delay)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = 0;
    attrProp.idProp = TUIDP_EXPOSURETM;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);
    return (1 + 1.0 * delay) * attrProp.dbValStep * 1000.0;
}

int RollingScanManager::ConvertLineTimeDelaySlitHeight(int value)
{
    TUCAM_PROP_ATTR attrProp;
    attrProp.nIdxChn = 0;
    attrProp.idProp = TUIDP_EXPOSURETM;
    TUCAM_Prop_GetAttr(cameraHandle, &attrProp);

    double exposureTime = 0;
    TUCAM_Prop_GetValue(cameraHandle, TUIDP_EXPOSURETM, &exposureTime);

    int lineTimeCount = (int)(exposureTime / attrProp.dbValStep);

    int result = 1;
    if (lineTimeCount > value)
    {
        result = (int)lineTimeCount / value;
    }
    else
    {
        result = 1;
        lineTimeCount = value;
        exposureTime = lineTimeCount * attrProp.dbValStep;
        TUCAM_Prop_SetValue(cameraHandle, TUIDP_EXPOSURETM, exposureTime);
        //m_ccmode->UpdateExposureTime((DWORD)(exposureTime * 1000));
        exposureTime = exposureTime * 1000;
        GlobalNotifyObserver(MESSAGE_UPDATE_EXPOSURE_TIME, &exposureTime);
    }
    return result;
}

void RollingScanManager::UpdateLineTimeDelayRange()
{
	GetCapaRange(TUIDC_ROLLINGSCANLTD, &lineTimeDelayMin, &lineTimeDelayMax);
	TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, &lineTimeDelay);
	lineIntervalTime = CalculateLineIntervalTime(lineTimeDelay);
	UpdateSlitHeightRange();
}

void RollingScanManager::GetLineTimeDelayRange(int *minValue, int *maxValue)
{
    *minValue = lineTimeDelayMin;
    *maxValue = lineTimeDelayMax;
}

void RollingScanManager::SetLineTimeDelay(int value)
{
    if (value == 0 && rollingScanMode != OFF)
    {
        value = 1;
    }
    if (lineTimeDelay == value)
    {
        return;
    }

    lineTimeDelay = value;
    lineTimeDelay = min(max(lineTimeDelay, lineTimeDelayMin), lineTimeDelayMax);
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, lineTimeDelay);
	slitHeight = ConvertLineTimeDelaySlitHeight(lineTimeDelay);
    slitHeight = min(max(slitHeight, slitHeightMin), slitHeightMax);
    lineIntervalTime = CalculateLineIntervalTime(lineTimeDelay);
}

void RollingScanManager::UpdateSlitHeightRange()
{
	int nImgMode = 0;
	GetCapaRange(TUIDC_ROLLINGSCANSLIT, &slitHeightMin, &slitHeightMax);
	TUCAM_Capa_GetValue(cameraHandle, TUIDC_ROLLINGSCANSLIT, &slitHeight);
	TUCAM_Capa_GetValue(cameraHandle, TUIDC_IMGMODESELECT, &nImgMode);
	if ((0x03 == nImgMode || 0x04 == nImgMode) && OFF != rollingScanMode)  // HighSpeed Mode
	{
		slitHeightMin = 2;
		slitHeightStep = 2;
		slitHeight = ((slitHeight + 1) >> 1) << 1;
		slitHeight = min(max(slitHeight, slitHeightMin), slitHeightMax);
	}
	else
	{
		slitHeightMin = 1;
		slitHeightStep = 1;
	}

	if (SLIT_HEIGHT == rollingScanMode)
	{
		slitHeight = min(max(slitHeight, slitHeightMin), slitHeightMax);
		TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANSLIT, slitHeight);
		lineTimeDelay = ConvertLineTimeDelaySlitHeight(slitHeight / slitHeightStep);
		lineTimeDelay = min(max(lineTimeDelay, lineTimeDelayMin), lineTimeDelayMax);
		TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, lineTimeDelay);
		lineIntervalTime = CalculateLineIntervalTime(lineTimeDelay);
	}
}

void RollingScanManager::SetSlitHeight(int value)
{
	if (OFF == rollingScanMode)
	{
		return;
	}
		
    if (slitHeight == value)
    {
        return;
    }

	slitHeight = value;
	if (0x02 == slitHeightMin)
	{
		slitHeight = ((value + 1) >> 1) << 1;
	}
	
    slitHeight = min(max(slitHeight, slitHeightMin), slitHeightMax);
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANSLIT, slitHeight);
	lineTimeDelay = ConvertLineTimeDelaySlitHeight(slitHeight / slitHeightStep);
    lineTimeDelay = min(max(lineTimeDelay, lineTimeDelayMin), lineTimeDelayMax);
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANLTD, lineTimeDelay);
    lineIntervalTime = CalculateLineIntervalTime(lineTimeDelay);
}

void RollingScanManager::GetReadoutDirectionList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_ROLLINGSCANDIR);
}

void RollingScanManager::SetReadoutDirection(int dir)
{
    if (readoutDirection == dir)
    {
        return;
    }

    readoutDirection = dir;
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANDIR, readoutDirection);
}

void RollingScanManager::GetReadoutDirectionResetList(vector<char *> &list)
{
    GetCapaTextList(list, TUIDC_ROLLINGSCANRESET);
}

void RollingScanManager::SetReadoutDirectionReset(int value)
{
    if (readoutDirectionReset == value)
    {
        return;
    }

    readoutDirectionReset = value;
    TUCAM_Capa_SetValue(cameraHandle, TUIDC_ROLLINGSCANRESET, readoutDirectionReset);
}

void RollingScanManager::SetDefaultRollingScanParameter()
{
    if (!IsSupportRollingScan())
    {
        return;
    }
    int mode = GetCapaDefaultValue(TUIDC_ROLLINGSCANMODE);
    lineTimeDelay = GetCapaDefaultValue(TUIDC_ROLLINGSCANLTD);
    slitHeight = GetCapaDefaultValue(TUIDC_ROLLINGSCANSLIT);

    rollingScanMode = -1;
    SetRollingScanMode(mode);
    if (mode == OFF)
    {
        lineTimeDelay = GetCapaDefaultValue(TUIDC_ROLLINGSCANLTD);
        slitHeight = GetCapaDefaultValue(TUIDC_ROLLINGSCANSLIT);
    }

    SetReadoutDirection(GetCapaDefaultValue(TUIDC_ROLLINGSCANDIR));
    SetReadoutDirectionReset(GetCapaDefaultValue(TUIDC_ROLLINGSCANRESET));
}

int RollingScanManager::GetCapaDefaultValue(int capaID)
{
    TUCAM_CAPA_ATTR attrCapa;
    attrCapa.idCapa = capaID;
    if (TUCAMRET_SUCCESS == TUCAM_Capa_GetAttr(cameraHandle, &attrCapa))
    {
        return attrCapa.nValDft;
    }
    return 0;
}

int RollingScanManager::GetSlitHeightSingleStep()
{
    int imageMode = 0;
    TUCAM_Capa_GetValue(cameraHandle, TUIDC_IMGMODESELECT, &imageMode);
    if (imageMode == 3)
    {
        return 2;
    }
    return 1;
}
