/*
*SPDX-FileContributor: SigamaNR implementation, modify the read/write register address and function.
*/
#if !defined(AFX_SIGAMANR_H__A6FC1A9A_6193_4B6C_B47F_B77B8F826A27__INCLUDED_)
#define AFX_SIGAMANR_H__A6FC1A9A_6193_4B6C_B47F_B77B8F826A27__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SigamaNR.h : header file
//
#define ID_ALL -1
#define ID_SLP -2
/////////////////////////////////////////////////////////////////////////////
// SigamaNR dialog

#define SIGAMA_NR_OPERATE_ADDRESS 0x58406c00
#define SIGAMA_NR_WEAK_REGION_TEMPORAL_ADDRESS 0x58406c01
#define SIGAMA_NR_WEAK_REGION_VAR_SCALE_AGIN_ADDRESS 0x58406c04
#define SIGAMA_NR_WEAK_REGION_V_MOT_REF_SCALE_ADDRESS 0x58406c07
#define SIGAMA_NR_NORMAL_REGION_TEMPORAL_ADDRESS 0x58406c02
#define SIGAMA_NR_NORMAL_REGION_VAR_SCALE_AGIN_ADDRESS 0x58406c05
#define SIGAMA_NR_NORMAL_REGION_V_MOT_REF_SCALE_ADDRESS 0x58406c08
#define SIGAMA_NR_STRONG_REGION_TEMPORAL_ADDRESS 0x58406c03
#define SIGAMA_NR_STRONG_REGION_VAR_SCALE_AGIN_ADDRESS 0x58406c06
#define SIGAMA_NR_STRONG_REGION_V_MOT_REF_SCALE_ADDRESS 0x58406c09
#define SIGAMA_NR_COMPLEXITY_LEVEL_LOW_TH_ADDRESS 0x58406c0c
#define SIGAMA_NR_COMPLEXITY_LEVEL_MIDDLE_TH_ADDRESS 0x58406c0b
#define SIGAMA_NR_COMPLEXITY_LEVEL_HIGH_TH_ADDRESS 0x58406c0a
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_WEAK_ADDRESS 0x58406c33
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_NORMAL_ADDRESS 0x58406c34
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_STRONG_ADDRESS 0x58406c35
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_LOW_NOISE_TH_ADDRESS 0x58406c0e
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_STATIC_TH_ADDRESS 0x58406c1f
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_TH_ADDRESS 0x58406c21
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_COMPLEX_VAR_SCALE_ADDRESS 0x58406c31
#define SIGAMA_NR_ADAPTIVE_STATIC_TH_DETAIL_SCALE_ADDRESS 0x58406c32
#define SIGAMA_NR_POST_TNR_GAIN_WEAK_ADDRESS 0x58406c37
#define SIGAMA_NR_POST_TNR_GAIN_NORMAL_ADDRESS 0x58406c38
#define SIGAMA_NR_POST_TNR_GAIN_STRONG_ADDRESS 0x58406c39
#define SIGAMA_NR_VARIANCE_UPPER_BOUND_WEAK_ADDRESS 0x58406c24
#define SIGAMA_NR_VARIANCE_UPPER_BOUND_NORMAL_ADDRESS 0x58406c28
#define SIGAMA_NR_VARIANCE_UPPER_BOUND_STRONG_ADDRESS 0x58406c2c
#define SIGAMA_NR_VARIANCE_TH_MOTION_TH_BASE_ADDRESS 0x58406c1d
#define SIGAMA_NR_VARIANCE_TH_MOTION_TH_BOUND_ADDRESS 0x58406c1e
#define SIGAMA_NR_VARIANCE_TH_1_ADDRESS 0x58406c0f
#define SIGAMA_NR_VARIANCE_TH_2_ADDRESS 0x58406c10
#define SIGAMA_NR_VARIANCE_TH_3_ADDRESS 0x58406c11
#define SIGAMA_NR_VARIANCE_TH_4_ADDRESS 0x58406c12
#define SIGAMA_NR_VARIANCE_TH_5_ADDRESS 0x58406c13
#define SIGAMA_NR_VARIANCE_TH_6_ADDRESS 0x58406c14
#define SIGAMA_NR_VARIANCE_TH_7_ADDRESS 0x58406c15
#define SIGAMA_NR_MOTION_TH_1_ADDRESS 0x58406c16
#define SIGAMA_NR_MOTION_TH_2_ADDRESS 0x58406c17
#define SIGAMA_NR_MOTION_TH_3_ADDRESS 0x58406c18
#define SIGAMA_NR_MOTION_TH_4_ADDRESS 0x58406c19
#define SIGAMA_NR_MOTION_TH_5_ADDRESS 0x58406c1a
#define SIGAMA_NR_MOTION_TH_6_ADDRESS 0x58406c1b
#define SIGAMA_NR_MOTION_TH_7_ADDRESS 0x58406c1c
#define SIGAMA_NR_MISC_CTL_ADDRESS 0x58406c3d


#include "ParamDefine.h"


typedef struct _SigamaNR_Region_Data
{
	BYTE bTemporal;
	BYTE bVarScale;
	BYTE bGain;
	BYTE bVMotScale;
	BYTE bVRefScale;
}SigamaNR_Region_Data;

typedef struct _SigamaNR_Complexity_level_Data
{
	int bLowTH;
	int bMiddleTH;
	int bHighTH;
}SigamaNR_Complexity_level_Data;

