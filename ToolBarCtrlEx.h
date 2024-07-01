#if !defined(AFX_TOOLBARCTRLEX_H__3E87D212_D4A1_429D_A0B2_C365F137DECC__INCLUDED_)
#define AFX_TOOLBARCTRLEX_H__3E87D212_D4A1_429D_A0B2_C365F137DECC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ToolBarCtrlEx.h : header file
//

#include "afxpriv.h"
/////////////////////////////////////////////////////////////////////////////
// CToolBarCtrlEx window

class CToolBarCtrlEx : public CToolBar
{
// Construction
public:
	CToolBarCtrlEx();
	void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CToolBarCtrlEx)
	//}}AFX_VIRTUAL
// Implementation
public:
	virtual ~CToolBarCtrlEx();

	// Generated message map functions
protected:
	//{{AFX_MSG(CToolBarCtrlEx)
		afx_msg LRESULT OnIdleUpdateCmdUI(WPARAM wParam, LPARAM lParam);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TOOLBARCTRLEX_H__3E87D212_D4A1_429D_A0B2_C365F137DECC__INCLUDED_)
