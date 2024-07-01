/*
*SPDX-FileContributor:  PEAKING_LTI implementation, modify the read/write register address and function.
*/
#if !defined(AFX_PEAK_LTI_H__9FD81243_D8EF_41EB_AC4B_1D9CD6D0CD45__INCLUDED_)
#include "SLRSharpnessDlg.h" 
#define AFX_PEAK_LTI_H__9FD81243_D8EF_41EB_AC4B_1D9CD6D0CD45__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PEAK_LTI.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI dialog
typedef struct
{
	int Sharp_Select;
	BOOL Peaking_en;
    BOOL LTI_en;
}PEAKING_LTI_PARA;

typedef struct
{
	int H_Peaking_Fixed_Filter;
	int Peaking_HP_Tap; 
	int Peaking_BP_Tap;
	int Peaking_EP_Tap;
	int PreLPFilter;
	int PostLPFilter;
    int DeOvershot_Sel;
}PEAKING_FILTER_PARA;

typedef struct
{
    int xp0;
    int xp1;
    int xp2;
    int xp3;
    int yp0;
    int yp1;
    int yp2;
    int mp1;
    int mp2;
    int H_Peaking_BP_Gain;
    int H_Peaking_EP_Gain;
    int H_Peaking_HP_Gain;
    int H_Peaking_Negative_Gain;
	int HP_2D_3_Tap_Gain;
	int HP_2D_5_Tap_Gain;
	int BP_2D_7_Tap_Gain;
	int BP_2D_9_Tap_Gain;
	int HP_2D_Coring;//coring_peak2d
    int V_Peaking_BP_3_tap_Gain;
    int V_Peaking_BP_5_tap_Gain;
    int H_Peaking_Coring;//h_peaking_coring
    int Peaking_Post_Coring;
    int V_Peaking_Coring;
    int Peaking_Threshold;
    int Peaking_H_Residual;//max_min_hs_lr_tap
    int Peaking_V_Residual;
    int Peaking_Different_TH;
    int Max_Clip;
    int Min_Clip;
    int Max_Gain;
    int Min_Gain;
}PEAKING_MODE_PARA;

typedef struct
{
	int DLTI_HP_Tap; 
	int DLTI_BP_Tap;
	int DLTI_EP_Tap;
	int PreLPFilter;
	int PostLPFilter;
	int LTI_Stepness_Filter;
	int DeOvershot_Sel;
}LTI_FILTER_PARA;

typedef struct
{
	int xp0;
	int xp1;
	int xp2;
	int xp3;
	int yp0;
	int yp1;
	int yp2;
	int mp1;
	int mp2;
	int LTI_BP_Gain;
	int LTI_EP_Gain;
	int LTI_HP_Gain;
	int H_Lti_Negative_Gain;
	int DLTI_Coring;
	int DLTI_Threshold;
	int Max_Clip;
	int Min_Clip;
	int Max_Gain;
	int Min_Gain;
	int DLTI_H_Residual;
}LTI_MODE_PARA;

typedef struct 
{
	PEAKING_LTI_PARA para;
	PEAKING_FILTER_PARA peakingPara;
	PEAKING_MODE_PARA peakingData;
	LTI_FILTER_PARA ltiPara;
	LTI_MODE_PARA ltiData;
}PEAKING_LTI_REG;

class PEAK_LTI : public CDialog
{
// Construction
private:
	void SetValue(int nID, int nItem);
      BYTE GetLocalValue(int nIDC);
      void LimitRange(int &value, int min, int max);
      BYTE GetRangeValue(int nIDC);
      void GetVarFromHw(void);
public:
	PEAK_LTI(CWnd* pParent = NULL);   // standard constructor
      char szText[100];
      CRect rectText;
	  bool m_bKeyEnter;
      COLORREF colorref[3];
      int m_nPeakingLTISrcIdxSel;
      void DrawBG(CMemDCEx &MemDC);
      void DrawFG(CMemDCEx &MemDC,BOOL index);
	  PEAKING_LTI_PARA m_Peaking_Lti_Para[MAP_SRCINDEX_MAX_NUM];
	  PEAKING_FILTER_PARA m_Peaking_Filter_Para[MAP_SRCINDEX_MAX_NUM];
      PEAKING_MODE_PARA m_Peaking_Data[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
  	  LTI_FILTER_PARA m_LTI_Filter_Para[MAP_SRCINDEX_MAX_NUM];
	  LTI_MODE_PARA m_LTI_Data[MAP_SRCINDEX_MAX_NUM][STRENGTH_INDEX_NUM];
	  PEAKING_LTI_REG m_PeakingLtiReg;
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
	  void ImportXml(xml_node tab_node, int tab_idx);
	  void UpdateDataToUI();
// Dialog Data
	//{{AFX_DATA(PEAK_LTI)
	enum { IDD = IDD_DIALOG_SLR_SHARPNESS_SUB7 };
	int		m_PEAKLTI_SrcIdxSel;
	BOOL	m_PeakIngLTISync;
	int		m_Peaking_DLTI_Table_Index;
	int		m_Peaking_DLTI_Bind_Source_Index;
	int		m_Peaking_LTI_Strength;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PEAK_LTI)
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
	void Draw(BOOL index);
      void SetUIRelatedVar();
      void Set_TableVar_to_LocalVar(void);
      void Set_LocalVar_to_TableVar(void);
      void Data_SetDlgItemToValue(int nCtrlID,int bSetAll);
	//{{AFX_MSG(PEAK_LTI)
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDeltaposSpinPeakingLTI(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSetBindSourceIndex();
	afx_msg void OnButtonPeakingDltiGetValue();
	afx_msg void OnButtonPeakingDltiSetValue();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PEAK_LTI_H__9FD81243_D8EF_41EB_AC4B_1D9CD6D0CD45__INCLUDED_)
