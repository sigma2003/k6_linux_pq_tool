#if !defined(AFX_LISTITEMEDIT_H__83A2F928_EF48_4214_A76A_5B0214FC8257__INCLUDED_)
#define AFX_LISTITEMEDIT_H__83A2F928_EF48_4214_A76A_5B0214FC8257__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListItemEdit.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListItemEdit window

class CListItemEdit : public CEdit
{
// Construction
public:
	CListItemEdit();

// Attributes
protected:
	BOOL m_bInputValid;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListItemEdit)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListItemEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CListItemEdit)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTITEMEDIT_H__83A2F928_EF48_4214_A76A_5B0214FC8257__INCLUDED_)
