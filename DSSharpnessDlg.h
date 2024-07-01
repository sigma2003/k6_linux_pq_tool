#if !defined(AFX_DSSHARPNESSDLG_H__CB29AE25_B47F_4426_8AD8_1783504452FF__INCLUDED_)
#define AFX_DSSHARPNESSDLG_H__CB29AE25_B47F_4426_8AD8_1783504452FF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DSSharpnessDlg.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define DS_SHARP_TAB_SEL_0_PER	0
#define DS_SHARP_TAB_SEL_50_PER	1
#define DS_SHARP_TAB_SEL_100_PER	2

#define DS_SHARP_SHOW_MODE_GAIN_CURVE	0
#define DS_SHARP_SHOW_MODE_DARK_MAP		1

#include "DSSharpnessItemDlg.h"
#include "DSSharpnessDarkItemDlg.h"
/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessDlg dialog

#define MAX_SHRP_HISTORY	600
typedef struct
{
	DS_RATIO chromaRatio;
	DS_LUMA_PARAM lumaParam;
	DS_CHROMA_PARAM chromaParam;
	DS_RES_PARAM resParam;
	DSSHRP_DARK_DATA darkParam;
} DSSHRP_DATA_SINGLE;
class CDSSharpnessDlg : public CDialog
{
// Construction
public:
	CDSSharpnessDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDSSharpnessDlg();
	friend class CDSSharpnessItemDlg;
	friend class CDSDirectDlg;
	friend class CDSSharpnessDarkItemDlg;
	
	DSSHRP_DATA m_dsshrpData[MAP_SRCINDEX_MAX_NUM];
	DSSHRP_DATA m_dsshrpData_No_Memc[MAP_SRCINDEX_MAX_NUM];
	DSSHRP_DATA m_dsshrpData_Memc[MAP_SRCINDEX_MAX_NUM];
	//DS_RATIO m_ratioC;
	CUndoQueue<DSSHRP_DATA> m_undoQueueDSSharp[MAP_SRCINDEX_MAX_NUM];
	CUndoQueue<DS_RATIO> m_undoQueueDSSharpRatioChroma;

	DSSHRP_DARK_DATA m_dsshrpdkData[MAP_SRCINDEX_MAX_NUM];
	DSSHRP_DARK_DATA m_dsshrpdkData_No_Memc[MAP_SRCINDEX_MAX_NUM];
	DSSHRP_DARK_DATA m_dsshrpdkData_Memc[MAP_SRCINDEX_MAX_NUM];

	CUndoQueue<DSSHRP_DARK_DATA> m_undoQueueDSSharpDark[MAP_SRCINDEX_MAX_NUM];
	DSSHRP_DATA_SINGLE m_dsshrpSingleData;
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nDSSharpSrcIdxSel;
	int m_nDSSharpSrcSel;
	void ExportXml(xml_node tab_node, int tabidx, bool emec);
	void ImportXml(xml_node tab_node, int tabidx, bool emec);
	void SetTableToMemc(bool bmemc);
	void SetMemcToTable(bool bmemc);
	void UpdateAllUI();

// Dialog Data
	//{{AFX_DATA(CDSSharpnessDlg)
	enum { IDD = IDD_DIALOG_DS_SHARPNESS };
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
	//{{AFX_VIRTUAL(CDSSharpnessDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CDSSharpnessItemDlg m_dlgDSSharpSubItem[2]; // For Sharp data
	CDSSharpnessDarkItemDlg m_dlgDSSharpDarkSubItem;
	BOOL m_bMouseDown[2];
	BOOL m_bMouseDownDark;
	int m_nTabSel[2];

	CRect m_rect[2];
	CRect m_rectDark;
	CRect m_rectDrawValueRange, m_rectDrawValueRangeDark;
	int m_nMaxRange;
	int m_nModeSelect;
	int m_nPtSel;
	INT m_nTabItemNum;
	BOOL m_bSync;

	DSSHARPBASE m_dsshrpTemp;
	DPOINT m_dptPosition[2];
	BOOL m_bShowRef, m_bShowPreview, m_bShowPreviewExt, m_bShowPreviewFree;
	BOOL m_bPositionLock[2];
	BOOL m_bPositionShow[2];
	bool m_bSyncSel;
	bool m_bMemc;
	BOOL m_bCheckSrcMatch;
	BOOL m_bSyncSlope;
	BOOL m_bShowDirectInfo;
	UINT m_nResSel;
	BOOL m_bAutoDetectResolution;
	BOOL m_bPreventDraw;
	
	void DrawCurveAll();
	void DrawCurve(int nType);
	void SetValue(); 
	void GetValue();
	void CalcPoint(IN DSSHARPBASE* dsshrpBase, OUT DSSHARPPT* dsshrpPT);
	void CalcMove(DSSHARPBASE *dsshrpBase, int nType, DPOINT* pdpoint);
	void CalcPreview(DSSHARPBASE* dsshrpBaseIn1, DSSHARPBASE* dsshrpBaseIn2, DSSHARPPT* dsshrpPTOut, int nPercent);
	void CalcData();
	void CreatSharpTab();
	void InitialSharpValue(int nStregth, int nSrc, int nType);
	void InitialAngleValue(int nResolution, int nSrc);
	void InitialRatioLumaValue(int nResolution, int nSrc);
	void InitialRatioChromaValue(int nSrc);
	void UpdateUI();
	void RefreshRatioStaticText();
	void ChipSeperate();
	void CalcDrawValueRange();
	void DrawGainLine(CMemDCEx &mdc, DSSHARPPT *dsshrpPT, Graphics &graphics, Pen &pen);
	void DrawBG(CMemDCEx &mdc);
	void MovePoint(CPoint point, int nType);
	void SelectPt(CPoint point, int nType);
	void InitialSharpDarkValue(int nSrc);
	void DrawBGDrak(CMemDCEx &mdc, DSSHARPDKBASE *dsshrpdkBase);
	void DrawDarkCurve();
	void SetShowMode();
	void MovePointDark(CPoint point);
	void SelectPtDark(CPoint point);
	void EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI=TRUE);
	CString GetXmlPath();
	void HideChromaControl();
	// Generated message map functions
	//{{AFX_MSG(CDSSharpnessDlg)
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
	afx_msg void OnDirectSel();
	afx_msg void OnDeltaposSpinRatioLuma(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinRatioChroma(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnApplyTo();
	afx_msg void OnResetGain();
	afx_msg void OnResetRatio();
	afx_msg void OnRadioShowMode();
	afx_msg void OnDestroy();
	afx_msg void OnResetDark();
	afx_msg void OnRedoDark();
	afx_msg void OnUndoDark();
	afx_msg void OnBtnDssharpSetIndex();
	afx_msg void OnBTNDSSHARPNESSExportValue();
	afx_msg void OnBTNDSSHARPNESSImportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DSSHARPNESSDLG_H__CB29AE25_B47F_4426_8AD8_1783504452FF__INCLUDED_)
