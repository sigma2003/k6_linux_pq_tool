/*
*SPDX-FileContributor:  AdiAnalyze implementation, modify the read/write register address and function.
*/
#if !defined(AFX_GAMMAVIRTUALPANEL_H__3C910348_6133_450C_906C_6C07D133A6AE__INCLUDED_)
#define AFX_GAMMAVIRTUALPANEL_H__3C910348_6133_450C_906C_6C07D133A6AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaVirtualPanel.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CGammaVirtualPanel dialog

class CGammaVirtualPanel : public CDialog
{
// Construction
public:
	CGammaVirtualPanel(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CGammaVirtualPanel)
	enum { IDD = IDD_DIALOG_GAMMA_VIRTUAL_PANEL };
	UINT	m_nHPos;
	UINT	m_nVPos;
	int		m_nGrayLevelIndex;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaVirtualPanel)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void CaptureGammaIndexFunc();

	CRect m_rectVirtual;
	CPoint m_pointVPHit;
	double m_dPercentX, m_dPercentY;
	UINT m_nPanelH, m_nPanelV;
	COLORRGB m_rgbIdx, m_rgbValue;
	COLORREF m_colorMark;
	int m_nGrayLevel;
	BOOL m_bIsHit;
	BOOL m_bMouseDown;
	
	void InitGrayLevel(CComboBox* pCombo);
	void DrawVirtualPanel(CPoint point);
	void SetBorder();
	void SetLocation();
	
	static unsigned __stdcall CaptureGammaIndexThread(LPVOID arg);

	// Generated message map functions
	//{{AFX_MSG(CGammaVirtualPanel)
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnChangeMarkColor();
	afx_msg void OnMarkClear();
	afx_msg void OnCaptureIndex();
	afx_msg void OnDestroy();
	afx_msg void OnSetDark();
	afx_msg void OnSetBright();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMAVIRTUALPANEL_H__3C910348_6133_450C_906C_6C07D133A6AE__INCLUDED_)