typedef struct _SigamaNR_Post_TNR_Gain_Data
{
	BYTE bWeak;
	BYTE bNormal;
	BYTE bStrong;
}SigamaNR_Post_TNR_Gain_Data;

typedef struct _SigamaNR_Variance_Upper_Bound_Data
{
	UINT bWeak[2];
	UINT bNormal[2];
	UINT bStrong[2];
}SigamaNR_Variance_Upper_Bound_Data;

typedef struct _SigamaNR_Adaptive_Static_TH_Data
{
	int bWeak;
	int bNormal;
	int bStrong;
	int bLowNoiseTH;
	int bStaticTH;
	int bDetailTH;
	int bComplexScale;
	int bVarScale;
	int bDetailScale;
}SigamaNR_Adaptive_Static_TH_Data;

typedef struct  
{
	int operate;
	int mode;
	int misc_ctrl;
} SigmaNR_Para;

typedef struct
{
	int bTemporal;
	int bVarScale;
	int bFilGain;
	int bVMotScale;
	int bVRefScale;
	int bPostGain;
}SigamaNR_Mode_Para;

typedef struct 
{
	int base;
	int bound;
	int variance_th_0;
	int variance_th_1;
	int variance_th_2;
	int variance_th_3;
	int variance_th_4;
	int variance_th_5;
	int variance_th_6;
	int motion_th_0;
	int motion_th_1;
	int motion_th_2;
	int motion_th_3;
	int motion_th_4;
	int motion_th_5;
	int motion_th_6;
}SigmaNR_Variance_Th;

typedef struct
{
	SigmaNR_Para nr_para;
	SigamaNR_Mode_Para mode[3];
	SigamaNR_Complexity_level_Data complexity_level;
	SigamaNR_Adaptive_Static_TH_Data adaptive_static;
	SigamaNR_Variance_Upper_Bound_Data upper_bound;
	SigmaNR_Variance_Th variance_th;
}SigmaNR_Reg;

class SigamaNR : public CDialog
{
// Construction
private:
	void SetValue(int nID, int nItem);
	void GetValue();
	void SetDlgItem();
	void ApplyToIndex(int srcIdx, int typeIdx);
	void InitSigamaNRComboBox();
	CString GetXmlPath();
	BOOL ImportXml(int nSelection = 100);
	BOOL ExportXml();
	void ResetComboMapSrc();
public:
	SigamaNR(CWnd* pParent = NULL);   // standard constructor
	void DrawBG(CMemDCEx &MemDC_IDC_FRAME_SIGAMA_NR);
	void DrawFG(CMemDCEx &MemDC_IDC_FRAME_SIGAMA_NR);
	void SelectPt_Sigama_NR(CPoint point);
	void MovePoint(CPoint point);
	char szText[100];
	COLORREF c[3];
	CRect rectText;
	CRect m_rectSigama_NR;
	int m_nPtSel;
	bool m_bMouseDownSigamaNR;
	BYTE m_byNRSrcIndex[MAP_SRC_NUM]; // each source selected table index
	int m_nNRMapIdxSel; // current table index(1 - 8) bind by current source
	int m_nNRMapSrcSel; //current source select in Bind source  
	BOOL m_bSigamaNRSync;
	BYTE m_nOperate[MAP_SRCINDEX_MAX_NUM];
	BYTE m_nSigamaNRMode[MAP_SRCINDEX_MAX_NUM];
	SigamaNR_Region_Data m_nRegionData[STRENGTH_MAX][MAP_SRCINDEX_MAX_NUM];
	SigamaNR_Adaptive_Static_TH_Data m_nAdaptiveStaticTH[MAP_SRCINDEX_MAX_NUM];
	SigamaNR_Variance_Upper_Bound_Data m_nVarianceUpperBound[MAP_SRCINDEX_MAX_NUM];
	SigamaNR_Complexity_level_Data m_nComplexityLevel[MAP_SRCINDEX_MAX_NUM];
	SigamaNR_Post_TNR_Gain_Data m_nPostTNRGain[MAP_SRCINDEX_MAX_NUM];
	SigmaNR_Reg m_SigmaNrReg;
	BYTE m_nSigamaNRBase[MAP_SRCINDEX_MAX_NUM];
	BYTE m_nSigamaNRBound[MAP_SRCINDEX_MAX_NUM];
	BYTE m_nVariance_TH[7][MAP_SRCINDEX_MAX_NUM];
	BYTE m_nMotion_TH[7][MAP_SRCINDEX_MAX_NUM];
	BYTE m_nSigamaNRMiscCtl[MAP_SRCINDEX_MAX_NUM];
	nr_common m_nrdata;
// Dialog Data
	//{{AFX_DATA(SigamaNR)
	enum { IDD = IDD_DIALOG_SIGMA_NR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SigamaNR)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(SigamaNR)
	afx_msg void OnBtnApplyAll();
	afx_msg void OnBtnApplyCurrent();
	afx_msg void OnBtnApplyTo();
	afx_msg void OnGetValue();
	virtual BOOL OnInitDialog();
	afx_msg void OnSetValue();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnSigamaNrSetIndex();
	afx_msg void OnBTNSIGMAExportValue();
	afx_msg void OnBTNSIGMAImportValue();
	afx_msg void OnReadXml();
	afx_msg void OnWriteXml();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SIGAMANR_H__A6FC1A9A_6193_4B6C_B47F_B77B8F826A27__INCLUDED_)
