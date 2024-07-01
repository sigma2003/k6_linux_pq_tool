#if !defined(AFX_DCSCENEDETSUB2DLG_H__92517EA2_3D6F_4D0D_9F64_DEC6CD059155__INCLUDED_)
#define AFX_DCSCENEDETSUB2DLG_H__92517EA2_3D6F_4D0D_9F64_DEC6CD059155__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DCSceneDetSub2Dlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDCSceneDetSub2Dlg dialog

class CDCSceneDetSub2Dlg : public CDialog
{
// Construction
public:
	CDCSceneDetSub2Dlg(CWnd* pParent = NULL);   // standard constructor
	friend class CDynamicContrastSceneDetectDlg;
	void UpdateUI();

// Dialog Data
	//{{AFX_DATA(CDCSceneDetSub2Dlg)
	enum { IDD = IDD_DIALOG_DC_SCENEDET_SUB2 };
	BOOL	m_bVarCondEn0;
	BOOL	m_bVarCondEn1;
	BOOL	m_bVarCondEn2;
	BOOL	m_bVarCondEn3;
	BOOL	m_bVarCondEn4;
	BOOL	m_bVarCondEn5;
	BOOL	m_bVarCondEn6;
	BOOL	m_bVarCondEn7;
	UINT	m_nDCSceneAlpha;
	UINT	m_nDCSceneVF0;
	UINT	m_nDCSceneVF1;
	UINT	m_nDCSceneVF2;
	UINT	m_nDCSceneVF3;
	UINT	m_nDCSceneVF4;
	UINT	m_nDCSceneVR0;
	UINT	m_nDCSceneVR1;
	UINT	m_nDCSceneVR2;
	UINT	m_nDCSceneVR3;
	UINT	m_nDCSceneVR4;
	UINT	m_nDCSceneVR5;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDCSceneDetSub2Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void UpdateValue();
	void SetParam();
	void ResetAlphaValue();
	BOOL m_bSpinInitied;
	CToolTipCtrl* m_pToolTip;
	
	// Generated message map functions
	//{{AFX_MSG(CDCSceneDetSub2Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DCSCENEDETSUB2DLG_H__92517EA2_3D6F_4D0D_9F64_DEC6CD059155__INCLUDED_)
