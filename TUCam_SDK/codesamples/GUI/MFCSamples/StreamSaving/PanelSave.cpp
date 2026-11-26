// PanelSave.cpp : implementation file
//

#include "stdafx.h"
#include "StreamSaving.h"
#include "PanelSave.h"
#include "afxdialogex.h"

#include "HelperRam.h"

#define TUIMG_RAWHEADER 0x58 
#define TUIMG_SAVE_RAWHEADER 0x400 

// CPanelSave dialog

IMPLEMENT_DYNAMIC(CPanelSave, CDialogEx)

CPanelSave::CPanelSave(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_SAVE, pParent)
    , m_helperCamera(nullptr)
    , m_helperSave(nullptr)
    , m_path(_T(""))
    , m_name(_T(""))
    , m_frames(1)
    , m_stacks(1)
    , m_buffers(0)
    , m_numUnderrun(0)
{

}

CPanelSave::~CPanelSave()
{
    m_helperSave = nullptr;
    m_helperCamera = nullptr;
}

void CPanelSave::ResetFps()
{
    m_helperFps.Reset();
}

double CPanelSave::GetGrabingFrameRate()
{
    return m_helperFps.GetFps();
}

void CPanelSave::EnablePanel()
{
    auto enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_BROWSE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_NAME)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_NAME)->EnableWindow(enabled);
    GetDlgItem(IDC_COMBO_FORMAT)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_STACKS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_STACKS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_STACKS)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_BUFFERS)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_BUFFERS)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_BUFFERS)->EnableWindow(enabled);

    GetDlgItem(IDC_LABEL_MAX)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_NOTICE)->EnableWindow(enabled);
}

void CPanelSave::UpdateValue()
{
    if (nullptr != m_helperCamera)
    {
        TUCAM_TRIGGER_ATTR triIn;
        m_helperCamera->GetTrigger(triIn);
        m_buffers = triIn.nBufFrames;
    }

    if (nullptr != m_helperSave)
    {
        auto format = m_helperSave->GetFormat();
        m_format.SetCurSel(format == TUFMT_TIF ? 0 : 1);

        m_frames = m_helperSave->GetFrames();
        m_stacks = m_helperSave->GetStacks();

        auto name = m_helperSave->GetName();
        std::wstring wName(name.begin(), name.end());
        m_name = wName.c_str();

        auto path = m_helperSave->GetPath();
        std::wstring wPath(path.begin(), path.end());
        m_path = wPath.c_str();
    }

    UpdateData(FALSE);
}

void CPanelSave::UpdateSaveFormat()
{
    m_format.ResetContent();

    m_format.AddString(_T("Tiff"));
    m_format.AddString(_T("Raw"));

    // Set default format is tiff
    m_format.SetCurSel(0);
}

void CPanelSave::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperStreamSave>(this, opCam);

        // Register raw data callback function
        // Stream saving must use this call back function
        helper->RegisterCallbackRawData(OnCallbackRawData, this);

        // Set default buffer numbers
        TUCAM_TRIGGER_ATTR triIn;
        helper->GetTrigger(triIn);
        triIn.nBufFrames = 3;
        helper->SetTrigger(triIn);
    }

    m_helperCamera = helper; 
}

void CPanelSave::OnCallbackRawData(void *contex)
{
    auto pIn = (CPanelSave *)contex;
    
    if (nullptr == pIn || nullptr == pIn->m_helperCamera || nullptr == pIn->m_helperSave)
    {
        return;
    }

    // 1.Get the frame from sdk
    TUCAM_RAWIMG_HEADER frame;
    if (!pIn->m_helperCamera->GetCallbackRawData(&frame))
    {
        pIn->m_helperFps.UpdateFrameRate(false);
        return;
    }

    // 2.Update the frame rate
    pIn->m_helperFps.UpdateFrameRate();

    // 3.Determine whether to save or not
    if (!pIn->m_helperSave->IsSaving())
    {
        return;
    }

    // 4.Get the buffer from the input queue
    auto block = pIn->m_helperQueue.GetBlockFromQueueInput();
    if (nullptr == block || nullptr == block->getDataPtr())
    {
        // Underrun frame
        ++pIn->m_numUnderrun;
        return;
    }
/*
    CString text;
    text.Format(_T("OnCallbackRawData====input:%d id:%d underrun:%d\n"), pIn->m_helperQueue.GetNumsQueueOutput(), block->getID(), pIn->m_numUnderrun);
    OutputDebugString(text);
*/
    // 5.Put the copied frame buffer into the output queue
    pIn->CopyFrame(block, &frame);

    // 6.Delivery block to queue output
    pIn->m_helperQueue.DeliveryBlockToQueueOutput(block);
}

