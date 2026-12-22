#if !defined(AFX_DSSHARPNESSITEMDLG_H__3107AD05_C7C0_4ED9_87FF_2F55516E3F1E__INCLUDED_)
#define AFX_DSSHARPNESSITEMDLG_H__3107AD05_C7C0_4ED9_87FF_2F55516E3F1E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DSSharpnessItemDlg.h : header file
//

enum{
	ANGLE_TYPE_ALL = 0,
	ANGLE_TYPE_H_OR_V,
	ANGLE_TYPE_H_AND_V
};

enum{
	ANGLE_SEL_V = 0,
	ANGLE_SEL_H
};

/////////////////////////////////////////////////////////////////////////////
// CDSSharpnessItemDlg dialog

typedef struct _DSSHARPNESS_POINT
{
	POINT npt0;
	POINT npt1;
	POINT npt2;
	POINT npt3;
}DSSHARPPT, *LPDSSHARPPT;

typedef struct _DS_SHARPNESS_BASE
{
	int nFac0;
	int nFac1;
	int nFac2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nOSLimit;
	int nUSLimit;
	unsigned char ucOSLimit[4];
	unsigned char ucUSLimit[4];
} DSSHARPBASE, *LPDSSHARPBASE;

typedef struct _DS_RATIO
{
	int nRatio0;
	int nRatio1;
	int nRatio2;
	int nRatio3;
	int nRatio4;
	int nRatio5;
	int nRatio6;
} DS_RATIO;

typedef struct _DS_LUMA_PARAM
{
	int nRatio0;
	int nRatio1;
	int nRatio2;
	int nRatio3;
	int nRatio4;
	int nRatio5;
	int nRatio6;
	int nFac0;
	int nFac1;
	int nFac2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nOversht;
	int nUnderSht;
	BYTE nShootCtrlOvun;
	BYTE nShootCtrlCrossTapsV;
	BYTE nShootCtrlCrossTapsH;
	BYTE nAngleOvershootLimit;
	BYTE nAngleUndershootLimit;
	BYTE nShootCtrlAngleTaps;
	BYTE reserved[2];
} DS_LUMA_PARAM;

typedef struct
{
	int nFac0;
	int nFac1;
	int nFac2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nOversht;
	int nUnderSht;
	BYTE nShootCtrlOvunC;
	BYTE nShootCtrlCrossTapsC;
	BYTE nAngleOvershootLimit;
	BYTE nAngleUndershootLimit;
	BYTE nShootCtrlAngleTaps;
	BYTE reserved[3];
} DS_CHROMA_PARAM;
typedef struct
{
	int disableFuncEn;
	int disableAngleSel;
} DS_RES_PARAM;
typedef struct _DS_SHRP_DATA
{
	DSSHARPBASE dsshrp[2][3];
	DS_RATIO ratioL[3];
	DS_RATIO ratioC;
	int nDSDirectSel[3];
	int nDSHVDirectSel[3];
} DSSHRP_DATA, *LPDSSHRP_DATA;

class CDSSharpnessItemDlg : public CDialog
{
// Construction
public:
	CDSSharpnessItemDlg(CWnd* pParent = NULL);   // standard constructor
	friend class CDSSharpnessDlg;

// Dialog Data
	//{{AFX_DATA(CDSSharpnessItemDlg)
	enum { IDD = IDD_DIALOG_DS_SHARPNESS_ITEM };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDSSharpnessItemDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nType;
	DSSHARPPT m_dsshrpPT;
	void UpdateUI();
	void CalcRegToPointAndUpdateUI(BOOL bEnableFix = TRUE);
	
	// Generated message map functions
	//{{AFX_MSG(CDSSharpnessItemDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DSSHARPNESSITEMDLG_H__3107AD05_C7C0_4ED9_87FF_2F55516E3F1E__INCLUDED_)
