#pragma once

class Raminfo : public CDialog
{
	DECLARE_DYNAMIC(Raminfo)

public:
	Raminfo(CWnd* pParent = NULL);
	virtual ~Raminfo();

	enum { IDD = IDD_DLGRAM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	DECLARE_MESSAGE_MAP()

private:
	float m_fActual;
	UINT m_nPercent;
	int frameNumber;

	void UpdateUI();
	void EnabledMemorySetControl();
	void UpdateFrameNumber();
	void SetActualEditText();

	afx_msg void OnBnClickedRadioActual();
	afx_msg void OnBnClickedRadioPercent();
	afx_msg void OnEnChangeEdtPercent();
	afx_msg void OnDeltaposSpnPercent(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
};
