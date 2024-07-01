#if !defined(AFX_COMBOBOXH_H__5D11047F_D36F_4560_8A58_50EA1F655B38__INCLUDED_)
#define AFX_COMBOBOXH_H__5D11047F_D36F_4560_8A58_50EA1F655B38__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ComboBoxH.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CComboBoxH window

class CComboBoxH : public CComboBox
{
// Construction
public:
	CComboBoxH();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CComboBoxH)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CComboBoxH();

	// Generated message map functions
protected:
	//{{AFX_MSG(CComboBoxH)
	afx_msg void OnDropdown();
	afx_msg void OnCloseup();
	//}}AFX_MSG

	BOOL m_bDroped;

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMBOBOXH_H__5D11047F_D36F_4560_8A58_50EA1F655B38__INCLUDED_)
