/*
*SPDX-FileContributor:  PREDLTI implementation, modify the read/write register address and function.
*/
#if !defined(AFX_PREDLTI_H__68E68957_7B0C_466A_B36D_CDD38B537C50__INCLUDED_)
#define AFX_PREDLTI_H__68E68957_7B0C_466A_B36D_CDD38B537C50__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreDLTI.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// PREDLTI dialog

#define reg_slr_dlti_en_pre			0x5840d720
#define reg_slr_dlti_gain_tap		0x5840d721
#define reg_slr_dlti_gain_0			0x5840d722
#define reg_slr_dlti_gain_1			0x5840d723
#define reg_slr_dlti_gain_2			0x5840d724
#define reg_slr_dlti_gain_th0		0x5840d725
#define reg_slr_dlti_gain_th1		0x5840d726
#define reg_slr_dlti_scale			0x5840d727
#define reg_slr_dlti_gain_slope0	0x5840d728
#define reg_slr_dlti_gain_slope1	0x5840d72c
#define reg_slr_dlti_c1_pre			0x5840d730
#define reg_slr_dlti_c2_pre			0x5840d734
#define reg_slr_dlti_c3_pre			0x5840d738
#define reg_slr_dlti_shoot_tap		0x5840d73c 

typedef struct _PRE_DLTI_DATA
{
	int nGain_0;
	int nGain_1;
	int nGain_2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
}PRE_DLTI_DATA;//modePara

typedef struct _PRE_DLTI_DATA2
{
	BOOL bPreDLTI_en;
	int nCoef_1;
	int nCoef_2;
	int nCoef_3;
	int nScale;
	int nGainTap;
	int nShootTap;
}PRE_DLTI_DATA2;//Data for VIP table

typedef struct
{
	PRE_DLTI_DATA2 para;
	PRE_DLTI_DATA modePara;
}PRE_DLTI_REG;

class PREDLTI : public CDialog
{
// Construction
public:
	PREDLTI(CWnd* pParent = NULL);   // standard constructor
	void DrawBG(CMemDCEx &MemDC_IDC_FRAME_PRE_DLTI);
	void DrawFG(CMemDCEx &MemDC_IDC_FRAME_PRE_DLTI);

	char szText[100];
	PRE_DLTI_DATA m_PRE_DLTI_DATA[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	PRE_DLTI_DATA2 m_PRE_DLTI_DATA2[MAP_SRCINDEX_MAX_NUM];
	PRE_DLTI_REG m_PreDLTIReg;
	int x[3][4],y[3][4];
	COLORREF c[3];
	CRect rectText;
	int nP1,nP3;
	CRect m_rect_PREDLTI;
	int aPREDLTIx[4];
	int aPREDLTIy[4];
	void SelectPt_PREDLTI(CPoint point);
	int m_nPtSel;
	bool m_bMouseDown_PREDLTI;
	bool m_bKeyEnter;
	void MovePoint(CPoint point);
	void UpdateHW();
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nPreDLTISrcIdxSel;
	int m_nPreDLTISrcSel;
	int nCoef1,nCoef2,nCoef3;
	void UpdateDataToUI();
	void InitFromVIPTable(BOOL bFrom_VIP_Table);
	void ExportXml(xml_node tab_node, int tab_idx);
	void ImportXml(xml_node tab_node, int tab_idx);
// Dialog Data
	//{{AFX_DATA(PREDLTI)
	enum { IDD = IDD_DIALOG_PREDLTI };
	BOOL	m_bSyncWithTV;
	BOOL    m_bRelated;
	BOOL	n_UserUpdate;
	int		m_preDLTI_Sharpness;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PREDLTI)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetDLTIModeComboBox();
	void SetUIVariable();
	void SetScrollRange();
	void SetTableValueToDefault(int TableIdx);
	void ComputeXY();

	int CheckReDraw(int CtrlID);

	void UI_ComputeRelatedAddr(int ScrollID);

	void Data_SetValueToHW(int nCtrlID,int bSetAll);
	void Data_SetValueToDlgItem(int nCtrlID,int bSetAll);
	void Data_SetScrollItemToValue(int nCtrlID,int nValue);
	void Data_SetDlgItemToValue(int nCtrlID,int bSetAll);
	void Data_SetRelatedValue(int CtrlID,int Gap);
	int CheckBoundary(int Value);
	// Generated message map functions
	//{{AFX_MSG(PREDLTI)
	afx_msg void OnPaint();
	afx_msg void OnBTNPREDLTIGetValue();
	afx_msg void OnBTNPREDLTIWriteToTV();
	afx_msg void OnBUTTONSetIndex();
	afx_msg void OnBtnApplyTo();
	afx_msg void OnBtnReset();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREDLTI_H__68E68957_7B0C_466A_B36D_CDD38B537C50__INCLUDED_)
