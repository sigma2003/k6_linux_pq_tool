#if !defined(AFX_RICHBUTTON_H__E715B8A5_D09D_4B44_94D3_F89E3FD58F02__INCLUDED_)
#define AFX_RICHBUTTON_H__E715B8A5_D09D_4B44_94D3_F89E3FD58F02__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RichButton.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CRichButton window

class CRichButton : public CButton
{
// Construction
public:
	CRichButton();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRichButton)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CRichButton();
	COLORREF m_cr3DHighLight;
	COLORREF m_cr3DLight;
	COLORREF m_cr3DDkShadow;
	COLORREF m_cr3DShadow;
	COLORREF m_cr3DFace;

//	BOOL Attach(const UINT nID, CWnd* pParent);
//	UINT m_nID;

	// Generated message map functions
protected:
	//{{AFX_MSG(CRichButton)
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RICHBUTTON_H__E715B8A5_D09D_4B44_94D3_F89E3FD58F02__INCLUDED_)
