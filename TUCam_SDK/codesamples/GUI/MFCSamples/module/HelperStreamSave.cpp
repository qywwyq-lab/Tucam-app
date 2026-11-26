#include "stdafx.h"
#include "HelperStreamSave.h"
#include "../sdk/inc/MultiFile.h"

// Import camera dynamic library
#ifndef _WIN64
#pragma comment(lib, "../sdk/lib/x86/MultiFile.lib")
#else
#pragma comment(lib, "../sdk/lib/x64/MultiFile.lib")
#endif

CHelperStreamSave::CHelperStreamSave(CWnd *msgWin, const TUCAM_OPEN &opCam)
    : CHelperImageSave(msgWin, opCam)
    , m_helperQueue(nullptr)
    , m_threadSaved(nullptr)
    , m_stackCount(0)
    , m_lastCount(0)
    , m_width(0)
    , m_height(0)
    , m_channels(1)
    , m_elemBytes(1)
{
}

CHelperStreamSave::~CHelperStreamSave()
{
    
}

void CHelperStreamSave::StopSaving()
{
    m_isSaving = false;

    if (nullptr == m_helperQueue)
    {
        m_helperQueue->AbortQueue();
    }

    m_threadSaved->join();
    m_threadSaved = nullptr;

    DestroyMultiFile();
}

void CHelperStreamSave::StartSaving()
{
    m_times++;
    m_count = 0;
    m_isSaving = true;

    CreateMultiFile();
    
    m_threadSaved = std::make_unique<std::thread>(runSavedToDisk, this);
}

void CHelperStreamSave::SetFrameInfo(const int &width, const int &height, const int &channels, const int &elemBytes)
{
    m_width = width;
    m_height = height;
    m_channels = channels;
    m_elemBytes = elemBytes;
}

bool CHelperStreamSave::SavingFrame(TUCAM_FRAME &frame)
{
    if (!Append_FileBuffer(frame.pBuffer + frame.usHeader, frame.uiImgSize))
    {
        return false;
    }

    ++m_count;
    ++m_stackCount;

    if (m_stacks == m_stackCount)
    {
        DestroyMultiFile(false);
        CreateMultiFile(false);
    }

    // Finished 
    if (m_count >= m_frames)
    {
        m_isSaving = false;

        if (nullptr != m_msgWin)
        {
            m_msgWin->PostMessage(WM_MSG_SAVE_STOP, (WPARAM)m_count, (LPARAM)m_frames);
        }
    }

    return true;
}

void __cdecl CHelperStreamSave::runSavedToDisk(void *param)
{
    auto helper = (CHelperStreamSave *)param;
    auto helperQueue = helper->m_helperQueue;

    if (nullptr == helper || nullptr == helperQueue)
    {
        return;
    }

    while (helper->IsSaving())
    {
        // 1.Get the buffer from the output queue
        auto block = helperQueue->GetBlockFromQueueOutput();
/*
        CString text;
        text.Format(_T("runSavedToDisk====output:%d id:%d \n"), helperQueue->GetNumsQueueOutput(), block->getID());
        OutputDebugString(text);
 */      
        // 2.Save to disk
        auto frame = (PTUCAM_FRAME)block->getDataPtr();
        helper->SavingFrame(*frame);
        
        // 3.Delivery block to queue input
        helperQueue->DeliveryBlockToQueueInput(block);
    }
}

bool CHelperStreamSave::CreateMultiFile(bool init /*= true*/)
{
    char captureName[64] = { 0 };
   
    m_stackCount = 0;

    if (TUFMT_TIF & m_format)
    {
        sprintf_s(captureName, "%02d_%02d.tif", m_times, m_count);
    }
    else if ((TUFMT_RAW & m_format) && (m_stacks > 1))
    {
        m_lastCount = m_count;
        sprintf_s(captureName, "%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", m_times, m_count, m_stacks, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
    }
    else
    {
        sprintf_s(captureName, "%02d_%02d-w_%d-h_%d-Mono%d.raw", m_times, m_count, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
    }

    auto filePath = m_path + "\\" + m_name + "_" + captureName;

    if (init)
    {
        Init_MultiFile((char *)filePath.c_str(), m_width, m_height, m_channels, 2 == m_elemBytes ? 16 : 8, m_stacks);
    }
    else
    {
        Open_MultiFile((char *)filePath.c_str());
    }

    return true;
}

void CHelperStreamSave::DestroyMultiFile(bool unInit /*= true*/)
{
    if (unInit)
    {
        Uninit_MultiFile();
    }
    else
    {
        Close_MultiFile();
    }

    if ((TUFMT_RAW & m_format) && m_stackCount > 1 && (m_stackCount != m_stacks))
    {
        char newName[64] = { 0 };
        char oldName[64] = { 0 };

        sprintf_s(oldName, "%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", m_times, m_lastCount, m_stacks, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
        sprintf_s(newName, "%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", m_times, m_lastCount, m_stackCount, m_width, m_height, 2 == m_elemBytes ? 16 : 8);

        auto oldPath = m_path + "\\" + m_name + "_" + oldName;
        auto newPath = m_path + "\\" + m_name + "_" + newName;
        rename(oldPath.c_str(), newPath.c_str());
    }
}