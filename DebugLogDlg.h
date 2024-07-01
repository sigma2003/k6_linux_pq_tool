#if !defined(AFX_DEBUGLOGDLG_H__DE88E7E1_9B13_42EC_9316_70BFAD65E456__INCLUDED_)
#define AFX_DEBUGLOGDLG_H__DE88E7E1_9B13_42EC_9316_70BFAD65E456__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugLogDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDebugLogDlg dialog

class CDebugLogDlg : public CDialog
{
// Construction
public:
	CDebugLogDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugLogDlg)
	enum { IDD = IDD_DIALOG_DEBUG_LOG };
	CEdit	m_edtRevice;
	CEdit	m_edtDebugLog;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugLogDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CRect m_rectListLog;
	CSize m_cxBoderSizeLeftTop, m_cxBoderSizeRightBottom;
	BOOL m_bInitialed;
	
	void AddLog(char* str);

	// Generated message map functions
	//{{AFX_MSG(CDebugLogDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnChangeEditRecive();
	afx_msg void OnBtnCleanLog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGLOGDLG_H__DE88E7E1_9B13_42EC_9316_70BFAD65E456__INCLUDED_)
