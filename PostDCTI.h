/*
*SPDX-FileContributor:  POSTDCTI implementation, modify the read/write register address and function.
*/

#if !defined(AFX_POSTDCTI_H__FEC4EADF_1C79_4B2B_B1AB_CF6C84FC064D__INCLUDED_)
#define AFX_POSTDCTI_H__FEC4EADF_1C79_4B2B_B1AB_CF6C84FC064D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PostDCTI.h : header file
//
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
/////////////////////////////////////////////////////////////////////////////
// POSTDCTI dialog

#define reg_slr_postdcti_c1_pre				0x5840df5c
#define reg_slr_postdcti_c2_pre				0x5840df60
#define reg_slr_postdcti_c3_pre				0x5840df64
#define reg_slr_postdcti_c4_pre				0x5840df68
#define reg_slr_postdcti_c5_pre				0x5840df6c
#define reg_slr_postdcti_c6_pre				0x5840df70
#define reg_slr_postdcti_en_post 			0x5840df00
#define reg_slr_postdcti_pre_icp_en			0x5840dfa4
#define reg_slr_postdcti_pre_icp_alpha		0x5840dfa8
#define reg_slr_postdcti_post_icp_en		0x5840dfac

#define reg_slr_postdcti_scale				0x5840df78
#define reg_slr_postdcti_gain_tap			0x5840df08
#define reg_slr_postdcti_shoot				0x5840df80

#define reg_slr_postdcti_gain0				0x5840df28
#define reg_slr_postdcti_gain1				0x5840df2c
#define reg_slr_postdcti_gain2				0x5840df30	
#define reg_slr_postdcti_th0				0x5840df34
#define reg_slr_postdcti_th1				0x5840df38
#define reg_slr_postdcti_slope0				0x5840df3c		
#define reg_slr_postdcti_slope1				0x5840df40

typedef struct _POST_DCTI_DATA
{
	int nGain_0;
	int nGain_1;
	int nGain_2;
	int nTh0;
	int nTh1;
	int nSlope0;
	int nSlope1;
}POST_DCTI_DATA;//20 elements

typedef struct _POST_DCTI_DATA2
{
	BOOL bPostDCTI_en;
	BOOL bPostChromaFilter_en;
	BOOL bPreChromaFilter_en;
	int nPostChromaFilterLevel;
	int nCoef_1;
	int nCoef_2;
	int nCoef_3;
	int nCoef_4;
	int nCoef_5;
	int nCoef_6;
	int nScale;
	int nGainTap;
	int nShootTap;
}POST_DCTI_DATA2;

typedef struct
{
	POST_DCTI_DATA2 para;
	POST_DCTI_DATA modePara;
}POST_DCTI_REG;

class POSTDCTI : public CDialog
{
// Construction
public:
	POSTDCTI(CWnd* pParent = NULL);   // standard constructor
void DrawBG(CMemDCEx &MemDC_IDC_FRAME_POST_DCTI);
void DrawFG(CMemDCEx &MemDC_IDC_FRAME_POST_DCTI);

POST_DCTI_DATA m_gPostDCTI[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
POST_DCTI_DATA2 m_gPostDCTI2[MAP_SRCINDEX_MAX_NUM];
POST_DCTI_REG m_PostDCTIReg;
char szText[100];
CRect rectText;
COLORREF c[3];
int nP1,nP3;
CRect m_rect_POSTDCTI;
int aPOSTDCTIx[4];
int aPOSTDCTIy[4];
int x[3][4],y[3][4];
void SelectPt_POSTDCTI(CPoint point);
int m_nPtSel;
bool m_bMouseDown_POSTDCTI;
bool m_bKeyEnter;
void MovePoint(CPoint point);
void ComputeXY();
void UpdateHW();
void InitFromVIPTable(BOOL bFrom_VIP_Table);
BYTE m_bySrcIndex[MAP_SRC_NUM];
int m_nPostDCTISrcIdxSel;
int m_nPostDCTISrcSel;
void ExportXml(xml_node tab_node, int tabidx);
void ImportXml(xml_node tab_node, int tabidx);
void UpdateDataToUI();

// Dialog Data
	//{{AFX_DATA(POSTDCTI)
	enum { IDD = IDD_DIALOG_POSTDCTI };
	BOOL    m_bRelated;
	BOOL	m_bSyncWithTV;
	int		m_postDCTI_Sharpness;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(POSTDCTI)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	
	//}}AFX_VIRTUAL

// Implementation
protected:
	void SetDCTIModeComboBox();
	void SetUIRelatedVar();
	void SetScrollRange();
	void SetTableValueToDefault(int TableIdx);

	void Data_SetValueToHW(int nCtrlID,int bSetAll);
	void Data_SetValueToDlgItem(int nCtrlID,int bSetAll);
	void Data_SetDlgItemToValue(int nCtrlID,int bSetAll);	
	void Data_SetScrollItemToValue(int nCtrlID,int nValue);

	void Data_SetRelatedValue(int CtrlID,int Gap);

	void CheckSyncToHw(int nCtrlID,int bSetAll);
	void UI_ComputeRelatedAddr(int ScrollID);
	int CheckReDraw(int CtrlID);
	int CheckBoundary(int Value);
	void Draw();
	// Generated message map functions
	//{{AFX_MSG(POSTDCTI)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBUTTONWriteToTV();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBUTTONPOSTDCTISetIndex();
	afx_msg void OnBtnPostdctiGetfromtv();
	afx_msg void OnBTNPOSTDCTIWriteToTV();
	afx_msg void OnBtnApplyTo();
	afx_msg void OnBtnReset();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_POSTDCTI_H__FEC4EADF_1C79_4B2B_B1AB_CF6C84FC064D__INCLUDED_)
