#pragma once

#include <string>
#include <memory>

// Import camera api defined header file
#include "../sdk/inc/TUCamApi.h"

#define WM_MSG_SAVE_STOP (WM_USER + 0x301)
#define WM_MSG_SAVE_START (WM_USER + 0x300)

class CHelperImageSave
{
public:
    CHelperImageSave(CWnd *msgWin, const TUCAM_OPEN &opCam);
    virtual ~CHelperImageSave();

    virtual void StopSaving();
    virtual void StartSaving();
    virtual bool SavingFrame(TUCAM_FRAME &frame);

    inline bool IsSaving() { return m_isSaving; }
    inline int GetFormat() { return m_format; }
    inline int GetFrames() { return m_frames; }
    inline int GetStacks() { return m_stacks; }
    inline int GetSavedNums() { return m_count; }
    inline std::string GetName() { return m_name; }
    inline std::string GetPath() { return m_path; }

    inline void SetFormat(const int &format)
    {
        if (TUFMT_TIF != format && TUFMT_RAW != format)
        {
            return;
        }

        m_format = format;
    }

    inline void SetFrames(const int &frames = 1)
    {
        m_frames = (frames < 1) ? 1 : frames;
    }

    inline void SetStacks(const int &stacks = 1)
    {
        m_stacks = (stacks < 1) ? 1 : stacks;
    }

    inline void SetPath(const std::string &path)
    {
        m_path = path.empty() ? ".\\" : path;
    }

    inline void SetName(const std::string &name)
    {
        m_name = name.empty() ? ".\\" : name;
    }

    inline void SetHandleParameter(const TUCAM_OPEN &opCam) { m_opCam = opCam; }

protected:

    void InitParameters();

    CWnd *m_msgWin;         // the window handle of message send to

    bool m_isSaving;        // is saving image

    int m_count;            // the number of saved frames
    int m_times;            // saved times
    int m_format;           // saved format
    int m_frames;           // number of frames saved
    int m_stacks;           // number of frames stack per file
    std::string m_path;     // the image saving path
    std::string m_name;     // the image saving name

    TUCAM_OPEN m_opCam;     // the opened camera handle parameter
};

using HelperImageSavePtr = std::unique_ptr<CHelperImageSave>;
