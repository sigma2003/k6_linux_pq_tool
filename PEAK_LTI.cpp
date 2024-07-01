/*
*SPDX-FileContributor:  PEAK LTI implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PEAK_LTI.h"
#include "SharpnessLib.h" 
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern PEAK_LTI *gPeakLTI;
extern int nSharpness_Strength;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI dialog

#define source_index_should_be_modify 0

PEAK_LTI::PEAK_LTI(CWnd* pParent /*=NULL*/)
	: CDialog(PEAK_LTI::IDD, pParent)
{
	gPeakLTI = (PEAK_LTI *)this;
	InitialMapSrcIndex(m_Peaking_DLTI_Src_to_Table_Map_array);
	m_Peaking_DLTI_Bind_Source_Index = MAP_SRC_DTV_SD;
	m_Peaking_DLTI_Table_Index = m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index];

	m_PeakIngLTISync = FALSE;
	colorref[0] = RGB(120,120,255);
	colorref[1] = RGB(255,0,0);
	colorref[2] = RGB(0,255,0);
	
	//{{AFX_DATA_INIT(PEAK_LTI)
	m_PeakingLtiReg.para.LTI_en = FALSE;
	m_PeakingLtiReg.para.Peaking_en = FALSE;
	m_PeakingLtiReg.ltiPara.PreLPFilter = FALSE;
	m_PeakingLtiReg.ltiPara.PostLPFilter = FALSE;
	m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter = FALSE;
	m_PeakingLtiReg.peakingPara.PreLPFilter = FALSE;
	m_PeakingLtiReg.peakingPara.PostLPFilter = FALSE;
	m_PeakingLtiReg.ltiPara.DLTI_EP_Tap = EP_11_TAP;
	m_PeakingLtiReg.ltiPara.DLTI_BP_Tap = BP_7_TAP;
	m_PeakingLtiReg.ltiPara.DLTI_HP_Tap = HP_3_TAP;
	m_PeakingLtiReg.peakingPara.Peaking_BP_Tap = BP_7_TAP;
	m_PeakingLtiReg.peakingPara.Peaking_EP_Tap = EP_11_TAP;
	m_PeakingLtiReg.peakingPara.Peaking_HP_Tap = HP_3_TAP;
	m_PEAKLTI_SrcIdxSel = 0;
	m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain = 0;
	m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain = 0;
	m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain = 0;
	m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain = 0;
	m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain = 0;
	m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain = 0;
	m_PeakingLtiReg.ltiData.LTI_HP_Gain = 0;
	m_PeakingLtiReg.ltiData.LTI_BP_Gain = 0;
	m_PeakingLtiReg.ltiData.LTI_EP_Gain = 0;
	m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain = 7;
	m_PeakingLtiReg.ltiData.DLTI_Coring = 0;
	m_PeakingLtiReg.ltiData.DLTI_Threshold = 0;
	m_PeakingLtiReg.peakingData.H_Peaking_Coring = 0;
	m_PeakingLtiReg.peakingData.Peaking_Post_Coring = 0;
	m_PeakingLtiReg.peakingData.V_Peaking_Coring = 0;
	m_PeakingLtiReg.peakingData.Peaking_Threshold = 0;
	m_PeakingLtiReg.peakingData.Max_Clip = 0;
	m_PeakingLtiReg.peakingData.Max_Gain = 0;
	m_PeakingLtiReg.peakingData.Min_Clip = 0;
	m_PeakingLtiReg.peakingData.Min_Gain = 0;
	m_PeakingLtiReg.ltiData.Max_Clip = 0;
	m_PeakingLtiReg.ltiData.Min_Clip = 0;
	m_PeakingLtiReg.ltiData.Min_Gain = 0;
	m_PeakingLtiReg.ltiData.Max_Gain = 0;
	m_PeakIngLTISync = FALSE;
	m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain = 0;
	m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain = 0;
	m_PeakingLtiReg.peakingData.HP_2D_Coring = 0;
	m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain = 0;
	m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain = 0;
	m_PeakingLtiReg.peakingData.Peaking_H_Residual = 0;
	m_PeakingLtiReg.peakingData.Peaking_V_Residual = 0;
	m_PeakingLtiReg.peakingData.Peaking_Different_TH = 0;
	m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter = 0;
	m_PeakingLtiReg.ltiPara.DeOvershot_Sel = 0;
	m_PeakingLtiReg.peakingPara.DeOvershot_Sel = 0;
	m_Peaking_DLTI_Table_Index = 0;
	m_Peaking_DLTI_Bind_Source_Index = 0;
	m_PeakingLtiReg.para.Sharp_Select = 0;
	m_PeakingLtiReg.ltiData.DLTI_H_Residual = 0;
	m_Peaking_LTI_Strength = STRENGTH_50_PERCENT;
	//}}AFX_DATA_INIT

	//initial value
	m_PEAKLTI_SrcIdxSel = 0;
	nSharpness_Strength=m_Peaking_LTI_Strength;
	InitTableVar();
	//Set_TableVar_to_LocalVar();
}


void PEAK_LTI::DoDataExchange(CDataExchange* pDX)
{

	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(PEAK_LTI)
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_LTI_EN, m_PeakingLtiReg.para.LTI_en);
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_PEAKING_EN, m_PeakingLtiReg.para.Peaking_en);
	DDX_Check(pDX, IDC_DLTI_LP_FILTER_PRE, m_PeakingLtiReg.ltiPara.PreLPFilter);
	DDX_Check(pDX, IDC_DLTI_LP_FILTER_POST, m_PeakingLtiReg.ltiPara.PostLPFilter);
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER, m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter);
	DDX_Check(pDX, IDC_PEAKING_LP_FILTER_PRE, m_PeakingLtiReg.peakingPara.PreLPFilter);
	DDX_Check(pDX, IDC_PEAKING_LP_FILTER_POST, m_PeakingLtiReg.peakingPara.PostLPFilter);
	DDX_Radio(pDX, IDC_RADIO_DLTI_EP_TAP, m_PeakingLtiReg.ltiPara.DLTI_EP_Tap);
	DDX_Radio(pDX, IDC_RADIO_DLTI_BP_TAP, m_PeakingLtiReg.ltiPara.DLTI_BP_Tap);
	DDX_Radio(pDX, IDC_RADIO_DLTI_HP_TAP, m_PeakingLtiReg.ltiPara.DLTI_HP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_BP_TAP, m_PeakingLtiReg.peakingPara.Peaking_BP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_EP_TAP, m_PeakingLtiReg.peakingPara.Peaking_EP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_HP_TAP, m_PeakingLtiReg.peakingPara.Peaking_HP_Tap);
	DDX_Text(pDX, IDC_EDIT_PEAKING_EP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_BP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_HP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_LTI_NEGATIVE_GAIN, m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_DLTI_HP_GAIN, m_PeakingLtiReg.ltiData.LTI_HP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_BP_GAIN, m_PeakingLtiReg.ltiData.LTI_BP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_EP_GAIN, m_PeakingLtiReg.ltiData.LTI_EP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_CORING, m_PeakingLtiReg.ltiData.DLTI_Coring);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.DLTI_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_THRESHOLD, m_PeakingLtiReg.ltiData.DLTI_Threshold);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.DLTI_Threshold, 0, 127);
	DDX_Text(pDX, IDC_EDIT_H_PEAKING_CORING, m_PeakingLtiReg.peakingData.H_Peaking_Coring);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.H_Peaking_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_POST_CORING, m_PeakingLtiReg.peakingData.Peaking_Post_Coring);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Peaking_Post_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_CORING, m_PeakingLtiReg.peakingData.V_Peaking_Coring);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.V_Peaking_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_THRESHOLD, m_PeakingLtiReg.peakingData.Peaking_Threshold);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Peaking_Threshold, 0, 127);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_CLIP, m_PeakingLtiReg.peakingData.Max_Clip);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Max_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_GAIN, m_PeakingLtiReg.peakingData.Max_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Max_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_CLIP, m_PeakingLtiReg.peakingData.Min_Clip);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Min_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_GAIN, m_PeakingLtiReg.peakingData.Min_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.Min_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_DLTI_MAX_CLIP, m_PeakingLtiReg.ltiData.Max_Clip);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.Max_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_MIN_CLIP, m_PeakingLtiReg.ltiData.Min_Clip);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.Min_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_MIN_GAIN, m_PeakingLtiReg.ltiData.Min_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.Min_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_DLTI_MAX_GAIN, m_PeakingLtiReg.ltiData.Max_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.ltiData.Max_Gain, 0, 7);
	DDX_Check(pDX, IDC_CHECK_PEAKING_LTI_SYNC, m_PeakIngLTISync);
	DDX_Text(pDX, IDC_EDIT_2D_HP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain);
	DDV_MinMaxInt(pDX, m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_HP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_CORING, m_PeakingLtiReg.peakingData.HP_2D_Coring);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.HP_2D_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_2D_BP_7_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_BP_9_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_H_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_H_Residual);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.Peaking_H_Residual, 0, 6);
	DDX_Text(pDX, IDC_EDIT_PEAKING_V_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_V_Residual);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.Peaking_V_Residual, 0, 3);
	DDX_Text(pDX, IDC_EDIT_PEAKING_DIFFERENT_TH, m_PeakingLtiReg.peakingData.Peaking_Different_TH);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.peakingData.Peaking_Different_TH, 0, 255);
	DDX_CBIndex(pDX, IDC_PEAKLTI_STEPNESS_FILTER, m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter);
	DDX_CBIndex(pDX, IDC_PEAKLTI_DLTI_SELECTION, m_PeakingLtiReg.ltiPara.DeOvershot_Sel);
	DDX_CBIndex(pDX, IDC_PEAKLTI_PEAKING_SELECTION, m_PeakingLtiReg.peakingPara.DeOvershot_Sel);
	DDX_CBIndex(pDX, IDC_COMBO_PEAK_LTI_TABLE_INDEX, m_Peaking_DLTI_Table_Index);
	DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_BIND_SRCSEL, m_Peaking_DLTI_Bind_Source_Index);
	DDX_CBIndex(pDX, IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT, m_PeakingLtiReg.para.Sharp_Select);
	DDX_Text(pDX, IDC_EDIT_DLTI_H_RESIDUAL, m_PeakingLtiReg.ltiData.DLTI_H_Residual);
	DDV_MinMaxUInt(pDX, m_PeakingLtiReg.ltiData.DLTI_H_Residual, 0, 3);
	DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_STRENGTH, m_Peaking_LTI_Strength);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PEAK_LTI, CDialog)
	//{{AFX_MSG_MAP(PEAK_LTI)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_HP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_BIND_INDEX, OnSetBindSourceIndex)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_GET_VALUE, OnButtonPeakingDltiGetValue)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_BP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_EP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_NEGATIVE_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LTI_NEGATIVE_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_HP_3_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_HP_5_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_BP_7_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_BP_9_TAP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_HP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_BP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_EP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_PEAKING_CORING, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_POST_CORING, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_CORING, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_CORING, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_CORING, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MAX_CLIP, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MIN_CLIP, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MAX_CLIP, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MIN_CLIP, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_DIFFERENT_TH, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_THRESHOLD, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_THRESHOLD, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MAX_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MIN_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MAX_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MIN_GAIN, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_H_RESIDUAL, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_V_RESIDUAL, OnDeltaposSpinPeakingLTI)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_H_RESIDUAL, OnDeltaposSpinPeakingLTI)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_SET_VALUE, OnButtonPeakingDltiSetValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI message handlers

void PEAK_LTI::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnLButtonDblClk(nFlags, point);
}

