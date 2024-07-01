/*
*SPDX-FileContributor:  CTitleTree implementation, modify the read/write register address and function.
*/
#if !defined(AFX_TITLETREE_H__7AE090C3_97AA_4D1E_87E8_7602DF8F36BC__INCLUDED_)
#define AFX_TITLETREE_H__7AE090C3_97AA_4D1E_87E8_7602DF8F36BC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TitleTree.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTitleTree view

class CTitleTree : public CTreeView
{
protected:
	CTitleTree();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CTitleTree)

// Attributes
public:
	void AddAllItems(CWnd* pWnd, int nActiveDlgID);
	void DelAllItems(BOOL bSkipSetupPage=FALSE);
	BOOL GetCurID(UINT &nID);
	BOOL SetIDPage(UINT nID);

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTitleTree)
	protected:
	virtual void OnDraw(CDC* pDC);      // overridden to draw this view
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL m_bPreventSelChange;
	void SetDlgViewSize();
	virtual ~CTitleTree();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
protected:
	//{{AFX_MSG(CTitleTree)
	afx_msg void OnSelchanged(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TITLETREE_H__7AE090C3_97AA_4D1E_87E8_7602DF8F36BC__INCLUDED_)
