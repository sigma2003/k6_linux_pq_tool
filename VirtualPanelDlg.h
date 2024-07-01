/*
*SPDX-FileContributor:  CVirtualPanelDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_VIRTUALPANELDLG_H__1F7E6E46_1B86_4ECF_ACA5_13F00BC459B1__INCLUDED_)
#define AFX_VIRTUALPANELDLG_H__1F7E6E46_1B86_4ECF_ACA5_13F00BC459B1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// VirtualPanelDlg.h : header file
//
#define VP_NONE				-1
#define VP_USER_CURVE		0
#define VP_DPY_ANALYZE		1
#define VP_ADI_ANALYZE		2
#define VP_MMC_ANALYZE		3
#define VP_NOISE_LEVEL_AVG	4
#define VP_NOISE_LEVEL_DATA	5
#define VP_DEBUG_SCH_COLOR	6
#define VP_DEBUG_SLR_WND	7
#define VP_COLOR_LUT		8
#define VP_MAX_NUM			9

#define SLR_TYPE_PRE		0
#define SLR_TYPE_POST		1

#define DRAW_DIRECT_H		0
#define DRAW_DIRECT_V		1

#define DRAW_STYLE_RECT		0
#define DRAW_STYLE_LINE		1
#define DRAW_STYLE_POINT	2

typedef void (CALLBACK* GETDATACALLBACK)(CWnd* pParentWnd);
/////////////////////////////////////////////////////////////////////////////
// CVirtualPanelDlg dialog

class CVirtualPanelDlg : public CDialog
{
// Construction
public:
	CVirtualPanelDlg(CWnd* pParent = NULL);   // standard constructor
	void AttachCallbackWnd(UINT nCallType, GETDATACALLBACK callbackGetData, CWnd *pParentWnd);
	void EnableBorder(int nEnable);
	void EnableADIMark(BOOL bEnable, BOOL bUseWindow);
	void SetDpyPercent(UINT nBarIndex, UINT nBarMask, UINT nPercent);
	void SetAdiMMCPercent(UINT nCurLoop, UINT nLoopNum, UINT nPercent);
	void SetPercent(UINT nPercent);
	UINT GetCallType(){return m_nCallType;}
	void SetCallType(UINT nCallType);
	void CalcStartEnd();
	int GetSlrType(){return m_nSlrType;}
	int GetDrawDirect(){return m_nDrawDirect;}
	void SetDlgItemIntegerValue(int ItemID,int SetValue);

	DPOINT m_dptStart, m_dptEnd;
	BOOL m_bIsGetting;
	BOOL m_bAutoUnFreeze;
	CWnd *m_pCallBackParentWnd;
	GETDATACALLBACK m_callbackGetData;

// Dialog Data
	//{{AFX_DATA(CVirtualPanelDlg)
	enum { IDD = IDD_DIALOG_VIRTUAL_PANEL };
	UINT	m_nPnlHSize;
	UINT	m_nPnlVSize;
	int		m_nDrawDirect;
	int		m_nSlrType;
	UINT	m_nStartH;
	UINT	m_nStartV;
	UINT	m_nEndH;
	UINT	m_nEndV;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CVirtualPanelDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	UINT m_nCallType;
	BOOL m_bCanChangePer;
	int	 m_nDrawStyle;
	CRect m_rectVirtualPanel;
	BOOL m_bMouseDown;
	UINT m_nAdiHS;
	UINT m_nAdiVS;
	UINT m_nDpyBarIndex;
	UINT m_nDpyBarMask;
	UINT m_nAdiMMCCurLoop;
	UINT m_nAdiMMCLoopNum;
	UINT m_nProgressPercent;
	COLORREF m_colorMark;

	void InitWindow();
	void GetVaildWindowSize();
	void ShowExtItem();
	void SetDpyBorder();
	void SetAdiSchWnd();
	void SetWindow(UINT nCallID);
	void DrawVirtualPanel();
	int DecideDrawStyle();

	// Generated message map functions
	//{{AFX_MSG(CVirtualPanelDlg)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSetWindow();
	afx_msg void OnChangeMarkColor();
	afx_msg void OnClose();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIRTUALPANELDLG_H__1F7E6E46_1B86_4ECF_ACA5_13F00BC459B1__INCLUDED_)