BOOL PEAK_LTI::OnInitDialog() 
{
	CDialog::OnInitDialog();
	int nIDC;

	m_bMouseDown_Peak = false;
	m_bMouseDown_LTI = false;

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_BIND_SRCSEL);
	CComboBox *pComboTableIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAK_LTI_TABLE_INDEX);

	InitialComboMapSrcIndex(pComboTableIndex, m_Peaking_DLTI_Src_to_Table_Map_array, FALSE);
	pComboTableIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
	InitialComboMapSrc(pCombo, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
	pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
	SetDlgItemInt(IDC_EDIT_PEAKING_DLTI_MAP_SOURCE_INDEX, m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
	
	GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING)->GetWindowRect(&m_rect_Peaking);
	this->ScreenToClient(&m_rect_Peaking);
	GetDlgItem(IDC_FRAME_PEAK_LTI_LTI)->GetWindowRect(&m_rect_LTI);
	this->ScreenToClient(&m_rect_LTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_STRENGTH))->SetCurSel(m_Peaking_LTI_Strength);
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT))->SetCurSel(m_PeakingLtiReg.para.Sharp_Select);

	nIDC = IDC_SPIN_PEAKING_HP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_BP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_EP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_NEGATIVE_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_LTI_NEGATIVE_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_2D_HP_3_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_2D_HP_5_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_2D_BP_7_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_2D_BP_9_TAP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_HP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_BP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_EP_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_H_PEAKING_CORING;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_POST_CORING;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_V_PEAKING_CORING;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_2D_CORING;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_CORING;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_MAX_CLIP;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_MIN_CLIP;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_MAX_CLIP;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_MIN_CLIP;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_DIFFERENT_TH;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_THRESHOLD;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_THRESHOLD;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_MAX_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_MIN_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_MAX_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_MIN_GAIN;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_H_RESIDUAL;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_PEAKING_V_RESIDUAL;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	nIDC = IDC_SPIN_DLTI_H_RESIDUAL;
	((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
	
	//InitFromVIPTable(TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL PEAK_LTI::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAK_LTI_TABLE_INDEX);
    
	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_PEAK_LTI_TABLE_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_PEAKLTI_SrcIdxSel == nSel) break;
				Set_LocalVar_to_TableVar();
				m_PEAKLTI_SrcIdxSel = nSel;
				Set_TableVar_to_LocalVar();
				Draw(e_Peaking);
				Draw(e_LTI);
				UpdateUI(0, ID_ALL);
			}
			else if (nCtrlID == IDC_COMBO_PEAKING_DLTI_BIND_SRCSEL)
			{
				m_Peaking_DLTI_Bind_Source_Index = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_PEAKING_DLTI_MAP_SOURCE_INDEX, m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);	
			}
			else if (nCtrlID == IDC_PEAKLTI_STEPNESS_FILTER)
			{
				m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				Set_LocalVar_to_TableVar();
			}
			else if(nCtrlID == IDC_PEAKLTI_PEAKING_SELECTION)
			{
				m_PeakingLtiReg.peakingPara.DeOvershot_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				Set_LocalVar_to_TableVar();
			}
			else if(nCtrlID == IDC_PEAKLTI_DLTI_SELECTION)
			{
				m_PeakingLtiReg.ltiPara.DeOvershot_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				Set_LocalVar_to_TableVar();
			}
			else if (nCtrlID == IDC_COMBO_PEAKING_DLTI_STRENGTH)
			{
				int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				if (nSharpness_Strength == nSel) break;
				Set_LocalVar_to_TableVar();
				nSharpness_Strength = nSel;
				m_Peaking_LTI_Strength = nSel;
				Set_TableVar_to_LocalVar();
				Draw(e_Peaking);
				Draw(e_LTI);	
				UpdateUI(0, ID_ALL);
				nCtrlID = IDC_CHECK_PEAKING_LTI_SYNC; //for update whole hw setting
			}
			else if(nCtrlID == IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT)
			{
				m_PeakingLtiReg.para.Sharp_Select = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				Set_LocalVar_to_TableVar();
			}
			if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) 
			{
				SetValue(nCtrlID, NULL);
			}
			break;
		case BN_CLICKED:
			if (nCtrlID == 1)
				return TRUE;
			else if(nCtrlID == IDC_CHECK_PEAKING_LTI_SYNC)
			{
				m_PeakIngLTISync=((CButton*)GetDlgItem(IDC_CHECK_PEAKING_LTI_SYNC))->GetCheck();
			}
			else if (nCtrlID == IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER)
			{
				m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKING_LTI_SYNC)
			{
				m_PeakIngLTISync = ((CButton*)GetDlgItem(IDC_CHECK_PEAKING_LTI_SYNC))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKLTI_PEAKING_EN)
			{
				m_PeakingLtiReg.para.Peaking_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKLTI_LTI_EN)
			{
				m_PeakingLtiReg.para.LTI_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_PEAKING_LP_FILTER_PRE)
			{
				m_PeakingLtiReg.peakingPara.PreLPFilter = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_PEAKING_LP_FILTER_POST)
			{
				m_PeakingLtiReg.peakingPara.PostLPFilter = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_DLTI_LP_FILTER_PRE)
			{
				m_PeakingLtiReg.ltiPara.PreLPFilter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_DLTI_LP_FILTER_POST)
			{
				m_PeakingLtiReg.ltiPara.PostLPFilter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP || nCtrlID == IDC_RADIO_PEAKING_HP_5_TAP )
			{
				if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP)
				{
					m_PeakingLtiReg.peakingPara.Peaking_HP_Tap = HP_3_TAP;
				}
				else
				{
					m_PeakingLtiReg.peakingPara.Peaking_HP_Tap = HP_5_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP || nCtrlID == IDC_RADIO_PEAKING_BP_9_TAP)
			{
				if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP)
				{
					m_PeakingLtiReg.peakingPara.Peaking_BP_Tap = BP_7_TAP;
				}
				else
				{
					m_PeakingLtiReg.peakingPara.Peaking_BP_Tap = BP_9_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP || nCtrlID == IDC_RADIO_PEAKING_EP_13_TAP)
			{
				if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP)
				{
					m_PeakingLtiReg.peakingPara.Peaking_EP_Tap = EP_11_TAP;
				}
				else
				{
					m_PeakingLtiReg.peakingPara.Peaking_EP_Tap = EP_13_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_HP_TAP || nCtrlID == IDC_RADIO_DLTI_HP_5_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_HP_TAP)
				{
					m_PeakingLtiReg.ltiPara.DLTI_HP_Tap = HP_3_TAP;
				}
				else
				{
					m_PeakingLtiReg.ltiPara.DLTI_HP_Tap = HP_5_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_BP_TAP || nCtrlID == IDC_RADIO_DLTI_BP_9_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_BP_TAP)
				{
					m_PeakingLtiReg.ltiPara.DLTI_BP_Tap = BP_7_TAP;
				}
				else
				{
					m_PeakingLtiReg.ltiPara.DLTI_BP_Tap = BP_9_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_EP_TAP || nCtrlID == IDC_RADIO_DLTI_EP_13_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_EP_TAP)
				{
					m_PeakingLtiReg.ltiPara.DLTI_EP_Tap = EP_11_TAP;
				}
				else
				{
					m_PeakingLtiReg.ltiPara.DLTI_EP_Tap = EP_13_TAP;
				}
			}
			Set_LocalVar_to_TableVar();
			if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) 
			{
				SetValue(nCtrlID, NULL);
			}
			break;
	case CBN_DROPDOWN:
		if (nCtrlID == IDC_COMBO_PEAK_LTI_TABLE_INDEX)
		{
			InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
			pComboSrcIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_PEAK_LTI_TABLE_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_Src_to_Table_Map_array, FALSE);
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;	
		case EN_CHANGE:
			
			//if (g_CFrmConnect->m_bTvConnect & m_PeakIngLTISync) 
			{
				//SetValue(nCtrlID, NULL);
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}


void PEAK_LTI::DrawFG(CMemDCEx &MemDC,BOOL index)
{
	int i,j;
	int x[4],y[4];
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;

	if(index == e_Peaking)
	{
		for(j=0;j<3;j++)
		{
			for(i=0;i<4;i++)
			{
				if(i<3)
				{
					MemDC.DrawValueColorLine(PeakingX[j][i],PeakingY[j][i],PeakingX[j][i+1], PeakingY[j][i+1], PS_DOT, 1, colorref[j]);
				}
				switch(i)
				{
					case 0:
						MemDC.DrawValueColorLine(0, PeakingY[j][i], PeakingX[j][i], PeakingY[j][i], PS_DOT, 1, colorref[j]);//어퐑-c_gain_0	
						break;
					case 1:
						break;	
					case 2:
						break;
					case 3:
						MemDC.DrawValueColorLine(PeakingX[j][i],PeakingY[j][i], 255, PeakingY[j][i], PS_DOT, 1, colorref[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
						break;
				}
			}
		}
	}
	else
	{
		for(j=0;j<3;j++)
		{
			for(i=0;i<4;i++)
			{
				if(i<3)
				{
					MemDC.DrawValueColorLine(LtiX[j][i],LtiY[j][i],LtiX[j][i+1], LtiY[j][i+1], PS_DOT, 1, colorref[j]);
				}
				switch(i)
				{
					case 0:
						MemDC.DrawValueColorLine(0, LtiY[j][i], LtiX[j][i], LtiY[j][i], PS_DOT, 1, colorref[j]);//어퐑-c_gain_0	
						break;
					case 1:
						break;	
					case 2:
						break;
					case 3:
						MemDC.DrawValueColorLine(LtiX[j][i],LtiY[j][i], 255, LtiY[j][i], PS_DOT, 1, colorref[j]);//어퐑-c_gain_2 (x3,y3)-(255,y3)
						break;
				}
			}
		}
	}
	if(index == e_Peaking)//0:LUMA,1:Chroma
	{
		for(i=0;i<4;i++)
		{
			x[i] = PeakingX[iStrength][i];//aCHROMA2DSHARPx[i];
			y[i] = PeakingY[iStrength][i];//aCHROMA2DSHARPy[i];
		}
	}
	else
	{
		for(i=0;i<4;i++)
		{
			x[i] = LtiX[iStrength][i];//aLUMA2DSHARPx[i];
			y[i] = LtiY[iStrength][i];//aLUMA2DSHARPy[i];
		}
	}
    //-----------------------------------------------------------------------------------
	for(i=0;i<4;i++)
	{
		MemDC.EllipseValueEx(x[i], y[i], 1, CONST_COLOR_W, CONST_COLOR_W, 4);
		MemDC.DrawValueColorLine(0, y[i], 255, y[i], PS_DOT, 1, RGB(96,96,96));	
		sprintf(szText, "%3d",y[i]);
		rectText.SetRect(MemDC.ValueToPoint(-12, y[i]-16), MemDC.ValueToPoint(10, y[i]+16));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[iStrength]);
		MemDC.DrawValueColorLine(x[i], 0, x[i], y[i], PS_DOT, 1, RGB(96,96,96));//a?줖Gge?uc_th0	(x0,0)-(x0,y0)
		if(i<3)
		MemDC.DrawValueColorLine(x[i], y[i], x[i+1], y[i+1], PS_SOLID, 2, colorref[iStrength]);//!O!N?uc_slope0	

		switch(i)
		{
		case 0:
			MemDC.DrawValueColorLine(0, y[i], x[i], y[i], PS_SOLID, 2, colorref[iStrength]);//?i?u-c_gain_0	
			break;
		case 1:
		case 2:
			break;
		case 3:
			//sprintf(szText, "nTh_diff1");
			MemDC.DrawValueColorLine(x[i], y[i], 255, y[i], PS_SOLID, 2, colorref[iStrength]);//?i?u-c_gain_2 (x3,y3)-(255,y3)
			break;
		}
		
		sprintf(szText,"%d",x[i]);
		rectText.SetRect(MemDC.ValueToPoint(x[i]-5, -20), MemDC.ValueToPoint(x[i]+20, 5));
		MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, colorref[iStrength]);
	}
	
}

void PEAK_LTI::DrawBG(CMemDCEx &MemDC)
{

	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(-20, -20, 280, 280);
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.DrawValueColorLine(0, 0, 280, 0, PS_SOLID, 2, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 0, 0, 280, PS_SOLID, 2, RGB(96,96,96));//y
	MemDC.DrawValueColorLine(255, 0, 255, 2, PS_SOLID, 4, RGB(96,96,96));//x
	MemDC.DrawValueColorLine(0, 255, 2, 255, PS_SOLID, 2, RGB(96,96,96));//y
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC.ValueToPoint(250, -20), MemDC.ValueToPoint(265, 5));
	MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));
	sprintf(szText, "%d", 255);
	rectText.SetRect(MemDC.ValueToPoint(-12, 255-16), MemDC.ValueToPoint(10, 255+16));
	MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255,0,0));

}


