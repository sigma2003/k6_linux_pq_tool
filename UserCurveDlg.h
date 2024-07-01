/*
*SPDX-FileContributor:  CUserCurveDlg implementation
*/
#if !defined(AFX_USERCURVEDLG_H__D809AEEC_A918_451B_AAB1_A8E93838CAC8__INCLUDED_)
#define AFX_USERCURVEDLG_H__D809AEEC_A918_451B_AAB1_A8E93838CAC8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// UserCurveDlg.h : header file
//
#include "DynamicContrastSceneDetectDlg.h"
#include "VirtualPanelDlg.h"

enum{
	HISTMODE_LUMA	=	0,
	HISTMODE_Detail,
	HISTMODE_LUMA_Detail,
	HISTMODE_END
};

#define SUB_DLG_DC_NEW_SCENE_DET    0

#define DC_MODE_OLD			0
#define DC_MODE_NEW_SW		1
#define DC_MODE_NEW_HW		2
#define DC_MODE_SCENE_DET	3

#define SLOPE_SEL_MAX		1
#define SLOPE_SEL_MIN		2
#define SLOPE_SEL_CHROMA	4

/////////////////////////////////////////////////////////////////////////////
// CUserCurveDlg dialog

class CUserCurveDlg : public CDialog
{
// Construction
public:
	CUserCurveDlg(CWnd* pParent = NULL);   // standard constructor

	friend class CDynamicContrastSceneDetectDlg;
	friend class CDCSceneDetSub1Dlg;
	friend class CDCSceneDetSub2Dlg;

	// VIP Table

	int m_nUserCurveSrcIdxSel;
	int m_nUserCurveSrcSel;

	dcc_common m_dcSWSceneDet;

	// Dynamic Contrast Mode Sel
	int m_nDCMode;
	BOOL dlc_sync;


	CDynamicContrastSceneDetectDlg m_dlgDynamicContrastSceneDetect;

// Dialog Data
	//{{AFX_DATA(CUserCurveDlg)
	enum { IDD = IDD_DIALOG_USER_CURVE };
	CTabCtrl	m_ctrlTab;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CUserCurveDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nTabSel;
	CMemDCEx m_MemDCBG;
	CRect m_rectUserCurve;
	CPoint ptMouseClick;
	BOOL m_bMouseDown;
	BOOL m_bDrawLumaHist;
	double m_dOutput[16], m_dSlope[16], m_dBin[16];
	double m_dHistogram[16], m_dHistogramPer[16];
	double m_dChromaHistogram[14];
	unsigned int m_nFinalBin[16], m_nFinalBinNoUser[16];//??
	long int m_nBinIndex[16];
	BOOL m_bDrawRef, m_bDrawFinalBin, m_bDrawFinalBinNoUser;
	unsigned long m_ulPixelNum[16], m_ulChromaPixelNum[14];
	double m_dChromaHistPer[14];
	double m_dPixelNumAvg, m_dPixelNumNormalizeAvg;
	double m_dChromaPixelNumAvg, m_dChromaPixelNumNormalizeAvg;
	double m_dDetailNumAvg, m_dDetailNumNormalizeAvg;
	double m_dHistogramDetail[16], m_dHistogramDetailAvg[16];
	unsigned long m_ulPixelNumTotal;

	///////////////////
	CPoint m_ptSelStart, m_ptSelEnd;
	double m_dAvgY;
	BOOL m_bDrawLumaSlopeCurve, m_bDrawChromaGainCurve;
	double m_dDynSatCurState, m_dDynSatCurStateNormalize;
	int m_nDynSatTh;
	int m_nDynSatMax;
	int m_nDynSatMin;
	int m_nDynSatCur;
	double m_dChromaW[6];
	BOOL m_bGetHistContinueMode;
	BOOL m_bGetHistRunning;
	// New Dynamic Contrast
	BOOL m_bCanDropNewDC;
	int m_nNewDCDropSel;

	// Scene Detect Dynamic Contrast
	int m_nCurSceneSel;
	BOOL m_bShowRealFinalCurve;

	CVirtualPanelDlg m_dlgVirtualPanel;

	// Get Luma Histogram
	void GetLumaHistogram();
	// Get Chroma Histogram
	void GetChromaHistogram();
	// Get Avg Y;
	void GetAvgY();



	BOOL CheckPointSceneDC(CPoint point);
	void MoveSceneDC(CPoint point);
	void SetWindowFunc();
	void DrawMemDCU();
	void DrawUserCurve();
	void SetWindow();
	void GetHistogramAll(BOOL bLuma=TRUE, BOOL bChroma=TRUE);
	void DcApplyTo();
	void DcApplyToScene();
	void DcApplyToSceneChroma();
	void DcApplyAll();
	void CreatTab(int nMode, BOOL bIsFirstInit=FALSE);
	void ChangeTabSel(int nSel);
	BOOL CheckNewDCRButtonDown(CPoint point);
	void InitSceneDCValue();
	void PopupSceneDCSubMenu(dcc_cfg *pdcBase, int nSel, int nIndex, CPoint &point);
	inline void SyncSceneDC();
	void SceneDCApplyAll();
	void SceneDCApplyTo();
	void ResetComboMapSrc();
	void GetFinalCurve();

	static unsigned __stdcall SetWindowThread(LPVOID arg);
	static unsigned __stdcall CUserCurveDlg::GetHistogramThread(LPVOID arg);

	static void CALLBACK GetDataCall(CWnd* pParentWnd);
	// Generated message map functions
	//{{AFX_MSG(CUserCurveDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnGetHistogram();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSetWindow();
	afx_msg void OnDestroy();
	afx_msg void OnVirtualPanel();
	afx_msg void OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBtnUserCurveSetIndex();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_USERCURVEDLG_H__D809AEEC_A918_451B_AAB1_A8E93838CAC8__INCLUDED_)
