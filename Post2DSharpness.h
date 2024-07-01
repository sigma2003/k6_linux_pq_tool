/*
*SPDX-FileContributor:  POST2DSHARPNESS implementation, modify the read/write register address and function.
*/
#if !defined(AFX_POST2DSHARPNESS_H__B648ABC1_F530_451B_8E54_28523631E1A7__INCLUDED_)
#define AFX_POST2DSHARPNESS_H__B648ABC1_F530_451B_8E54_28523631E1A7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Post2DSharpness.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// POST2DSHARPNESS dialog

//Register #define
#define slr_2d_l_gain_0		0x5840dd0c
#define slr_2d_l_gain_1		0x5840dd10
#define slr_2d_l_gain_2		0x5840dd14
#define slr_2d_l_gain_th0	0x5840dd18
#define slr_2d_l_gain_th1 	0x5840dd1c
#define slr_2d_l_gain_slope0 	0x5840dd20
#define slr_2d_l_gain_slope1 	0x5840dd24
#define slr_2d_c_gain_0		0x5840dd28
#define slr_2d_c_gain_1		0x5840dd2c
#define slr_2d_c_gain_2		0x5840dd30
#define slr_2d_c_gain_th0	0x5840dd34
#define slr_2d_c_gain_th1 	0x5840dd38
#define slr_2d_c_gain_slope0 	0x5840dd3c
#define slr_2d_c_gain_slope1 	0x5840dd40
#define slr_2d_l_scale	 	0x5840dd54
#define slr_2d_c_scale	 	0x5840dd58
#define slr_2d_l_shoot_tap 	0x5840dd5c
#define slr_2d_c_shoot_tap 	0x5840dd60
#define slr_2d_l_ovsht_fac 	0x5840dd64
#define slr_2d_l_unsht_fac 	0x5840dd68
#define slr_2d_c_ovsht_fac 	0x5840dd6c
#define slr_2d_c_unsht_fac 	0x5840dd70
#define slr_2d_l_ovsht_clip 	0x5840dd74
#define slr_2d_l_unsht_clip 	0x5840dd78
#define slr_2d_c_ovsht_clip 	0x5840dd7c
#define slr_2d_c_unsht_clip 	0x5840dd80
#define slr_2d_l_sel 		0x5840dd44
#define slr_2d_c_sel 		0x5840dd84
#define slr_2d_sharp_en		0x5840dd00

#define slr_2d_l_gain_tap		0x5840dd04
#define slr_2d_c_gain_tap		0x5840dd08
#define bCHROMA 1
#define bLUMA   0

enum
{
	DrawLuma=0x1,
	DrawChroma=0x2,
	DrawAll=0x3,
};

typedef struct{
	int nFilterMode;
	int nScale;
	int nGaintap;
	int nShoottap;
}POST_2DSHARP_PARA;

typedef struct
{
	int nlGain_0;
	int nlGain_1;
	int nlGain_2;
	int nlTh0;
	int nlTh1;
	int nlSlope0;
	int nlSlope1;
	int nlNormalOvershoot; 
	int nlNormalUnderhoot;	
	int nlOvershootFactor;
	int nlUnderhootFactor;	
}POST_2DSHARP_LUMA_MODE;

typedef struct _POST_2DSHARP_DATA
{	
	int ncGain_0;
	int ncGain_1;
	int ncGain_2;
	int ncTh0;
	int ncTh1;
	int ncSlope0;
	int ncSlope1;
}POST_2DSHARP_CHROMA_MODE;

typedef struct 
{
	BOOL bPost2DSharpEn;
	POST_2DSHARP_PARA typeLC[2];
	POST_2DSHARP_LUMA_MODE lumaPara;
	POST_2DSHARP_CHROMA_MODE chromaPara;
}POST_2DSHARP_REG;

