/*
*SPDX-FileContributor:  RANGE implementation, modify the read/write register address and function.
*/
#if !defined(AFX_RANGEDLG_H__50534BD1_3D54_4D3E_934C_5232FE7C7F17__INCLUDED_)
#define AFX_RANGEDLG_H__50534BD1_3D54_4D3E_934C_5232FE7C7F17__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RangeDlg.h : header file
//
#define COLOR_MATRIX_YPP_COMP_OFFSET  64*4
#define COLOR_MATRIX_GAIN_BIT_SYSTEM  10
#define BRIGHTNESS_OFFSET  (2 << (COLOR_MATRIX_GAIN_BIT_SYSTEM - 1))
#ifndef COLORMATRIX_MAP 
#define COLORMATRIX_MAP _declspec(dllexport)  
#else  
#define COLORMATRIX_MAP _declspec(dllimport)  
#endif

#include "ParamDefine.h"
#include "DSSharpnessDlg.h"
#include "SharpnessItemDlg.h"
#include "HSharpnessDlg.h"
#include "HSharpnessItemDlg.h"
#include "PreDCTI.h"
#include "PreDLTI.h"
#include "PostDCTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PeakingDlg.h"
#include "PEAK_LTI.h"
#include "DPYTopSharpnessDlg.h"

/////////////////////////////////////////////////////////////////////////////
// CRangeDlg dialog

typedef struct _RANGE_SET
{
	int nBrightness;
	int nContrast;
	int nSaturation;
	int nSharpness;
	int nTintGet;//hue

	int nRGain;
	int nGGain;
	int nBGain;
	int nROffset;
	int nGOffset;
	int nBOffset;
} RANGE_SET, *LPRANGE_SET;

typedef struct colormatrix_para {
	short csc_value[12];
}COLOR_MATRIX;
typedef struct gamma_data_t {
	UINT32 lut[GAMMA_LEVEL_TOTAL];
}GAMMA_DATA;

typedef struct range_data_t {
	int brightness;
	int contrast;
	int saturation;
	int sharpness;
	int hue;
	int ct_gain[3];
	int ct_bias[3];
}RANGE_DATA;

typedef struct colormatrix_buff
{
	COLOR_MATRIX *input;
	COLOR_MATRIX *output;
	GAMMA_DATA *cur_lut;
	GAMMA_DATA *gamma_out;
	RANGE_DATA pt_para;
}COLORMATRIX_BUFF;

typedef struct{
	DS_LUMA_PARAM luma_para;
	DS_CHROMA_PARAM chroma_para;
}DS_SHARP_TYPE;

typedef struct {
	DS_SHARP_TYPE weak;
	DS_SHARP_TYPE medium;
	DS_SHARP_TYPE strong;
}DSSHRP_MODE_DATA;

typedef struct {
	SHARPORIG weak;
	SHARPORIG medium;
	SHARPORIG strong;
}DDYSHRP_MODE_DATA;

typedef struct{
	HSHARPPARAM hSharpParam[2];
}HSHRP_TYPE;

typedef struct {
	HSHRP_TYPE weak;
	HSHRP_TYPE medium;
	HSHRP_TYPE strong;
}HSHRP_MODE_DATA;

typedef struct {
	PRE_DCTI_DATA weak;
	PRE_DCTI_DATA medium;
	PRE_DCTI_DATA strong;
}PREDCTI_MODE_DATA;

typedef struct{
	POST_2DSHARP_LUMA_MODE lumaPara;
	POST_2DSHARP_CHROMA_MODE chromaPara;
}POST_2DSHARP_MODE;

typedef struct{
	POST_2DSHARP_MODE weak;
	POST_2DSHARP_MODE medium;
	POST_2DSHARP_MODE strong;
}POST_2DSHARP_MODE_DATA;

typedef struct{
	PEAKING_MODE_PARA weak;
	PEAKING_MODE_PARA medium;
	PEAKING_MODE_PARA strong;
}PEAKING_MODE_DATA;

typedef struct{
	LTI_MODE_PARA weak;
	LTI_MODE_PARA medium;
	LTI_MODE_PARA strong;
}LTI_MODE_DATA;

typedef struct{
	PEAKING_MODE_DATA peakingData;
	LTI_MODE_DATA ltiData;
}PEAKING_LTI_MODE;

typedef struct{
	PEAKING res;
}PEAKING_FILTER_DATA;
typedef struct 
{
	PRE_DLTI_DATA weak;
	PRE_DLTI_DATA medium;
	PRE_DLTI_DATA strong;
}PRE_DLTI_MODE_DATA;
typedef struct 
{
	POST_DCTI_DATA weak;
	POST_DCTI_DATA medium;
	POST_DCTI_DATA strong;
}POST_DCTI_MODE_DATA;
typedef struct 
{
	POST_DLTI_DATA weak;
	POST_DLTI_DATA medium;
	POST_DLTI_DATA strong;
}POST_DLTI_MODE_DATA;

typedef struct sharpness_mode_t {
	DSSHRP_MODE_DATA ds_mode;
	DDYSHRP_MODE_DATA dpy_mode;
	HSHRP_MODE_DATA hor_mode;
	PREDCTI_MODE_DATA predcti_mode;
	PRE_DLTI_MODE_DATA predlti_mode;
	POST_DCTI_MODE_DATA postdcti_mode;
	POST_DLTI_MODE_DATA postdlti_mode;
	POST_2DSHARP_MODE_DATA sharp2d_mode;
	PEAKING_LTI_MODE peaking_lti_mode;
	PEAKING_LTI_MODE dpy_peaking_lti_mode;
	PEAKING_LTI_MODE dpy_cb_peaking_lti_mode;
	PEAKING_LTI_MODE dpy_cr_peaking_lti_mode;
} SHARPNESS_MODE;

