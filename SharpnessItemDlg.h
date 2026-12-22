
/*
*SPDX-FileContributor:  CSharpnessItemDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SHARPNESSITEMDLG_H__77A61A46_C1BF_4200_9829_637467DC6FE2__INCLUDED_)
#define AFX_SHARPNESSITEMDLG_H__77A61A46_C1BF_4200_9829_637467DC6FE2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SharpnessItemDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSharpnessItemDlg dialog

typedef struct _SHARPNESS_POINT
{
	POINT npt0;
	POINT npt1;
	POINT npt2;
	POINT npt3;
}SHARPPT, *LPSHARPPT;

typedef struct _SHARPNESS_BASE
{
	int nPx;
	int nPy;
	int nSmooth;
	int nSharpness;
	int nTrans1;
	int nTrans2;
	int nLimit;
	unsigned char ucLimit[4];
	int nSmooth2;
	int nP3x;
} SHARPBASE, *LPSHARPBASE;
typedef struct _SHARPNESS_ORIG
{
	int hl_trans1;
	int hl_trans2;
	int hl_smooth;
	int hl_sharp;
	int hl_limit;
	int hl_pivotx;
	int hl_pivoty;
	int hc_trans1;
	int hc_trans2;
	int hc_smooth;
	int hc_sharp;
	int hc_limit;
	int hc_pivotx;
	int hc_pivoty;
	int hl_smooth2;
	int hl_p3x;
	int hc_smooth2;
	int hc_p3x;
} SHARPORIG;

BOOL IsShrpBaseValid(const SHARPBASE* shrpBase);

class CSharpnessItemDlg : public CDialog
{
// Construction
public:
	CSharpnessItemDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CSharpnessDlg;

// Dialog Data
	//{{AFX_DATA(CSharpnessItemDlg)
	enum { IDD = IDD_DIALOG_SHARPNESS_ITEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSharpnessItemDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	SHARPPT m_shrpPT;
	int m_nLumaChromaType;
	void UpdateUI();
	void CalcRegToPointAndUpdateUI();
	void CalcPointToReg(int nPoint, BOOL bVertical);

	// Generated message map functions
	//{{AFX_MSG(CSharpnessItemDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SHARPNESSITEMDLG_H__77A61A46_C1BF_4200_9829_637467DC6FE2__INCLUDED_)
