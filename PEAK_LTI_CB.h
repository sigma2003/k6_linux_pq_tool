/*
*SPDX-FileContributor:  PEAK_LTI_CB implementation, modify the read/write register address and function.
*/

#if !defined(AFX_PEAK_LTI_CB_H__58660A01_490A_4980_AFCA_D13395F1E7CE__INCLUDED_)
#define AFX_PEAK_LTI_CB_H__58660A01_490A_4980_AFCA_D13395F1E7CE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PEAK_LTI_CB.h : header file
//

#include "SLRSharpnessDlg.h" 
#include "PEAK_LTI_CR.h"
/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI_CB dialog

typedef struct _PEAKING_LTI_CB_DATA
{
    int Sharp_Select; //** share parameter with peak_lti.h
    int xp0[e_MAXNUM][STRENGTH_INDEX_NUM];
    int xp1[e_MAXNUM][STRENGTH_INDEX_NUM];
    int xp2[e_MAXNUM][STRENGTH_INDEX_NUM];
    int xp3[e_MAXNUM][STRENGTH_INDEX_NUM];
    int yp0[e_MAXNUM][STRENGTH_INDEX_NUM];
    int yp1[e_MAXNUM][STRENGTH_INDEX_NUM];
    int yp2[e_MAXNUM][STRENGTH_INDEX_NUM];
    int mp1[e_MAXNUM][STRENGTH_INDEX_NUM];
    int mp2[e_MAXNUM][STRENGTH_INDEX_NUM];
    BOOL Peaking_en;
    BOOL LTI_en;
    BOOL H_Peaking_Fixed_Filter; // share with peak_lti
    int H_Peaking_BP_Gain[STRENGTH_INDEX_NUM];
    int H_Peaking_EP_Gain[STRENGTH_INDEX_NUM];
    int H_Peaking_HP_Gain[STRENGTH_INDEX_NUM];
    int H_Peaking_Negative_Gain[STRENGTH_INDEX_NUM];
    BOOL Peaking_HP_Tap; 
    BOOL Peaking_BP_Tap;
    BOOL Peaking_EP_Tap;
    int V_Peaking_BP_3_tap_Gain[STRENGTH_INDEX_NUM];
    int V_Peaking_BP_5_tap_Gain[STRENGTH_INDEX_NUM];
    BOOL PreLPFilter[e_MAXNUM];
    BOOL PostLPFilter[e_MAXNUM];
    int H_Peaking_Coring[STRENGTH_INDEX_NUM];
    int Peaking_Post_Coring[STRENGTH_INDEX_NUM];
    int V_Peaking_Coring[STRENGTH_INDEX_NUM];
    int Peaking_Threshold[STRENGTH_INDEX_NUM];
    UINT HP_2D_3_Tap_Gain[STRENGTH_INDEX_NUM];
    UINT HP_2D_5_Tap_Gain[STRENGTH_INDEX_NUM];
    UINT BP_2D_7_Tap_Gain[STRENGTH_INDEX_NUM];
    UINT BP_2D_9_Tap_Gain[STRENGTH_INDEX_NUM];
    UINT HP_2D_Coring[STRENGTH_INDEX_NUM];
    UINT Peaking_H_Residual[STRENGTH_INDEX_NUM];
    UINT Peaking_V_Residual[STRENGTH_INDEX_NUM];
    UINT Peaking_Different_TH[STRENGTH_INDEX_NUM];
    BOOL DLTI_HP_Tap; 
    BOOL DLTI_BP_Tap;
    BOOL DLTI_EP_Tap;
    int LTI_BP_Gain[STRENGTH_INDEX_NUM];
    int LTI_EP_Gain[STRENGTH_INDEX_NUM];
    int LTI_HP_Gain[STRENGTH_INDEX_NUM];
    int LTI_Stepness_Filter;
    int DLTI_Coring[STRENGTH_INDEX_NUM];
    int DLTI_Threshold[STRENGTH_INDEX_NUM];
    BOOL DeOvershot_Sel[e_MAXNUM];
    int Max_Clip[e_MAXNUM][STRENGTH_INDEX_NUM];
    int Max_Gain[e_MAXNUM][STRENGTH_INDEX_NUM];
    int Min_Clip[e_MAXNUM][STRENGTH_INDEX_NUM];
    int Min_Gain[e_MAXNUM][STRENGTH_INDEX_NUM];
    UINT DLTI_H_Residual[STRENGTH_INDEX_NUM];
    int H_Lti_Negative_Gain[STRENGTH_INDEX_NUM];
}PEAKING_LTI_CB_DATA;