void PEAK_LTI::Draw(BOOL index) 
{	

	if(index == e_Peaking)
	{
		CMemDCEx MemDC_IDC_FRAME_PEAKLTI_PEAKING(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
		DrawBG(MemDC_IDC_FRAME_PEAKLTI_PEAKING);
		DrawFG(MemDC_IDC_FRAME_PEAKLTI_PEAKING, index);
	}
	else
	{
		CMemDCEx MemDC_IDC_FRAME_PEAKLTI_LTI(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
		DrawBG(MemDC_IDC_FRAME_PEAKLTI_LTI);
		DrawFG(MemDC_IDC_FRAME_PEAKLTI_LTI, index);
	}
}

void PEAK_LTI::OnPaint() 
{

	CPaintDC dc(this); // device context for painting
	UpdateUI(0, ID_ALL);
	Draw(e_Peaking);
	Draw(e_LTI);
	
}

BOOL PEAK_LTI::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		m_bKeyEnter=TRUE;
		Data_SetDlgItemToValue(::GetDlgCtrlID(pMsg->hwnd), TRUE);
		return true;
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

void PEAK_LTI::SelectPt(CPoint point)
{
	CCalcDCValue calcDC_PEAKING(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
	CCalcDCValue calcDC_LTI(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
	calcDC_PEAKING.SetCoord(-20, -20, 280, 280);
	calcDC_LTI.SetCoord(-20, -20, 280, 280);

	DPOINT dpointPeaking = calcDC_PEAKING.PointToValue(point, TRUE);
	DPOINT dpointLti = calcDC_LTI.PointToValue(point, TRUE);
	int dTolerance = 10;
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;
	int i;
	
	for (i = 0; i < 4; i++)
	{
		if (abs(PeakingX[iStrength][i]-dpointPeaking.x)<dTolerance && abs(PeakingY[iStrength][i]-dpointPeaking.y)<dTolerance)
		{
			m_nPtSelPeaking = i;
			m_bMouseDown_Peak = TRUE;
			break;
		}

		if (abs(LtiX[iStrength][i]-dpointLti.x)<dTolerance && abs(LtiY[iStrength][i]-dpointLti.y)<dTolerance)
		{
			m_nPtSelLTI = i;
			m_bMouseDown_LTI = TRUE;
			break;
		}
	}
	
}

void PEAK_LTI::MovePoint(CPoint point)
{
	CCalcDCValue Peaking_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
	Peaking_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT Peaking_dpoint = Peaking_calcDC.PointToValue(point, TRUE);
	CCalcDCValue Lti_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
	Lti_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT Lti_dpoint = Lti_calcDC.PointToValue(point, TRUE);
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;

	if (m_bMouseDown_Peak)
	{
		PeakingX[iStrength][m_nPtSelPeaking] = max(0, min(ROUND(Peaking_dpoint.x), 255)); // memory for the point on the frame
		PeakingY[iStrength][m_nPtSelPeaking] = max(0, min(ROUND(Peaking_dpoint.y), 255));

		if(m_nPtSelPeaking == 1)//point 1 & point 2 share the same y coordinate
		{
			PeakingY[iStrength][2] = PeakingY[iStrength][1] ;
		}
		else if(m_nPtSelPeaking == 2)
		{
			PeakingY[iStrength][1]  = PeakingY[iStrength][2] ;
		}

		Set_LocalVar_to_TableVar();
		Draw(e_Peaking);
	}

	if (m_bMouseDown_LTI)
	{
		LtiX[iStrength][m_nPtSelLTI] = max(0, min(ROUND(Lti_dpoint.x), 255));
		LtiY[iStrength][m_nPtSelLTI] = max(0, min(ROUND(Lti_dpoint.y), 255));

		if(m_nPtSelLTI == 1)//point 1 & point 2 share the same y coordinate
		{
			LtiY[iStrength][2] = LtiY[iStrength][1] ;
		}
		else if(m_nPtSelLTI == 2)
		{
			LtiY[iStrength][1]  = LtiY[iStrength][2] ;
		}
		Set_LocalVar_to_TableVar();
		Draw(e_LTI);
	}
	
}


void PEAK_LTI::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
		MovePoint(point);	
	CDialog::OnMouseMove(nFlags, point);
}

void PEAK_LTI::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
		SelectPt(point);
	
	CDialog::OnLButtonDown(nFlags, point);
}

void PEAK_LTI::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(m_bMouseDown_Peak || m_bMouseDown_LTI)
	{
		if (g_CFrmConnect->m_bTvConnect & m_PeakIngLTISync)
		{
			SetValue(IDC_FRAME_PEAK_LTI_PEAKING, NULL);
		}

	}
	m_bMouseDown_Peak = FALSE;
	m_bMouseDown_LTI = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}


void PEAK_LTI::Set_TableVar_to_LocalVar(void)
{
	int SrcIdx = gPeakLTI->m_PEAKLTI_SrcIdxSel;
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;
	m_PeakingLtiReg.para.Sharp_Select = gPeakLTI->m_Peaking_Lti_Para[SrcIdx].Sharp_Select;

	PeakingX[iStrength][0] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].xp0;
	PeakingX[iStrength][1] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].xp1;
	PeakingX[iStrength][2] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].xp2;
	PeakingX[iStrength][3] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].xp3;
	PeakingY[iStrength][0] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].yp0;
	PeakingY[iStrength][1] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].yp1;
	PeakingY[iStrength][2] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].yp1;
	PeakingY[iStrength][3] = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].yp2;

	LtiX[iStrength][0] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].xp0;
	LtiX[iStrength][1] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].xp1;
	LtiX[iStrength][2] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].xp2;
	LtiX[iStrength][3] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].xp3;
	LtiY[iStrength][0] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].yp0;
	LtiY[iStrength][1] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].yp1;
	LtiY[iStrength][2] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].yp1;
	LtiY[iStrength][3] = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].yp2;

	//Peaking
	m_PeakingLtiReg.para.Peaking_en = gPeakLTI->m_Peaking_Lti_Para[SrcIdx].Peaking_en;
	m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter = !(gPeakLTI->m_Peaking_Filter_Para[SrcIdx].H_Peaking_Fixed_Filter);
	gPeakLTI->m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_HP_Gain;
	gPeakLTI->m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_BP_Gain;
	gPeakLTI->m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_EP_Gain;
	gPeakLTI->m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_Negative_Gain;

	gPeakLTI->m_PeakingLtiReg.peakingPara.Peaking_HP_Tap = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].Peaking_HP_Tap;
	gPeakLTI->m_PeakingLtiReg.peakingPara.Peaking_BP_Tap = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].Peaking_BP_Tap;
	gPeakLTI->m_PeakingLtiReg.peakingPara.Peaking_EP_Tap = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].Peaking_EP_Tap;
	
	gPeakLTI->m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_BP_3_tap_Gain;
	gPeakLTI->m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_BP_5_tap_Gain;

	gPeakLTI->m_PeakingLtiReg.peakingPara.PreLPFilter = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].PreLPFilter;
	gPeakLTI->m_PeakingLtiReg.peakingPara.PostLPFilter = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].PostLPFilter;

	gPeakLTI->m_PeakingLtiReg.peakingData.H_Peaking_Coring = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_Coring;
	gPeakLTI->m_PeakingLtiReg.peakingData.Peaking_Post_Coring = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Peaking_Post_Coring;
	gPeakLTI->m_PeakingLtiReg.peakingData.V_Peaking_Coring = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_Coring;
	gPeakLTI->m_PeakingLtiReg.peakingData.Peaking_Threshold = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Peaking_Threshold;
	m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].HP_2D_3_Tap_Gain;
	m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].HP_2D_5_Tap_Gain;
	m_PeakingLtiReg.peakingData.HP_2D_Coring = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].HP_2D_Coring;
	m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].BP_2D_7_Tap_Gain;
	m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].BP_2D_9_Tap_Gain;


	//DLTI
	m_PeakingLtiReg.para.LTI_en = gPeakLTI->m_Peaking_Lti_Para[SrcIdx].LTI_en;
	gPeakLTI->m_PeakingLtiReg.ltiData.LTI_HP_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].LTI_HP_Gain;
	gPeakLTI->m_PeakingLtiReg.ltiData.LTI_BP_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].LTI_BP_Gain;
	gPeakLTI->m_PeakingLtiReg.ltiData.LTI_EP_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].LTI_EP_Gain;
	gPeakLTI->m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].H_Lti_Negative_Gain;

	gPeakLTI->m_PeakingLtiReg.ltiPara.DLTI_HP_Tap = gPeakLTI->m_LTI_Filter_Para[SrcIdx].DLTI_HP_Tap;
	gPeakLTI->m_PeakingLtiReg.ltiPara.DLTI_BP_Tap = gPeakLTI->m_LTI_Filter_Para[SrcIdx].DLTI_BP_Tap;
	gPeakLTI->m_PeakingLtiReg.ltiPara.DLTI_EP_Tap = gPeakLTI->m_LTI_Filter_Para[SrcIdx].DLTI_EP_Tap;

	gPeakLTI->m_PeakingLtiReg.ltiPara.PreLPFilter = gPeakLTI->m_LTI_Filter_Para[SrcIdx].PreLPFilter;
	gPeakLTI->m_PeakingLtiReg.ltiPara.PostLPFilter = gPeakLTI->m_LTI_Filter_Para[SrcIdx].PostLPFilter;

	gPeakLTI->m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter = gPeakLTI->m_LTI_Filter_Para[SrcIdx].LTI_Stepness_Filter;
	gPeakLTI->m_PeakingLtiReg.ltiData.DLTI_Coring = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].DLTI_Coring;
	gPeakLTI->m_PeakingLtiReg.ltiData.DLTI_Threshold = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].DLTI_Threshold;

	m_PeakingLtiReg.peakingPara.DeOvershot_Sel = gPeakLTI->m_Peaking_Filter_Para[SrcIdx].DeOvershot_Sel;
	m_PeakingLtiReg.ltiPara.DeOvershot_Sel = gPeakLTI->m_LTI_Filter_Para[SrcIdx].DeOvershot_Sel;

	m_PeakingLtiReg.peakingData.Max_Clip = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Max_Clip;
	m_PeakingLtiReg.peakingData.Max_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Max_Gain;
	m_PeakingLtiReg.peakingData.Min_Clip = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Min_Clip;
	m_PeakingLtiReg.peakingData.Min_Gain = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Min_Gain;

	m_PeakingLtiReg.ltiData.Max_Clip = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].Max_Clip;
	m_PeakingLtiReg.ltiData.Max_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].Max_Gain;
	m_PeakingLtiReg.ltiData.Min_Clip = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].Min_Clip;
	m_PeakingLtiReg.ltiData.Min_Gain = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].Min_Gain;

	m_PeakingLtiReg.peakingData.Peaking_H_Residual = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Peaking_H_Residual;
	m_PeakingLtiReg.peakingData.Peaking_V_Residual = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Peaking_V_Residual;
	m_PeakingLtiReg.peakingData.Peaking_Different_TH = gPeakLTI->m_Peaking_Data[SrcIdx][iStrength].Peaking_Different_TH;
	m_PeakingLtiReg.ltiData.DLTI_H_Residual = gPeakLTI->m_LTI_Data[SrcIdx][iStrength].DLTI_H_Residual;
	
}


void PEAK_LTI::GetVarFromHw(void)
{
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;
	int iSrcIdx = gPeakLTI->m_PEAKLTI_SrcIdxSel;

	int bRet = g_CFrmConnect->m_pfReadTuningModule(E_PEAKING_LTI_Y, BSL_CMD_READ_TUNING_MODULE, &(gPeakLTI->m_PeakingLtiReg), sizeof(PEAKING_LTI_REG));
	if (bRet != sizeof(PEAKING_LTI_REG))
	{
		AfxMessageBox("Read Peak_LTI Parameter Failed!");
		return;
	}
	else 
	{
		m_Peaking_Data[iSrcIdx][iStrength].xp0 = m_PeakingLtiReg.peakingData.xp0;
		m_Peaking_Data[iSrcIdx][iStrength].xp1 = m_PeakingLtiReg.peakingData.xp1;
		m_Peaking_Data[iSrcIdx][iStrength].xp2 = m_PeakingLtiReg.peakingData.xp2;
		m_Peaking_Data[iSrcIdx][iStrength].xp3 = m_PeakingLtiReg.peakingData.xp3;
		m_Peaking_Data[iSrcIdx][iStrength].yp0 = m_PeakingLtiReg.peakingData.yp0;
		m_Peaking_Data[iSrcIdx][iStrength].yp1 = m_PeakingLtiReg.peakingData.yp1;
		m_Peaking_Data[iSrcIdx][iStrength].yp2 = m_PeakingLtiReg.peakingData.yp2;
		m_Peaking_Data[iSrcIdx][iStrength].mp1 = m_PeakingLtiReg.peakingData.mp1;
		m_Peaking_Data[iSrcIdx][iStrength].mp2 = m_PeakingLtiReg.peakingData.mp2;

		m_LTI_Data[iSrcIdx][iStrength].xp0 = m_PeakingLtiReg.ltiData.xp0;
		m_LTI_Data[iSrcIdx][iStrength].xp1 = m_PeakingLtiReg.ltiData.xp1;
		m_LTI_Data[iSrcIdx][iStrength].xp2 = m_PeakingLtiReg.ltiData.xp2;
		m_LTI_Data[iSrcIdx][iStrength].xp3 = m_PeakingLtiReg.ltiData.xp3;
		m_LTI_Data[iSrcIdx][iStrength].yp0 = m_PeakingLtiReg.ltiData.yp0;
		m_LTI_Data[iSrcIdx][iStrength].yp1 = m_PeakingLtiReg.ltiData.yp1;
		m_LTI_Data[iSrcIdx][iStrength].yp2 = m_PeakingLtiReg.ltiData.yp2;
		m_LTI_Data[iSrcIdx][iStrength].mp1 = m_PeakingLtiReg.ltiData.mp1;
		m_LTI_Data[iSrcIdx][iStrength].mp2 = m_PeakingLtiReg.ltiData.mp2;
		AfxMessageBox("Read Peak_LTI Parameter Successed");
	}	
}

