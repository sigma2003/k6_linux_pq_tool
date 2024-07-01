
#if !defined(AFX_HSHARPNESSDLG_H__CFDC04A4_9C52_4AB7_B07F_2A002FD42687__INCLUDED_)
#define AFX_HSHARPNESSDLG_H__CFDC04A4_9C52_4AB7_B07F_2A002FD42687__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// HSharpnessDlg.h : header file
//
#include "HSharpnessItemDlg.h"
#include "HSharpnessDarkItemDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define H_SHARP_TAB_SEL_0_PER	0
#define H_SHARP_TAB_SEL_50_PER	1
#define H_SHARP_TAB_SEL_100_PER	2

#define H_SHARP_SHOW_MODE_GAIN_CURVE	0
#define H_SHARP_SHOW_MODE_DARK_MAP		1

/////////////////////////////////////////////////////////////////////////////
// CHSharpnessDlg dialog
typedef struct
{
	HSHARPPARAM hSharpParam[2];
	HSHARPDKBASE hDarkParam;
} HSHRP_DATA_SINGLE;

class CHSharpnessDlg : public CDialog
{
// Construction
public:
	CHSharpnessDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHSharpnessDlg();
	friend class CHSharpnessItemDlg;
	friend class CHSharpnessDarkItemDlg;

	// For VIP Table
	HSHRP_DATA m_hshrpData[MAP_SRCINDEX_MAX_NUM];
	CUndoQueue<HSHRP_DATA> m_undoQueueHSharp[MAP_SRCINDEX_MAX_NUM];
	HSHRP_DARK_DATA m_hshrpdkData[MAP_SRCINDEX_MAX_NUM];
	CUndoQueue<HSHRP_DARK_DATA> m_undoQueueHSharpDark[MAP_SRCINDEX_MAX_NUM];
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	HSHRP_DATA_SINGLE m_hshrpSingleData;
	int m_nHSharpSrcIdxSel;
	int m_nHSharpSrcSel;
	void ImportXml(xml_node tab_node, int tabidx);
	void ExportXml(xml_node tab_node, int tabidx);

	// Dialog Data
	//{{AFX_DATA(CHSharpnessDlg)
	enum { IDD = IDD_DIALOG_H_SHARPNESS };
	CStatic	m_staticDoIDDark;
	CButton	m_btnUnDoDark;
	CButton	m_btnReDoDark;
	CButton	m_btnUnDo;
	CButton	m_btnReDo;
	CStatic	m_staticDoID;
	CTabCtrl	m_ctrlTabC;
	CTabCtrl	m_ctrlTabL;
	int		m_nShowMode;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHSharpnessDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CHSharpnessItemDlg m_dlgHSharpSubItem[2];
	CHSharpnessDarkItemDlg m_dlgHSharpDarkSubItem;
	CToolTipCtrl m_tt;
	BOOL m_bMouseDown[2];
	BOOL m_bMouseDownDark;
	int m_nTabSel[2];
	UINT m_nResSel;
	
	CRect m_rect[2];
	CRect m_rectDark;
	CRect m_rectDrawValueRange, m_rectDrawValueRangeDark;
	int m_nMaxRange;
	int m_nModeSelect;
	int m_nPtSel;
	UINT m_nTabItemNum;
	BOOL m_bSync;

	HSHARPBASE m_dsshrpTemp;
	DPOINT m_dptPosition[2];
	BOOL m_bShowRef, m_bShowPreview, m_bShowPreviewExt, m_bShowPreviewFree;
	BOOL m_bPositionLock[2];
	BOOL m_bPositionShow[2];
	bool m_bSyncSel;
	BOOL m_bCheckSrcMatch;

	BOOL m_bPreventDraw;
	
	void DrawCurveAll();
	void DrawCurve(int nType);
	void SetValue(); 
	void GetValue();
	void CalcPoint(IN HSHARPBASE* dsshrpBase, OUT HSHARPPT* dsshrpPT);
	void CalcMove(HSHARPBASE *dsshrpBase, int nType, DPOINT* pdpoint);
	void CalcPreview(HSHARPBASE* dsshrpBaseIn1, HSHARPBASE* dsshrpBaseIn2, HSHARPPT* dsshrpPTOut, int nPercent);
	void CalcData();
	void CreatSharpTab();
	void InitialSharpValue(int nStregth, int nSrc, int nType);
	void CalcDrawValueRange();
	void DrawGainLine(CMemDCEx &mdc, HSHARPPT *dsshrpPT, Graphics &graphics, Pen &pen);
	void DrawBG(CMemDCEx &mdc);
	void MovePoint(CPoint point, int nType);
	void SelectPt(CPoint point, int nType);
	void DrawDarkCurve();
	void DrawBGDrak(CMemDCEx &mdc, HSHARPDKBASE *dsshrpdkBase);
	void SetShowMode();
	void MovePointDark(CPoint point);
	void InitialSharpDarkValue(int nSrc);
	void SelectPtDark(CPoint point);
	void UpdateUI();
	void EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI=TRUE);
	CString GetXmlPath();


	// Generated message map functions
	//{{AFX_MSG(CHSharpnessDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnApplyAll();
	afx_msg void OnSelchangeTabL(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeTabC(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSave();
	afx_msg void OnLoad();
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnApplyTo();
	afx_msg void OnResetGain();
	afx_msg void OnRadioShowMode();
	afx_msg void OnDestroy();
	afx_msg void OnResetDark();
	afx_msg void OnRedoDark();
	afx_msg void OnUndoDark();
	afx_msg void OnBtnHsharpSetIndex();
	afx_msg void OnBTNHSHARPNESSImportValue();
	afx_msg void OnBTNHSHARPNESSExportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HSHARPNESSDLG_H__CFDC04A4_9C52_4AB7_B07F_2A002FD42687__INCLUDED_)
