
#if !defined(AFX_HSHARPNESSDARKITEMDLG_H__289BB084_515B_45EB_8802_04348F1EFC1E__INCLUDED_)
#define AFX_HSHARPNESSDARKITEMDLG_H__289BB084_515B_45EB_8802_04348F1EFC1E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HSharpnessDarkItemDlg.h : header file
//

typedef struct _H_SHARPNESS_DARK_BASE
{
	int bEnable;
	int nTh[4];
	int nFac[4];
	int nSlope[5];
} HSHARPDKBASE, *LPHSHARPDKBASE, HSHRP_DARK_DATA, *LPHSHRP_DARK_DATA;

/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDarkItemDlg dialog

class CHSharpnessDarkItemDlg : public CDialog
{
// Construction
public:
	CHSharpnessDarkItemDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CHSharpnessDlg;

// Dialog Data
	//{{AFX_DATA(CHSharpnessDarkItemDlg)
	enum { IDD = IDD_DIALOG_H_SHARPNESS_DARK_ITEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHSharpnessDarkItemDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void CalcSlope(int nPt);
	void UpdateUI();

	// Generated message map functions
	//{{AFX_MSG(CHSharpnessDarkItemDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HSHARPNESSDARKITEMDLG_H__289BB084_515B_45EB_8802_04348F1EFC1E__INCLUDED_)
