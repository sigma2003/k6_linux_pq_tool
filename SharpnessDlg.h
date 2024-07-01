/*
*SPDX-FileContributor:  CSharpnessDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SHARPNESSDLG_H__97F59106_6887_4B6C_A783_096A76286F88__INCLUDED_)
#define AFX_SHARPNESSDLG_H__97F59106_6887_4B6C_A783_096A76286F88__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SharpnessDlg.h : header file
//
#include "SharpnessItemDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define MAX_SHRP_HISTORY	600
#define SEL_POINT_0 0
#define SEL_POINT_1 1
#define SEL_POINT_2 2
#define SEL_POINT_3 3

enum{
	SHRP_TYPE_LUMA = 0,
	SHRP_TYPE_CHROMA
};


typedef struct _SHRP_DATA
{
	SHARPBASE shrpBase[2][6];
} SHRP_DATA, *LPSHRP_DATA;
/////////////////////////////////////////////////////////////////////////////
// CSharpnessDlg dialog

class CSharpnessDlg : public CDialog
{
// Construction
public:
	CSharpnessDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CSharpnessDlg();

	// For VIP Table
	SHRP_DATA m_shrpData[MAP_SRCINDEX_MAX_NUM];
	SHRP_DATA m_shrpData_No_Memc[MAP_SRCINDEX_MAX_NUM];
	SHRP_DATA m_shrpData_Memc[MAP_SRCINDEX_MAX_NUM];

	SHARPORIG shrpOrig;
	CUndoQueue<SHRP_DATA> m_undoQueueSharpness[MAP_SRCINDEX_MAX_NUM];
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nSharpSrcIdxSel;
	int m_nSharpSrcSel;
	void ExportXml(xml_node tab_node, int tabidx, bool bmemc);
	void ImportXml(xml_node tab_node, int tabidx, bool bmemc);
	void SetTableToMemc(bool bmemc);
	void SetMemcToTable(bool bmemc);

	friend class CSharpnessItemDlg;

// Dialog Data
	//{{AFX_DATA(CSharpnessDlg)
	enum { IDD = IDD_DIALOG_SHARPNESS };
	CStatic	m_staticDoID;
	CButton	m_btnUnDo;
	CButton	m_btnReDo;
	CTabCtrl	m_ctrlTabC;
	CTabCtrl	m_ctrlTabL;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSharpnessDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSharpnessItemDlg m_dlgSharpnessSubItem[2];
	CDC m_MemDC;
	CBitmap m_MemBitmap, *m_pOldBit;
	CToolTipCtrl m_tt;
	BOOL m_bMouseDown[2];
	int m_nTabSel[2];
	int m_nResSel;

	CRect m_rectL, m_rectLCenter;
	CRect m_rectC, m_rectCCenter;
	int m_nMinX, m_nMaxX, m_nMinY, m_nMaxY;
	int m_nModeSelect;
	int m_nPtSel;
	UINT m_nTabItemNum;
	char m_szTip[256];
	SHARPBASE m_shrpTemp;
	DPOINT m_dptPosition[2];
	BOOL m_bShowRef, m_bShowPreview, m_bShowPreviewExt, m_bShowPreviewFree;
	BOOL m_bPositionLockL, m_bPositionLockC;
	BOOL m_bPositionShow[2];
	BOOL m_bDropTriggerL, m_bDropTriggerC;
	BOOL m_bCheckSrcMatch;
	BOOL m_bSyncSlope;
	BOOL m_bSyncSel;
	BOOL m_bSync;
	BOOL m_bMemc;
	int m_nPreviewLine;
	int m_nPreviewPercent;
	POINT m_nptDropStart;
	POINT m_nptDrop;
	
	void DrawCurveAll();
	void DrawMemDC();
	void DecideCurvePath(SHARPBASE *shrpBase, CRect &rectCenter, DPOINT &dptMax, DPOINT&dptMin, GraphicsPath &path);
	void DrawCurve(UINT nID, UINT nCurTabSel, int nLumaChromaType, BOOL bDrawDropLine, BOOL bDrawPositionLine, DPOINT &dptPosition);
	void SetValue();
	void GetValue();
	void CalcPreview(SHARPBASE* shrpBaseIn1, SHARPBASE* shrpBaseIn2, SHARPBASE* shrpBaseOut, int nPercent);
	BOOL PointSel(SHARPBASE *shrpBase, SHARPPT *shrpPT, CRect &rectCenter, CPoint &point);
	BOOL MovePoint(SHARPPT *shrpPT, CRect &rectCenter, CPoint &point);
	void MovePosition(CRect &rectCenter, CPoint &point, DPOINT &dptPosition);
	void CreatSharpTab();
	void InitialValue(int nSrcIdx, int nLumaChromaType, int nStrength);
	void CalcRegToPoint(IN SHARPBASE* shrpBase, OUT SHARPPT* shrpPT);
	void EnableLimitByResolution(BOOL bEnable, BOOL bUpdateUI=TRUE);
	int HandleSlp(int slp, BOOL bSetHW);
	CString GetXmlPath();
	// Generated message map functions
	//{{AFX_MSG(CSharpnessDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnSelchangeTabL(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeTabC(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnApplyAll();
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnSave();
	afx_msg void OnLoad();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnDestroy();
	afx_msg void OnSyncSlope();
	afx_msg void OnDeltaposSpinPreviewLine(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinPreviewPer(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnApplyTo();
	afx_msg void OnBtnSharpSetIndex();
	afx_msg void OnBTNDPYSHARPNESSExportValue();
	afx_msg void OnBTNDPYSHARPNESSImportValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SHARPNESSDLG_H__97F59106_6887_4B6C_A783_096A76286F88__INCLUDED_)
