#if !defined(AFX_ADIANALYZEDLG_H__6DF171F3_62F8_4273_A90B_FED31027709D__INCLUDED_)
#define AFX_ADIANALYZEDLG_H__6DF171F3_62F8_4273_A90B_FED31027709D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AdiAnalyzeDlg.h : header file
//

#define MAX_LOOP 32

/////////////////////////////////////////////////////////////////////////////
// CAdiAnalyzeDlg dialog

class CAdiAnalyzeDlg : public CDialog
{
// Construction
public:
	CAdiAnalyzeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CAdiAnalyzeDlg();

// Dialog Data
	//{{AFX_DATA(CAdiAnalyzeDlg)
	enum { IDD = IDD_DIALOG_ADI_ANALYZE };
	int		m_nFieldSel;
	int		m_nMMCFrame;
	UINT	m_nMeasLoops;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAdiAnalyzeDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void GetDataFunc();
	void ReleaseGetData();
	static unsigned __stdcall GetDataThread(LPVOID arg);

	CPtrList m_YCCLoopList[MAX_LOOP];
	CPtrList m_RGBLoopList[MAX_LOOP];
	BOOL m_bRGBSource[MAX_LOOP];
	//	bool m_bYCCLoop[MAX_LOOP];
	BOOL m_bYCCLoopShow[MAX_LOOP];
	
	CRect m_rectY, m_rectU, m_rectV;
	BOOL m_bMouseDown, m_bDrawLine, m_bDrawPoint, m_bSyncPosition, m_bIsITU601, m_bDrawHSV, m_bDrawH, m_bReget;
	int m_nYMaxY, m_nYMinY, m_nUMaxY, m_nUMinY, m_nVMaxY, m_nVMinY;
	int m_nYMaxX, m_nYMinX, m_nUMaxX, m_nUMinX, m_nVMaxX, m_nVMinX, m_nMaxX, m_nMinX;
	int m_nYMaxYOrg, m_nYMinYOrg, m_nUMaxYOrg, m_nUMinYOrg, m_nVMaxYOrg, m_nVMinYOrg;
	int m_nYMaxXOrg, m_nYMinXOrg, m_nUMaxXOrg, m_nUMinXOrg, m_nVMaxXOrg, m_nVMinXOrg;
	
	BOOL m_bYShowPosition, m_bUShowPosition, m_bVShowPosition;
	BOOL m_bYLockPosition, m_bULockPosition, m_bVLockPosition;
	BOOL m_bDrawYScalerWnd, m_bDrawUScalerWnd, m_bDrawVScalerWnd;
	DPOINT m_dptMove, m_dptYPosition, m_dptUPosition, m_dptVPosition, m_dptScalerStart, m_dptScalerEnd;
	int m_nLoops, m_nCurLoop, m_nLastLoop;
	BYTE m_bProgress;
	BOOL m_bDrawRGB;
	BOOL m_bReadMMC;
	
	void RegetData();
	void GetData();
	void DrawY();
	void DrawU();
	void DrawV();
	void GfxFreeze(BOOL bFreeze);
	void SaveAdiData();
	
	void ADI_ReadPixel(double dPercentX1, double dPercentY1, double dPercentX2, double dPercentY2, UINT nMark, int nLoop);
	void MMC_ReadPixel(double dPercentX1, double dPercentY1, double dPercentX2, double dPercentY2, UINT nMark, int nLoop);
	
	static void CALLBACK GetDataCall(CWnd* pParentWnd);

	// Generated message map functions
	//{{AFX_MSG(CAdiAnalyzeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnGetData();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnSpinyYMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyYMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinYMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyUMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyUMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinUMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinUMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyVMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyVMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRegetData();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnVirtualPanel();
	afx_msg void OnGfxFreeze();
	afx_msg void OnSpinYMax(NMHDR* pNMHDR, LRESULT* pResult);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ADIANALYZEDLG_H__6DF171F3_62F8_4273_A90B_FED31027709D__INCLUDED_)