class POST2DSHARPNESS : public CDialog
{
// Construction
public:
	POST2DSHARPNESS(CWnd* pParent = NULL);   // standard constructor
	void DrawBG(CMemDCEx &MemDC);
	void DrawFG(CMemDCEx &Mem,BOOL LUMAorCHROMA);
	BOOL bPost2DSharp_en[MAP_SRCINDEX_MAX_NUM];
	POST_2DSHARP_PARA m_Post2DSharpPara[MAP_SRCINDEX_MAX_NUM][2];//0:luma 1:chroma
	POST_2DSHARP_LUMA_MODE m_Post2DSharpLuma[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	POST_2DSHARP_CHROMA_MODE m_Post2DSharpChroma[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];

	BOOL bPost2DSharp_en_No_Memc[MAP_SRCINDEX_MAX_NUM];
	POST_2DSHARP_PARA m_Post2DSharpPara_No_Memc[MAP_SRCINDEX_MAX_NUM][2];//0:luma 1:chroma
	POST_2DSHARP_LUMA_MODE m_Post2DSharpLuma_No_Memc[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	POST_2DSHARP_CHROMA_MODE m_Post2DSharpChroma_No_Memc[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];

	BOOL bPost2DSharp_en_Memc[MAP_SRCINDEX_MAX_NUM];
	POST_2DSHARP_PARA m_Post2DSharpPara_Memc[MAP_SRCINDEX_MAX_NUM][2];//0:luma 1:chroma
	POST_2DSHARP_LUMA_MODE m_Post2DSharpLuma_Memc[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	POST_2DSHARP_CHROMA_MODE m_Post2DSharpChroma_Memc[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];

	POST_2DSHARP_REG m_Post2DReg;
	char szText[100];
	int lx[3][4],ly[3][4],cx[3][4],cy[3][4];
	COLORREF c[3];
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nPost2DSharpSrcIdxSel;
	int m_nPost2DSharpSrcSel;
	CRect rectText;
	int nlP1,nlP3,ncP1,ncP3;
	CRect m_rect_2DSharpLUMA,m_rect_2DSharpCHROMA;
	int aLUMA2DSHARPx[4],aLUMA2DSHARPy[4];
	int aCHROMA2DSHARPx[4],aCHROMA2DSHARPy[4];
	void SelectPt(CPoint point);
	int m_nPtSelLUMA,m_nPtSelCHROMA;
	bool m_bMouseDown_2DLUMA,m_bMouseDown_2DCHROMA;
	bool m_bKeyEnter;
	void MovePoint(CPoint point);
	void ComputeXY(BOOL LC);
	void UpdateHW();
	void Draw(int type);
	void InitFromVIPTable(BOOL bFrom_VIP_Table);
	void Data_SetDlgItemToValue(int nCtrlID,int bSetAll);
	void Data_SetScrollItemToValue(int nCtrlID,int bSetAll);
	void Data_SetValueToDlgItem(int nCtrlID,int bSetAll);
	void Data_SetValueToHW(int nCtrlID,int bSetAll);
	void SetHWValuetoUIValue();
	BOOL  bChroma;
	BOOL  bLuma;
	BOOL  m_bMemc;
	void ExportXml(xml_node tab_node, int tab_idx, bool bmemc);
	void ImportXml(xml_node tab_node, int tab_idx, bool bmemc);
	void SetTableToMemc(bool bmemc);
	void SetMemcToTable(bool bmemc);
	void UpdateDataToUI();
// Dialog Data
	//{{AFX_DATA(POST2DSHARPNESS)
	enum { IDD = IDD_DIALOG_POST2DSHARPNESS };
	BOOL	m_bSyncWithTV;
	BOOL    m_bRelated;
	BOOL	n_UserUpdate;
	int		m_Post2D_Sharpness;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(POST2DSHARPNESS)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetScrollRange();
	void SetTableValueToDefault(int TableIdx);
	void UI_ComputeRelatedAddr(int ScrollID);
	void UI_SetPicVariable(int DrawType);
	void Data_SetRelatedValue(int CtrlID,int Gap);
	void SetUIRelatedVar();
	int CheckBoundary(int Value);
	// Generated message map functions
	//{{AFX_MSG(POST2DSHARPNESS)
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBUTTONPOST2DSHARPSetIndex2();
	afx_msg void OnBtnPost2DSharpGetFromTV();
	afx_msg void OnBtnPost2DSharpWriteToTV();
	afx_msg void OnBtnReset();
	afx_msg void OnBtnApplyTo();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POST2DSHARPNESS_H__B648ABC1_F530_451B_8E54_28523631E1A7__INCLUDED_)
