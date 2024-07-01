#if !defined(AFX_DEBUGMISCDLG_H__0523863C_8B76_4D1D_8481_1E5DA3F27C61__INCLUDED_)
#define AFX_DEBUGMISCDLG_H__0523863C_8B76_4D1D_8481_1E5DA3F27C61__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugMiscDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDebugMiscDlg dialog

class CDebugMiscDlg : public CDialog
{
// Construction
public:
	CDebugMiscDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugMiscDlg)
	enum { IDD = IDD_DIALOG_DEBUG_MISC };
	CString	m_strBMax;
	CString	m_strBMax2;
	CString	m_strBMin;
	CString	m_strBMin2;
	CString	m_strGMax;
	CString	m_strGMax2;
	CString	m_strGMin;
	CString	m_strGMin2;
	CString	m_strRMax;
	CString	m_strRMax2;
	CString	m_strRMin;
	CString	m_strRMin2;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugMiscDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	__int64 m_nFileLength;

	void GetSearch();
	static void CALLBACK GetDataCall(CWnd* pParentWnd);

	// Generated message map functions
	//{{AFX_MSG(CDebugMiscDlg)
	afx_msg void OnVirtualPanel();
	afx_msg void OnSchWnd();
	afx_msg void OnSchAll();
	afx_msg void OnFileLoad();
	afx_msg void OnCut();
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGMISCDLG_H__0523863C_8B76_4D1D_8481_1E5DA3F27C61__INCLUDED_)
