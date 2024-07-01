
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetAllPLLDlg.h : header file
//
#include "ListCtrlEx.h"
/////////////////////////////////////////////////////////////////////////////
// CPanelSetAllPLLDlg dialog

class CPanelSetAllPLLDlg : public CDialog
{
// Construction
public:
	CPanelSetAllPLLDlg(CWnd* pParent = NULL);   // standard constructor
	void RefreshDivMatchListTable();
	void ReleaseDivMatchData();
	void ActivePLLList();

// Dialog Data
	//{{AFX_DATA(CPanelSetAllPLLDlg)
	enum { IDD = IDD_DIALOG_PANEL_ALL_PLL };
		CListCtrl	m_ctrlListDiv;
	//}}AFX_DATA
	int m_nDivMatchCount;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetAllPLLDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL
	void CreateDivTable();
	void RebuildDivListTable(int nNewCount);

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CPanelSetAllPLLDlg)
	afx_msg void OnPaint();
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnDestroy();
	afx_msg void OnDblclkListDiv(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

