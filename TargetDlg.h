/*
*SPDX-FileContributor:  CTargetDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_TARGETDLG_H__787C7062_64E7_42BA_8F0D_BCD9A70BF21A__INCLUDED_)
#define AFX_TARGETDLG_H__787C7062_64E7_42BA_8F0D_BCD9A70BF21A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// TargetDlg.h : header file
//
#include "ListCtrlEx.h"
#include "SCurveDlg.h"

#define MAX_CVE_HISTORY 200

enum CT_REF_TYPE
{
	CT_REF_TYPE_MANUAL_GAMMA,
	CT_REF_TYPE_TARGET_XY
};


typedef struct _SCURVE_POINT_DATA	
{
	UINT nID;
	int nCveType;
	int nPTExt;
	int nCveColor;
	DPOINT dptStart, dptLeft, dptMid, dptRight, dptEnd;
	DPOINT dptLeftExt, dptMidLeft, dptMidRight, dptRightExt; // Extend
	DPOINT dptStartR, dptLeftR, dptMidR, dptRightR, dptEndR;
	DPOINT dptStartG, dptLeftG, dptMidG, dptRightG, dptEndG;
	DPOINT dptStartB, dptLeftB, dptMidB, dptRightB, dptEndB;
} CVE_DATA, *LPCVE_DATA;

/////////////////////////////////////////////////////////////////////////////
// CTargetDlg dialog

class CTargetDlg : public CDialog
{
// Construction
public:
	CTargetDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CTargetDlg();
	friend class CSCurveDlg;
	
	void SetTargetLvUseTable();
	BOOL m_bNeedRefreshAfterLoadSetting;

// Dialog Data
	//{{AFX_DATA(CTargetDlg)
	enum { IDD = IDD_DIALOG_TARGET };
	CListCtrlEx	m_ctrlListTargetTable;
	CString	m_strDayLightT;
	CString	m_strDayLightX;
	CString	m_strDayLightY;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTargetDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CSCurveDlg m_dlgSCurve;
	CRect m_rectSCurve, m_rectGammaCurve, m_rectTargetLv, m_rectTargetxy;
	bool m_bRefPanelOrgCurve;
	BOOL m_bMouseDown;
	BOOL m_bRefresh;
	BOOL m_bCalcXY;
	bool m_bExtendPointAdv;
	BOOL m_bEnableSCurveOnTimePreview;
	double pdGammaIdxLinear[GAMMA_LEVEL_TOTAL];
	double pdGammaLvRef[GAMMA_LEVEL_TOTAL];
	int m_nTargetTableGammaIndex, m_nTargetTableGammaIndexOld;
	CT_REF_TYPE m_nTargetCTRefType;

	DPOINT m_dptMax, m_dptMin;
	DPOINT m_dptStart, m_dptLeft, m_dptMid, m_dptRight, m_dptEnd;
	DPOINT m_dptLeftExt, m_dptMidLeft, m_dptMidRight, m_dptRightExt; // Extend
	DPOINT m_dptStartR, m_dptLeftR, m_dptMidR, m_dptRightR, m_dptEndR;
	DPOINT m_dptStartG, m_dptLeftG, m_dptMidG, m_dptRightG, m_dptEndG;
	DPOINT m_dptStartB, m_dptLeftB, m_dptMidB, m_dptRightB, m_dptEndB;

	void SetRadioCurve(int nCurveType);
	void DrawSCurve(int nLoadType);
	void UpdateGammaIndex();
	void DrawTargetLvCurve(int nLoadType);
	void CleanTargetTable();
	void AddQueue(BOOL bRedraw=TRUE);

	void SetTargetLvItems(int nLoadType);
	void SetTargetXYItems(int nLoadType);
	void SetEditDoubleText(int nCtrlID, double dValue);
	void DrawGammaCurve(int nLoadType);
	void DrawTargetxyCurve();
	void DrawMemDC();
	void TargetXYSmoothing(int nInterval);
	void ReNewFun();

	static unsigned _stdcall ReNewThread(LPVOID arg);
	// Add by Ren begin
	CDC m_MemDCTargetLv, m_MemDCGrid;
	CBitmap m_MemBitmapTargetLv, *m_pOldBitTargetLv, m_MemBitmapGrid, *m_pOldBitGrid;
	// Add by Ren end

	void UpdateGlobalPoints();
	void CreateTargetTable();
	void SetTargetTableText();
	void SetExcelTarget(Worksheets* pexSheets, double* dTargetLv, int nInterval);
	void SaveGammaNoCalc();
	void SaveGammaCalcWithTargetLv();

	CPtrList m_CveDataList;
	int m_nCurQueSel;
	UINT m_nDoCount;
	BOOL m_bNeedRefreshQueBtn;
	void BackupData(CVE_DATA *cveData);
	void RestoreData(CVE_DATA *cveData);
	void InitialQueue();
	void AddTailQueue(BOOL bRedraw=TRUE);
	void RemoveHeadQueue();
	void RemoveTailQueue();
	void RemoveAllQueue();
	void SetQueBtn();
	void Undo();
	void Redo();

	// Generated message map functions
	//{{AFX_MSG(CTargetDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRadioSelectCurveType();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnReNewGamma();
	afx_msg void OnDestroy();
	afx_msg void OnSaveGamma();
	afx_msg void OnItemchangedListTargetTable(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinXyMax(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSpinXyMin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetfocusEditDaylightT();
	afx_msg void OnSetfocusEditDaylightXY();
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TARGETDLG_H__787C7062_64E7_42BA_8F0D_BCD9A70BF21A__INCLUDED_)