void PEAK_LTI::Set_LocalVar_to_TableVar(void)
{
	int iSrcIdx = gPeakLTI->m_PEAKLTI_SrcIdxSel;
	int xDist, Ydist;
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;

	m_Peaking_Lti_Para[iSrcIdx].Sharp_Select = m_PeakingLtiReg.para.Sharp_Select;
	m_Peaking_Data[iSrcIdx][iStrength].xp0 = PeakingX[iStrength][0];
	m_Peaking_Data[iSrcIdx][iStrength].xp1 = PeakingX[iStrength][1];
	m_Peaking_Data[iSrcIdx][iStrength].xp2 = PeakingX[iStrength][2];
	m_Peaking_Data[iSrcIdx][iStrength].xp3 = PeakingX[iStrength][3];
	m_Peaking_Data[iSrcIdx][iStrength].yp0 = PeakingY[iStrength][0];
	m_Peaking_Data[iSrcIdx][iStrength].yp1 = PeakingY[iStrength][1];
	m_Peaking_Data[iSrcIdx][iStrength].yp2 = PeakingY[iStrength][3];
	
	xDist = PeakingX[iStrength][1] - PeakingX[iStrength][0];
	Ydist = PeakingY[iStrength][1] - PeakingY[iStrength][0];
	TRACE("[Set_LocalVar_to_TableVar - %d] iSrcIdx = %d, iStrength = %d, X1, X0 = %d, %d, Y1, Y0 = %d, %d", __LINE__, iSrcIdx, iStrength, PeakingX[iStrength][1], PeakingX[iStrength][0], PeakingY[iStrength][1], PeakingY[iStrength][0]);
	m_Peaking_Data[iSrcIdx][iStrength].mp1 = ComputeSlope(xDist<<2, Ydist<<6);
      TRACE("[Set_LocalVar_to_TableVar - %d] ComputeSlope(xDist<<2, Ydist<<6) = %d", __LINE__, ComputeSlope(xDist<<2, Ydist<<6));
	
	xDist = PeakingX[iStrength][3] - PeakingX[iStrength][2];
	Ydist = PeakingY[iStrength][2] - PeakingY[iStrength][3];
	m_Peaking_Data[iSrcIdx][iStrength].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

	m_LTI_Data[iSrcIdx][iStrength].xp0 = LtiX[iStrength][0];
	m_LTI_Data[iSrcIdx][iStrength].xp1 = LtiX[iStrength][1];
	m_LTI_Data[iSrcIdx][iStrength].xp2 = LtiX[iStrength][2];
	m_LTI_Data[iSrcIdx][iStrength].xp3 = LtiX[iStrength][3];
	m_LTI_Data[iSrcIdx][iStrength].yp0 = LtiY[iStrength][0];
	m_LTI_Data[iSrcIdx][iStrength].yp1 = LtiY[iStrength][1];
	m_LTI_Data[iSrcIdx][iStrength].yp2 = LtiY[iStrength][3];
	
	xDist = LtiX[iStrength][1] - LtiX[iStrength][0];
	Ydist = LtiY[iStrength][1] - LtiY[iStrength][0];
	m_LTI_Data[iSrcIdx][iStrength].mp1 = ComputeSlope(xDist<<2, Ydist<<6);
	
	xDist = LtiX[iStrength][3] - LtiX[iStrength][2];
	Ydist = LtiY[iStrength][2] - LtiY[iStrength][3];
	m_LTI_Data[iSrcIdx][iStrength].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

	m_Peaking_Lti_Para[iSrcIdx].Peaking_en = m_PeakingLtiReg.para.Peaking_en;
	m_Peaking_Lti_Para[iSrcIdx].LTI_en = m_PeakingLtiReg.para.LTI_en;
	m_Peaking_Filter_Para[iSrcIdx].H_Peaking_Fixed_Filter = !(m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter);
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_HP_Gain = m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_BP_Gain = m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_EP_Gain = m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_Negative_Gain = m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_BP_3_tap_Gain = m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_BP_5_tap_Gain = m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain;
	m_Peaking_Filter_Para[iSrcIdx].PreLPFilter = m_PeakingLtiReg.peakingPara.PreLPFilter;
	m_LTI_Filter_Para[iSrcIdx].PreLPFilter = m_PeakingLtiReg.ltiPara.PreLPFilter;
	m_Peaking_Filter_Para[iSrcIdx].PostLPFilter = m_PeakingLtiReg.peakingPara.PostLPFilter;
	m_LTI_Filter_Para[iSrcIdx].PostLPFilter = m_PeakingLtiReg.ltiPara.PostLPFilter;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_HP_Tap = m_PeakingLtiReg.peakingPara.Peaking_HP_Tap;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_BP_Tap = m_PeakingLtiReg.peakingPara.Peaking_BP_Tap;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_EP_Tap = m_PeakingLtiReg.peakingPara.Peaking_EP_Tap;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_Coring = m_PeakingLtiReg.peakingData.H_Peaking_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Post_Coring = m_PeakingLtiReg.peakingData.Peaking_Post_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_Coring = m_PeakingLtiReg.peakingData.V_Peaking_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Threshold = m_PeakingLtiReg.peakingData.Peaking_Threshold;
	m_LTI_Filter_Para[iSrcIdx].DLTI_HP_Tap = m_PeakingLtiReg.ltiPara.DLTI_HP_Tap;
	m_LTI_Filter_Para[iSrcIdx].DLTI_BP_Tap = m_PeakingLtiReg.ltiPara.DLTI_BP_Tap;
	m_LTI_Filter_Para[iSrcIdx].DLTI_EP_Tap = m_PeakingLtiReg.ltiPara.DLTI_EP_Tap;
	m_LTI_Data[iSrcIdx][iStrength].LTI_HP_Gain = m_PeakingLtiReg.ltiData.LTI_HP_Gain;
	m_LTI_Data[iSrcIdx][iStrength].LTI_BP_Gain = m_PeakingLtiReg.ltiData.LTI_BP_Gain;
	m_LTI_Data[iSrcIdx][iStrength].LTI_EP_Gain = m_PeakingLtiReg.ltiData.LTI_EP_Gain;
	m_LTI_Filter_Para[iSrcIdx].LTI_Stepness_Filter = m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter;
	m_LTI_Data[iSrcIdx][iStrength].H_Lti_Negative_Gain = m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_Coring = m_PeakingLtiReg.ltiData.DLTI_Coring;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_Threshold = m_PeakingLtiReg.ltiData.DLTI_Threshold;
	m_Peaking_Filter_Para[iSrcIdx].DeOvershot_Sel = m_PeakingLtiReg.peakingPara.DeOvershot_Sel;
	m_LTI_Filter_Para[iSrcIdx].DeOvershot_Sel = m_PeakingLtiReg.ltiPara.DeOvershot_Sel;
	m_Peaking_Data[iSrcIdx][iStrength].Max_Clip = m_PeakingLtiReg.peakingData.Max_Clip;
	m_LTI_Data[iSrcIdx][iStrength].Max_Clip = m_PeakingLtiReg.ltiData.Max_Clip;
	m_Peaking_Data[iSrcIdx][iStrength].Max_Gain = m_PeakingLtiReg.peakingData.Max_Gain;
	m_LTI_Data[iSrcIdx][iStrength].Max_Gain = m_PeakingLtiReg.ltiData.Max_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].Min_Clip = m_PeakingLtiReg.peakingData.Min_Clip;
	m_LTI_Data[iSrcIdx][iStrength].Min_Clip = m_PeakingLtiReg.ltiData.Min_Clip;
	m_Peaking_Data[iSrcIdx][iStrength].Min_Gain = m_PeakingLtiReg.peakingData.Min_Gain;
	m_LTI_Data[iSrcIdx][iStrength].Min_Gain = m_PeakingLtiReg.ltiData.Min_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_H_Residual = m_PeakingLtiReg.peakingData.Peaking_H_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_V_Residual = m_PeakingLtiReg.peakingData.Peaking_V_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Different_TH = m_PeakingLtiReg.peakingData.Peaking_Different_TH;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_H_Residual = m_PeakingLtiReg.ltiData.DLTI_H_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_3_Tap_Gain = m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_5_Tap_Gain = m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_Coring = m_PeakingLtiReg.peakingData.HP_2D_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].BP_2D_7_Tap_Gain = m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].BP_2D_9_Tap_Gain = m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain;
	
}

void PEAK_LTI::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{

	if(nCtrlID==IDC_EDIT_PEAKING_HP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN); 
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_BP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN); 
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_EP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_NEGATIVE_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain);
	}
	if(nCtrlID==IDC_EDIT_LTI_NEGATIVE_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain = GetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain);
	}
	if(nCtrlID==IDC_EDIT_2D_HP_3_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_HP_5_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_BP_7_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_BP_9_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_CORING|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.HP_2D_Coring = GetDlgItemInt(IDC_EDIT_2D_CORING);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.HP_2D_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_PeakingLtiReg.peakingData.HP_2D_Coring);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_H_PEAKING_CORING|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.H_Peaking_Coring = GetDlgItemInt(IDC_EDIT_H_PEAKING_CORING);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.H_Peaking_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_PeakingLtiReg.peakingData.H_Peaking_Coring);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_POST_CORING|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Peaking_Post_Coring = GetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Peaking_Post_Coring, 0, 255);	
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_PeakingLtiReg.peakingData.Peaking_Post_Coring);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_CORING|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.V_Peaking_Coring = GetDlgItemInt(IDC_EDIT_V_PEAKING_CORING);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.V_Peaking_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_PeakingLtiReg.peakingData.V_Peaking_Coring);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_THRESHOLD|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Peaking_Threshold = GetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Peaking_Threshold, 0, 127);
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_PeakingLtiReg.peakingData.Peaking_Threshold);
	}

	if(nCtrlID==IDC_EDIT_DLTI_HP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.LTI_HP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.LTI_HP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_PeakingLtiReg.ltiData.LTI_HP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_BP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.LTI_BP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.LTI_BP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_PeakingLtiReg.ltiData.LTI_BP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_EP_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.LTI_EP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.LTI_EP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_PeakingLtiReg.ltiData.LTI_EP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_CORING|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.DLTI_Coring = GetDlgItemInt(IDC_EDIT_DLTI_CORING);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.DLTI_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_PeakingLtiReg.ltiData.DLTI_Coring);
	}

	if(nCtrlID==IDC_EDIT_DLTI_THRESHOLD|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.DLTI_Threshold = GetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.DLTI_Threshold, 0, 127);
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_PeakingLtiReg.ltiData.DLTI_Threshold);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MAX_CLIP|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Max_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Max_Clip, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_PeakingLtiReg.peakingData.Max_Clip);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MAX_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Max_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Max_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_PeakingLtiReg.peakingData.Max_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MIN_CLIP|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Min_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Min_Clip, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_PeakingLtiReg.peakingData.Min_Clip);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MIN_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Min_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Min_Gain, 0, 7);	
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_PeakingLtiReg.peakingData.Min_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MAX_CLIP|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.Max_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.Max_Clip, 0, 255);	
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_PeakingLtiReg.ltiData.Max_Clip);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MIN_CLIP|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.Min_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.Min_Clip, 0, 255);	
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_PeakingLtiReg.ltiData.Min_Clip);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MAX_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.Max_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.Max_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_PeakingLtiReg.ltiData.Max_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MIN_GAIN|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.Min_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.Min_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_PeakingLtiReg.ltiData.Min_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_H_RESIDUAL|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Peaking_H_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Peaking_H_Residual, 0, 6);	
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_H_Residual);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_V_RESIDUAL|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Peaking_V_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Peaking_V_Residual, 0, 3);
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_V_Residual);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_DIFFERENT_TH|| bSetAll)
	{
		m_PeakingLtiReg.peakingData.Peaking_Different_TH = GetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH);
		LIMIT_RANGE(m_PeakingLtiReg.peakingData.Peaking_Different_TH, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_PeakingLtiReg.peakingData.Peaking_Different_TH);
	}

	if(nCtrlID==IDC_EDIT_DLTI_H_RESIDUAL|| bSetAll)
	{
		m_PeakingLtiReg.ltiData.DLTI_H_Residual = GetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL);
		LIMIT_RANGE(m_PeakingLtiReg.ltiData.DLTI_H_Residual, 0, 6);	
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_PeakingLtiReg.ltiData.DLTI_H_Residual);
	}
	
	Set_LocalVar_to_TableVar();

	if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) 
	{
		SetValue(nCtrlID, NULL);
	}
}

void PEAK_LTI::SetUIRelatedVar()
{

}


