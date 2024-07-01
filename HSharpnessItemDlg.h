#if !defined(AFX_HSHARPNESSITEMDLG_H__F69DD5BA_03ED_464F_9589_DE56BFF73DCE__INCLUDED_)
#define AFX_HSHARPNESSITEMDLG_H__F69DD5BA_03ED_464F_9589_DE56BFF73DCE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HSharpnessItemDlg.h : header file
//

typedef struct _HSHARPNESS_POINT
{
	POINT npt0;
	POINT npt1;
	POINT npt2;
	POINT npt3;
}HSHARPPT, *LPHSHARPPT;

typedef struct _H_SHARPNESS_BASE
{
	int nFac0;
	int nFac1;
	int nFac2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nOSLimit;
	int nUSLimit;
	unsigned char ucOSLimit[4];
	unsigned char ucUSLimit[4];
} HSHARPBASE, *LPHSHARPBASE;

typedef struct _H_SHRP_DATA
{
	HSHARPBASE hshrp[2][3];
} HSHRP_DATA, *LPHSHRP_DATA;

typedef struct
{
	int nFac0;
	int nFac1;
	int nFac2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int oversht;
	int undersht;
} HSHARPPARAM;

/////////////////////////////////////////////////////////////////////////////
// CHSharpnessItemDlg dialog

class CHSharpnessItemDlg : public CDialog
{
// Construction
public:
	CHSharpnessItemDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CHSharpnessDlg;

// Dialog Data
	//{{AFX_DATA(CHSharpnessItemDlg)
	enum { IDD = IDD_DIALOG_H_SHARPNESS_ITEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHSharpnessItemDlg)
	public:
		virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
		virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nType;
	HSHARPPT m_hshrpPT;
	void UpdateUI();
	void CalcRegToPointAndUpdateUI(BOOL bEnableFix = TRUE);

	// Generated message map functions
	//{{AFX_MSG(CHSharpnessItemDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HSHARPNESSITEMDLG_H__F69DD5BA_03ED_464F_9589_DE56BFF73DCE__INCLUDED_)
