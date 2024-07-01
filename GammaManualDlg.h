/*
*SPDX-FileContributor:  GammaManual implementation, add xml import and export function.
*/
#if !defined(AFX_GAMMAMANUALDLG_H__3630C051_2164_4786_8C97_08995AC7FE8D__INCLUDED_)
#define AFX_GAMMAMANUALDLG_H__3630C051_2164_4786_8C97_08995AC7FE8D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// GammaManualDlg.h : header file
//

#include "ToolBarCtrlEx.h"

#define R_CURVE	0
#define G_CURVE	1
#define B_CURVE	2
#define W_CURVE 3

#define MODE_FULL_MANUAL	0
#define MODE_HALF_MANUAL	1
#define MODE_RATIO_MANUAL	2
#define MODE_FINE_TUNE		3

#define SEL_TOLERANCE	5

#define MAX_MANUAL_GAMMA_PT_HISTORY	100

typedef struct _GAMMA_UNDO_DATA
{
	CFoldPointList dropPtListR;
	CFoldPointList dropPtListG;
	CFoldPointList dropPtListB;
	UINT nID;
	UINT nModeSel;
 	BOOL m_bUseImportData;
 	COLORRGB prgbGammaRef[GAMMA_LEVEL_TOTAL];
 	CPtrList smoothList;
} GAMMA_UNDO_DATA, *LPGAMMA_UNDO_DATA;

/////////////////////////////////////////////////////////////////////////////
// CGammaManualDlg dialog

class CGammaManualDlg : public CDialog
{
// Construction
public:
	CGammaManualDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CGammaManualDlg();

// Dialog Data
	//{{AFX_DATA(CGammaManualDlg)
	enum { IDD = IDD_DIALOG_GAMMA_MANUAL };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGammaManualDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	CRect m_rectGamma;
	CSize m_cxBoderSizeLeftTop, m_cxBoderSizeRightBottom;
	BOOL m_bRectInitialed;
	BOOL m_bPointInitialed;
	int m_nRegionMinX, m_nRegionMaxX, m_nRegionMinY, m_nRegionMaxY;
	double m_dScaler;
	CPoint m_ptDropStart, m_ptDropEnd;
	BOOL m_bMouseDown;
	DPOINT m_dptCursor, m_dptDropStart;
	COLORRGB m_prgbGamma[GAMMA_LEVEL_TOTAL];
	COLORRGB m_prgbGammaImport[GAMMA_LEVEL_TOTAL];
	COLORRGB m_prgbGammaRatioOut[GAMMA_LEVEL_TOTAL];
	CFoldPointList m_DropPtListR, m_DropPtListG, m_DropPtListB;
	BOOL m_bPointEnableR[GAMMA_LEVEL_TOTAL]; 
	BOOL m_bPointEnableG[GAMMA_LEVEL_TOTAL];
	BOOL m_bPointEnableB[GAMMA_LEVEL_TOTAL];
	int m_nCurveSelect;
	int m_nPointSelect;
	POSITION m_posPointR, m_posPointG, m_posPointB;
	double m_dYStartR, m_dYStartG, m_dYStartB;
	BOOL m_bDropPointFlag;
	BOOL m_bModifiedX;
	BOOL m_bModifiedY;
	BOOL m_bMouseMoved;
	CRect m_rectRClick, m_rectGClick, m_rectBClick, m_rectWClick;
	CToolBarCtrlEx* m_pwndToolBar;
	BOOL m_bSync;
	BOOL m_bUseImportData;
	int m_nModeSel;
	
	CPtrList m_GammaPtDataList;
	int m_nCurQueSel;
	int m_nCurQueID;
	UINT m_nDoCount;
	
	void DestroyGammaPtData(GAMMA_UNDO_DATA *gammaPtData);
	void AddQueue();
	void BackupData(GAMMA_UNDO_DATA *gammaData);
	void RestoreData(GAMMA_UNDO_DATA *gammaData);
	void InitialQueue();
	void AddTailQueue();
	void RemoveHeadQueue();
	void RemoveTailQueue();
	void RemoveAllQueue();
	void SetQueBtn();
	void Undo();
	void Redo();
	
	void DrawGamma();
	void CalcCursorPoint(CPoint &point);
	void InitialPoint();
	void CalcCurve();
	void FreeDropList();
	void CheckPoint(BOOL bAddPoint);
	void AddPoint(int nIndex);
	void GetDropPtPos();
	BOOL GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance);
	void ResetCurve(int nCurve);
	void SaveGammaFile();
	void DeletePoint(int nCurveSel, int &nPointSel);
	void ShiftPointX(int nCurveSel, int &nPointSel, int nOffset);
	void ShiftPointY(int nCurveSel, int nOffset);
	void RefreshToolBar();
	void SyncGammaTable();
	BOOL LoadManualGammaTable(LPCTSTR szFile);
	void SaveManualGammaTable(LPCTSTR szFile);
	void AddManualPointToList(int nFLag, int nIndex, double dValue);
	void TransferRatioCurve(COLORRGB *prgbGammaRef, COLORRGB *prgbGammaRatio, COLORRGB *prgbGammaOut);
	
	static UINT __cdecl SyncGammaTableFunThread(LPVOID pParam);

	// Generated message map functions
	//{{AFX_MSG(CGammaManualDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRSel();
	afx_msg void OnGSel();
	afx_msg void OnBSel();
	afx_msg void OnWSel();
	afx_msg void OnView12();
	afx_msg void OnView1x();
	afx_msg void OnView2x();
	afx_msg void OnView4x();
	afx_msg void OnUndo();
	afx_msg void OnRedo();
	afx_msg void OnSync();
	afx_msg void OnNew();
	afx_msg void OnOpen();
	afx_msg void OnSave();
	afx_msg void OnSet();
	afx_msg void OnSaveGamma();
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_GAMMAMANUALDLG_H__3630C051_2164_4786_8C97_08995AC7FE8D__INCLUDED_)