void PEAK_LTI::InitTableVar(void)
{
	int xDist, Ydist;
	int i, j;

	for(i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		gPeakLTI->m_Peaking_Lti_Para[i].Sharp_Select = 0;
		gPeakLTI->m_Peaking_Lti_Para[i].Peaking_en = FALSE;
		gPeakLTI->m_Peaking_Lti_Para[i].LTI_en = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].H_Peaking_Fixed_Filter = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].PreLPFilter = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].PreLPFilter = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].PostLPFilter = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].PostLPFilter = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].Peaking_HP_Tap = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].Peaking_BP_Tap = FALSE;
		gPeakLTI->m_Peaking_Filter_Para[i].Peaking_EP_Tap = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].DLTI_HP_Tap = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].DLTI_BP_Tap = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].DLTI_EP_Tap = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].LTI_Stepness_Filter = 0;
		gPeakLTI->m_Peaking_Filter_Para[i].DeOvershot_Sel = FALSE;
		gPeakLTI->m_LTI_Filter_Para[i].DeOvershot_Sel = FALSE;

		for(j = 0; j < STRENGTH_INDEX_NUM; j++)
		{
			
			gPeakLTI->m_Peaking_Data[i][j].xp0 = 25;
			gPeakLTI->m_Peaking_Data[i][j].xp1 = 50;
			gPeakLTI->m_Peaking_Data[i][j].xp2 = 75;
			gPeakLTI->m_Peaking_Data[i][j].xp3 = 100;
			gPeakLTI->m_Peaking_Data[i][j].yp0 = 25;
			gPeakLTI->m_Peaking_Data[i][j].yp1 = 50;
			gPeakLTI->m_Peaking_Data[i][j].yp2 = 40;

			xDist = gPeakLTI->m_Peaking_Data[i][j].xp1 - gPeakLTI->m_Peaking_Data[i][j].xp0;
			Ydist = gPeakLTI->m_Peaking_Data[i][j].yp1 - gPeakLTI->m_Peaking_Data[i][j].yp0;
			gPeakLTI->m_Peaking_Data[i][j].mp1 = ComputeSlope(xDist<<2, Ydist<<6);
			
			xDist = gPeakLTI->m_Peaking_Data[i][j].xp3 - gPeakLTI->m_Peaking_Data[i][j].xp2;
			Ydist = gPeakLTI->m_Peaking_Data[i][j].yp1 - gPeakLTI->m_Peaking_Data[i][j].yp2;
			gPeakLTI->m_Peaking_Data[i][j].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

			gPeakLTI->m_LTI_Data[i][j].xp0 = 25;
			gPeakLTI->m_LTI_Data[i][j].xp1 = 50;
			gPeakLTI->m_LTI_Data[i][j].xp2 = 75;
			gPeakLTI->m_LTI_Data[i][j].xp3 = 100;
			gPeakLTI->m_LTI_Data[i][j].yp0 = 25;
			gPeakLTI->m_LTI_Data[i][j].yp1 = 50;
			gPeakLTI->m_LTI_Data[i][j].yp2 = 40;
			
			xDist = gPeakLTI->m_LTI_Data[i][j].xp1  - gPeakLTI->m_LTI_Data[i][j].xp0;
			Ydist = gPeakLTI->m_LTI_Data[i][j].yp1 - gPeakLTI->m_LTI_Data[i][j].yp0;
			gPeakLTI->m_LTI_Data[i][j].mp1 = ComputeSlope(xDist<<2, Ydist<<6);
			
			xDist = gPeakLTI->m_LTI_Data[i][j].xp3 - gPeakLTI->m_LTI_Data[i][j].xp2;
			Ydist = gPeakLTI->m_LTI_Data[i][j].yp1 - gPeakLTI->m_LTI_Data[i][j].yp2;
			gPeakLTI->m_LTI_Data[i][j].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

			gPeakLTI->m_Peaking_Data[i][j].H_Peaking_HP_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].H_Peaking_BP_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].H_Peaking_EP_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].H_Peaking_Negative_Gain = 0;        
			gPeakLTI->m_Peaking_Data[i][j].V_Peaking_BP_3_tap_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].V_Peaking_BP_5_tap_Gain = 0;

			gPeakLTI->m_Peaking_Data[i][j].H_Peaking_Coring = 0;
			gPeakLTI->m_Peaking_Data[i][j].Peaking_Post_Coring = 0;
			gPeakLTI->m_Peaking_Data[i][j].V_Peaking_Coring = 0;
			gPeakLTI->m_Peaking_Data[i][j].Peaking_Threshold = 0;

			gPeakLTI->m_LTI_Data[i][j].LTI_HP_Gain = 0;
			gPeakLTI->m_LTI_Data[i][j].LTI_BP_Gain = 0;
			gPeakLTI->m_LTI_Data[i][j].LTI_EP_Gain = 0;
			gPeakLTI->m_LTI_Data[i][j].H_Lti_Negative_Gain = 7;   
			gPeakLTI->m_LTI_Data[i][j].DLTI_Coring = 0;
			gPeakLTI->m_LTI_Data[i][j].DLTI_Threshold = 0;

			gPeakLTI->m_Peaking_Data[i][j].Max_Clip = 0;
			gPeakLTI->m_LTI_Data[i][j].Max_Clip = 0;
			gPeakLTI->m_Peaking_Data[i][j].Max_Gain = 0;
			gPeakLTI->m_LTI_Data[i][j].Max_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].Min_Clip= 0;
			gPeakLTI->m_LTI_Data[i][j].Min_Clip = 0;
			gPeakLTI->m_Peaking_Data[i][j].Min_Gain = 0;
			gPeakLTI->m_LTI_Data[i][j].Min_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].Peaking_H_Residual = 0;
			gPeakLTI->m_Peaking_Data[i][j].Peaking_V_Residual = 0;
			gPeakLTI->m_Peaking_Data[i][j].Peaking_Different_TH = 0;
			gPeakLTI->m_LTI_Data[i][j].DLTI_H_Residual = 0;
			gPeakLTI->m_Peaking_Data[i][j].HP_2D_3_Tap_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].HP_2D_5_Tap_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].HP_2D_Coring = 0;
			gPeakLTI->m_Peaking_Data[i][j].BP_2D_7_Tap_Gain = 0;
			gPeakLTI->m_Peaking_Data[i][j].BP_2D_9_Tap_Gain = 0;
		}
	}

	m_nPtSelLTI = 0;
	m_nPtSelPeaking = 0;
	
}

void PEAK_LTI::InitFromVIPTable(BOOL bFrom_VIP_Table)
{

	if(bFrom_VIP_Table)
	{
		Set_TableVar_to_LocalVar();
	}
	else//from HW register
	{
		GetVarFromHw();
		Set_LocalVar_to_TableVar();
	}
	
	SetUIRelatedVar();
	//Data_SetValueToDlgItem(0xff,TRUE);	
	//SetDCTIModeComboBox();
}

void PEAK_LTI::UpdateUI(int nID, int nItem)
{
	CComboBox* pPeakingDLTISharpModeSel = (CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT);

	Set_TableVar_to_LocalVar();

	if (nID == IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT || nItem == ID_ALL)
	{
	      TRACE("[UpdateUI - %d] m_2D_Sharp_Sel = %d", __LINE__, m_PeakingLtiReg.para.Sharp_Select);
		((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT))->SetCurSel(m_PeakingLtiReg.para.Sharp_Select);
	}

	if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter);
	}
	
	if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCurSel(m_PeakingLtiReg.peakingPara.DeOvershot_Sel);
	}

	if (nID == IDC_PEAKLTI_DLTI_SELECTION ||  nID == IDC_EDIT_COLOR_SATURATION_TH_1 || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCurSel(m_PeakingLtiReg.ltiPara.DeOvershot_Sel);
	}

	if (nID == IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->SetCheck(m_PeakingLtiReg.peakingPara.H_Peaking_Fixed_Filter);
	}

	if (nID == IDC_CHECK_PEAKLTI_PEAKING_EN || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->SetCheck(m_PeakingLtiReg.para.Peaking_en);
	}

	if (nID == IDC_CHECK_PEAKLTI_LTI_EN || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->SetCheck(m_PeakingLtiReg.para.LTI_en);
	}

	if (nID == IDC_PEAKING_LP_FILTER_PRE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->SetCheck(m_PeakingLtiReg.peakingPara.PreLPFilter);
	}

	if (nID == IDC_PEAKING_LP_FILTER_POST || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->SetCheck(m_PeakingLtiReg.peakingPara.PostLPFilter);
	}

	if(nID == IDC_RADIO_PEAKING_HP_TAP || nID == IDC_RADIO_PEAKING_HP_5_TAP || nItem ==  ID_ALL)
	{		
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_TAP))->SetCheck(0 == m_PeakingLtiReg.peakingPara.Peaking_HP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_5_TAP))->SetCheck(1 == m_PeakingLtiReg.peakingPara.Peaking_HP_Tap);	
	}
	
	if(nID == IDC_RADIO_PEAKING_BP_TAP || nID == IDC_RADIO_PEAKING_BP_9_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_TAP))->SetCheck(0 == m_PeakingLtiReg.peakingPara.Peaking_BP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_9_TAP))->SetCheck(1 == m_PeakingLtiReg.peakingPara.Peaking_BP_Tap);	
	}

	if(nID == IDC_RADIO_PEAKING_EP_TAP || nID == IDC_RADIO_PEAKING_EP_13_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_TAP))->SetCheck(0 == m_PeakingLtiReg.peakingPara.Peaking_EP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_13_TAP))->SetCheck(1 == m_PeakingLtiReg.peakingPara.Peaking_EP_Tap);
	}
	
	if (nID == IDC_DLTI_LP_FILTER_PRE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->SetCheck(m_PeakingLtiReg.ltiPara.PreLPFilter);
	}

	if (nID == IDC_DLTI_LP_FILTER_POST || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->SetCheck(m_PeakingLtiReg.ltiPara.PostLPFilter);
	}

	if(nID == IDC_RADIO_DLTI_HP_TAP || nID == IDC_RADIO_DLTI_HP_5_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_TAP))->SetCheck(0 == m_PeakingLtiReg.ltiPara.DLTI_HP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_5_TAP))->SetCheck(1 == m_PeakingLtiReg.ltiPara.DLTI_HP_Tap);
	}

	if(nID == IDC_RADIO_DLTI_BP_TAP || nID == IDC_RADIO_DLTI_BP_9_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_TAP))->SetCheck(0 == m_PeakingLtiReg.ltiPara.DLTI_BP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_9_TAP))->SetCheck(1 == m_PeakingLtiReg.ltiPara.DLTI_BP_Tap);
	}

	if(nID == IDC_RADIO_DLTI_EP_TAP || nID == IDC_RADIO_DLTI_EP_13_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_TAP))->SetCheck(0 == m_PeakingLtiReg.ltiPara.DLTI_EP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_13_TAP))->SetCheck(1 == m_PeakingLtiReg.ltiPara.DLTI_EP_Tap);
	}

	if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_PeakingLtiReg.ltiPara.LTI_Stepness_Filter);
	}

	if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCheck(m_PeakingLtiReg.peakingPara.DeOvershot_Sel);
	}

	if (nID == IDC_PEAKLTI_DLTI_SELECTION || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCheck(m_PeakingLtiReg.ltiPara.DeOvershot_Sel);
	}

	if(nID == IDC_SPIN_PEAKING_BP_GAIN || nID == IDC_EDIT_PEAKING_BP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_HP_GAIN || nID == IDC_EDIT_PEAKING_HP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_EP_GAIN || nID == IDC_EDIT_PEAKING_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_NEGATIVE_GAIN || nID == IDC_EDIT_PEAKING_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain);
	}
	if(nID == IDC_SPIN_LTI_NEGATIVE_GAIN || nID == IDC_EDIT_LTI_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain);
	}
	if(nID == IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain);
	}

	if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nID == IDC_SPIN_2D_HP_3_TAP_GAIN || nID == IDC_EDIT_2D_HP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_HP_5_TAP_GAIN || nID == IDC_EDIT_2D_HP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_BP_7_TAP_GAIN || nID == IDC_EDIT_2D_BP_7_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_BP_9_TAP_GAIN || nID == IDC_EDIT_2D_BP_9_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain);
	}

	if(nID == IDC_SPIN_DLTI_HP_GAIN || nID == IDC_EDIT_DLTI_HP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_PeakingLtiReg.ltiData.LTI_HP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_BP_GAIN || nID == IDC_EDIT_DLTI_BP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_PeakingLtiReg.ltiData.LTI_BP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_PeakingLtiReg.ltiData.LTI_EP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_PeakingLtiReg.ltiData.LTI_EP_Gain);
	}

	if(nID == IDC_SPIN_H_PEAKING_CORING || nID == IDC_EDIT_H_PEAKING_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_PeakingLtiReg.peakingData.H_Peaking_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_POST_CORING || nID == IDC_EDIT_PEAKING_POST_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_PeakingLtiReg.peakingData.Peaking_Post_Coring);
	}

	if(nID == IDC_SPIN_V_PEAKING_CORING || nID == IDC_EDIT_V_PEAKING_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_PeakingLtiReg.peakingData.V_Peaking_Coring);
	}

	if(nID == IDC_SPIN_2D_CORING || nID == IDC_EDIT_2D_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_PeakingLtiReg.peakingData.HP_2D_Coring);
	}

	if(nID == IDC_SPIN_DLTI_CORING || nID == IDC_EDIT_DLTI_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_PeakingLtiReg.ltiData.DLTI_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_CLIP || nID == IDC_EDIT_PEAKING_MAX_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_PeakingLtiReg.peakingData.Max_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_CLIP || nID == IDC_EDIT_PEAKING_MIN_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_PeakingLtiReg.peakingData.Min_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MAX_CLIP || nID == IDC_EDIT_DLTI_MAX_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_PeakingLtiReg.ltiData.Max_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MIN_CLIP || nID == IDC_EDIT_DLTI_MIN_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_PeakingLtiReg.ltiData.Min_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_DIFFERENT_TH || nID == IDC_EDIT_PEAKING_DIFFERENT_TH || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_PeakingLtiReg.peakingData.Peaking_Different_TH);
	}

	if(nID == IDC_SPIN_PEAKING_THRESHOLD || nID == IDC_EDIT_PEAKING_THRESHOLD || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_PeakingLtiReg.peakingData.Peaking_Threshold);
	}

	if(nID == IDC_SPIN_DLTI_THRESHOLD || nID == IDC_EDIT_DLTI_THRESHOLD || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_PeakingLtiReg.ltiData.DLTI_Threshold);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_GAIN || nID == IDC_EDIT_PEAKING_MAX_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_PeakingLtiReg.peakingData.Max_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_GAIN || nID == IDC_EDIT_PEAKING_MIN_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_PeakingLtiReg.peakingData.Min_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MAX_GAIN || nID == IDC_EDIT_DLTI_MAX_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_PeakingLtiReg.ltiData.Max_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MIN_GAIN || nID == IDC_EDIT_DLTI_MIN_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_PeakingLtiReg.ltiData.Min_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_H_RESIDUAL || nID == IDC_EDIT_PEAKING_H_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_H_Residual);
	}

	if(nID == IDC_SPIN_PEAKING_V_RESIDUAL || nID == IDC_EDIT_PEAKING_V_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_V_Residual);
	}

	if(nID == IDC_SPIN_DLTI_H_RESIDUAL || nID == IDC_EDIT_DLTI_H_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_PeakingLtiReg.ltiData.DLTI_H_Residual);
	}
}
void PEAK_LTI::SetValue(int nID, int nItem)
{
	int iSrcIdx = gPeakLTI->m_PEAKLTI_SrcIdxSel;
	int iStrength = gPeakLTI->m_Peaking_LTI_Strength;

	m_PeakingLtiReg.peakingData.xp0 = m_Peaking_Data[iSrcIdx][iStrength].xp0;
	m_PeakingLtiReg.peakingData.xp1 = m_Peaking_Data[iSrcIdx][iStrength].xp1;
	m_PeakingLtiReg.peakingData.xp2 = m_Peaking_Data[iSrcIdx][iStrength].xp2;
	m_PeakingLtiReg.peakingData.xp3 = m_Peaking_Data[iSrcIdx][iStrength].xp3;
	m_PeakingLtiReg.peakingData.yp0 = m_Peaking_Data[iSrcIdx][iStrength].yp0;
	m_PeakingLtiReg.peakingData.yp1 = m_Peaking_Data[iSrcIdx][iStrength].yp1;
	m_PeakingLtiReg.peakingData.yp2 = m_Peaking_Data[iSrcIdx][iStrength].yp2;
	m_PeakingLtiReg.peakingData.mp1 = m_Peaking_Data[iSrcIdx][iStrength].mp1;
	m_PeakingLtiReg.peakingData.mp2 = m_Peaking_Data[iSrcIdx][iStrength].mp2;

	m_PeakingLtiReg.ltiData.xp0 = m_LTI_Data[iSrcIdx][iStrength].xp0;
	m_PeakingLtiReg.ltiData.xp1 = m_LTI_Data[iSrcIdx][iStrength].xp1;
	m_PeakingLtiReg.ltiData.xp2 = m_LTI_Data[iSrcIdx][iStrength].xp2;
	m_PeakingLtiReg.ltiData.xp3 = m_LTI_Data[iSrcIdx][iStrength].xp3;
	m_PeakingLtiReg.ltiData.yp0 = m_LTI_Data[iSrcIdx][iStrength].yp0;
	m_PeakingLtiReg.ltiData.yp1 = m_LTI_Data[iSrcIdx][iStrength].yp1;
	m_PeakingLtiReg.ltiData.yp2 = m_LTI_Data[iSrcIdx][iStrength].yp2;
	m_PeakingLtiReg.ltiData.mp1 = m_LTI_Data[iSrcIdx][iStrength].mp1;
	m_PeakingLtiReg.ltiData.mp2 = m_LTI_Data[iSrcIdx][iStrength].mp2;

	int bRet = g_CFrmConnect->m_pfWriteTuningModule(E_PEAKING_LTI_Y, BSL_CMD_WRITE_TUNING_MODULE, &m_PeakingLtiReg, sizeof(PEAKING_LTI_REG));
	if (!bRet)
	{
		AfxMessageBox("Write Peak_LTI Parameter Failed!");
		return;
	}
	else 
	{
		UpdateTapSetting();
		AfxMessageBox("Write Peak_LTI Parameter Successed");
	}
}

