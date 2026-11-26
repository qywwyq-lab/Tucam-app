#pragma once

#include <thread>

#include "HelperQueue.h"
#include "HelperImageSave.h"

using ThreadPtr = std::unique_ptr<std::thread>;

class CHelperStreamSave : public CHelperImageSave
{
public:
    CHelperStreamSave(CWnd *msgWin, const TUCAM_OPEN &opCam);
    ~CHelperStreamSave();

    virtual void StopSaving();
    virtual void StartSaving();
    virtual bool SavingFrame(TUCAM_FRAME &frame);

    void SetFrameInfo(const int &width, const int &height, const int &channels, const int &elemBytes);

    inline void SetHelperQueuePointer(CHelperQueue *helperQueue) { m_helperQueue = helperQueue; }

    static void __cdecl runSavedToDisk(void *param);

protected:

    bool CreateMultiFile(bool init = true);
    void DestroyMultiFile(bool unInit = true);

    int m_lastCount;
    int m_stackCount;   

    int m_width;
    int m_height;
    int m_channels;
    int m_elemBytes;

    ThreadPtr m_threadSaved;        // The save to disk thread pointer
    CHelperQueue *m_helperQueue;    // The helper queue object pointer
};

using HelperStreamSavePtr = std::unique_ptr<CHelperStreamSave>;
