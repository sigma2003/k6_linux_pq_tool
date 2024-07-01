#if !defined(AFX_GAMMADLG_H__E44263E9_6CF2_4ADA_9E6F_43EF7FFD61CC__INCLUDED_)
#define AFX_GAMMADLG_H__E44263E9_6CF2_4ADA_9E6F_43EF7FFD61CC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGammaDlg dialog

class CGammaDlg : public CDialog
{
// Construction
public:
	CGammaDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CGammaDlg();

// Dialog Data
	//{{AFX_DATA(CGammaDlg)
	enum { IDD = IDD_DIALOG_GAMMA };
	CTabCtrl	m_ctrlTabGamma;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CDialog *m_pDlgGamma[5];
	int m_nCurTab;
	void CreateSubWindow(int nTabIndex);

	// Generated message map functions
	//{{AFX_MSG(CGammaDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeTabGamma(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMADLG_H__E44263E9_6CF2_4ADA_9E6F_43EF7FFD61CC__INCLUDED_)