void CPanelSave::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PATH, m_path);
    DDX_Text(pDX, IDC_EDIT_NAME, m_name);
    DDX_Text(pDX, IDC_EDIT_FRAMES, m_frames);
    DDX_Text(pDX, IDC_EDIT_STACKS, m_stacks);
    DDX_Text(pDX, IDC_EDIT_BUFFERS, m_buffers);
    DDX_Control(pDX, IDC_COMBO_FORMAT, m_format);
}

BOOL CPanelSave::PreTranslateMessage(MSG* pMsg)
{
    if (pMsg->wParam == VK_ESCAPE)
    {
        return TRUE;
    }

    if (pMsg->wParam == VK_RETURN)
    {
        switch (GetFocus()->GetDlgCtrlID())
        {
        case IDC_EDIT_NAME:
            UpdateData();
            SetImageSaveName(m_name);
            break;

        case IDC_EDIT_FRAMES:
            UpdateData();
            SetImageSaveFrames(m_frames);
            break;

        case IDC_EDIT_STACKS:
            UpdateData();
            SetImageSaveStacks(m_stacks);
            break;

        case IDC_EDIT_BUFFERS:
            UpdateData();
            SetBufferNumbers(m_buffers);
            break;

        default:
            break;
        }

        return TRUE;
    }

    return CDialogEx::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CPanelSave, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_SAVE, &CPanelSave::OnBnClickedButtonSave)
    ON_BN_CLICKED(IDC_BUTTON_BROWSE, &CPanelSave::OnBnClickedButtonBrowse)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FRAMES, &CPanelSave::OnDeltaposSpinFrames)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_STACKS, &CPanelSave::OnDeltaposSpinStacks)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_BUFFERS, &CPanelSave::OnDeltaposSpinBuffers)
    ON_CBN_SELCHANGE(IDC_COMBO_FORMAT, &CPanelSave::OnCbnSelchangeComboFormat)
    ON_MESSAGE(WM_MSG_SAVE_STOP, &CPanelSave::OnMessageSaveStop)
END_MESSAGE_MAP()


// CPanelSave message handlers


void CPanelSave::OnBnClickedButtonSave()
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    if (m_helperSave->IsSaving())
    {
        StopSaving();
    }
    else
    {
        StartSaving();
    }    
}

void CPanelSave::OnBnClickedButtonBrowse()
{
    BROWSEINFO bi;
    ITEMIDLIST *pidl;
    TCHAR dir[MAX_PATH];

    bi.hwndOwner = NULL;
    bi.pidlRoot = NULL;
    bi.pszDisplayName = dir;
    bi.lpszTitle = _T("Select a directory");
    bi.ulFlags = 80; /*BIF_RETURNONLYFSDIRS*/
    bi.lpfn = NULL;
    bi.lParam = 0;
    bi.iImage = 0;

    pidl = (ITEMIDLIST *)SHBrowseForFolder(&bi);

    if (pidl && SHGetPathFromIDList(pidl, dir))
    {
        if (dir[3])
        {
            _tcscat_s(dir, _T("\\"));
        }

        GetDlgItem(IDC_EDIT_PATH)->SetWindowText(dir);

        SetImageSavePath(dir);
    }
}

void CPanelSave::OnCbnSelchangeComboFormat()
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    if (1 == m_format.GetCurSel())
    {
        m_helperSave->SetFormat(TUFMT_RAW);
    }
    else
    {
        m_helperSave->SetFormat(TUFMT_TIF);
    }
}

void CPanelSave::OnDeltaposSpinFrames(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);

    m_frames = GetDlgItemInt(IDC_EDIT_FRAMES);

    if (pNMUpDown->iDelta < 0)
    {
        m_frames += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_frames <= 1)
        {
            return;
        }

        m_frames -= 1;
    }

    CString text;
    text.Format(_T("%d"), m_frames);
    GetDlgItem(IDC_EDIT_FRAMES)->SetWindowText(text);

    SetImageSaveFrames(m_frames);

    *pResult = 0;
}

void CPanelSave::OnDeltaposSpinStacks(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    m_stacks = GetDlgItemInt(IDC_EDIT_STACKS);

    if (pNMUpDown->iDelta < 0)
    {
        m_stacks += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (m_stacks <= 1)
        {
            return;
        }

        m_stacks -= 1;
    }

    CString text;
    text.Format(_T("%d"), m_stacks);
    GetDlgItem(IDC_EDIT_STACKS)->SetWindowText(text);

    SetImageSaveStacks(m_stacks);

    *pResult = 0;
}

