
#if !defined(AFX_DPYANALYZEDLG_H__C7730B74_9726_428B_8D9E_FB155B2DB989__INCLUDED_)
#define AFX_DPYANALYZEDLG_H__C7730B74_9726_428B_8D9E_FB155B2DB989__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DpyAnalyzeDlg.h : header file
//

#include "VirtualPanelDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CDpyAnalyzeDlg dialog

typedef struct _DPY_DATA
{
	CPtrList YCCStageList[5];
	CPtrList RGBStageList[5];
	UINT nYCCStageNum[5];
	BOOL bYCCStage[5];
	BOOL bDrawH;
} DPY_DATA, *LPDPY_DATA;

class CDpyAnalyzeDlg : public CDialog
{
// Construction
public:
	CDpyAnalyzeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDpyAnalyzeDlg();

// Dialog Data
	//{{AFX_DATA(CDpyAnalyzeDlg)
	enum { IDD = IDD_DIALOG_DPY_ANALYZE };
	CString	m_strStageEdit0;
	CString	m_strStageEdit1;
	CString	m_strStageEdit2;
	CString	m_strStageEdit3;
	CString	m_strStageEdit4;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDpyAnalyzeDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CToolTipCtrl m_tooltip;
	void DPY_ReadPixel(UINT x1, UINT y1, UINT x2, UINT y2, UINT nMark, UINT nStage);
	static unsigned __stdcall GetDataThread(LPVOID arg);
	void GetDataFunc();

	CPtrList m_YCCStageList[5];
	CPtrList m_RGBStageList[5];
	BYTE m_bProgress[5];
	BOOL m_bYCCStage[5];
	BOOL m_bYCCStageShow[5];
	int m_nYCCStageNum[5];
	BOOL m_bYShowPosition, m_bUShowPosition, m_bVShowPosition;
	BOOL m_bYLockPosition, m_bULockPosition, m_bVLockPosition;
	int m_nYMaxY, m_nYMinY, m_nUMaxY, m_nUMinY, m_nVMaxY, m_nVMinY;
	int m_nYMaxX, m_nYMinX, m_nUMaxX, m_nUMinX, m_nVMaxX, m_nVMinX, m_nMaxX, m_nMinX;
	int m_nYMaxYOrg, m_nYMinYOrg, m_nUMaxYOrg, m_nUMinYOrg, m_nVMaxYOrg, m_nVMinYOrg;
	int m_nYMaxXOrg, m_nYMinXOrg, m_nUMaxXOrg, m_nUMinXOrg, m_nVMaxXOrg, m_nVMinXOrg;
	CRect m_rectY, m_rectU, m_rectV;
	BOOL m_bMouseDown, m_bDrawLine, m_bDrawPoint, m_bSyncPosition;
	BOOL m_bDrawYScalerWnd, m_bDrawUScalerWnd, m_bDrawVScalerWnd;
	DPOINT m_dptMove, m_dptYPosition, m_dptUPosition, m_dptVPosition, m_dptScalerStart, m_dptScalerEnd;
	BOOL m_bIsITU601, m_bDrawHSV, m_bDrawH;
	CPtrList m_DpyDataList;
	int m_nCurSel;
	BOOL m_bDrawRGB;
	UINT m_nStageMask;
	
	void UpdateDpyData(int nIndex);
	void GetData();
	void DrawY();
	void DrawU();
	void DrawV();
	void SaveDpyData(BOOL bSaveAll);
	void RenewStageTip();
	void ReleaseGetData();

	static void CALLBACK GetDataCall(CWnd* pParentWnd);

	// Generated message map functions
	//{{AFX_MSG(CDpyAnalyzeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnGetData();
	afx_msg void OnSpinyYMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinYMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinUMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinUMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinVMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSpinyYMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyYMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyUMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyUMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyVMinX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinyVMaxX(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnMsgfilterRichedit(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnVirtualPanel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DPYANALYZEDLG_H__C7730B74_9726_428B_8D9E_FB155B2DB989__INCLUDED_)