void PEAK_LTI::UpdateTapSetting(void)
{
	//H peaking
	H_Peaking_Tap_Num = 1;
	V_Peaking_Tap_Num = 1;
	DLTI_Tap_Num = 1;
	Peaking_2D_Tap_Num = 1;

	if(m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain != 0)
	{
		if(m_PeakingLtiReg.peakingPara.Peaking_EP_Tap == EP_11_TAP)
		{
			H_Peaking_Tap_Num = 5;	
		}
		else
		{
			H_Peaking_Tap_Num = 6;	
		}
	}
	else if(m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain == 0 && m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain != 0)
	{
		if(m_PeakingLtiReg.peakingPara.Peaking_BP_Tap == BP_7_TAP)
		{
			H_Peaking_Tap_Num = 3;	
		}
		else
		{
			H_Peaking_Tap_Num = 4;	
		}
	}
	else if(m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain == 0 && m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain == 0 && m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain != 0)
	{
		if(m_PeakingLtiReg.peakingPara.Peaking_HP_Tap == HP_3_TAP)
		{
			H_Peaking_Tap_Num = 1;	
		}
		else
		{
			H_Peaking_Tap_Num = 2;	
		}
	}
	else
	{
		if(m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain != 0)
		{
			H_Peaking_Tap_Num = 2;	
		}
		else
		{
			H_Peaking_Tap_Num = 1;	
		}	
	}

	// 2D
	if(m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 4;
	}
	else if(m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain == 0 && m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 3;
	}
	else if(m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain == 0 && m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain == 0 && m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 2;
	}
	else
	{
		Peaking_2D_Tap_Num = 1;
	}


	//DLTI
	if(m_PeakingLtiReg.ltiData.LTI_EP_Gain != 0)
	{
		if(m_PeakingLtiReg.ltiPara.DLTI_EP_Tap == EP_11_TAP)
		{
			DLTI_Tap_Num = 5;	
		}
		else
		{
			DLTI_Tap_Num = 6;	
		}
	}
	else if(m_PeakingLtiReg.ltiData.LTI_EP_Gain == 0 && m_PeakingLtiReg.ltiData.LTI_BP_Gain != 0)
	{
		if(m_PeakingLtiReg.ltiPara.DLTI_BP_Tap == BP_7_TAP)
		{
			DLTI_Tap_Num = 3;	
		}
		else
		{
			DLTI_Tap_Num = 4;	
		}
	}
	else if(m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain == 0 && m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain == 0 && m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain != 0)
	{
		if(m_PeakingLtiReg.peakingPara.Peaking_HP_Tap == HP_3_TAP)
		{
			DLTI_Tap_Num = 1;	
		}
		else
		{
			DLTI_Tap_Num = 2;	
		}
	}

	//V Peaing
	if(m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain != 0)
	{
		V_Peaking_Tap_Num = 2;
	}
	else
	{
		V_Peaking_Tap_Num = 1;
	}

	//hw request, if 2D tap > V peaking, use 2d tap number
	if(Peaking_2D_Tap_Num > V_Peaking_Tap_Num)
	{
		V_Peaking_Tap_Num = 2;
	}

	//temp change value to 0 for demo
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_lr_tap)&0xf8)+((H_Peaking_Tap_Num > Peaking_2D_Tap_Num)? H_Peaking_Tap_Num : Peaking_2D_Tap_Num));
	//g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_lr_tap, 0)
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_h_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_h_lr_tap)&0xf8)+((H_Peaking_Tap_Num > Peaking_2D_Tap_Num)? H_Peaking_Tap_Num : Peaking_2D_Tap_Num));
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_v_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_v_lr_tap)&0xfc)+V_Peaking_Tap_Num);
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_lr_tap_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_lr_tap_lti)&0xf8)+DLTI_Tap_Num);
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_h_lr_tap_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_h_lr_tap_lti)&0xf8)+DLTI_Tap_Num);
}

void PEAK_LTI::LimitRange(int &value, int min, int max)
{
	value = (value > max) ? max : ((value < min) ? min : value);
}


BYTE PEAK_LTI::GetLocalValue(int nIDC)
{
	BYTE value = 0;

	switch(nIDC)
	{
	case IDC_SPIN_PEAKING_HP_GAIN:
		value = m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain;
		break;
	case IDC_SPIN_PEAKING_BP_GAIN:
		value = m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain;
		break;
	case IDC_SPIN_PEAKING_EP_GAIN:
		value = m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain;
		break;
	case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
		value = m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain;
		break;
	case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain;
		break;
	case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain;
		break;
	case IDC_SPIN_2D_HP_3_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain;
		break;
	case IDC_SPIN_2D_HP_5_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain;
		break;
	case IDC_SPIN_2D_BP_7_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain;
		break;
	case IDC_SPIN_2D_BP_9_TAP_GAIN:
		value = m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain;
		break;
	case IDC_SPIN_DLTI_HP_GAIN:
		value = m_PeakingLtiReg.ltiData.LTI_HP_Gain;
		break;
	case IDC_SPIN_DLTI_BP_GAIN:
		value = m_PeakingLtiReg.ltiData.LTI_BP_Gain;
		break;
	case IDC_SPIN_DLTI_EP_GAIN:	
		value = m_PeakingLtiReg.ltiData.LTI_EP_Gain;
		break;
	case IDC_SPIN_LTI_NEGATIVE_GAIN:	
		value = m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain;
		break;
	case IDC_SPIN_H_PEAKING_CORING:
		value = m_PeakingLtiReg.peakingData.H_Peaking_Coring;
		break;
	case IDC_SPIN_PEAKING_POST_CORING:
		value = m_PeakingLtiReg.peakingData.Peaking_Post_Coring;
		break;
	case IDC_SPIN_V_PEAKING_CORING:
		value = m_PeakingLtiReg.peakingData.V_Peaking_Coring;
		break;
	case IDC_SPIN_2D_CORING:	
		value = m_PeakingLtiReg.peakingData.HP_2D_Coring;
		break;
	case IDC_SPIN_DLTI_CORING:
		value = m_PeakingLtiReg.ltiData.DLTI_Coring;
		break;
	case IDC_SPIN_PEAKING_MAX_CLIP:
		value = m_PeakingLtiReg.peakingData.Max_Clip;
		break;
	case IDC_SPIN_PEAKING_MIN_CLIP:
		value = m_PeakingLtiReg.peakingData.Min_Clip;
		break;
	case IDC_SPIN_DLTI_MAX_CLIP:
		value = m_PeakingLtiReg.ltiData.Max_Clip;
		break;
	case IDC_SPIN_DLTI_MIN_CLIP:
		value = m_PeakingLtiReg.ltiData.Min_Clip;
		break;
	case IDC_SPIN_PEAKING_DIFFERENT_TH:	
		value = m_PeakingLtiReg.peakingData.Peaking_Different_TH;
		break;
	case IDC_SPIN_PEAKING_THRESHOLD:
		value = m_PeakingLtiReg.peakingData.Peaking_Threshold;
		break;
	case IDC_SPIN_DLTI_THRESHOLD:	
		value = m_PeakingLtiReg.ltiData.DLTI_Threshold;
		break;
	case IDC_SPIN_PEAKING_MAX_GAIN:
		value = m_PeakingLtiReg.peakingData.Max_Gain;
		break;
	case IDC_SPIN_PEAKING_MIN_GAIN:	
		value = m_PeakingLtiReg.peakingData.Min_Gain;
		break;
	case IDC_SPIN_DLTI_MAX_GAIN:
		value = m_PeakingLtiReg.ltiData.Max_Gain;
		break;
	case IDC_SPIN_DLTI_MIN_GAIN:
		value = m_PeakingLtiReg.ltiData.Min_Gain;
		break;
	case IDC_SPIN_PEAKING_H_RESIDUAL:
		value = m_PeakingLtiReg.peakingData.Peaking_H_Residual;
		break;
	case IDC_SPIN_PEAKING_V_RESIDUAL:
		value = m_PeakingLtiReg.peakingData.Peaking_V_Residual;
		break;
	case IDC_SPIN_DLTI_H_RESIDUAL:
		value = m_PeakingLtiReg.ltiData.DLTI_H_Residual;
		break;	
	default:
		break;
	}

	return value;
}