void CPanelSave::OnDeltaposSpinBuffers(NMHDR *pNMHDR, LRESULT *pResult)
{
    LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
    
    // Add your control notification handler code here
    m_buffers = GetDlgItemInt(IDC_EDIT_BUFFERS);

    if (pNMUpDown->iDelta < 0)
    {
        m_buffers += 1;
    }
    else if (pNMUpDown->iDelta > 0)
    {
        if (3 == m_buffers)
        {
            return;
        }

        if (m_buffers < 3)
        {
            m_buffers = 3;
        }
        else
        {
            m_buffers -= 1;
        }
    }

    SetBufferNumbers(m_buffers);

    *pResult = 0;
}

LRESULT CPanelSave::OnMessageSaveStop(WPARAM wparam, LPARAM lparam)
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->StopSaving();
    }

    EnablePanel();

    return 0L;
}

void CPanelSave::SetImageSavePath(const CString &dir)
{
    std::wstring wPath(dir.GetString());

    std::string path(wPath.begin(), wPath.end());
    m_helperSave->SetPath(path);
}

void CPanelSave::SetImageSaveName(const CString &name)
{
    std::wstring wName(name.GetString());

    std::string imgName(wName.begin(), wName.end());
    m_helperSave->SetName(imgName);
}

void CPanelSave::SetImageSaveFrames(const int &frames)
{
    m_helperSave->SetFrames(frames);
}

void CPanelSave::SetImageSaveStacks(const int &stacks)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // 1.Calculate if the remaining memory is sufficient
    CHelperRam ram;
    auto framesBytes = m_helperCamera->GetFrameBytes();
    auto keepBytes = ram.GetNeedRamBytes(framesBytes, m_buffers);
    auto frames4GB = (int)ram.GetFrames(4294967296, framesBytes);   // 4GB
    auto framesMax = (int)ram.GetToBeSavedFramesMax(framesBytes, (m_helperCamera->IsCapturing() ? keepBytes : (keepBytes << 1)));

    m_stacks = min(stacks, frames4GB);
    m_stacks = min(m_stacks, (framesMax >> 1));

    CString text;
    text.Format(_T("%d"), m_stacks);
    GetDlgItem(IDC_EDIT_STACKS)->SetWindowText(text);
    
    m_helperSave->SetStacks(m_stacks);
}

void CPanelSave::SetImageSaveFormat(const int &format)
{
    int savedFmt = (0 == format) ? TUFMT_TIF : TUFMT_RAW;

    m_helperSave->SetFormat(savedFmt);
}

void CPanelSave::StopSaving()
{
    if (nullptr == m_helperSave || !m_helperSave->IsSaving())
    {
        return;
    }

    m_helperSave->StopSaving();
    m_helperQueue.RevokeBuffer();
}

void CPanelSave::StartSaving()
{
    if (nullptr == m_helperSave || nullptr == m_helperCamera)
    {
        return;
    }

    UpdateData();

    // Set saving parameter
    SetImageSaveName(m_name);
    SetImageSaveStacks(m_stacks);
    SetImageSaveFrames(m_frames);
    SetImageSaveFormat(m_format.GetCurSel());

    auto path = m_helperSave->GetPath();
    std::wstring wPath(path.begin(), path.end());
    CString filePath(wPath.c_str());

    // Whether the folder exists, create if it does not exist
    if (!PathIsDirectory(filePath))
    {
        CreateDirectory(filePath, NULL);
    }

    // Create helper queue buffer
    auto frameBytes = m_helperCamera->GetFrameBytes();
    m_helperQueue.RevokeBuffer();
    if (!m_helperQueue.AllocAndAnnounceBuffer(frameBytes, m_buffers))
    {
        AfxMessageBox(_T("Create memory buffer failed!"));
        return;
    }

    m_numUnderrun = 0;
    
    m_helperSave->SetHelperQueuePointer(&m_helperQueue);
    m_helperSave->SetFrameInfo(m_helperCamera->GetFrameWidth(), m_helperCamera->GetFrameHeight(), m_helperCamera->GetFrameChannels(), m_helperCamera->GetFrameElemBytes());
    m_helperSave->StartSaving();
    EnablePanel();
}