typedef struct sharpness_data_t {
	DSSHRP_DATA_SINGLE ds_data;
	SHARPORIG dpy_data;
	HSHRP_DATA_SINGLE hor_data;
	PRE_DCTI_REG predcti_data;
	PRE_DLTI_REG predlti_data;
	POST_DCTI_REG postdcti_data;
	POST_DLTI_REG postdlti_data;
	POST_2DSHARP_REG sharp2d_data;
	PEAKING_LTI_REG peaking_lti_data;
	PEAKING_FILTER_DATA peaking_filter_data;
	DPYTOP_Y_REG dpy_sharp_top_data;
	DPYTOP_CB_REG dpy_sharp_top_cb_data;
	DPYTOP_CR_REG dpy_sharp_top_cr_data;
} SHARPNESS_DATA;

typedef struct sharpness_buff
{
	SHARPNESS_MODE input_m;
	SHARPNESS_DATA input;
	SHARPNESS_DATA* output;
	SHARPNESS_MODE* output_m;
} SHARPNESS_BUFF;

typedef struct imgquality_reg
{
	cm_reg cm_out;
	RANGE_DATA pt_para;
	GAMMA_DATA gamma_out;
	SHARPNESS_DATA sharpness_out;
}IMGQUALITY_REG;

typedef void (_cdecl *pfColormatrixValueMap) (COLOR_MATRIX *cur, RANGE_DATA range,COLOR_MATRIX *target);
typedef void (_cdecl *pfgammaValueMap) (GAMMA_DATA *cur_lut, RANGE_DATA range,GAMMA_DATA *target);
typedef void (_cdecl *pfinit_colormatrix_buff) (COLORMATRIX_BUFF *pt_buff);
typedef void (_cdecl *pffree_colormatrix_buff) (COLORMATRIX_BUFF *pt_buff); 
typedef void (_cdecl *pfinit_sharpness_buff) (SHARPNESS_BUFF *pt_buff);
typedef void (_cdecl *pffree_sharpness_buff) (SHARPNESS_BUFF *pt_buff);
typedef void (_cdecl *pfSharpnessValueMap) (INT sharpness, SHARPNESS_MODE src_mode, SHARPNESS_DATA src, SHARPNESS_DATA *target);

class CRangeDlg : public CDialog
{
// Construction
public:
	CRangeDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CRangeDlg();
	// For VIP Table
	RANGE_SET  m_rangeForGet[MAP_SRCINDEX_MAX_NUM];
	COLORMATRIX_BUFF m_CmData;
	SHARPNESS_BUFF m_SharpnessData;
	IMGQUALITY_REG m_ImgQualityReg;
	BOOL m_bUseFullHue;
	BOOL m_bPCnoGamma;
	int m_nOSDGainBitSystem;
	int m_nOSDBiasBitSystem;
	BOOL m_bAllow2XGainMax;
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nRangeSrcIdxSel;
	int m_nRangeSrcSel;
	// For connect initial
	HMODULE pCmMap;
	pfColormatrixValueMap m_pfColormatrixValueMap;
	pfgammaValueMap m_pfgammaValueMap;
	pfinit_colormatrix_buff m_pfinit_colormatrix_buff;
	pffree_colormatrix_buff m_pffree_colormatrix_buff;
	pfinit_sharpness_buff m_pfinit_sharpness_buff;
	pffree_sharpness_buff m_ppffree_sharpness_buff;
	pfSharpnessValueMap m_pfSharpnessValueMap;

// Dialog Data
	//{{AFX_DATA(CRangeDlg)
	enum { IDD = IDD_DIALOG_RANGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRangeDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_nLastChangeCtrlID;
	BOOL m_bSync, m_bCTSync, m_bDebugSync, m_bStyle;
	BOOL m_bModifiedValue;
	BOOL m_bCheckSrcMatch;
	BOOL m_bContrastBypass;
	BOOL m_bBrightnessBypass;
	BOOL m_bCTGainBypass;
	BOOL m_bCTBiasBypass;
	int m_nAdvItem;
	//=========for SW system=============
	int m_nGainBitSystem;
	int m_nBiasBitSystem;
	void LoadColorMatrixMapLib();
	void InitialValue();
	void UpdateUI();
	void SetRange();
	void GetRange();
	void GetRangeSW();
	void SetRangeSW();
	void SetDebug();
	void SyncColorTempRange(RANGE_SET *range);
	void SetHueScrollRange();
	void ProcessEditCtrl(int nCtrlID);
	void SetStyleWndReadOnly();

	void RadioRange(UINT nID);
	void SetMaxGainRange();
	void ChangeGainBit(int nFrom, int nTo);

	// Generated message map functions
	//{{AFX_MSG(CRangeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnSetValue();
	afx_msg void OnGetValue();
	afx_msg void OnReset();
	afx_msg void OnBtnRangeSetIndex();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_RANGEDLG_H__50534BD1_3D54_4D3E_934C_5232FE7C7F17__INCLUDED_)
