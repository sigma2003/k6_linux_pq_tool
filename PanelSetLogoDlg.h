#if !defined(AFX_PANELSETLOGODLG_H__6EFCDB39_8AB9_4602_AB6B_33EEB52F8C57__INCLUDED_)
#define AFX_PANELSETLOGODLG_H__6EFCDB39_8AB9_4602_AB6B_33EEB52F8C57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PanelSetLogoDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPanelSetLogoDlg dialog

class CPanelSetLogoDlg : public CDialog
{
// Construction
public:
	CPanelSetLogoDlg(CWnd* pParent = NULL);   // standard constructor
	bool m_bMouseDown;

// Dialog Data
	//{{AFX_DATA(CPanelSetLogoDlg)
	enum { IDD = IDD_DIALOG_PANEL_SET_LOGO };
	//}}AFX_DATA
	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;

	void DrawLogoBin();
	void DrawLogo();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPanelSetLogoDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPanelSetLogoDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnLogoBgColor();
	afx_msg void OnLogoLoad();
	afx_msg void OnBmp2bin();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSaveBmp();
	afx_msg void OnJpeg2bin();
	afx_msg void OnLoadPanelSet();
	afx_msg void OnGenPanelSet();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PANELSETLOGODLG_H__6EFCDB39_8AB9_4602_AB6B_33EEB52F8C57__INCLUDED_)
