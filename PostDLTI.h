/*
*SPDX-FileContributor:  POSTDLTI implementation, modify the read/write register address and function.
*/
#if !defined(AFX_POSTDLTI_H__E1544E7D_9FD2_4F93_BFB7_C15D675E68DA__INCLUDED_)
#define AFX_POSTDLTI_H__E1544E7D_9FD2_4F93_BFB7_C15D675E68DA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PostDLTI.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// POSTDLTI dialog

#define slr_dlti_c1_pre 0x5840df44
#define slr_dlti_c2_pre 0x5840df48
#define slr_dlti_c3_pre 0x5840df4c
#define slr_dlti_c4_pre 0x5840df50
#define slr_dlti_c5_pre 0x5840df54
#define slr_dlti_c6_pre 0x5840df58

#define slr_dlti_dclip_en_post			0x5840dfb0
#define slr_dlti_dclip_sel_post			0x5840dfb4
#define slr_dlti_dclip_ovsht_dclip_post 0x5840dfb8
#define slr_dlti_dclip_unsht_dclip_post 0x5840dfbc
#define slr_dlti_dclip_ovsht_clip_post	0x5840df94
#define slr_dlti_dclip_unsht_clip_post	0x5840df98


#define slr_dlti_scale_post				0x5840df74
#define slr_dlti_gain_tap_post			0x5840df04
#define slr_dlti_shoot_tap_post			0x5840df7c
#define slr_dlti_ovsht_fac_post			0x5840df84
#define slr_dlti_unsht_fac_post			0x5840df88


#define slr_dlti_gain_0_post			0x5840df0c
#define slr_dlti_gain_1_post			0x5840df10
#define slr_dlti_gain_2_post			0x5840df14
#define slr_dlti_gain_th0_post			0x5840df18
#define slr_dlti_gain_th1_post			0x5840df1c
#define slr_dlti_gain_slope0_post		0x5840df20
#define slr_dlti_gain_slope1_post		0x5840df24

typedef struct _POST_DLTI_DATA
{
	int nGain_0;
	int nGain_1;
	int nGain_2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nNormalOvershoot;
	int nNormalUndershoot;
}POST_DLTI_DATA;//mode para

typedef struct _POST_DLTI_DATA2
{
	BOOL bDynamicClip_en;
	int nDynamicClipMode;
	int nCoef_1;
	int nCoef_2;
	int nCoef_3;
	int nCoef_4;
	int nCoef_5;
	int nCoef_6;
	int nDynamicClipOvershoot;
	int nDynamicClipUndershoot;
	int nDynamicClipOvershootfactor;
	int nDynamicClipUndershootfactor;
	int nScale;
	int nGainTap;
	int nShootTap;
}POST_DLTI_DATA2;

typedef struct
{
	POST_DLTI_DATA2 para;
	POST_DLTI_DATA modePara;
}POST_DLTI_REG;

class POSTDLTI : public CDialog
{
// Construction
public:
	POSTDLTI(CWnd* pParent = NULL);   // standard constructor
void DrawBG(CMemDCEx &MemDC_IDC_FRAME_POST_DLTI);
void DrawFG(CMemDCEx &MemDC_IDC_FRAME_POST_DLTI);

POST_DLTI_DATA m_PostDLTI[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
POST_DLTI_DATA2 m_PostDLTI2[MAP_SRCINDEX_MAX_NUM];
POST_DLTI_REG m_PostDLTIReg;
char szText[100];
int x[3][4];
int y[3][4];
BYTE m_bySrcIndex[MAP_SRC_NUM];
int m_nPostDLTISrcIdxSel;
int m_nPostDLTISrcSel;
CRect rectText;
int nP1,nP3;
COLORREF c[3];
CRect m_rect_POSTDLTI;
int aPOSTDLTIx[4];
int aPOSTDLTIy[4];
void InitFromVIPTable(BOOL bFrom_VIP_Table);
void SelectPt_POSTDLTI(CPoint point);
int m_nPtSel;
bool m_bMouseDown_POSTDLTI;
bool m_bKeyEnter;
void MovePoint(CPoint point);
void ComputeXY();
void UpdateHW();
void ExportXml(xml_node tab_node, int tab_idx);
void ImportXml(xml_node tab_node, int tab_idx);
void UpdateDataToUI();
// Dialog Data
	//{{AFX_DATA(POSTDLTI)
	enum { IDD = IDD_DIALOG_POSTDLTI };
	BOOL	m_bSyncWithTV;
	BOOL    m_bRelated;
	BOOL	n_UserUpdate;
	int		m_postDLTI_Sharpness;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(POSTDLTI)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetDLTIModeComboBox();
	void SetDLTIModeToTV();
	void SetUIRelatedVar();
	void SetScrollBarRange();
	void SetTableValueToDefault(int TableIdx);

	void UI_ComputeRelatedAddr(int ScrollID);

	void Data_SetValueToHW(int nCtrlID,int bSetAll);
	void Data_SetValueToDlgItem(int nCtrlID,int bSetAll);
	void Data_SetDlgItemValueToVar(int nCtrlID,int bSetAll);
	void Data_SetScrollItemToVar(int nCtrlID,int nValue);
	void Data_SetRelatedValue(int CtrlID,int Gap);

	void Draw();
	int CheckReDraw(int CtrlID);
	
	void CheckSyncToHw(int nCtrlID,int bSetAll);
	// Generated message map functions
	//{{AFX_MSG(POSTDLTI)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBUTTONPOSTDLTISetIndex();
	afx_msg void OnnBTNPOSTDLTIGetFromTv();
	afx_msg void OnBTNPOSTDLTIWriteToTV();
	afx_msg void OnBtnApplyTo();
	afx_msg void OnBtnReset();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POSTDLTI_H__E1544E7D_9FD2_4F93_BFB7_C15D675E68DA__INCLUDED_)
