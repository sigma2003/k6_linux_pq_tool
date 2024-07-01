/*
*SPDX-FileContributor:  PreDCTI implementation, modify the read/write register address and function.
*/
#if !defined(AFX_PREDCTI_H__11DBB8DB_3052_4AEB_88E7_D851F03AE9A5__INCLUDED_)
#define AFX_PREDCTI_H__11DBB8DB_3052_4AEB_88E7_D851F03AE9A5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PreDCTI.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// PREDCTI dialog
#define reg_slr_dcti_gain_lp			0x5840d740
#define reg_slr_dcti_gain_slope_lp	0x5840d744
#define reg_slr_dcti_en_pre			0x5840de00
#define reg_slr_dcti_gain_tap		0x5840de04
#define reg_slr_dcti_gain_0			0x5840de08
#define reg_slr_dcti_gain_1			0x5840de0c
#define reg_slr_dcti_gain_2			0x5840de10
#define reg_slr_dcti_gain_th0		0x5840de14
#define reg_slr_dcti_gain_th1		0x5840de18
#define reg_slr_dcti_gain_slope0	0x5840de1c
#define reg_slr_dcti_gain_slope1	0x5840de20
#define reg_slr_dcti_c1_pre			0x5840de24
#define reg_slr_dcti_c2_pre			0x5840de28
#define reg_slr_dcti_c3_pre			0x5840de2c
#define reg_slr_dcti_scale			0x5840de30 
#define reg_slr_dcti_shoot_tap		0x5840de34 
#define reg_slr_pre_icp_en			0x5840de48 
#define reg_slr_pre_icp_alpha		0x5840de4c
#define reg_slr_post_icp_en			0x5840de50

typedef struct _PRE_DCTI_DATA
{
	int nGain_0;
	int nGain_1;
	int nGain_2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
	int nGain_lp;
	int nSlope_lp;
}PRE_DCTI_DATA;//modePara

typedef struct _PRE_DCTI_DATA2
{
	BOOL bPreDCTI_en;
	BOOL bPreChromaFilter_en;
	BOOL bPostChromaFilter_en;
	int nPreChromaFilterLevel;
	int nCoef_1;
	int nCoef_2;
	int nCoef_3;
	int nScale;
	int nGainTap;
	int nShootTap;
}PRE_DCTI_DATA2;//Data for VIP table

typedef struct
{
	PRE_DCTI_DATA2 para;
	PRE_DCTI_DATA modePara;
}PRE_DCTI_REG;

class PREDCTI : public CDialog
{
// Construction
public:
	PREDCTI(CWnd* pParent = NULL);   // standard constructor
	void DrawBG(CMemDCEx &MemDC_IDC_FRAME_PRE_DCTI);
	void DrawFG(CMemDCEx &MemDC_IDC_FRAME_PRE_DCTI);

	char szText[100];
	PRE_DCTI_DATA m_PRE_DCTI_DATA[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	PRE_DCTI_DATA2 m_PRE_DCTI_DATA2[MAP_SRCINDEX_MAX_NUM];
	int x[STRENGTH_INDEX_NUM][6],y[STRENGTH_INDEX_NUM][6]; // 6 = ([th0][gain_0]), ([][gain_1]), ([th1][]), ([][gain_2]), ([0][gain_lp]),([tho][fake_point_to_calculate_slope_lp])
	COLORREF c[3];
	CRect rectText;
	int nP1,nP3, nP5;
	CRect m_rect_PREDCTI;
	int aPREDCTIx[6];
	int aPREDCTIy[6];
	void SelectPt_PREDCTI(CPoint point);
	int m_nPtSel;
	bool m_bMouseDown_PREDCTI;
	bool m_bKeyEnter;
	void MovePoint(CPoint point);
	void UpdateHW();
	BYTE m_bySrcIndex[MAP_SRC_NUM];
	int m_nPreDCTISrcIdxSel;
	int m_nPreDCTISrcSel;
	int nCoef1,nCoef2,nCoef3;
	PRE_DCTI_REG m_PreDCTIReg;

	void UpdateDataToUI();
	void InitFromVIPTable(BOOL bFrom_VIP_Table);
	void ExportXml(xml_node tab_node, int tab_idx);
	void ImportXml(xml_node tab_node, int tab_idx);
	void updateUI();
// Dialog Data
	//{{AFX_DATA(PREDCTI)
	enum { IDD = IDD_DIALOG_PREDCTI };
	BOOL	m_bSyncWithTV;
	BOOL    m_bRelated;
	BOOL	n_UserUpdate;
	int		m_preDCTI_Sharpness;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PREDCTI)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetDCTIModeComboBox();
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
	//{{AFX_MSG(PREDCTI)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBUTTONSetIndex();
	afx_msg void OnBTNPREDCTIGetValue();
	afx_msg void OnBTNPREDCTIWriteToTV();
	afx_msg void OnBtnApplyTo();
	afx_msg void OnBtnReset();
	//}}AFX_MSG
	//void InitialValue(int nSrcGroupIdx, int nStrength);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PREDCTI_H__11DBB8DB_3052_4AEB_88E7_D851F03AE9A5__INCLUDED_)
