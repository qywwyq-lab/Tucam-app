#include "stdafx.h"
#include "HelperImageSave.h"

CHelperImageSave::CHelperImageSave(CWnd *msgWin, const TUCAM_OPEN &opCam)
    : m_msgWin(msgWin)
    , m_opCam(opCam)
    , m_path(".\\")
    , m_name("TU")
    , m_count(0)
    , m_times(0)
    , m_frames(1)
    , m_stacks(1)
    , m_isSaving(false)
    , m_format(TUFMT_TIF)
{
    InitParameters();
}

CHelperImageSave::~CHelperImageSave()
{
    
}

void CHelperImageSave::StopSaving()
{
    
}

void CHelperImageSave::StartSaving()
{
    m_times++;
    m_count = 0;
    m_isSaving = true;
}

bool CHelperImageSave::SavingFrame(TUCAM_FRAME &frame)
{
    TUCAM_FRAME frameSave;
    TUCAM_FILE_SAVE fileSave;

    auto fileName = m_path + "\\" + m_name + "_" + std::to_string(m_times) + "_" + std::to_string(m_count+1);

    fileSave.nSaveFmt = m_format;
    memcpy(&frameSave, &frame, sizeof(TUCAM_FRAME));
    fileSave.pFrame = &frameSave;
    fileSave.pstrSavePath = (char *)fileName.c_str();

    if (TUCAMRET_SUCCESS != TUCAM_File_SaveImage(m_opCam.hIdxTUCam, fileSave))
    {
        return false;
    }

    m_count++;

    // Finished 
    if (m_count >= m_frames)
    {
        m_isSaving = false;

        if (nullptr != m_msgWin)
        {
            m_msgWin->PostMessage(WM_MSG_SAVE_STOP);
        }
    }

    return true;
}

void CHelperImageSave::InitParameters()
{
    // Get the current path
    wchar_t directroy[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, directroy);

    std::wstring wPath(directroy);
    std::string path(wPath.begin(), wPath.end());

    // Get the camera model
    TUCAM_VALUE_INFO valInfo;
    valInfo.nID = TUIDI_CAMERA_MODEL;
    valInfo.nTextSize = 0;
    valInfo.pText = nullptr;
    
    TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, &valInfo);
    std::string name = valInfo.pText;

    // Get the serial number
    char sn[TUSN_SIZE] = { 0 };

    TUCAM_REG_RW regRW;
    regRW.nRegType = TUREG_SN;
    regRW.pBuf = &sn[0];
    regRW.nBufSize = TUSN_SIZE;

    TUCAM_Reg_Read(m_opCam.hIdxTUCam, regRW);
    std::string value = sn;
    value = value.empty() ? "" : " [" + value + "]";

    std::string model = name + value;

    m_name = "TU";
    m_path = path;
    m_path += "\\" + model;
    m_frames = 1;
    m_stacks = 1;
}