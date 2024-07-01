#if !defined(AFX_DEBUGDLGPAGE1_H__E1ECCBD1_5036_416B_A504_F1DC9662A541__INCLUDED_)
#define AFX_DEBUGDLGPAGE1_H__E1ECCBD1_5036_416B_A504_F1DC9662A541__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DebugDlgPage1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDebugDlgPage1 dialog

class CDebugDlgPage1 : public CDialog
{
// Construction
public:
	void GetDebugFunc();
	void SetInitValue(BOOL DoInit, BOOL Inited);
	void SetSync(BOOL sync);
	CDebugDlgPage1(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDebugDlgPage1)
	enum { IDD = IDD_DIALOG_DEBUG_PAGE1 };
	BOOL 	m_bSNRH;
	BOOL 	m_bSNRV;
	BOOL 	m_bTNRL;
	BOOL 	m_bTNRC;
	BOOL 	m_bSNRSigma;
	BOOL 	m_bMNR;
	BOOL	m_bBNR;
	BOOL 	m_bBNRV;
	BOOL 	m_bDebugDBK;
	BOOL 	m_bDebugTNR;
	BOOL 	m_bDebugMNR;
	BOOL 	m_DebugBLK;
	BOOL 	m_bHistEQ;
	BOOL 	m_bDC;
	BOOL 	m_bDS;
	BOOL 	m_bUserCurve;
	BOOL 	m_bShrpLH;
	BOOL 	m_bShrpCH;
	BOOL 	m_bShrpLV;
	BOOL 	m_bShrpCV;
	BOOL 	m_bClearWhite;
	BOOL 	m_bMatrix;
	BOOL 	m_bYPPEn;
	BOOL 	m_bRange;
	BOOL 	m_bCT;
	BOOL 	m_bGammaEnable;
	BOOL 	m_bFrmLock;
	BOOL 	m_bOSD;
	BOOL 	m_bDebugDS;
	BOOL 	m_bTNRULow;
	BOOL 	m_bSNRULow;
	BOOL 	m_bSync;
	int		m_nDSShrpDirect;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDebugDlgPage1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	BOOL m_bDoInit;
	BOOL m_bInited;
	UINT m_nClearWhite;
	BOOL m_bUseFullHue;
	ST_PQ_CMDSET_CLR_MATRIX m_clrMatrix;
	UINT m_nSharpLH, m_nSharpLV, m_nSharpCH, m_nSharpCV;
	
	void HideSharpnessControl();
	// Generated message map functions
	//{{AFX_MSG(CDebugDlgPage1)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DEBUGDLGPAGE1_H__E1ECCBD1_5036_416B_A504_F1DC9662A541__INCLUDED_)
