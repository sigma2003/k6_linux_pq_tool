/*
*SPDX-FileContributor:  CPanelSetFineTuneDlg implementation, modify the read/write register address and function.
*/
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetFineTuneDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPanelSetFineTuneDlg dialog

class CPanelSetFineTuneDlg : public CDialog
{
// Construction
public:
	CPanelSetFineTuneDlg(CWnd* pParent = NULL);   // standard constructor


// Dialog Data
	//{{AFX_DATA(CPanelSetFineTuneDlg)
	enum { IDD = IDD_DIALOG_PANEL_SET_FINE_TUNE };
	//}}AFX_DATA



// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetFineTuneDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPanelSetFineTuneDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDeltaposSpinRefdiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinNdiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinTxDiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinFdDiv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinHT(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVT(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinHPDS(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVPDS(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnGetFineTune();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.