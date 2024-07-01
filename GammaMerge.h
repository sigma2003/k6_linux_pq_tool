/*
*SPDX-FileContributor:  GammaMerge implementation, add xml merge function.
*/
#if !defined(AFX_GAMMAMERGE_H__BDE4AB03_778F_4A23_AE4E_C4A5B14DFDA8__INCLUDED_)
#define AFX_GAMMAMERGE_H__BDE4AB03_778F_4A23_AE4E_C4A5B14DFDA8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaMerge.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGammaMerge dialog

class CGammaMerge : public CDialog
{
// Construction
public:
	CGammaMerge(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGammaMerge)
	enum { IDD = IDD_DIALOG_GAMMA_MERGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaMerge)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void OpenGammaTable(int nCtrlID);
	BOOL CheckGammaSizeAndSel(IN LPCTSTR lpszFileName, OUT int &nCount, OUT int &nIndex);
	// Generated message map functions
	//{{AFX_MSG(CGammaMerge)
	afx_msg void OnBtnLoadMergeGamma();
	afx_msg void OnBtnBuildGamma();
	afx_msg void OnBtnReplaceGammaTable();
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMAMERGE_H__BDE4AB03_778F_4A23_AE4E_C4A5B14DFDA8__INCLUDED_)
