
#if !defined(AFX_EDITH_H__32928658_4289_43F1_BFB2_BC0509A56D9C__INCLUDED_)
#define AFX_EDITH_H__32928658_4289_43F1_BFB2_BC0509A56D9C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// EditH.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CEditH window

class CEditH : public CEdit
{
// Construction
public:
	CEditH();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEditH)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CEditH();
	void ParseCmd(LPCTSTR pCmdStr);

	// Generated message map functions
protected:
	//{{AFX_MSG(CEditH)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_EDITH_H__32928658_4289_43F1_BFB2_BC0509A56D9C__INCLUDED_)
