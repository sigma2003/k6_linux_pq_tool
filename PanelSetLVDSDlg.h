

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetLVDSDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPanelSetPanelDlg dialog

class CPanelSetLVDSDlg : public CDialog
{
// Construction
public:
	CPanelSetLVDSDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CPanelSetLVDSDlg)
	enum { IDD = IDD_DIALOG_PANEL_SET_LVDS };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetLVDSDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPanelSetPanelDlg)
	virtual BOOL OnInitDialog();
	void FindLVDSMap(int nPreLvdsMap, int nPostLvdsMap, BOOL bEvenOdd);
	afx_msg void OnLoadPanelSet();
	afx_msg void OnGenPanelSet();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.