void CPanelSave::SetBufferNumbers(const int &frames)
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    // 1.Data acquisition must be stopped before changing the buffer
    bool isLiving = m_helperCamera->IsCapturing();
    if (isLiving)
    {
        m_helperCamera->StopCapturing();
    }

    // 2.Calculate if the remaining memory is sufficient
    CHelperRam ram;
    auto framesBytes = m_helperCamera->GetFrameBytes();
    auto keepBytes = ram.GetNeedRamBytes(framesBytes, m_stacks);
    auto framesMax = (int)ram.GetToBeSavedFramesMax(framesBytes, keepBytes);

    m_buffers = max(frames, 3);
    m_buffers = min(m_buffers, (framesMax >> 1)); // SDK need buffers and application need buffers
    
    CString text;
    text.Format(_T("%d"), m_buffers);
    GetDlgItem(IDC_EDIT_BUFFERS)->SetWindowText(text);

    // 3.Set the buffer numbers into sdk
    TUCAM_TRIGGER_ATTR triAttr;
    m_helperCamera->GetTrigger(triAttr);
    triAttr.nBufFrames = m_buffers;
    m_helperCamera->SetTrigger(triAttr);

    // 4.Restore the acquisition status before the change
    if (isLiving)
    {
        m_helperCamera->StartCapturing();
    }
}

void CPanelSave::CopyFrame(DataBlock *block, PTUCAM_RAWIMG_HEADER src)
{
    auto data = block->getDataPtr();
    auto dst = (PTUCAM_FRAME)data;

    // Raw data channel value is 1
    dst->ucChannels = 1;
    dst->usHeader = 1024;
    dst->ucDepth = src->ucDepth;
    dst->usWidth = src->usWidth;
    dst->usHeight = src->usHeight;    
    dst->ucElemBytes = src->ucElemBytes;
    dst->uiWidthStep = dst->usWidth * dst->ucElemBytes * dst->ucChannels;
    dst->uiImgSize = dst->uiWidthStep * dst->usHeight;
    dst->pBuffer = (PUCHAR)data;

    int fixSrcPos = (dst->uiWidthStep << 1) + TUIMG_SAVE_RAWHEADER;
    int fixDstPos = TUIMG_SAVE_RAWHEADER;

    // Flip and Copy
    fixSrcPos = (src->usHeight - 3) * dst->uiWidthStep + TUIMG_SAVE_RAWHEADER;
    fixDstPos = fixSrcPos + (dst->uiWidthStep << 1);
    memcpy(dst->pBuffer + dst->usHeader, src->pImgData, src->uiImgSize);

    // fix header
    if (dst->uiWidthStep > TUIMG_RAWHEADER)
    {
        memcpy(dst->pBuffer + dst->usHeader, src->pImgData + fixSrcPos, TUIMG_RAWHEADER);
    }
/*
    FlipVertically(dst, src, dst->uiWidthStep);
  
    auto data = block->getDataPtr();
    auto dst = (PTUCAM_RAWIMG_HEADER)data;

    memcpy(data, src, sizeof(TUCAM_RAWIMG_HEADER));
    
    dst->ucChannels = 1;
    dst->pImgData = (PUCHAR)data;
    
    int widthStep = dst->usWidth * dst->ucElemBytes * dst->ucChannels;

    int fixSrcPos = (widthStep << 1) + TUIMG_SAVE_RAWHEADER;
    int fixDstPos = TUIMG_SAVE_RAWHEADER;

    // Flip and Copy
    fixSrcPos = (src->usHeight - 3) * widthStep + TUIMG_SAVE_RAWHEADER;
    fixDstPos = fixSrcPos + (widthStep << 1);
    FlipVertically(dst, src, widthStep, TUIMG_SAVE_RAWHEADER);

    // fix header
    if (widthStep > TUIMG_RAWHEADER)
    {
        memcpy(dst->pImgData + fixDstPos, dst->pImgData + fixSrcPos, TUIMG_RAWHEADER);
    }
 */
}

bool CPanelSave::FlipVertically(PTUCAM_FRAME dst, PTUCAM_RAWIMG_HEADER src, const int &widthStep)
{
    if (NULL == dst || NULL == dst->pBuffer || NULL == src || NULL == src->pImgData)
    {
        return false;
    }

    auto i = 0;
    auto height = src->usHeight;

    unsigned char *head = nullptr;
    unsigned char *tail = nullptr;

    head = dst->pBuffer + dst->usHeader;
    tail = src->pImgData + (height - 1) * widthStep;

    for (i = 0; i < height; ++i)
    {
        memcpy(head, tail, widthStep);

        head += widthStep;
        tail -= widthStep;
    }

    return true;
}