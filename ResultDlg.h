/*
*SPDX-FileContributor:  CResultDlg implementation, modify the read/write register address and function.
*/
#if !defined(AFX_RESULTDLG_H__569FD0DB_9AD4_4016_AC4C_93ABC42DA4CB__INCLUDED_)
#define AFX_RESULTDLG_H__569FD0DB_9AD4_4016_AC4C_93ABC42DA4CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ResultDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CResultDlg dialog

class CResultDlg : public CDialog
{
// Construction
public:
	CResultDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CResultDlg)
	enum { IDD = IDD_DIALOG_RESULT };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CResultDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL m_bViewR, m_bViewG, m_bViewB, m_bViewW, m_bView20, m_bView22, m_bView25;
	BOOL bDrawMeasurePattern;
	BOOL bShowPatternxyLv, bDrawPatternLvNormalize;
	int m_nCurrentReadPosition, m_nMaxReadPosition;
	BOOL bDrawCIERange;
	BOOL m_nDrawColorSpace;
	CPoint ptMouseClick;

	CRect m_rectMeasure, m_rectFinalLv, m_rectFinalxy, m_rectEstimateLv, m_rectEstimatexy, m_rectPatternxyLv;
	CRect m_rectR, m_rectG, m_rectB, m_rectW, m_rect20, m_rect22, m_rect25;
	CRect m_rectPatternLvNormalize;
	CDC m_MemDCFinalLv, m_MemDCFinalxy, m_MemDCEstimateLv, m_MemDCEstimatexy, m_MemDCPatternLv, m_MemDCPatternxy;
	CBitmap m_MemBitmapFinalLv, *m_pOldBitFinalLv, m_MemBitmapFinalxy, *m_pOldBitFinalxy, m_MemBitmapEstimateLv, *m_pOldBitEstimateLv, m_MemBitmapEstimatexy, *m_pOldBitEstimatexy, m_MemBitmapPatternLv, *m_pOldBitPatternLv, m_MemBitmapPatternxy, *m_pOldBitPatternxy;
	CDC m_MemDCCIE;
	CBitmap m_MemBitmapCIE, *m_pOldBitCIE;
	
	bool bMouseDownEstimateLv, bMouseDownEstimatexy, bMouseDownFinalLv, bMouseDownFinalxy, bMouseDownPatternLv, bMouseDownPatternxy;;
	bool bShowPositionEstimateLv, bShowPositionEstimatexy, bShowPositionFinalLv, bShowPositionFinalxy, bShowPositionPatternLv, bShowPositionPatternxy;
	DPOINT m_dptEstimateLv, m_dptEstimatexy, m_dptFinalLv, m_dptFinalxy, m_dptPatternLv, m_dptPatternxy;
	double m_pdGammaIdxLinear[GAMMA_LEVEL_TOTAL], pdPatternGammaIdxLinear[256];
	CHROMATICITY m_pcmReadMaxR; // Panel Max R (read from Excel)
	CHROMATICITY m_pcmReadMaxG; // Panel Max G (read from Excel)
	CHROMATICITY m_pcmReadMaxB; // Panel Max B (read from Excel)
	CHROMATICITY m_pcmReadMeasureR[GAMMA_LEVEL_TOTAL]; // Panel original R (read from Excel)
	CHROMATICITY m_pcmReadMeasureG[GAMMA_LEVEL_TOTAL]; // Panel original G (read from Excel)
	CHROMATICITY m_pcmReadMeasureB[GAMMA_LEVEL_TOTAL]; // Panel original B (read from Excel)
	CPtrList prgbGammaReadList;
	CPtrList pcmMeasureReadList;
	bool m_bDrawReadResultAdv;

	void DrawMeasureCurve();
	void DrawCorrectCurve();
	void DrawEstimateLvCurve();
	void DrawEstimatexyCurve();
	void DrawFinalLvCurve();
	void DrawFinalxyCurve();

	void DrawMemEstimateLvCurve();
	void DrawMemEstimatexyCurve();
	void DrawMemFinalLvCurve();
	void DrawMemFinalxyCurve();
	void DrawMemPatternLvCurve();
	void DrawMemPatternxyCurve();
	void DrawMemCIE();

	bool LoadMeasureCurve();
	bool LoadMeasureCurveAdv();

	void CalcCIECurvePoint(CRect& rect, DPOINT& dptValue, DPOINT& dptMax, DPOINT& dptMin, CPoint &pt, double dptList[][2], int nPointNum, int nSplneClose);

	// Generated message map functions
	//{{AFX_MSG(CResultDlg)
	afx_msg void OnSaveETargetLv();
	afx_msg void OnSaveETargetxy();
	afx_msg void OnPaint();
	afx_msg void OnSaveMTargetLv();
	afx_msg void OnSaveMTargetXy();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLoadMeasurePattern();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RESULTDLG_H__569FD0DB_9AD4_4016_AC4C_93ABC42DA4CB__INCLUDED_)