class PEAK_LTI_CB : public CDialog
{
// Construction
private:
	void SetValue(int nID, int nItem);
      BYTE GetLocalValue(int nIDC);
      void LimitRange(int &value, int min, int max);
      BYTE GetRangeValue(int nIDC);
      void GetVarFromHw(void);
      PEAK_LTI_CR m_dlgPeakLtiCr;
      
public:
	PEAK_LTI_CB(CWnd* pParent = NULL);   // standard constructor
	char szText[100];
      CRect rectText;
      COLORREF colorref[3];
      int m_nPeakingLTISrcIdxSel;
      void DrawBG(CMemDCEx &MemDC);
      void DrawFG(CMemDCEx &MemDC,BOOL index);
      PEAKING_LTI_CB_DATA m_Peaking_LTI[MAP_SRCINDEX_MAX_NUM];
      //int Frame_Peaking_x[4],Frame_Peaking_y[4], Frame_Lti_x[4],Frame_Lti_y[4]; //redudant??????
      int PeakingX[STRENGTH_INDEX_NUM][4],PeakingY[STRENGTH_INDEX_NUM][4],LtiX[STRENGTH_INDEX_NUM][4],LtiY[STRENGTH_INDEX_NUM][4]; 
      int x[3][4],y[3][4];
      bool m_bMouseDown_Peak;
      bool m_bMouseDown_LTI;
      int m_nPtSelLTI;
	int m_nPtSelPeaking;
      CRect m_rect_Peaking,m_rect_LTI;
      UINT H_Peaking_Tap_Num, V_Peaking_Tap_Num, DLTI_Tap_Num, Peaking_2D_Tap_Num;
      BYTE m_Peaking_DLTI_Src_to_Table_Map_array[MAP_SRC_NUM];
      void SelectPt(CPoint point);
      void MovePoint(CPoint point);
      void InitTableVar(void);
      void InitFromVIPTable(BOOL bFrom_VIP_Table);
      BOOL UpdateValue(int nIDC, WORD value);
      void UpdateTapSetting(void);
	  void ExportXml(xml_node tab_node, int tab_idx);
	  void ImportXml(xml_node tab_node, int tabidx);
	  void UpdateDataToUI();
	  void Set_TableVar_to_LocalVar(void);
      void Set_LocalVar_to_TableVar(void);
	  void Draw(BOOL index);
      void SetUIRelatedVar(); 
      void Data_SetDlgItemToValue(int nCtrlID,int bSetAll);

// Dialog Data
	//{{AFX_DATA(PEAK_LTI_CB)
	enum { IDD = IDD_DIALOG_SLR_SHARPNESS_PEAK_LTI_CB };
	BOOL	m_LTI_en;
	BOOL	m_Peaking_en;
	BOOL	m_PeakIngLTISync;
	BOOL	m_H_Peaking_Fixed_Filter;
	BOOL	m_Peaking_LP_Filter_Pre;
	BOOL	m_Peaking_LP_Filter_Post;
	int		m_Peaking_DLTI_Table_Index;
	int		m_2D_Sharp_Sel;
	BOOL	m_DLTI_Post_LP_Filter;
	BOOL	m_DLTI_Pre_LP_Filter;
	int		m_DLTI_BP_Tap;
	int		m_DLTI_EP_Tap;
	int		m_DLTI_HP_Tap;
	int		m_Peaking_BP_Tap;
	int		m_Peaking_EP_Tap;
	int		m_Peaking_HP_Tap;
	int		m_H_Peaking_BP_Gain;
	int		m_H_Peaking_EP_Gain;
	int		m_H_Peaking_HP_Gain;
	int		m_H_Peaking_Negative_Gain;
	int		m_DLTI_EP_Gain;
	int		m_DLTI_HP_Gain;
	int		m_DLTI_BP_Gain;
	int		m_V_Peaking_BP_3_Tap_Gain;
	int		m_V_Peaking_BP_5_Tap_Gain;
	UINT	m_2D_Coring;
	UINT	m_2D_HP_3_Tap_Gain;
	UINT	m_2D_HP_5_Tap_Gain;
	UINT	m_2D_BP_7_Tap_Gain;
	UINT	m_2D_BP_9_Tap_Gain;
	int		m_H_Peaking_Coring;
	int		m_V_Peaking_Coring;
	int		m_DLTI_Coring;
	int		m_Peaking_Threshold;
	int		m_DLTI_Threshold;
	int		m_Peaking_Post_Coring;
	int		m_Peaking_Max_Clip;
	int		m_Peaking_Max_Gain;
	int		m_Peaking_Min_Clip;
	int		m_Peaking_Min_Gain;
	int		m_DLTI_Max_Clip;
	int		m_DLTI_Min_Clip;
	int		m_DLTI_Max_Gain;
	int		m_DLTI_Min_Gain;
	UINT	m_Peaking_H_Residual;
	UINT	m_Peaking_V_Residual;
	UINT	m_Peaking_Different_TH;
	int		m_DLTI_Stepness_Filter;
	int		m_DeOvershot_DLTI_Sel;
	int		m_DeOvershot_Peaking_Sel;
	UINT	m_DLTI_H_Residual;
	int		m_Peaking_LTI_Strength;
	int		m_Peaking_DLTI_Bind_Source_Index;
      int		m_PEAKLTI_SrcIdxSel; 
	int		m_H_Lti_Negative_Gain;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PEAK_LTI_CB)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
      virtual void UpdateUI(int nID, int nItem);
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions

	//{{AFX_MSG(PEAK_LTI_CB)
	afx_msg void OnButtonPeakingDltiCbGetValue();
	afx_msg void OnButtonPeakingDltiCbSetValue();
	afx_msg void OnDeltaposSpinPeakingLtiCb(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSetBindSourceIndex();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PEAK_LTI_CB_H__58660A01_490A_4980_AFCA_D13395F1E7CE__INCLUDED_)