BYTE PEAK_LTI::GetRangeValue(int nIDC)
{
	BYTE range = 0;

	switch(nIDC)
	{
	case IDC_SPIN_PEAKING_HP_GAIN:
	case IDC_SPIN_PEAKING_BP_GAIN:
	case IDC_SPIN_PEAKING_EP_GAIN:
	case IDC_SPIN_PEAKING_NEGATIVE_GAIN:
	case IDC_SPIN_LTI_NEGATIVE_GAIN:
	case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
	case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
	case IDC_SPIN_2D_HP_3_TAP_GAIN:
	case IDC_SPIN_2D_HP_5_TAP_GAIN:
	case IDC_SPIN_2D_BP_7_TAP_GAIN:
	case IDC_SPIN_2D_BP_9_TAP_GAIN:
	case IDC_SPIN_DLTI_HP_GAIN:
	case IDC_SPIN_DLTI_BP_GAIN:
	case IDC_SPIN_DLTI_EP_GAIN:	
		range = 15;
		break;
	case IDC_SPIN_H_PEAKING_CORING:
	case IDC_SPIN_PEAKING_POST_CORING:
	case IDC_SPIN_V_PEAKING_CORING:
	case IDC_SPIN_2D_CORING:	
	case IDC_SPIN_DLTI_CORING:
	case IDC_SPIN_PEAKING_MAX_CLIP:
	case IDC_SPIN_PEAKING_MIN_CLIP:
	case IDC_SPIN_DLTI_MAX_CLIP:
	case IDC_SPIN_DLTI_MIN_CLIP:
	case IDC_SPIN_PEAKING_DIFFERENT_TH:	
		range = 255;
		break;
	case IDC_SPIN_PEAKING_THRESHOLD:
	case IDC_SPIN_DLTI_THRESHOLD:	
		range = 127;
		break;
	case IDC_SPIN_PEAKING_MAX_GAIN:
	case IDC_SPIN_PEAKING_MIN_GAIN:	
	case IDC_SPIN_DLTI_MAX_GAIN:
	case IDC_SPIN_DLTI_MIN_GAIN:
		range = 7;
		break;
	case IDC_SPIN_PEAKING_V_RESIDUAL:
		range = 2;
		break;
	case IDC_SPIN_PEAKING_H_RESIDUAL:
	case IDC_SPIN_DLTI_H_RESIDUAL:
		range = 6;
		break;	
	default:
		break;
	}

	return range;
}


BOOL PEAK_LTI::UpdateValue(int nIDC, WORD value)
{
	int index = nIDC;

	switch(nIDC)
	{
	case IDC_SPIN_PEAKING_HP_GAIN:
		m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_HP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_BP_GAIN:
		m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_BP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_EP_GAIN:
		m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_EP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
		m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_PeakingLtiReg.peakingData.H_Peaking_Negative_Gain, FALSE);
		break;
	case IDC_SPIN_LTI_NEGATIVE_GAIN:	
		m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain = value;
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_PeakingLtiReg.ltiData.H_Lti_Negative_Gain, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
		m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_3_tap_Gain, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
		m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.V_Peaking_BP_5_tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_HP_3_TAP_GAIN:
		m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_3_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_HP_5_TAP_GAIN:
		m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_PeakingLtiReg.peakingData.HP_2D_5_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_BP_7_TAP_GAIN:
		m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_7_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_BP_9_TAP_GAIN:
		m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_PeakingLtiReg.peakingData.BP_2D_9_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_HP_GAIN:
		m_PeakingLtiReg.ltiData.LTI_HP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_PeakingLtiReg.ltiData.LTI_HP_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_BP_GAIN:
		m_PeakingLtiReg.ltiData.LTI_BP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_PeakingLtiReg.ltiData.LTI_BP_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_EP_GAIN:	
		m_PeakingLtiReg.ltiData.LTI_EP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_PeakingLtiReg.ltiData.LTI_EP_Gain, FALSE);
		break;
	case IDC_SPIN_H_PEAKING_CORING:
		m_PeakingLtiReg.peakingData.H_Peaking_Coring = value;
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_PeakingLtiReg.peakingData.H_Peaking_Coring, FALSE);
		break;
	case IDC_SPIN_PEAKING_POST_CORING:
		m_PeakingLtiReg.peakingData.Peaking_Post_Coring = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_PeakingLtiReg.peakingData.Peaking_Post_Coring, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_CORING:
		m_PeakingLtiReg.peakingData.V_Peaking_Coring = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_PeakingLtiReg.peakingData.V_Peaking_Coring, FALSE);
		break;
	case IDC_SPIN_2D_CORING:	
		m_PeakingLtiReg.peakingData.HP_2D_Coring = value;
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_PeakingLtiReg.peakingData.HP_2D_Coring, FALSE);
		break;
	case IDC_SPIN_DLTI_CORING:
		m_PeakingLtiReg.ltiData.DLTI_Coring = value;
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_PeakingLtiReg.ltiData.DLTI_Coring, FALSE);
		break;
	case IDC_SPIN_PEAKING_MAX_CLIP:
		m_PeakingLtiReg.peakingData.Max_Clip = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_PeakingLtiReg.peakingData.Max_Clip, FALSE);
		break;
	case IDC_SPIN_PEAKING_MIN_CLIP:
		m_PeakingLtiReg.peakingData.Min_Clip = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_PeakingLtiReg.peakingData.Min_Clip, FALSE);
		break;
	case IDC_SPIN_DLTI_MAX_CLIP:
		m_PeakingLtiReg.ltiData.Max_Clip = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_PeakingLtiReg.ltiData.Max_Clip, FALSE);
		break;
	case IDC_SPIN_DLTI_MIN_CLIP:
		m_PeakingLtiReg.ltiData.Min_Clip = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_PeakingLtiReg.ltiData.Min_Clip, FALSE);
		break;
	case IDC_SPIN_PEAKING_DIFFERENT_TH:	
		m_PeakingLtiReg.peakingData.Peaking_Different_TH = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_PeakingLtiReg.peakingData.Peaking_Different_TH, FALSE);
		break;
	case IDC_SPIN_PEAKING_THRESHOLD:
		m_PeakingLtiReg.peakingData.Peaking_Threshold = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_PeakingLtiReg.peakingData.Peaking_Threshold, FALSE);
		break;
	case IDC_SPIN_DLTI_THRESHOLD:	
		m_PeakingLtiReg.ltiData.DLTI_Threshold = value;
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_PeakingLtiReg.ltiData.DLTI_Threshold, FALSE);
		break;
	case IDC_SPIN_PEAKING_MAX_GAIN:
		m_PeakingLtiReg.peakingData.Max_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_PeakingLtiReg.peakingData.Max_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_MIN_GAIN:	
		m_PeakingLtiReg.peakingData.Min_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_PeakingLtiReg.peakingData.Min_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_MAX_GAIN:
		m_PeakingLtiReg.ltiData.Max_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_PeakingLtiReg.ltiData.Max_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_MIN_GAIN:
		m_PeakingLtiReg.ltiData.Min_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_PeakingLtiReg.ltiData.Min_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_H_RESIDUAL:
		m_PeakingLtiReg.peakingData.Peaking_H_Residual = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_H_Residual, FALSE);
		break;
	case IDC_SPIN_PEAKING_V_RESIDUAL:
		m_PeakingLtiReg.peakingData.Peaking_V_Residual = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_PeakingLtiReg.peakingData.Peaking_V_Residual, FALSE);
		break;
	case IDC_SPIN_DLTI_H_RESIDUAL:
		m_PeakingLtiReg.ltiData.DLTI_H_Residual = value;
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_PeakingLtiReg.ltiData.DLTI_H_Residual, FALSE);
		break;	
	default:
		return FALSE;
	}

	Set_LocalVar_to_TableVar();
	if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) SetValue(nIDC, NULL);

	return TRUE;
}


void PEAK_LTI::OnDeltaposSpinPeakingLTI(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	int value = GetLocalValue(pNMHDR->idFrom)+pNMUpDown->iDelta;

	LimitRange(value, 0, GetRangeValue(pNMHDR->idFrom));
	if (UpdateValue(pNMHDR->idFrom, value))
	{
		//SetDlgItem(ID_ALL);
		//g_pNRSub3->DrawSNRMapCurve();
	}
	
	*pResult = 0;
}


void PEAK_LTI::OnSetBindSourceIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_BIND_SRCSEL);
	int nIndex = GetDlgItemInt(IDC_EDIT_PEAKING_DLTI_MAP_SOURCE_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index] = nIndex;
	InitialComboMapSrc(pCombo, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
	pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
	
}

void PEAK_LTI::OnButtonPeakingDltiGetValue() 
{

	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}
	
	InitFromVIPTable(FALSE);
	Draw(e_Peaking);
	Draw(e_LTI);
	UpdateUI(0, ID_ALL);
}

void PEAK_LTI::UpdateDataToUI() 
{
	Set_TableVar_to_LocalVar();
	SetUIRelatedVar();
	Draw(e_Peaking);
	Draw(e_LTI);
	UpdateUI(0, ID_ALL);
}

void PEAK_LTI::OnButtonPeakingDltiSetValue() 
{

	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}
	
	SetValue(0, ID_ALL);
}

