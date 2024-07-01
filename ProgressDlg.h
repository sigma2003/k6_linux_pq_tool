#if !defined(AFX_PROGRESSDLG_H__F6A5101A_772B_4BBD_9AAF_EB276C858670__INCLUDED_)
#define AFX_PROGRESSDLG_H__F6A5101A_772B_4BBD_9AAF_EB276C858670__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ProgressDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CProgressDlg dialog

class CProgressDlg : public CDialog
{
// Construction
public:
	CProgressDlg(CWnd* pParent = NULL);   // standard constructor

	//CStatic* m_pStaticMsg;
	CProgressCtrl* m_pProgress;
	CStatic* m_pStaticPercent;

// Dialog Data
	//{{AFX_DATA(CProgressDlg)
	enum { IDD = IDD_DIALOG_PROGRESSDLG };
	CStatic	m_ctrlStaticPercent;
	CProgressCtrl	m_ctrlProgress;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CProgressDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CProgressDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PROGRESSDLG_H__F6A5101A_772B_4BBD_9AAF_EB276C858670__INCLUDED_)
