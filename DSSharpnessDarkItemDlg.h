#if !defined(AFX_DSSHARPNESSDARKITEMDLG_H__6B7D0575_36B9_4CE4_8E34_B6A9EBA7CBFA__INCLUDED_)
#define AFX_DSSHARPNESSDARKITEMDLG_H__6B7D0575_36B9_4CE4_8E34_B6A9EBA7CBFA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DSSharpnessDarkItemDlg.h : header file
//

typedef struct _DS_SHARPNESS_DARK_BASE
{
	int bEnable;
	int nTh[4];
	int nFac[4];
	int nSlope[5];
} DSSHARPDKBASE, *LPDSSHARPDKBASE, DSSHRP_DARK_DATA, *LPDSSHRP_DARK_DATA;

/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessDarkItemDlg dialog

class CDSSharpnessDarkItemDlg : public CDialog
{
// Construction
public:
	CDSSharpnessDarkItemDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CDSSharpnessDlg;

// Dialog Data
	//{{AFX_DATA(CDSSharpnessDarkItemDlg)
	enum { IDD = IDD_DIALOG_DS_SHARPNESS_DARK_ITEM };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDSSharpnessDarkItemDlg)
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
	//{{AFX_MSG(CDSSharpnessDarkItemDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DSSHARPNESSDARKITEMDLG_H__6B7D0575_36B9_4CE4_8E34_B6A9EBA7CBFA__INCLUDED_)