void PEAK_LTI::ExportXml(xml_node tab_node, int tabidx)
{
	//peaking_lti
	xml_node peaking_lti = tab_node.append_child("mode");
	peaking_lti.append_attribute("Name") = "peaking_lti"; 

	xml_node config = peaking_lti.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node _2d_sel_sp = config.append_child("param");
	_2d_sel_sp.append_attribute("Name") = "sel_sp";
	_2d_sel_sp.append_attribute("DecValue") = gPeakLTI->m_Peaking_Lti_Para[tabidx].Sharp_Select;

	xml_node peak_en = config.append_child("param");
	peak_en.append_attribute("Name") = "peak_en";
	peak_en.append_attribute("DecValue") = gPeakLTI->m_Peaking_Lti_Para[tabidx].Peaking_en;

	xml_node lti_en = config.append_child("param");
	lti_en.append_attribute("Name") = "lti_en";
	lti_en.append_attribute("DecValue") = gPeakLTI->m_Peaking_Lti_Para[tabidx].LTI_en;

	//peaking
	xml_node filter = peaking_lti.append_child("filter");
	filter.append_attribute("mode") = "peaking";

	config = filter.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node fix_filter_mode = config.append_child("param");
	fix_filter_mode.append_attribute("Name") = "fix_filter_mode";
	fix_filter_mode.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].H_Peaking_Fixed_Filter;

	xml_node hp_tap = config.append_child("param");
	hp_tap.append_attribute("Name") = "hp_tap";
	hp_tap.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_HP_Tap;

	xml_node bp_tap = config.append_child("param");
	bp_tap.append_attribute("Name") = "bp_tap";
	bp_tap.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_BP_Tap;

	xml_node ep_tap = config.append_child("param");
	ep_tap.append_attribute("Name") = "ep_tap";
	ep_tap.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_EP_Tap;

	xml_node pre_lp_filter = config.append_child("param");
	pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
	pre_lp_filter.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].PreLPFilter;

	xml_node post_lp_filter = config.append_child("param");
	post_lp_filter.append_attribute("Name") = "post_lp_filter";
	post_lp_filter.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].PostLPFilter;

	xml_node deovsht_sel = config.append_child("param");
	deovsht_sel.append_attribute("Name") = "deovsht_sel";
	deovsht_sel.append_attribute("DecValue") = gPeakLTI->m_Peaking_Filter_Para[tabidx].DeOvershot_Sel;
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = filter.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		xml_node xp0 = config.append_child("param");
		xp0.append_attribute("Name") = "xp0";
		xp0.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp0;

		xml_node xp1 = config.append_child("param");
		xp1.append_attribute("Name") = "xp1";
		xp1.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp1;

		xml_node xp2 = config.append_child("param");
		xp2.append_attribute("Name") = "xp2";
		xp2.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp2;

		xml_node xp3 = config.append_child("param");
		xp3.append_attribute("Name") = "xp3";
		xp3.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp3;

		xml_node yp0 = config.append_child("param");
		yp0.append_attribute("Name") = "yp0";
		yp0.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp0;
		
		xml_node yp1 = config.append_child("param");
		yp1.append_attribute("Name") = "yp1";
		yp1.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp1;
		
		xml_node yp2 = config.append_child("param");
		yp2.append_attribute("Name") = "yp2";
		yp2.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp2;

		xml_node mp1 = config.append_child("param");
		mp1.append_attribute("Name") = "mp1";
		mp1.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].mp1;
		
		xml_node mp2 = config.append_child("param");
		mp2.append_attribute("Name") = "mp2";
		mp2.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].mp2;

		xml_node bp_gain = config.append_child("param");
		bp_gain.append_attribute("Name") = "bp_gain";
		bp_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_BP_Gain;
		
		xml_node ep_gain = config.append_child("param");
		ep_gain.append_attribute("Name") = "ep_gain";
		ep_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_EP_Gain;
		
		xml_node hp_gain = config.append_child("param");
		hp_gain.append_attribute("Name") = "hp_gain";
		hp_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_HP_Gain;
		
		xml_node neg_gain = config.append_child("param");
		neg_gain.append_attribute("Name") = "neg_gain";
		neg_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_Negative_Gain;

		xml_node _2d_hp0_gain = config.append_child("param");
		_2d_hp0_gain.append_attribute("Name") = "hp0_gain_peak2d";
		_2d_hp0_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_3_Tap_Gain;
		
		xml_node _2d_hp1_gain = config.append_child("param");
		_2d_hp1_gain.append_attribute("Name") = "hp1_gain_peak2d";
		_2d_hp1_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_5_Tap_Gain;
		
		xml_node _2d_bp0_gain = config.append_child("param");
		_2d_bp0_gain.append_attribute("Name") = "bp0_gain_peak2d";
		_2d_bp0_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].BP_2D_7_Tap_Gain;
		
		xml_node _2d_bp1_gain = config.append_child("param");
		_2d_bp1_gain.append_attribute("Name") = "bp1_gain_peak2d";
		_2d_bp1_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].BP_2D_9_Tap_Gain;

		xml_node _2d_coring = config.append_child("param");
		_2d_coring.append_attribute("Name") = "coring_peak2d";
		_2d_coring.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_Coring;

		xml_node hp_gain_v31 = config.append_child("param"); 
		hp_gain_v31.append_attribute("Name") = "hp_gain_v31";
		hp_gain_v31.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_3_tap_Gain;
		
		xml_node hp_gain_v51 = config.append_child("param");
		hp_gain_v51.append_attribute("Name") = "hp_gain_v51";
		hp_gain_v51.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_5_tap_Gain;
		
		xml_node h_peaking_coring = config.append_child("param");
		h_peaking_coring.append_attribute("Name") = "h_peaking_coring";
		h_peaking_coring.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_Coring;
		
		xml_node post_coring = config.append_child("param");
		post_coring.append_attribute("Name") = "post_coring";
		post_coring.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Post_Coring;
		
		xml_node v_peaking_coring = config.append_child("param");
		v_peaking_coring.append_attribute("Name") = "v_peaking_coring";
		v_peaking_coring.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_Coring;

		xml_node threshold = config.append_child("param");
		threshold.append_attribute("Name") =  "threshold";
		threshold.append_attribute("DecValue") =  gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Threshold;
		
		xml_node max_min_hs_lr_tap = config.append_child("param");
		max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
		max_min_hs_lr_tap.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_H_Residual;
		
		xml_node max_min_vs_lr_tap = config.append_child("param");
		max_min_vs_lr_tap.append_attribute("Name") = "max_min_vs_lr_tap";
		max_min_vs_lr_tap.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_V_Residual;
		
		xml_node diff_th = config.append_child("param");
		diff_th.append_attribute("Name") = "diff_th";
		diff_th.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Different_TH;
		
		xml_node max_clip = config.append_child("param");
		max_clip.append_attribute("Name") = "max_clip";
		max_clip.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Max_Clip;

		xml_node min_clip = config.append_child("param");
		min_clip.append_attribute("Name") = "min_clip";
		min_clip.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Min_Clip;
		
		xml_node max_gain = config.append_child("param");
		max_gain.append_attribute("Name") = "max_gain";
		max_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Max_Gain;
		
		xml_node min_gain = config.append_child("param");
		min_gain.append_attribute("Name") = "min_gain";
		min_gain.append_attribute("DecValue") = gPeakLTI->m_Peaking_Data[tabidx][modeidx].Min_Gain;	
	}

	//lti
	filter = peaking_lti.append_child("filter");
	filter.append_attribute("mode") = "lti";
	
	config = filter.append_child("config");
	config.append_attribute("mode") = "all";

	hp_tap = config.append_child("param");
	hp_tap.append_attribute("Name") = "hp_tap";
	hp_tap.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_HP_Tap;
	
	bp_tap = config.append_child("param");
	bp_tap.append_attribute("Name") = "bp_tap";
	bp_tap.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_BP_Tap;

	ep_tap = config.append_child("param");
	ep_tap.append_attribute("Name") = "ep_tap";
	ep_tap.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_EP_Tap;

	pre_lp_filter = config.append_child("param");
	pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
	pre_lp_filter.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].PreLPFilter;

	post_lp_filter = config.append_child("param");
	post_lp_filter.append_attribute("Name") = "post_lp_filter";
	post_lp_filter.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].PostLPFilter;

	xml_node st_filter = config.append_child("param");
	st_filter.append_attribute("Name") = "st_filter";
	st_filter.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].LTI_Stepness_Filter;

	deovsht_sel = config.append_child("param");
	deovsht_sel.append_attribute("Name") = "deovsht_sel";
	deovsht_sel.append_attribute("DecValue") = gPeakLTI->m_LTI_Filter_Para[tabidx].DeOvershot_Sel;

	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = filter.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		xml_node xp0 = config.append_child("param");
		xp0.append_attribute("Name") = "xp0";
		xp0.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].xp0;

		xml_node xp1 = config.append_child("param");
		xp1.append_attribute("Name") = "xp1";
		xp1.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].xp1;

		xml_node xp2 = config.append_child("param");
		xp2.append_attribute("Name") = "xp2";
		xp2.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].xp2;

		xml_node xp3 = config.append_child("param");
		xp3.append_attribute("Name") = "xp3";
		xp3.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].xp3;
		
		xml_node yp0 = config.append_child("param");
		yp0.append_attribute("Name") = "yp0";
		yp0.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].yp0;
		
		xml_node yp1 = config.append_child("param");
		yp1.append_attribute("Name") = "yp1";
		yp1.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].yp1;

		xml_node yp2 = config.append_child("param");
		yp2.append_attribute("Name") = "yp2";
		yp2.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].yp2;

		xml_node mp1 = config.append_child("param");
		mp1.append_attribute("Name") = "mp1";
		mp1.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].mp1;
		
		xml_node mp2 = config.append_child("param");
		mp2.append_attribute("Name") = "mp2";
		mp2.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].mp2;

		xml_node bp_gain = config.append_child("param");
		bp_gain.append_attribute("Name") = "bp_gain";
		bp_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_BP_Gain;
		
		xml_node ep_gain = config.append_child("param");
		ep_gain.append_attribute("Name") = "ep_gain";
		ep_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_EP_Gain;
		
		xml_node hp_gain = config.append_child("param");
		hp_gain.append_attribute("Name") = "hp_gain";
		hp_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_HP_Gain;
		
		xml_node neg_gain = config.append_child("param");
		neg_gain.append_attribute("Name") = "neg_gain";
		neg_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].H_Lti_Negative_Gain;

		xml_node dlti_coring = config.append_child("param");
		dlti_coring.append_attribute("Name") ="dlti_coring";
		dlti_coring.append_attribute("DecValue") =gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_Coring;

		xml_node dlti_threshold = config.append_child("param");
		dlti_threshold.append_attribute("Name") = "dlti_threshold";
		dlti_threshold.append_attribute("DecValue") =gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_Threshold;

		xml_node max_clip = config.append_child("param");
		max_clip.append_attribute("Name") = "max_clip";
		max_clip.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].Max_Clip;
		
		xml_node min_clip = config.append_child("param");
		min_clip.append_attribute("Name") = "min_clip";
		min_clip.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].Min_Clip;
		
		xml_node max_gain = config.append_child("param");
		max_gain.append_attribute("Name") = "max_gain";
		max_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].Max_Gain;
		
		xml_node min_gain = config.append_child("param");
		min_gain.append_attribute("Name") = "min_gain";
		min_gain.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].Min_Gain;
		
		xml_node max_min_hs_lr_tap = config.append_child("param");
		max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
		max_min_hs_lr_tap.append_attribute("DecValue") = gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_H_Residual;
	}
}

void PEAK_LTI::ImportXml(xml_node tab_node, int tabidx)
{
	//peaking_lti
	xml_node peaking_lti = tab_node.find_child_by_attribute("mode", "Name", "peaking_lti");

	//config all
	xml_node peaking_lti_config = peaking_lti.first_child();

	xml_node paramnode = peaking_lti_config.first_child();
	gPeakLTI->m_Peaking_Lti_Para[tabidx].Sharp_Select = atoi(paramnode.attribute("DecValue").value());//sel_sp

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_Peaking_Lti_Para[tabidx].Peaking_en = atoi(paramnode.attribute("DecValue").value());//peak_en

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_Peaking_Lti_Para[tabidx].LTI_en = atoi(paramnode.attribute("DecValue").value());//lti_en

	//peaking
	xml_node filter = peaking_lti_config.next_sibling();

	xml_node config = filter.first_child();

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].H_Peaking_Fixed_Filter = atoi(paramnode.attribute("DecValue").value());//fix_filter_mode

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].Peaking_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].PreLPFilter = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].PostLPFilter = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

	paramnode = config.first_child();
	gPeakLTI->m_Peaking_Filter_Para[tabidx].DeOvershot_Sel = atoi(paramnode.attribute("DecValue").value());//deovsht_sel
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();//weak medium strong

		paramnode = config.first_child();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp0 = atoi(paramnode.attribute("DecValue").value());//xp0

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].xp3 = atoi(paramnode.attribute("DecValue").value());//xp3

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp0 = atoi(paramnode.attribute("DecValue").value());//yp0
			
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp1 = atoi(paramnode.attribute("DecValue").value());
			
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].yp2 = atoi(paramnode.attribute("DecValue").value());//yp2

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].mp1 = atoi(paramnode.attribute("DecValue").value());//mp1
			
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].mp2 = atoi(paramnode.attribute("DecValue").value());//mp2

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_BP_Gain = atoi(paramnode.attribute("DecValue").value());//bp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_EP_Gain = atoi(paramnode.attribute("DecValue").value());//ep_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_HP_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_Negative_Gain = atoi(paramnode.attribute("DecValue").value());//neg_gain

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_3_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp0_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_5_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp1_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].BP_2D_7_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//bp0_gain_peak2d
			
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].BP_2D_9_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//bp1_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].HP_2D_Coring = atoi(paramnode.attribute("DecValue").value());//coring_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_3_tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain_v31
			
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_5_tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain_v51

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].H_Peaking_Coring = atoi(paramnode.attribute("DecValue").value());//h_peaking_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Post_Coring = atoi(paramnode.attribute("DecValue").value());//post_coring

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].V_Peaking_Coring = atoi(paramnode.attribute("DecValue").value());//v_peaking_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Threshold = atoi(paramnode.attribute("DecValue").value());//threshold

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_H_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_V_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_vs_lr_tap
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Peaking_Different_TH = atoi(paramnode.attribute("DecValue").value());//diff_th
		
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Max_Clip = atoi(paramnode.attribute("DecValue").value());//max_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Min_Clip = atoi(paramnode.attribute("DecValue").value());//min_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Max_Gain = atoi(paramnode.attribute("DecValue").value());//max_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_Data[tabidx][modeidx].Min_Gain = atoi(paramnode.attribute("DecValue").value());//min_gain
	}

	//lti
	filter = filter.next_sibling();
	
	config = filter.first_child();//all

	paramnode = config.first_child();
	gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].DLTI_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].PreLPFilter = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter
	
	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].PostLPFilter = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].LTI_Stepness_Filter = atoi(paramnode.attribute("DecValue").value());//st_filter
	
	paramnode = paramnode.next_sibling();
	gPeakLTI->m_LTI_Filter_Para[tabidx].DeOvershot_Sel = atoi(paramnode.attribute("DecValue").value());//deovsht_sel

	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();//weak medium strong
		
		paramnode = config.first_child();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].xp0 = atoi(paramnode.attribute("DecValue").value());//xp0

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].xp1 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].xp2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].xp3 = atoi(paramnode.attribute("DecValue").value());//xp3

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].yp0 = atoi(paramnode.attribute("DecValue").value());//yp0
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].yp1 = atoi(paramnode.attribute("DecValue").value());
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].yp2 = atoi(paramnode.attribute("DecValue").value());//yp2

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].mp1 = atoi(paramnode.attribute("DecValue").value());//mp1
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].mp2 = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_BP_Gain = atoi(paramnode.attribute("DecValue").value());//bp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_EP_Gain = atoi(paramnode.attribute("DecValue").value());//ep_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].LTI_HP_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].H_Lti_Negative_Gain = atoi(paramnode.attribute("DecValue").value());//neg_gain

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_Coring = atoi(paramnode.attribute("DecValue").value());//dlti_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_Threshold = atoi(paramnode.attribute("DecValue").value());//dlti_threshold

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].Max_Clip = atoi(paramnode.attribute("DecValue").value());//max_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].Min_Clip = atoi(paramnode.attribute("DecValue").value());//min_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].Max_Gain = atoi(paramnode.attribute("DecValue").value());//max_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].Min_Gain = atoi(paramnode.attribute("DecValue").value());//min_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTI->m_LTI_Data[tabidx][modeidx].DLTI_H_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap
	}
}