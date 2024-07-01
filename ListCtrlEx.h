#if !defined(AFX_LISTCTRLEX_H__27033BAD_41B1_4974_997B_36EE4A5ABF5D__INCLUDED_)
#define AFX_LISTCTRLEX_H__27033BAD_41B1_4974_997B_36EE4A5ABF5D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ListCtrlEx.h : header file
//

#include "ListItemEdit.h"

#define LVS_EX_DOUBLEBUFFER 0x00010000

typedef struct _ITEM_COLOR
{
	int nItem;
	int nSubItem;
	COLORREF crText;
	COLORREF crBK;
} ITEMCOLOR, *LPITEMCOLOR;

/////////////////////////////////////////////////////////////////////////////
// CListCtrlEx window

class CListCtrlEx : public CListCtrl
{
// Construction
public:
	CListCtrlEx();

// Attributes
public:
	CListItemEdit m_edit;
	int m_nItem;
	int m_nSubItem;
	double m_dItemValue;
	BOOL m_bEditing;
	BOOL m_bModified;
	CString m_strItemValue;
	BOOL m_bMaskEnable;
	BOOL m_bMaskSubItemEditableEnable;
	BOOL m_bIsDouble;
	BOOL m_bEnableDelKey;
	unsigned long m_ulMask;
	unsigned long m_ulMaskSubItemEditable;
	CPtrList m_pcrList;

// Operations
public:
	BOOL BeginEdit();
	void EndEdit(BOOL bValidate);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CListCtrlEx)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CListCtrlEx();

	// Generated message map functions
protected:
	//{{AFX_MSG(CListCtrlEx)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LISTCTRLEX_H__27033BAD_41B1_4974_997B_36EE4A5ABF5D__INCLUDED_)
