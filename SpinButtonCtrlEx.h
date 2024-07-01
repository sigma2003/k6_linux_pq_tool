#if !defined(AFX_SPINBUTTONCTRLEX_H__40F6B4E1_AEAB_4038_83E6_82BD370DEB7A__INCLUDED_)
#define AFX_SPINBUTTONCTRLEX_H__40F6B4E1_AEAB_4038_83E6_82BD370DEB7A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SpinButtonCtrlEx.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSpinButtonCtrlEx window

class CSpinButtonCtrlEx : public CSpinButtonCtrl
{
// Construction
public:
	CSpinButtonCtrlEx();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSpinButtonCtrlEx)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CSpinButtonCtrlEx();

	// Generated message map functions
protected:
	//{{AFX_MSG(CSpinButtonCtrlEx)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SPINBUTTONCTRLEX_H__40F6B4E1_AEAB_4038_83E6_82BD370DEB7A__INCLUDED_)
