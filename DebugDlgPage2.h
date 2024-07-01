#if !defined(AFX_DEBUGDLGPAGE2_H__86AB0899_2E99_426E_A5FC_B55EC5A81BE5__INCLUDED_)
#define AFX_DEBUGDLGPAGE2_H__86AB0899_2E99_426E_A5FC_B55EC5A81BE5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugDlgPage2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage2 dialog

typedef struct _LOW_ANGLE_SET
{
	BOOL bEnable;
	BOOL bLeftRight;
	int nAngleFrom;
	int nAngleTo;
	COLORREF crColor;
} LOW_ANGLE_SET;

class CDebugDlgPage2 : public CDialog
{
// Construction
public:
	void GetDebugFunc();
	void SetInitValue(BOOL DoInit, BOOL Inited);
	void SetSync(BOOL sync);
	CDebugDlgPage2(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugDlgPage2)
	enum { IDD = IDD_DIALOG_DEBUG_PAGE2 };
	BOOL 	m_bMeshAll;
	BOOL 	m_bBobAll;
	BOOL 	m_bMad;
	BOOL 	m_bLowAngle;
	BOOL 	m_bMPEG;
	BOOL 	m_bMeshF;
	BOOL	m_bPullDown;
	BOOL 	m_bDebugVDI;
	BOOL 	m_bMBWSlr;
	BOOL 	m_bMBWVdi;
	BOOL 	m_bDebugMBW;
	BOOL 	m_bDebugMBWTPW;
	BOOL 	m_bDebugLowAngle;
	BOOL 	m_bLowAngleAll;
	BOOL 	m_bDebugLowAngleSet;
	BOOL	m_bGME;
	BOOL	m_bHME;
	BOOL	m_bDebugGME;
	BOOL	m_bDebugHMEReg;
	BOOL	m_bDebugHMEGmv;
	BOOL 	m_bRG0;
	BOOL 	m_bRG1;
	BOOL 	m_bRG2;
	BOOL 	m_bRG3;
	BOOL 	m_bRG4;
	BOOL 	m_bRG5;
	BOOL 	m_bFL;
	BOOL 	m_bSync;
	int  	m_nVdiMode;
	int  	m_nDebugAngleSel;
	int  	m_nLowAngleLRSel;
	int  	m_nAngleSelFrom;
	int  	m_nAngleSelTo;
	int  	m_nSlrConfig;
	int  	m_nSlr4H;
	int  	m_nSlrH;
	int  	m_nSlrV;
	CString	m_strSlr4H;
	CString	m_strSlrH;
	CString	m_strSlrV;
	CComboBox	m_cmbAngleSelTo;
	CComboBox	m_cmbAngleSelFrom;
	CComboBox	m_cmbLowAngleSetSel;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugDlgPage2)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL m_bDoInit;
	BOOL m_bInited;
	LOW_ANGLE_SET m_LowAngleSet[5];
	UINT m_nPullDownTh;
	
	void ClearDebugModeDlgItem();
	void SetWindow();
	void SetLowAngleSelDlgItem(int nSel);
	
	static void CALLBACK GetDataCall(CWnd* pParentWnd);
	
	// Generated message map functions
	//{{AFX_MSG(CDebugDlgPage2)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnMsgfilterRicheditDebugLowAngleColor(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDropdownComboSlrConfig();
	afx_msg void OnVirtualPanel();
	afx_msg void OnSetWindow();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGDLGPAGE2_H__86AB0899_2E99_426E_A5FC_B55EC5A81BE5__INCLUDED_)
