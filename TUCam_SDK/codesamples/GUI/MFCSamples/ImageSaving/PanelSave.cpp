// PanelSave.cpp : implementation file
//

#include "stdafx.h"
#include "ImageSaving.h"
#include "PanelSave.h"
#include "afxdialogex.h"
#include "ImageSavingDlg.h"


// CPanelSave1 dialog

IMPLEMENT_DYNAMIC(CPanelSave, CDialogEx)

CPanelSave::CPanelSave(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_PANEL_SAVE, pParent)
    , m_helperCamera(nullptr)
    , m_helperSave(nullptr)
{

}

CPanelSave::~CPanelSave()
{
}


void CPanelSave::EnablePanel()
{
    auto enabled = (nullptr == m_helperCamera || !m_helperCamera->IsOpened()) ? FALSE : TRUE;
    GetDlgItem(IDC_BUTTON_LIVE)->EnableWindow(enabled);


    enabled = (nullptr != m_helperSave) ? TRUE : FALSE;
    enabled = enabled && !m_helperSave->IsSaving();

    GetDlgItem(IDC_BUTTON_SAVE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_PATH)->EnableWindow(enabled);
    GetDlgItem(IDC_BUTTON_BROWSE)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_NAME)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_NAME)->EnableWindow(enabled);

    GetDlgItem(IDC_EDIT_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_SPIN_FRAMES)->EnableWindow(enabled);
    GetDlgItem(IDC_LABEL_FRAMES)->EnableWindow(enabled);
}

void CPanelSave::UpdateValue()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    UpdateLiveButtonText();

    if (nullptr == m_helperSave)
    {
        return;
    }

    m_frames = m_helperSave->GetFrames();

    auto name = m_helperSave->GetName();
    std::wstring wName(name.begin(), name.end());
    m_name = wName.c_str();

    auto path = m_helperSave->GetPath();
    std::wstring wPath(path.begin(), path.end());
    m_path = wPath.c_str();

    UpdateData(FALSE);
}

void CPanelSave::UpdateParameterRange()
{
}

void CPanelSave::SetHelperCameraPointer(CHelperCamera *helper)
{
    if (nullptr != helper)
    {
        auto opCam = helper->GetHandleParameter();
        m_helperSave = std::make_unique<CHelperImageSave>(this, opCam);
        helper->SetHelperSavePointer(m_helperSave.get());
    }

    m_helperCamera = helper;
}

void CPanelSave::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
    DDX_Text(pDX, IDC_EDIT_PATH, m_path);
    DDX_Text(pDX, IDC_EDIT_NAME, m_name);
    DDX_Text(pDX, IDC_EDIT_FRAMES, m_frames);
}


BEGIN_MESSAGE_MAP(CPanelSave, CDialogEx)
    ON_BN_CLICKED(IDC_BUTTON_LIVE, &CPanelSave::OnBnClickedButtonLive)
    ON_BN_CLICKED(IDC_BUTTON_SAVE, &CPanelSave::OnBnClickedButtonSave)
    ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_FRAMES, &CPanelSave::OnDeltaposSpinFrames)
    ON_MESSAGE(WM_MSG_SAVE_STOP, &CPanelSave::OnMessageSaveStop)
END_MESSAGE_MAP()


// CPanelSave1 message handlers


void CPanelSave::OnBnClickedButtonLive()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    if (m_helperCamera->IsCapturing())
    {
        m_helperCamera->StopCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_STOP);
    }
    else
    {
        m_helperCamera->StartCapturing();
        this->GetParent()->PostMessage(WM_MSG_CAPTURE_START);
    }

    UpdateLiveButtonText();
}

void CPanelSave::OnBnClickedButtonSave()
{
    if (nullptr == m_helperSave || m_helperSave->IsSaving())
    {
        return;
    }

    UpdateData();
    SetImageSaveName(m_name);
    SetImageSaveFrames(m_frames);

    auto path = m_helperSave->GetPath();
    std::wstring wPath(path.begin(), path.end());
    CString filePath(wPath.c_str());

    // Whether the folder exists, create if it does not exist
    if (!PathIsDirectory(filePath))
    {
        CreateDirectory(filePath, NULL);
    }

    m_helperSave->StartSaving();
    EnablePanel();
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

LRESULT CPanelSave::OnMessageSaveStop(WPARAM wparam, LPARAM lparam)
{
    EnablePanel();

    return 0L;
}

void CPanelSave::UpdateLiveButtonText()
{
    if (nullptr == m_helperCamera)
    {
        return;
    }

    CString text;
    text = m_helperCamera->IsCapturing() ? _T("Stop") : _T("Live");
    GetDlgItem(IDC_BUTTON_LIVE)->SetWindowText(text);
}

void CPanelSave::SetImageSavePath(const CString &dir)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    std::wstring wPath(dir.GetString());

    std::string path(wPath.begin(), wPath.end());
    m_helperSave->SetPath(path);
}

void CPanelSave::SetImageSaveName(const CString &name)
{
    if (nullptr == m_helperSave)
    {
        return;
    }

    std::wstring wName(name.GetString());

    std::string imgName(wName.begin(), wName.end());
    m_helperSave->SetName(imgName);
}

void CPanelSave::SetImageSaveFrames(const int &frames)
{
    if (nullptr != m_helperSave)
    {
        m_helperSave->SetFrames(frames);
    }
}