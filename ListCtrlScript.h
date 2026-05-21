#if !defined(AFX_LISTCTRLSCRIPT_H__EAC72233_AB4E_477D_9235_CBD4CE7C0FE8__INCLUDED_)
#define AFX_LISTCTRLSCRIPT_H__EAC72233_AB4E_477D_9235_CBD4CE7C0FE8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListCtrlScript.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CListCtrlScript window

class CListCtrlScript : public CListCtrl
{
// Construction
public:
	CListCtrlScript();

// Attributes
protected:
	void ItemMove(UINT nDirect);
	void DeleteSelItem();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListCtrlScript)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListCtrlScript();

	// Generated message map functions
protected:
	//{{AFX_MSG(CListCtrlScript)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTCTRLSCRIPT_H__EAC72233_AB4E_477D_9235_CBD4CE7C0FE8__INCLUDED_)
