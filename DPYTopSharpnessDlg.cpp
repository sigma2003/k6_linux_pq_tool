/*
*SPDX-FileContributor:  DPY TOP sharpness implementation
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "DPYTopSharpnessDlg.h"
#include "SharpnessLib.h"
#include "PreDCTI.h"
#include "PostDCTI.h"
#include "PreDLTI.h"
#include "PostDLTI.h"
#include "Post2DSharpness.h"
#include "PEAK_LTI.h"
#include "PEAK_LTI_CB.h"
#include "PEAK_LTI_CR.h"
#include "ProgressDlg.h"
#include "DSSharpnessDlg.h"
#include "SharpnessDlg.h"
#include "SLRSharpnessDlg.h"
#include "PeakingDlg.h"
#include "HSharpnessDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CDSSharpnessDlg *g_pDSSharpness;
extern CSharpnessDlg *g_pSharpness;
extern CSLRSharpnessDlg *g_pSLRSharpness;
extern CPeakingDlg *g_pPeaking;
extern CHSharpnessDlg *g_pHSharpness;
extern PREDCTI *gPreDCTI;
extern PREDLTI *gPreDLTI;
extern POSTDCTI *gPostDCTI;
extern POSTDLTI *gPostDLTI;
extern POST2DSHARPNESS *gPost2DSharp;
extern PEAK_LTI *gPeakLTI;
extern PEAK_LTI_CB *gPeakLTICb;
extern PEAK_LTI_CR *gPeakLTICr;

CDPYTopSharpnessDlg *gDpyTop;

extern int nSharpness_Strength;
extern CFrmConnect *g_CFrmConnect;

#define source_index_should_be_modify 0

CDPYTopSharpnessDlg::CDPYTopSharpnessDlg(CWnd* pParent /*=NULL*/)
: CDialog(CDPYTopSharpnessDlg::IDD, pParent)
{
	int xDist, yDist;

	gDpyTop = (CDPYTopSharpnessDlg *)this;
	InitialMapSrcIndex(m_Peaking_DLTI_Src_to_Table_Map_array);
	InitialMapSrcIndex(m_Peaking_DLTI_CB_Src_to_Table_Map_array);
	InitialMapSrcIndex(m_Peaking_DLTI_CR_Src_to_Table_Map_array);
	m_Peaking_DLTI_Bind_Source_Index = MAP_SRC_DTV_SD;
	m_Peaking_DLTI_Table_Index = m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index];

	m_PeakIngLTISync = FALSE;
	colorref[0] = RGB(120,120,255);
	colorref[1] = RGB(255,0,0);
	colorref[2] = RGB(0,255,0);

	m_DpyTopReg.para.LTI_en = FALSE;
	m_DpyTopReg.para.Peaking_en = FALSE;
	m_DpyTopReg.ltiPara.PreLPFilter = FALSE;
	m_DpyTopReg.ltiPara.PostLPFilter = FALSE;
	m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter = FALSE;
	m_DpyTopReg.peakingPara.PreLPFilter = FALSE;
	m_DpyTopReg.peakingPara.PostLPFilter = FALSE;
	m_DpyTopReg.ltiPara.DLTI_EP_Tap = EP_11_TAP;
	m_DpyTopReg.ltiPara.DLTI_BP_Tap = BP_7_TAP;
	m_DpyTopReg.ltiPara.DLTI_HP_Tap = HP_3_TAP;
	m_DpyTopReg.peakingPara.Peaking_BP_Tap = BP_7_TAP;
	m_DpyTopReg.peakingPara.Peaking_EP_Tap = EP_11_TAP;
	m_DpyTopReg.peakingPara.Peaking_HP_Tap = HP_3_TAP;
	m_PEAKLTI_SrcIdxSel = 0;

	m_DpyTopReg.peakingData.xp0= 25;
	m_DpyTopReg.peakingData.xp1 = 50;
	m_DpyTopReg.peakingData.xp2 = 75;
	m_DpyTopReg.peakingData.xp3 = 100;
	m_DpyTopReg.peakingData.yp0 = 25;
	m_DpyTopReg.peakingData.yp1 = 50;
	m_DpyTopReg.peakingData.yp2 = 40;
	xDist = m_DpyTopReg.peakingData.xp1 - m_DpyTopReg.peakingData.xp0;
	yDist = m_DpyTopReg.peakingData.yp1 - m_DpyTopReg.peakingData.yp0;
	m_DpyTopReg.peakingData.mp1 = ComputeSlope(xDist << 2, yDist << 6);
	xDist = m_DpyTopReg.peakingData.xp3 - m_DpyTopReg.peakingData.xp2;
	yDist = m_DpyTopReg.peakingData.yp1 - m_DpyTopReg.peakingData.yp2;
	m_DpyTopReg.peakingData.mp2 = ComputeSlope(xDist << 2, yDist << 6);
	m_DpyTopReg.peakingData.H_Peaking_EP_Gain = 0;
	m_DpyTopReg.peakingData.H_Peaking_BP_Gain = 0;
	m_DpyTopReg.peakingData.H_Peaking_HP_Gain = 0;
	m_DpyTopReg.peakingData.H_Peaking_Negative_Gain = 0;
	m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain = 0;
	m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain = 0;
	m_DpyTopReg.ltiData.LTI_HP_Gain = 0;
	m_DpyTopReg.ltiData.LTI_BP_Gain = 0;
	m_DpyTopReg.ltiData.LTI_EP_Gain = 0;
	m_DpyTopReg.ltiData.H_Lti_Negative_Gain = 7;
	m_DpyTopReg.ltiData.DLTI_Coring = 0;
	m_DpyTopReg.ltiData.DLTI_Threshold = 0;
	m_DpyTopReg.peakingData.H_Peaking_Coring = 0;
	m_DpyTopReg.peakingData.Peaking_Post_Coring = 0;
	m_DpyTopReg.peakingData.V_Peaking_Coring = 0;
	m_DpyTopReg.peakingData.Peaking_Threshold = 0;
	m_DpyTopReg.peakingData.Max_Clip = 0;
	m_DpyTopReg.peakingData.Max_Gain = 0;
	m_DpyTopReg.peakingData.Min_Clip = 0;
	m_DpyTopReg.peakingData.Min_Gain = 0;
	m_DpyTopReg.ltiData.Max_Clip = 0;
	m_DpyTopReg.ltiData.Min_Clip = 0;
	m_DpyTopReg.ltiData.Min_Gain = 0;
	m_DpyTopReg.ltiData.Max_Gain = 0;
	m_PeakIngLTISync = FALSE;
	m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain = 0;
	m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain = 0;
	m_DpyTopReg.peakingData.HP_2D_Coring = 0;
	m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain = 0;
	m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain = 0;
	m_DpyTopReg.peakingData.Peaking_H_Residual = 0;
	m_DpyTopReg.peakingData.Peaking_V_Residual = 0;
	m_DpyTopReg.peakingData.Peaking_Different_TH = 0;
	m_DpyTopReg.ltiPara.LTI_Stepness_Filter = 0;
	m_DpyTopReg.ltiPara.DeOvershot_Sel = 0;
	m_DpyTopReg.peakingPara.DeOvershot_Sel = 0;
	m_Peaking_DLTI_Table_Index = 0;
	m_Peaking_DLTI_Bind_Source_Index = 0;
	m_DpyTopReg.para.Dpy_sharp_en = 0;

	m_DpyTopReg.ltiData.xp0 = 25;
	m_DpyTopReg.ltiData.xp1 = 50;
	m_DpyTopReg.ltiData.xp2 = 75;
	m_DpyTopReg.ltiData.xp3 = 100;
	m_DpyTopReg.ltiData.yp0 = 25;
	m_DpyTopReg.ltiData.yp1 = 50;
	m_DpyTopReg.ltiData.yp2 = 40;
	xDist = m_DpyTopReg.ltiData.xp1 - m_DpyTopReg.ltiData.xp0;
	yDist = m_DpyTopReg.ltiData.yp1 - m_DpyTopReg.ltiData.yp0;
	m_DpyTopReg.ltiData.mp1 = ComputeSlope(xDist << 2, yDist << 6);
	xDist = m_DpyTopReg.ltiData.xp3 - m_DpyTopReg.ltiData.xp2;
	yDist = m_DpyTopReg.ltiData.yp1 - m_DpyTopReg.ltiData.yp2;
	m_DpyTopReg.ltiData.mp2 = ComputeSlope(xDist << 2, yDist << 6);
	m_DpyTopReg.ltiData.DLTI_H_Residual = 0;
	m_DpyTopYReg.para = m_DpyTopCBReg.para = m_DpyTopCRReg.para = m_DpyTopReg.para;
	m_DpyTopYReg.peakingPara = m_DpyTopCBReg.peakingPara = m_DpyTopCRReg.peakingPara = m_DpyTopReg.peakingPara;
	m_DpyTopYReg.peakingData = m_DpyTopCBReg.peakingData = m_DpyTopCRReg.peakingData = m_DpyTopReg.peakingData;
	m_DpyTopYReg.ltiPara = m_DpyTopCBReg.ltiPara = m_DpyTopCRReg.ltiPara = m_DpyTopReg.ltiPara;
	m_DpyTopYReg.ltiData = m_DpyTopCBReg.ltiData = m_DpyTopCRReg.ltiData = m_DpyTopReg.ltiData;

	m_Peaking_LTI_Strength = STRENGTH_50_PERCENT;
	m_Peaking_Type = 0;
	//}}AFX_DATA_INIT

	//initial value
	m_PEAKLTI_SrcIdxSel = 0;
	nSharpness_Strength=m_Peaking_LTI_Strength;
	InitTableVar();
	//Set_TableVar_to_LocalVar();
}


void CDPYTopSharpnessDlg::DoDataExchange(CDataExchange* pDX)
{

	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_CHECK_DPY_SHARPNESS_EN, m_DpyTopReg.para.Dpy_sharp_en);
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_LTI_EN, m_DpyTopReg.para.LTI_en);
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_PEAKING_EN, m_DpyTopReg.para.Peaking_en);
	DDX_Check(pDX, IDC_DLTI_LP_FILTER_PRE, m_DpyTopReg.ltiPara.PreLPFilter);
	DDX_Check(pDX, IDC_DLTI_LP_FILTER_POST, m_DpyTopReg.ltiPara.PostLPFilter);
	DDX_Check(pDX, IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER, m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter);
	DDX_Check(pDX, IDC_PEAKING_LP_FILTER_PRE, m_DpyTopReg.peakingPara.PreLPFilter);
	DDX_Check(pDX, IDC_PEAKING_LP_FILTER_POST, m_DpyTopReg.peakingPara.PostLPFilter);
	DDX_Radio(pDX, IDC_RADIO_DLTI_EP_TAP, m_DpyTopReg.ltiPara.DLTI_EP_Tap);
	DDX_Radio(pDX, IDC_RADIO_DLTI_BP_TAP, m_DpyTopReg.ltiPara.DLTI_BP_Tap);
	DDX_Radio(pDX, IDC_RADIO_DLTI_HP_TAP, m_DpyTopReg.ltiPara.DLTI_HP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_BP_TAP, m_DpyTopReg.peakingPara.Peaking_BP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_EP_TAP, m_DpyTopReg.peakingPara.Peaking_EP_Tap);
	DDX_Radio(pDX, IDC_RADIO_PEAKING_HP_TAP, m_DpyTopReg.peakingPara.Peaking_HP_Tap);
	DDX_Text(pDX, IDC_EDIT_PEAKING_EP_GAIN, m_DpyTopReg.peakingData.H_Peaking_EP_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.H_Peaking_EP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_BP_GAIN, m_DpyTopReg.peakingData.H_Peaking_BP_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.H_Peaking_BP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_HP_GAIN, m_DpyTopReg.peakingData.H_Peaking_HP_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.H_Peaking_HP_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_DpyTopReg.peakingData.H_Peaking_Negative_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.H_Peaking_Negative_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_LTI_NEGATIVE_GAIN, m_DpyTopReg.ltiData.H_Lti_Negative_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.H_Lti_Negative_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_DLTI_HP_GAIN, m_DpyTopReg.ltiData.LTI_HP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_BP_GAIN, m_DpyTopReg.ltiData.LTI_BP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_EP_GAIN, m_DpyTopReg.ltiData.LTI_EP_Gain);
	DDX_Text(pDX, IDC_EDIT_DLTI_CORING, m_DpyTopReg.ltiData.DLTI_Coring);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.DLTI_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_THRESHOLD, m_DpyTopReg.ltiData.DLTI_Threshold);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.DLTI_Threshold, 0, 127);
	DDX_Text(pDX, IDC_EDIT_H_PEAKING_CORING, m_DpyTopReg.peakingData.H_Peaking_Coring);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.H_Peaking_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_POST_CORING, m_DpyTopReg.peakingData.Peaking_Post_Coring);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Peaking_Post_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_V_PEAKING_CORING, m_DpyTopReg.peakingData.V_Peaking_Coring);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.V_Peaking_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_THRESHOLD, m_DpyTopReg.peakingData.Peaking_Threshold);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Peaking_Threshold, 0, 127);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_CLIP, m_DpyTopReg.peakingData.Max_Clip);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Max_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_GAIN, m_DpyTopReg.peakingData.Max_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Max_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_CLIP, m_DpyTopReg.peakingData.Min_Clip);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Min_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_GAIN, m_DpyTopReg.peakingData.Min_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.Min_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_DLTI_MAX_CLIP, m_DpyTopReg.ltiData.Max_Clip);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.Max_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_MIN_CLIP, m_DpyTopReg.ltiData.Min_Clip);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.Min_Clip, 0, 255);
	DDX_Text(pDX, IDC_EDIT_DLTI_MIN_GAIN, m_DpyTopReg.ltiData.Min_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.Min_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_DLTI_MAX_GAIN, m_DpyTopReg.ltiData.Max_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.ltiData.Max_Gain, 0, 7);
	DDX_Check(pDX, IDC_CHECK_PEAKING_LTI_SYNC, m_PeakIngLTISync);
	DDX_Text(pDX, IDC_EDIT_2D_HP_3_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain);
	DDV_MinMaxInt(pDX, m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_HP_5_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_CORING, m_DpyTopReg.peakingData.HP_2D_Coring);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.HP_2D_Coring, 0, 255);
	DDX_Text(pDX, IDC_EDIT_2D_BP_7_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_2D_BP_9_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain, 0, 15);
	DDX_Text(pDX, IDC_EDIT_PEAKING_H_RESIDUAL, m_DpyTopReg.peakingData.Peaking_H_Residual);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.Peaking_H_Residual, 0, 6);
	DDX_Text(pDX, IDC_EDIT_PEAKING_V_RESIDUAL, m_DpyTopReg.peakingData.Peaking_V_Residual);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.Peaking_V_Residual, 0, 3);
	DDX_Text(pDX, IDC_EDIT_PEAKING_DIFFERENT_TH, m_DpyTopReg.peakingData.Peaking_Different_TH);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.peakingData.Peaking_Different_TH, 0, 255);
	DDX_CBIndex(pDX, IDC_PEAKLTI_STEPNESS_FILTER, m_DpyTopReg.ltiPara.LTI_Stepness_Filter);
	DDX_CBIndex(pDX, IDC_PEAKLTI_DLTI_SELECTION, m_DpyTopReg.ltiPara.DeOvershot_Sel);
	DDX_CBIndex(pDX, IDC_PEAKLTI_PEAKING_SELECTION, m_DpyTopReg.peakingPara.DeOvershot_Sel);
	DDX_CBIndex(pDX, IDC_COMBO_PEAK_LTI_TABLE_INDEX, m_Peaking_DLTI_Table_Index);
	DDX_CBIndex(pDX, IDC_COMBO_DPY_TOP_BIND_SRCSEL, m_Peaking_DLTI_Bind_Source_Index);
	DDX_Text(pDX, IDC_EDIT_DLTI_H_RESIDUAL, m_DpyTopReg.ltiData.DLTI_H_Residual);
	DDV_MinMaxUInt(pDX, m_DpyTopReg.ltiData.DLTI_H_Residual, 0, 3);
	DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_STRENGTH, m_Peaking_LTI_Strength);
	DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_TYPE, m_Peaking_Type);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDPYTopSharpnessDlg, CDialog)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_HP_GAIN, OnDeltaposSpinPeakingLTI)
	ON_BN_CLICKED(IDC_BUTTON_DPY_BIND_INDEX, OnSetBindSourceIndex)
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
	ON_BN_CLICKED(IDC_BUTTON_DPY_TOP_IMPORT, &CDPYTopSharpnessDlg::OnBTNDPYTOPImportValue)
	ON_BN_CLICKED(IDC_BUTTON_DPY_TOP_EXPORT, &CDPYTopSharpnessDlg::OnBTNDPYTOPExportValue)
END_MESSAGE_MAP()


void CDPYTopSharpnessDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CDialog::OnLButtonDblClk(nFlags, point);
}

BOOL CDPYTopSharpnessDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	int nIDC;

	m_bMouseDown_Peak = false;
	m_bMouseDown_LTI = false;

	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_DPY_TOP_BIND_SRCSEL);
	CComboBox *pComboTableIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAK_LTI_TABLE_INDEX);

	InitialComboMapSrcIndex(pComboTableIndex, m_Peaking_DLTI_Src_to_Table_Map_array, FALSE);
	pComboTableIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
	InitialComboMapSrc(pCombo, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
	pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
	SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);

	GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING)->GetWindowRect(&m_rect_Peaking);
	this->ScreenToClient(&m_rect_Peaking);
	GetDlgItem(IDC_FRAME_PEAK_LTI_LTI)->GetWindowRect(&m_rect_LTI);
	this->ScreenToClient(&m_rect_LTI);
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_STRENGTH))->SetCurSel(m_Peaking_LTI_Strength);
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_TYPE))->AddString(_T("Y"));
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_TYPE))->AddString(_T("CB"));
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_TYPE))->AddString(_T("CR"));
	((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_DLTI_TYPE))->SetCurSel(m_Peaking_Type);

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

BOOL CDPYTopSharpnessDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_PEAK_LTI_TABLE_INDEX);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_PEAK_LTI_TABLE_INDEX)
		{
			/*int nSel = pComboSrcIndex->GetCurSel();
			if (m_PEAKLTI_SrcIdxSel == nSel) break;
			Set_LocalVar_to_TableVar();
			m_PEAKLTI_SrcIdxSel = nSel;
			Set_TableVar_to_LocalVar(TRUE);
			Draw(e_Peaking);
			Draw(e_LTI);
			UpdateUI(0, ID_ALL);*/


			int nSel = pComboSrcIndex->GetCurSel();
			int SrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
			if (m_PEAKLTI_SrcIdxSel == nSel) break;
			Set_TableVar_to_LocalVar(TRUE);
			SetTableVar(m_Peaking_Type, SrcIdx);
			GetViewVar();

			m_PEAKLTI_SrcIdxSel = nSel;
			UpdateMap();
			SetViewVar();
			Set_TableVar_to_LocalVar(FALSE);
			Draw(e_Peaking);
			Draw(e_LTI);
			UpdateUI(0, ID_ALL);
		}
		else if (nCtrlID == IDC_COMBO_DPY_TOP_BIND_SRCSEL)
		{
			m_Peaking_DLTI_Bind_Source_Index = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			switch (m_Peaking_Type)
			{
			case 0:
				SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
				break;
			case 1:
				SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_CB_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
				break;
			case 2:
				SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_CR_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
				break;
			default:
				break;
			}
		}
		else if (nCtrlID == IDC_PEAKLTI_STEPNESS_FILTER)
		{
			m_DpyTopReg.ltiPara.LTI_Stepness_Filter = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			Set_LocalVar_to_TableVar();
		}
		else if(nCtrlID == IDC_PEAKLTI_PEAKING_SELECTION)
		{
			m_DpyTopReg.peakingPara.DeOvershot_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			Set_LocalVar_to_TableVar();
		}
		else if(nCtrlID == IDC_PEAKLTI_DLTI_SELECTION)
		{
			m_DpyTopReg.ltiPara.DeOvershot_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			Set_LocalVar_to_TableVar();
		}
		else if (nCtrlID == IDC_COMBO_PEAKING_DLTI_STRENGTH)
		{
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			if (nSharpness_Strength == nSel) break;
			Set_LocalVar_to_TableVar();
			nSharpness_Strength = nSel;
			m_Peaking_LTI_Strength = nSel;
			Set_TableVar_to_LocalVar(TRUE);
			Draw(e_Peaking);
			Draw(e_LTI);	
			UpdateUI(0, ID_ALL);
			nCtrlID = IDC_CHECK_PEAKING_LTI_SYNC; //for update whole hw setting
		}
		else if (nCtrlID == IDC_COMBO_PEAKING_DLTI_TYPE) {
			int nSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			int SrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
			if (m_Peaking_Type == nSel)break;
			Set_TableVar_to_LocalVar(TRUE);
			SetTableVar(m_Peaking_Type, SrcIdx);
			GetViewVar();

			m_Peaking_Type = nSel;
			//GetTableVar(m_Peaking_Type, SrcIdx);
			UpdateMap();
			SetViewVar();
			Set_TableVar_to_LocalVar(FALSE);
			Draw(e_Peaking);
			Draw(e_LTI);
			UpdateUI(0, ID_ALL);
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
			m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_PEAKING_LTI_SYNC)
		{
			m_PeakIngLTISync = ((CButton*)GetDlgItem(IDC_CHECK_PEAKING_LTI_SYNC))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_DPY_SHARPNESS_EN)
		{
			m_DpyTopReg.para.Dpy_sharp_en = ((CButton*)GetDlgItem(IDC_CHECK_DPY_SHARPNESS_EN))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_PEAKLTI_PEAKING_EN)
		{
			m_DpyTopReg.para.Peaking_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->GetCheck() ? TRUE : FALSE;
		}
		else if (nCtrlID == IDC_CHECK_PEAKLTI_LTI_EN)
		{
			m_DpyTopReg.para.LTI_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->GetCheck() ? TRUE : FALSE;
		}
		else if(nCtrlID == IDC_PEAKING_LP_FILTER_PRE)
		{
			m_DpyTopReg.peakingPara.PreLPFilter = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
		}
		else if(nCtrlID == IDC_PEAKING_LP_FILTER_POST)
		{
			m_DpyTopReg.peakingPara.PostLPFilter = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
		}
		else if(nCtrlID == IDC_DLTI_LP_FILTER_PRE)
		{
			m_DpyTopReg.ltiPara.PreLPFilter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
		}
		else if(nCtrlID == IDC_DLTI_LP_FILTER_POST)
		{
			m_DpyTopReg.ltiPara.PostLPFilter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
		}
		else if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP || nCtrlID == IDC_RADIO_PEAKING_HP_5_TAP )
		{
			if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP)
			{
				m_DpyTopReg.peakingPara.Peaking_HP_Tap = HP_3_TAP;
			}
			else
			{
				m_DpyTopReg.peakingPara.Peaking_HP_Tap = HP_5_TAP;
			}
		}
		else if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP || nCtrlID == IDC_RADIO_PEAKING_BP_9_TAP)
		{
			if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP)
			{
				m_DpyTopReg.peakingPara.Peaking_BP_Tap = BP_7_TAP;
			}
			else
			{
				m_DpyTopReg.peakingPara.Peaking_BP_Tap = BP_9_TAP;
			}
		}
		else if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP || nCtrlID == IDC_RADIO_PEAKING_EP_13_TAP)
		{
			if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP)
			{
				m_DpyTopReg.peakingPara.Peaking_EP_Tap = EP_11_TAP;
			}
			else
			{
				m_DpyTopReg.peakingPara.Peaking_EP_Tap = EP_13_TAP;
			}
		}
		else if(nCtrlID == IDC_RADIO_DLTI_HP_TAP || nCtrlID == IDC_RADIO_DLTI_HP_5_TAP)
		{
			if(nCtrlID == IDC_RADIO_DLTI_HP_TAP)
			{
				m_DpyTopReg.ltiPara.DLTI_HP_Tap = HP_3_TAP;
			}
			else
			{
				m_DpyTopReg.ltiPara.DLTI_HP_Tap = HP_5_TAP;
			}
		}
		else if(nCtrlID == IDC_RADIO_DLTI_BP_TAP || nCtrlID == IDC_RADIO_DLTI_BP_9_TAP)
		{
			if(nCtrlID == IDC_RADIO_DLTI_BP_TAP)
			{
				m_DpyTopReg.ltiPara.DLTI_BP_Tap = BP_7_TAP;
			}
			else
			{
				m_DpyTopReg.ltiPara.DLTI_BP_Tap = BP_9_TAP;
			}
		}
		else if(nCtrlID == IDC_RADIO_DLTI_EP_TAP || nCtrlID == IDC_RADIO_DLTI_EP_13_TAP)
		{
			if(nCtrlID == IDC_RADIO_DLTI_EP_TAP)
			{
				m_DpyTopReg.ltiPara.DLTI_EP_Tap = EP_11_TAP;
			}
			else
			{
				m_DpyTopReg.ltiPara.DLTI_EP_Tap = EP_13_TAP;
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
			switch (m_Peaking_Type)
			{
			case 0:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
				break;
			case 1:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_CB_Src_to_Table_Map_array, TRUE);
				break;
			case 2:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_CR_Src_to_Table_Map_array, TRUE);
				break;
			default:
				break;
			}
			pComboSrcIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
			AutoSetComboWidth(pComboSrcIndex, this);
		}
		break;
	case CBN_CLOSEUP:
		if (nCtrlID == IDC_COMBO_PEAK_LTI_TABLE_INDEX)
		{
			int nIndex = pComboSrcIndex->GetCurSel();
			switch (m_Peaking_Type)
			{
			case 0:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_Src_to_Table_Map_array, FALSE);
				break;
			case 1:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_CB_Src_to_Table_Map_array, FALSE);
				break;
			case 2:
				InitialComboMapSrcIndex(pComboSrcIndex, m_Peaking_DLTI_CR_Src_to_Table_Map_array, FALSE);
				break;
			default:
				break;
			}
			pComboSrcIndex->SetCurSel(nIndex);
		}
		break;	
	case EN_CHANGE:

		//if (m_PeakIngLTISync) 
		{
			//SetValue(nCtrlID, NULL);
		}
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}


void CDPYTopSharpnessDlg::DrawFG(CMemDCEx &MemDC,BOOL index)
{
	int i,j;
	int x[4],y[4];
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;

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
					MemDC.DrawValueColorLine(0, PeakingY[j][i], PeakingX[j][i], PeakingY[j][i], PS_DOT, 1, colorref[j]);//绢絬-c_gain_0	
					break;
				case 1:
					break;	
				case 2:
					break;
				case 3:
					MemDC.DrawValueColorLine(PeakingX[j][i],PeakingY[j][i], 255, PeakingY[j][i], PS_DOT, 1, colorref[j]);//绢絬-c_gain_2 (x3,y3)-(255,y3)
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
					MemDC.DrawValueColorLine(0, LtiY[j][i], LtiX[j][i], LtiY[j][i], PS_DOT, 1, colorref[j]);//绢絬-c_gain_0	
					break;
				case 1:
					break;	
				case 2:
					break;
				case 3:
					MemDC.DrawValueColorLine(LtiX[j][i],LtiY[j][i], 255, LtiY[j][i], PS_DOT, 1, colorref[j]);//绢絬-c_gain_2 (x3,y3)-(255,y3)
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
		MemDC.DrawValueColorLine(x[i], 0, x[i], y[i], PS_DOT, 1, RGB(96,96,96));//a?Gge?uc_th0	(x0,0)-(x0,y0)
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

void CDPYTopSharpnessDlg::DrawBG(CMemDCEx &MemDC)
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


void CDPYTopSharpnessDlg::Draw(BOOL index) 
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

void CDPYTopSharpnessDlg::OnDestroy() {
	int SrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
	Set_TableVar_to_LocalVar(TRUE);
	SetTableVar(m_Peaking_Type, SrcIdx);
}

void CDPYTopSharpnessDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	//UpdateUI(0, ID_ALL);
	Data_SetDlgItemToValue(0, true);
	Draw(e_Peaking);
	Draw(e_LTI);

}

BOOL CDPYTopSharpnessDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		Data_SetDlgItemToValue(::GetDlgCtrlID(pMsg->hwnd), TRUE);
		return true;
	}	
	return CDialog::PreTranslateMessage(pMsg);
}

void CDPYTopSharpnessDlg::SelectPt(CPoint point)
{
	CCalcDCValue calcDC_PEAKING(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
	CCalcDCValue calcDC_LTI(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
	calcDC_PEAKING.SetCoord(-20, -20, 280, 280);
	calcDC_LTI.SetCoord(-20, -20, 280, 280);

	DPOINT dpointPeaking = calcDC_PEAKING.PointToValue(point, TRUE);
	DPOINT dpointLti = calcDC_LTI.PointToValue(point, TRUE);
	int dTolerance = 10;
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;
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

void CDPYTopSharpnessDlg::MovePoint(CPoint point)
{
	CCalcDCValue Peaking_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
	Peaking_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT Peaking_dpoint = Peaking_calcDC.PointToValue(point, TRUE);
	CCalcDCValue Lti_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
	Lti_calcDC.SetCoord(-20, -20, 280, 280);
	DPOINT Lti_dpoint = Lti_calcDC.PointToValue(point, TRUE);
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;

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
		Set_TableVar_to_LocalVar(TRUE);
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
		Set_TableVar_to_LocalVar(TRUE);
		Draw(e_LTI);
	}

}


void CDPYTopSharpnessDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
		MovePoint(point);	
	CDialog::OnMouseMove(nFlags, point);
}

void CDPYTopSharpnessDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
		SelectPt(point);

	CDialog::OnLButtonDown(nFlags, point);
}

void CDPYTopSharpnessDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if(m_bMouseDown_Peak || m_bMouseDown_LTI){
		if (g_CFrmConnect->m_bTvConnect & m_PeakIngLTISync) 
		{
			SetValue(IDC_FRAME_PEAK_LTI_PEAKING, NULL);
		}
	}
	m_bMouseDown_Peak = FALSE;
	m_bMouseDown_LTI = FALSE;

	CDialog::OnLButtonUp(nFlags, point);
}


void CDPYTopSharpnessDlg::Set_TableVar_to_LocalVar(BOOL setView)
{
	int iType = gDpyTop->m_Peaking_Type;
	int SrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;
	int xDist, yDist;
	if (setView) {
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp0 = PeakingX[iStrength][0];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp1 = PeakingX[iStrength][1];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp2 = PeakingX[iStrength][2];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp3 = PeakingX[iStrength][3];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp0 = PeakingY[iStrength][0];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1 = PeakingY[iStrength][1];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1 = PeakingY[iStrength][2];
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp2 = PeakingY[iStrength][3];
		xDist = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp1 - gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp0;
		yDist = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1 - gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp0;
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].mp1 = ComputeSlope(xDist << 2, yDist << 6);
		xDist = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp3 - gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp2;
		yDist = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1 - gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp2;
		gDpyTop->m_Peaking_Data[SrcIdx][iStrength].mp2 = ComputeSlope(xDist << 2, yDist << 6);

		gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp0 = LtiX[iStrength][0];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp1 = LtiX[iStrength][1];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp2 = LtiX[iStrength][2];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp3 = LtiX[iStrength][3];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp0 = LtiY[iStrength][0];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1 = LtiY[iStrength][1];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1 = LtiY[iStrength][2];
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp2 = LtiY[iStrength][3];
		xDist = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp1 - gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp0;
		yDist = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1 - gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp0;
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].mp1 = ComputeSlope(xDist << 2, yDist << 6);
		xDist = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp3 - gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp2;
		yDist = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1 - gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp2;
		gDpyTop->m_LTI_Data[SrcIdx][iStrength].mp2 = ComputeSlope(xDist << 2, yDist << 6);
		SetTableVar(iType, SrcIdx);
	}
	else
	{
		GetTableVar(iType, SrcIdx);
		PeakingX[iStrength][0] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp0;
		PeakingX[iStrength][1] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp1;
		PeakingX[iStrength][2] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp2;
		PeakingX[iStrength][3] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp3;
		PeakingY[iStrength][0] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp0;
		PeakingY[iStrength][1] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1;
		PeakingY[iStrength][2] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1;
		PeakingY[iStrength][3] = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp2;

		LtiX[iStrength][0] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp0;
		LtiX[iStrength][1] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp1;
		LtiX[iStrength][2] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp2;
		LtiX[iStrength][3] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp3;
		LtiY[iStrength][0] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp0;
		LtiY[iStrength][1] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1;
		LtiY[iStrength][2] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1;
		LtiY[iStrength][3] = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp2;
	}
	m_DpyTopReg.para.Dpy_sharp_en = gDpyTop->m_Peaking_Lti_Para[SrcIdx].Dpy_sharp_en;

	m_DpyTopReg.peakingData.xp0 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp0;
	m_DpyTopReg.peakingData.xp1 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp1;
	m_DpyTopReg.peakingData.xp2 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp2;
	m_DpyTopReg.peakingData.xp3 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].xp3;
	m_DpyTopReg.peakingData.yp0 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp0;
	m_DpyTopReg.peakingData.yp1 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp1;
	m_DpyTopReg.peakingData.yp2 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].yp2;
	m_DpyTopReg.peakingData.mp1 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].mp1;
	m_DpyTopReg.peakingData.mp2 = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].mp2;

	m_DpyTopReg.ltiData.xp0 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp0;
	m_DpyTopReg.ltiData.xp1 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp1;
	m_DpyTopReg.ltiData.xp2 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp2;
	m_DpyTopReg.ltiData.xp3 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].xp3;
	m_DpyTopReg.ltiData.yp0 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp0;
	m_DpyTopReg.ltiData.yp1 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp1;
	m_DpyTopReg.ltiData.yp2 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].yp2;
	m_DpyTopReg.ltiData.mp1 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].mp1;
	m_DpyTopReg.ltiData.mp2 = gDpyTop->m_LTI_Data[SrcIdx][iStrength].mp2;

	//Peaking
	gDpyTop->m_DpyTopReg.para.Peaking_en = gDpyTop->m_Peaking_Lti_Para[SrcIdx].Peaking_en;
	gDpyTop->m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter = gDpyTop->m_Peaking_Filter_Para[SrcIdx].H_Peaking_Fixed_Filter;
	gDpyTop->m_DpyTopReg.peakingData.H_Peaking_HP_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_HP_Gain;
	gDpyTop->m_DpyTopReg.peakingData.H_Peaking_BP_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_BP_Gain;
	gDpyTop->m_DpyTopReg.peakingData.H_Peaking_EP_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_EP_Gain;
	gDpyTop->m_DpyTopReg.peakingData.H_Peaking_Negative_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_Negative_Gain;

	gDpyTop->m_DpyTopReg.peakingPara.Peaking_HP_Tap = gDpyTop->m_Peaking_Filter_Para[SrcIdx].Peaking_HP_Tap;
	gDpyTop->m_DpyTopReg.peakingPara.Peaking_BP_Tap = gDpyTop->m_Peaking_Filter_Para[SrcIdx].Peaking_BP_Tap;
	gDpyTop->m_DpyTopReg.peakingPara.Peaking_EP_Tap = gDpyTop->m_Peaking_Filter_Para[SrcIdx].Peaking_EP_Tap;

	gDpyTop->m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_BP_3_tap_Gain;
	gDpyTop->m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_BP_5_tap_Gain;

	gDpyTop->m_DpyTopReg.peakingPara.PreLPFilter = gDpyTop->m_Peaking_Filter_Para[SrcIdx].PreLPFilter;
	gDpyTop->m_DpyTopReg.peakingPara.PostLPFilter = gDpyTop->m_Peaking_Filter_Para[SrcIdx].PostLPFilter;

	gDpyTop->m_DpyTopReg.peakingData.H_Peaking_Coring = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].H_Peaking_Coring;
	gDpyTop->m_DpyTopReg.peakingData.Peaking_Post_Coring = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Peaking_Post_Coring;
	gDpyTop->m_DpyTopReg.peakingData.V_Peaking_Coring = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].V_Peaking_Coring;
	gDpyTop->m_DpyTopReg.peakingData.Peaking_Threshold = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Peaking_Threshold;
	gDpyTop->m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].HP_2D_3_Tap_Gain;
	gDpyTop->m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].HP_2D_5_Tap_Gain;
	gDpyTop->m_DpyTopReg.peakingData.HP_2D_Coring = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].HP_2D_Coring;
	gDpyTop->m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].BP_2D_7_Tap_Gain;
	gDpyTop->m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].BP_2D_9_Tap_Gain;


	//DLTI
	gDpyTop->m_DpyTopReg.para.LTI_en = gDpyTop->m_Peaking_Lti_Para[SrcIdx].LTI_en;
	gDpyTop->m_DpyTopReg.ltiData.LTI_HP_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].LTI_HP_Gain;
	gDpyTop->m_DpyTopReg.ltiData.LTI_BP_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].LTI_BP_Gain;
	gDpyTop->m_DpyTopReg.ltiData.LTI_EP_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].LTI_EP_Gain;
	gDpyTop->m_DpyTopReg.ltiData.H_Lti_Negative_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].H_Lti_Negative_Gain;

	gDpyTop->m_DpyTopReg.ltiPara.DLTI_HP_Tap = gDpyTop->m_LTI_Filter_Para[SrcIdx].DLTI_HP_Tap;
	gDpyTop->m_DpyTopReg.ltiPara.DLTI_BP_Tap = gDpyTop->m_LTI_Filter_Para[SrcIdx].DLTI_BP_Tap;
	gDpyTop->m_DpyTopReg.ltiPara.DLTI_EP_Tap = gDpyTop->m_LTI_Filter_Para[SrcIdx].DLTI_EP_Tap;

	gDpyTop->m_DpyTopReg.ltiPara.PreLPFilter = gDpyTop->m_LTI_Filter_Para[SrcIdx].PreLPFilter;
	gDpyTop->m_DpyTopReg.ltiPara.PostLPFilter = gDpyTop->m_LTI_Filter_Para[SrcIdx].PostLPFilter;

	gDpyTop->m_DpyTopReg.ltiPara.LTI_Stepness_Filter = gDpyTop->m_LTI_Filter_Para[SrcIdx].LTI_Stepness_Filter;
	gDpyTop->m_DpyTopReg.ltiData.DLTI_Coring = gDpyTop->m_LTI_Data[SrcIdx][iStrength].DLTI_Coring;
	gDpyTop->m_DpyTopReg.ltiData.DLTI_Threshold = gDpyTop->m_LTI_Data[SrcIdx][iStrength].DLTI_Threshold;

	gDpyTop->m_DpyTopReg.peakingPara.DeOvershot_Sel = gDpyTop->m_Peaking_Filter_Para[SrcIdx].DeOvershot_Sel;
	gDpyTop->m_DpyTopReg.ltiPara.DeOvershot_Sel = gDpyTop->m_LTI_Filter_Para[SrcIdx].DeOvershot_Sel;

	gDpyTop->m_DpyTopReg.peakingData.Max_Clip = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Max_Clip;
	gDpyTop->m_DpyTopReg.peakingData.Max_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Max_Gain;
	gDpyTop->m_DpyTopReg.peakingData.Min_Clip = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Min_Clip;
	gDpyTop->m_DpyTopReg.peakingData.Min_Gain = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Min_Gain;

	gDpyTop->m_DpyTopReg.ltiData.Max_Clip = gDpyTop->m_LTI_Data[SrcIdx][iStrength].Max_Clip;
	gDpyTop->m_DpyTopReg.ltiData.Max_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].Max_Gain;
	gDpyTop->m_DpyTopReg.ltiData.Min_Clip = gDpyTop->m_LTI_Data[SrcIdx][iStrength].Min_Clip;
	gDpyTop->m_DpyTopReg.ltiData.Min_Gain = gDpyTop->m_LTI_Data[SrcIdx][iStrength].Min_Gain;

	gDpyTop->m_DpyTopReg.peakingData.Peaking_H_Residual = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Peaking_H_Residual;
	gDpyTop->m_DpyTopReg.peakingData.Peaking_V_Residual = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Peaking_V_Residual;
	gDpyTop->m_DpyTopReg.peakingData.Peaking_Different_TH = gDpyTop->m_Peaking_Data[SrcIdx][iStrength].Peaking_Different_TH;
	gDpyTop->m_DpyTopReg.ltiData.DLTI_H_Residual = gDpyTop->m_LTI_Data[SrcIdx][iStrength].DLTI_H_Residual;

}

void CDPYTopSharpnessDlg::SetViewVar(void) {
	int iType = gDpyTop->m_Peaking_Type;
	if (iType == 0) {
		m_DpyTopReg.para = m_DpyTopYReg.para;
		m_DpyTopReg.peakingPara = m_DpyTopYReg.peakingPara;
		m_DpyTopReg.peakingData = m_DpyTopYReg.peakingData;
		m_DpyTopReg.ltiPara = m_DpyTopYReg.ltiPara;
		m_DpyTopReg.ltiData = m_DpyTopYReg.ltiData;
	}
	else if (iType == 1) {
		m_DpyTopReg.para = m_DpyTopCBReg.para;
		m_DpyTopReg.peakingPara = m_DpyTopCBReg.peakingPara;
		m_DpyTopReg.peakingData = m_DpyTopCBReg.peakingData;
		m_DpyTopReg.ltiPara = m_DpyTopCBReg.ltiPara;
		m_DpyTopReg.ltiData = m_DpyTopCBReg.ltiData;
	}
	else if (iType == 2) {
		m_DpyTopReg.para = m_DpyTopCRReg.para;
		m_DpyTopReg.peakingPara = m_DpyTopCRReg.peakingPara;
		m_DpyTopReg.peakingData = m_DpyTopCRReg.peakingData;
		m_DpyTopReg.ltiPara = m_DpyTopCRReg.ltiPara;
		m_DpyTopReg.ltiData = m_DpyTopCRReg.ltiData;
	}
}

void CDPYTopSharpnessDlg::GetViewVar(void) {
	if (m_Peaking_Type == 0) {
		m_DpyTopYReg.para = m_DpyTopReg.para;
		m_DpyTopYReg.peakingPara = m_DpyTopReg.peakingPara;
		m_DpyTopYReg.peakingData = m_DpyTopReg.peakingData;
		m_DpyTopYReg.ltiPara = m_DpyTopReg.ltiPara;
		m_DpyTopYReg.ltiData = m_DpyTopReg.ltiData;
	}
	else if (m_Peaking_Type == 1) {
		m_DpyTopCBReg.para = m_DpyTopReg.para;
		m_DpyTopCBReg.peakingPara = m_DpyTopReg.peakingPara;
		m_DpyTopCBReg.peakingData = m_DpyTopReg.peakingData;
		m_DpyTopCBReg.ltiPara = m_DpyTopReg.ltiPara;
		m_DpyTopCBReg.ltiData = m_DpyTopReg.ltiData;
	}
	else if (m_Peaking_Type == 2) {
		m_DpyTopCRReg.para = m_DpyTopReg.para;
		m_DpyTopCRReg.peakingPara = m_DpyTopReg.peakingPara;
		m_DpyTopCRReg.peakingData = m_DpyTopReg.peakingData;
		m_DpyTopCRReg.ltiPara = m_DpyTopReg.ltiPara;
		m_DpyTopCRReg.ltiData = m_DpyTopReg.ltiData;
	}
}

void CDPYTopSharpnessDlg::GetVarFromHw(void)
{
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;
	int iSrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
	int iType = gDpyTop->m_Peaking_Type;
	int bRet = 0;
	if (iType == 0) {
		bRet = g_CFrmConnect->m_pfReadTuningModule(E_DPYTOP, BSL_CMD_READ_TUNING_MODULE, &(gDpyTop->m_DpyTopYReg), sizeof(DPYTOP_Y_REG));
	}
	else if (iType == 1) {
		bRet = g_CFrmConnect->m_pfReadTuningModule(E_DPY_SHARPNESS_TOP_CB, BSL_CMD_READ_TUNING_MODULE, &(gDpyTop->m_DpyTopCBReg), sizeof(DPYTOP_CB_REG));
	}
	else if(iType == 2) {
		bRet = g_CFrmConnect->m_pfReadTuningModule(E_DPY_SHARPNESS_TOP_CR, BSL_CMD_READ_TUNING_MODULE, &(gDpyTop->m_DpyTopCRReg), sizeof(DPYTOP_CR_REG));
	}
	else
	{
		AfxMessageBox("Read DPY TOP Type Failed!");
		return;
	}
	if (bRet != sizeof(DPYTOP_REG))
	{
		AfxMessageBox("Read DPY TOP Parameter Failed!");
		return;
	}
	else 
	{
		SetViewVar();
		AfxMessageBox("Read DPY TOP Parameter Successed");
	}	
}

void CDPYTopSharpnessDlg::Set_LocalVar_to_TableVar(void)
{
	int iSrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
	int xDist, Ydist;
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;

	m_Peaking_Lti_Para[iSrcIdx].Dpy_sharp_en = m_DpyTopReg.para.Dpy_sharp_en;

	m_Peaking_Data[iSrcIdx][iStrength].xp0 = m_DpyTopReg.peakingData.xp0;
	m_Peaking_Data[iSrcIdx][iStrength].xp1 = m_DpyTopReg.peakingData.xp1;
	m_Peaking_Data[iSrcIdx][iStrength].xp2 = m_DpyTopReg.peakingData.xp2;
	m_Peaking_Data[iSrcIdx][iStrength].xp3 = m_DpyTopReg.peakingData.xp3;
	m_Peaking_Data[iSrcIdx][iStrength].yp0 = m_DpyTopReg.peakingData.yp0;
	m_Peaking_Data[iSrcIdx][iStrength].yp1 = m_DpyTopReg.peakingData.yp1;
	m_Peaking_Data[iSrcIdx][iStrength].yp2 = m_DpyTopReg.peakingData.yp2;
	m_Peaking_Data[iSrcIdx][iStrength].mp1 = m_DpyTopReg.peakingData.mp1;
	m_Peaking_Data[iSrcIdx][iStrength].mp2 = m_DpyTopReg.peakingData.mp2;

	m_LTI_Data[iSrcIdx][iStrength].xp0 = m_DpyTopReg.ltiData.xp0;
	m_LTI_Data[iSrcIdx][iStrength].xp1 = m_DpyTopReg.ltiData.xp1;
	m_LTI_Data[iSrcIdx][iStrength].xp2 = m_DpyTopReg.ltiData.xp2;
	m_LTI_Data[iSrcIdx][iStrength].xp3 = m_DpyTopReg.ltiData.xp3;
	m_LTI_Data[iSrcIdx][iStrength].yp0 = m_DpyTopReg.ltiData.yp0;
	m_LTI_Data[iSrcIdx][iStrength].yp1 = m_DpyTopReg.ltiData.yp1;
	m_LTI_Data[iSrcIdx][iStrength].yp2 = m_DpyTopReg.ltiData.yp2;
	m_LTI_Data[iSrcIdx][iStrength].mp1 = m_DpyTopReg.ltiData.mp1;
	m_LTI_Data[iSrcIdx][iStrength].mp2 = m_DpyTopReg.ltiData.mp2;

	PeakingX[iStrength][0] = m_Peaking_Data[iSrcIdx][iStrength].xp0;
	PeakingX[iStrength][1] = m_Peaking_Data[iSrcIdx][iStrength].xp1;
	PeakingX[iStrength][2] = m_Peaking_Data[iSrcIdx][iStrength].xp2;
	PeakingX[iStrength][3] = m_Peaking_Data[iSrcIdx][iStrength].xp3;
	PeakingY[iStrength][0] = m_Peaking_Data[iSrcIdx][iStrength].yp0;
	PeakingY[iStrength][1] = m_Peaking_Data[iSrcIdx][iStrength].yp1;
	PeakingY[iStrength][2] = m_Peaking_Data[iSrcIdx][iStrength].yp1;
	PeakingY[iStrength][3] = m_Peaking_Data[iSrcIdx][iStrength].yp2;

	LtiX[iStrength][0] = m_LTI_Data[iSrcIdx][iStrength].xp0;
	LtiX[iStrength][1] = m_LTI_Data[iSrcIdx][iStrength].xp1;
	LtiX[iStrength][2] = m_LTI_Data[iSrcIdx][iStrength].xp2;
	LtiX[iStrength][3] = m_LTI_Data[iSrcIdx][iStrength].xp3;
	LtiY[iStrength][0] = m_LTI_Data[iSrcIdx][iStrength].yp0;
	LtiY[iStrength][1] = m_LTI_Data[iSrcIdx][iStrength].yp1;
	LtiY[iStrength][2] = m_LTI_Data[iSrcIdx][iStrength].yp1;
	LtiY[iStrength][3] = m_LTI_Data[iSrcIdx][iStrength].yp2;

	m_Peaking_Lti_Para[iSrcIdx].Peaking_en = m_DpyTopReg.para.Peaking_en;
	m_Peaking_Lti_Para[iSrcIdx].LTI_en = m_DpyTopReg.para.LTI_en;
	m_Peaking_Filter_Para[iSrcIdx].H_Peaking_Fixed_Filter = m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_HP_Gain = m_DpyTopReg.peakingData.H_Peaking_HP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_BP_Gain = m_DpyTopReg.peakingData.H_Peaking_BP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_EP_Gain = m_DpyTopReg.peakingData.H_Peaking_EP_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_Negative_Gain = m_DpyTopReg.peakingData.H_Peaking_Negative_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_BP_3_tap_Gain = m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_BP_5_tap_Gain = m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain;
	m_Peaking_Filter_Para[iSrcIdx].PreLPFilter = m_DpyTopReg.peakingPara.PreLPFilter;
	m_LTI_Filter_Para[iSrcIdx].PreLPFilter = m_DpyTopReg.ltiPara.PreLPFilter;
	m_Peaking_Filter_Para[iSrcIdx].PostLPFilter = m_DpyTopReg.peakingPara.PostLPFilter;
	m_LTI_Filter_Para[iSrcIdx].PostLPFilter = m_DpyTopReg.ltiPara.PostLPFilter;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_HP_Tap = m_DpyTopReg.peakingPara.Peaking_HP_Tap;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_BP_Tap = m_DpyTopReg.peakingPara.Peaking_BP_Tap;
	m_Peaking_Filter_Para[iSrcIdx].Peaking_EP_Tap = m_DpyTopReg.peakingPara.Peaking_EP_Tap;
	m_Peaking_Data[iSrcIdx][iStrength].H_Peaking_Coring = m_DpyTopReg.peakingData.H_Peaking_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Post_Coring = m_DpyTopReg.peakingData.Peaking_Post_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].V_Peaking_Coring = m_DpyTopReg.peakingData.V_Peaking_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Threshold = m_DpyTopReg.peakingData.Peaking_Threshold;
	m_LTI_Filter_Para[iSrcIdx].DLTI_HP_Tap = m_DpyTopReg.ltiPara.DLTI_HP_Tap;
	m_LTI_Filter_Para[iSrcIdx].DLTI_BP_Tap = m_DpyTopReg.ltiPara.DLTI_BP_Tap;
	m_LTI_Filter_Para[iSrcIdx].DLTI_EP_Tap = m_DpyTopReg.ltiPara.DLTI_EP_Tap;
	m_LTI_Data[iSrcIdx][iStrength].LTI_HP_Gain = m_DpyTopReg.ltiData.LTI_HP_Gain;
	m_LTI_Data[iSrcIdx][iStrength].LTI_BP_Gain = m_DpyTopReg.ltiData.LTI_BP_Gain;
	m_LTI_Data[iSrcIdx][iStrength].LTI_EP_Gain = m_DpyTopReg.ltiData.LTI_EP_Gain;
	m_LTI_Filter_Para[iSrcIdx].LTI_Stepness_Filter = m_DpyTopReg.ltiPara.LTI_Stepness_Filter;
	m_LTI_Data[iSrcIdx][iStrength].H_Lti_Negative_Gain = m_DpyTopReg.ltiData.H_Lti_Negative_Gain;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_Coring = m_DpyTopReg.ltiData.DLTI_Coring;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_Threshold = m_DpyTopReg.ltiData.DLTI_Threshold;
	m_Peaking_Filter_Para[iSrcIdx].DeOvershot_Sel = m_DpyTopReg.peakingPara.DeOvershot_Sel;
	m_LTI_Filter_Para[iSrcIdx].DeOvershot_Sel = m_DpyTopReg.ltiPara.DeOvershot_Sel;
	m_Peaking_Data[iSrcIdx][iStrength].Max_Clip = m_DpyTopReg.peakingData.Max_Clip;
	m_LTI_Data[iSrcIdx][iStrength].Max_Clip = m_DpyTopReg.ltiData.Max_Clip;
	m_Peaking_Data[iSrcIdx][iStrength].Max_Gain = m_DpyTopReg.peakingData.Max_Gain;
	m_LTI_Data[iSrcIdx][iStrength].Max_Gain = m_DpyTopReg.ltiData.Max_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].Min_Clip = m_DpyTopReg.peakingData.Min_Clip;
	m_LTI_Data[iSrcIdx][iStrength].Min_Clip = m_DpyTopReg.ltiData.Min_Clip;
	m_Peaking_Data[iSrcIdx][iStrength].Min_Gain = m_DpyTopReg.peakingData.Min_Gain;
	m_LTI_Data[iSrcIdx][iStrength].Min_Gain = m_DpyTopReg.ltiData.Min_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_H_Residual = m_DpyTopReg.peakingData.Peaking_H_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_V_Residual = m_DpyTopReg.peakingData.Peaking_V_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].Peaking_Different_TH = m_DpyTopReg.peakingData.Peaking_Different_TH;
	m_LTI_Data[iSrcIdx][iStrength].DLTI_H_Residual = m_DpyTopReg.ltiData.DLTI_H_Residual;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_3_Tap_Gain = m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_5_Tap_Gain = m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].HP_2D_Coring = m_DpyTopReg.peakingData.HP_2D_Coring;
	m_Peaking_Data[iSrcIdx][iStrength].BP_2D_7_Tap_Gain = m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain;
	m_Peaking_Data[iSrcIdx][iStrength].BP_2D_9_Tap_Gain = m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain;

	int iType = gDpyTop->m_Peaking_Type;
	//根据cb/cr/y类型设置local
	SetTableVar(iType, iSrcIdx);
}

void CDPYTopSharpnessDlg::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{

	if(nCtrlID==IDC_EDIT_PEAKING_HP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.H_Peaking_HP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN); 
		LIMIT_RANGE(m_DpyTopReg.peakingData.H_Peaking_HP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_DpyTopReg.peakingData.H_Peaking_HP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_BP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.H_Peaking_BP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN); 
		LIMIT_RANGE(m_DpyTopReg.peakingData.H_Peaking_BP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_DpyTopReg.peakingData.H_Peaking_BP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_EP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.H_Peaking_EP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.H_Peaking_EP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_DpyTopReg.peakingData.H_Peaking_EP_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_NEGATIVE_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.H_Peaking_Negative_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.H_Peaking_Negative_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_DpyTopReg.peakingData.H_Peaking_Negative_Gain);
	}
	if(nCtrlID==IDC_EDIT_LTI_NEGATIVE_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.H_Lti_Negative_Gain = GetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.H_Lti_Negative_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_DpyTopReg.ltiData.H_Lti_Negative_Gain);
	}
	if(nCtrlID==IDC_EDIT_2D_HP_3_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_HP_5_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_BP_7_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_BP_9_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_2D_CORING|| bSetAll)
	{
		m_DpyTopReg.peakingData.HP_2D_Coring = GetDlgItemInt(IDC_EDIT_2D_CORING);
		LIMIT_RANGE(m_DpyTopReg.peakingData.HP_2D_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_DpyTopReg.peakingData.HP_2D_Coring);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nCtrlID==IDC_EDIT_H_PEAKING_CORING|| bSetAll)
	{
		m_DpyTopReg.peakingData.H_Peaking_Coring = GetDlgItemInt(IDC_EDIT_H_PEAKING_CORING);
		LIMIT_RANGE(m_DpyTopReg.peakingData.H_Peaking_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_DpyTopReg.peakingData.H_Peaking_Coring);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_POST_CORING|| bSetAll)
	{
		m_DpyTopReg.peakingData.Peaking_Post_Coring = GetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Peaking_Post_Coring, 0, 255);	
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_DpyTopReg.peakingData.Peaking_Post_Coring);
	}

	if(nCtrlID==IDC_EDIT_V_PEAKING_CORING|| bSetAll)
	{
		m_DpyTopReg.peakingData.V_Peaking_Coring = GetDlgItemInt(IDC_EDIT_V_PEAKING_CORING);
		LIMIT_RANGE(m_DpyTopReg.peakingData.V_Peaking_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_DpyTopReg.peakingData.V_Peaking_Coring);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_THRESHOLD|| bSetAll)
	{
		m_DpyTopReg.peakingData.Peaking_Threshold = GetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Peaking_Threshold, 0, 127);
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_DpyTopReg.peakingData.Peaking_Threshold);
	}

	if(nCtrlID==IDC_EDIT_DLTI_HP_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.LTI_HP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.LTI_HP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DpyTopReg.ltiData.LTI_HP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_BP_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.LTI_BP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.LTI_BP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DpyTopReg.ltiData.LTI_BP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_EP_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.LTI_EP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.LTI_EP_Gain, 0, 15);
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DpyTopReg.ltiData.LTI_EP_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_CORING|| bSetAll)
	{
		m_DpyTopReg.ltiData.DLTI_Coring = GetDlgItemInt(IDC_EDIT_DLTI_CORING);
		LIMIT_RANGE(m_DpyTopReg.ltiData.DLTI_Coring, 0, 255);
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DpyTopReg.ltiData.DLTI_Coring);
	}

	if(nCtrlID==IDC_EDIT_DLTI_THRESHOLD|| bSetAll)
	{
		m_DpyTopReg.ltiData.DLTI_Threshold = GetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD);
		LIMIT_RANGE(m_DpyTopReg.ltiData.DLTI_Threshold, 0, 127);
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DpyTopReg.ltiData.DLTI_Threshold);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MAX_CLIP|| bSetAll)
	{
		m_DpyTopReg.peakingData.Max_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Max_Clip, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_DpyTopReg.peakingData.Max_Clip);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MAX_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.Max_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Max_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_DpyTopReg.peakingData.Max_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MIN_CLIP|| bSetAll)
	{
		m_DpyTopReg.peakingData.Min_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Min_Clip, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_DpyTopReg.peakingData.Min_Clip);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_MIN_GAIN|| bSetAll)
	{
		m_DpyTopReg.peakingData.Min_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Min_Gain, 0, 7);	
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_DpyTopReg.peakingData.Min_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MAX_CLIP|| bSetAll)
	{
		m_DpyTopReg.ltiData.Max_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP);
		LIMIT_RANGE(m_DpyTopReg.ltiData.Max_Clip, 0, 255);	
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DpyTopReg.ltiData.Max_Clip);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MIN_CLIP|| bSetAll)
	{
		m_DpyTopReg.ltiData.Min_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP);
		LIMIT_RANGE(m_DpyTopReg.ltiData.Min_Clip, 0, 255);	
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DpyTopReg.ltiData.Min_Clip);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MAX_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.Max_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.Max_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DpyTopReg.ltiData.Max_Gain);
	}

	if(nCtrlID==IDC_EDIT_DLTI_MIN_GAIN|| bSetAll)
	{
		m_DpyTopReg.ltiData.Min_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN);
		LIMIT_RANGE(m_DpyTopReg.ltiData.Min_Gain, 0, 7);
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DpyTopReg.ltiData.Min_Gain);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_H_RESIDUAL|| bSetAll)
	{
		m_DpyTopReg.peakingData.Peaking_H_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Peaking_H_Residual, 0, 6);	
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_DpyTopReg.peakingData.Peaking_H_Residual);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_V_RESIDUAL|| bSetAll)
	{
		m_DpyTopReg.peakingData.Peaking_V_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Peaking_V_Residual, 0, 3);
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_DpyTopReg.peakingData.Peaking_V_Residual);
	}

	if(nCtrlID==IDC_EDIT_PEAKING_DIFFERENT_TH|| bSetAll)
	{
		m_DpyTopReg.peakingData.Peaking_Different_TH = GetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH);
		LIMIT_RANGE(m_DpyTopReg.peakingData.Peaking_Different_TH, 0, 255);
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_DpyTopReg.peakingData.Peaking_Different_TH);
	}

	if(nCtrlID==IDC_EDIT_DLTI_H_RESIDUAL|| bSetAll)
	{
		m_DpyTopReg.ltiData.DLTI_H_Residual = GetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL);
		LIMIT_RANGE(m_DpyTopReg.ltiData.DLTI_H_Residual, 0, 6);	
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DpyTopReg.ltiData.DLTI_H_Residual);
	}

	Set_LocalVar_to_TableVar();

	if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) 
	{
		SetValue(nCtrlID, NULL);
	}
}

void CDPYTopSharpnessDlg::SetUIRelatedVar()
{

}


void CDPYTopSharpnessDlg::InitTableVar(void)
{
	int xDist, Ydist;
	int i, j;

	for(i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
	{
		gDpyTop->m_Peaking_Lti_Para[i].Dpy_sharp_en = 0;
		gDpyTop->m_Peaking_Lti_Para[i].Peaking_en = FALSE;
		gDpyTop->m_Peaking_Lti_Para[i].LTI_en = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].H_Peaking_Fixed_Filter = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].PreLPFilter = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].PreLPFilter = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].PostLPFilter = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].PostLPFilter = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].Peaking_HP_Tap = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].Peaking_BP_Tap = FALSE;
		gDpyTop->m_Peaking_Filter_Para[i].Peaking_EP_Tap = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].DLTI_HP_Tap = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].DLTI_BP_Tap = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].DLTI_EP_Tap = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].LTI_Stepness_Filter = 0;
		gDpyTop->m_Peaking_Filter_Para[i].DeOvershot_Sel = FALSE;
		gDpyTop->m_LTI_Filter_Para[i].DeOvershot_Sel = FALSE;
		

		for(j = 0; j < STRENGTH_INDEX_NUM; j++)
		{
			gDpyTop->m_Peaking_Data[i][j].xp0 = PeakingX[j][0] = 25;
			gDpyTop->m_Peaking_Data[i][j].xp1 = PeakingX[j][1] = 50;
			gDpyTop->m_Peaking_Data[i][j].xp2 = PeakingX[j][2] =75;
			gDpyTop->m_Peaking_Data[i][j].xp3 = PeakingX[j][3] =100;
			gDpyTop->m_Peaking_Data[i][j].yp0 = PeakingY[j][0] =25;
			gDpyTop->m_Peaking_Data[i][j].yp1 = PeakingY[j][1] = PeakingY[j][2] = 50;
			gDpyTop->m_Peaking_Data[i][j].yp2 = PeakingY[j][3] = 40;

			xDist = gDpyTop->m_Peaking_Data[i][j].xp1 - gDpyTop->m_Peaking_Data[i][j].xp0;
			Ydist = gDpyTop->m_Peaking_Data[i][j].yp1 - gDpyTop->m_Peaking_Data[i][j].yp0;
			gDpyTop->m_Peaking_Data[i][j].mp1 = ComputeSlope(xDist<<2, Ydist<<6);

			xDist = gDpyTop->m_Peaking_Data[i][j].xp3 - gDpyTop->m_Peaking_Data[i][j].xp2;
			Ydist = gDpyTop->m_Peaking_Data[i][j].yp1 - gDpyTop->m_Peaking_Data[i][j].yp2;
			gDpyTop->m_Peaking_Data[i][j].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

			gDpyTop->m_LTI_Data[i][j].xp0 = LtiX[j][0] = 25;
			gDpyTop->m_LTI_Data[i][j].xp1 = LtiX[j][1] = 50;
			gDpyTop->m_LTI_Data[i][j].xp2 = LtiX[j][2] = 75;
			gDpyTop->m_LTI_Data[i][j].xp3 = LtiX[j][3] = 100;
			gDpyTop->m_LTI_Data[i][j].yp0 = LtiY[j][0] = 25;
			gDpyTop->m_LTI_Data[i][j].yp1 = LtiY[j][1] = LtiY[j][2] = 50;
			gDpyTop->m_LTI_Data[i][j].yp2 = LtiY[j][3] = 40;

			xDist = gDpyTop->m_LTI_Data[i][j].xp1  - gDpyTop->m_LTI_Data[i][j].xp0;
			Ydist = gDpyTop->m_LTI_Data[i][j].yp1 - gDpyTop->m_LTI_Data[i][j].yp0;
			gDpyTop->m_LTI_Data[i][j].mp1 = ComputeSlope(xDist<<2, Ydist<<6);

			xDist = gDpyTop->m_LTI_Data[i][j].xp3 - gDpyTop->m_LTI_Data[i][j].xp2;
			Ydist = gDpyTop->m_LTI_Data[i][j].yp1 - gDpyTop->m_LTI_Data[i][j].yp2;
			gDpyTop->m_LTI_Data[i][j].mp2 = ComputeSlope(xDist<<2, Ydist<<6);

			gDpyTop->m_Peaking_Data[i][j].H_Peaking_HP_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].H_Peaking_BP_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].H_Peaking_EP_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].H_Peaking_Negative_Gain = 0;        
			gDpyTop->m_Peaking_Data[i][j].V_Peaking_BP_3_tap_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].V_Peaking_BP_5_tap_Gain = 0;

			gDpyTop->m_Peaking_Data[i][j].H_Peaking_Coring = 0;
			gDpyTop->m_Peaking_Data[i][j].Peaking_Post_Coring = 0;
			gDpyTop->m_Peaking_Data[i][j].V_Peaking_Coring = 0;
			gDpyTop->m_Peaking_Data[i][j].Peaking_Threshold = 0;

			gDpyTop->m_LTI_Data[i][j].LTI_HP_Gain = 0;
			gDpyTop->m_LTI_Data[i][j].LTI_BP_Gain = 0;
			gDpyTop->m_LTI_Data[i][j].LTI_EP_Gain = 0;
			gDpyTop->m_LTI_Data[i][j].H_Lti_Negative_Gain = 7;   
			gDpyTop->m_LTI_Data[i][j].DLTI_Coring = 0;
			gDpyTop->m_LTI_Data[i][j].DLTI_Threshold = 0;

			gDpyTop->m_Peaking_Data[i][j].Max_Clip = 0;
			gDpyTop->m_LTI_Data[i][j].Max_Clip = 0;
			gDpyTop->m_Peaking_Data[i][j].Max_Gain = 0;
			gDpyTop->m_LTI_Data[i][j].Max_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].Min_Clip= 0;
			gDpyTop->m_LTI_Data[i][j].Min_Clip = 0;
			gDpyTop->m_Peaking_Data[i][j].Min_Gain = 0;
			gDpyTop->m_LTI_Data[i][j].Min_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].Peaking_H_Residual = 0;
			gDpyTop->m_Peaking_Data[i][j].Peaking_V_Residual = 0;
			gDpyTop->m_Peaking_Data[i][j].Peaking_Different_TH = 0;
			gDpyTop->m_LTI_Data[i][j].DLTI_H_Residual = 0;
			gDpyTop->m_Peaking_Data[i][j].HP_2D_3_Tap_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].HP_2D_5_Tap_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].HP_2D_Coring = 0;
			gDpyTop->m_Peaking_Data[i][j].BP_2D_7_Tap_Gain = 0;
			gDpyTop->m_Peaking_Data[i][j].BP_2D_9_Tap_Gain = 0;
		}
		SetTableVar(0, i);
		SetTableVar(1, i);
		SetTableVar(2, i);
	}

	m_nPtSelLTI = 0;
	m_nPtSelPeaking = 0;

}

void CDPYTopSharpnessDlg::InitFromVIPTable(BOOL bFrom_VIP_Table)
{

	if(bFrom_VIP_Table)
	{
		Set_TableVar_to_LocalVar(TRUE);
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

void CDPYTopSharpnessDlg::UpdateUI(int nID, int nItem)
{
	Set_TableVar_to_LocalVar(TRUE);

	if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_DpyTopReg.ltiPara.LTI_Stepness_Filter);
	}

	if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCurSel(m_DpyTopReg.peakingPara.DeOvershot_Sel);
	}

	if (nID == IDC_PEAKLTI_DLTI_SELECTION ||  nID == IDC_EDIT_COLOR_SATURATION_TH_1 || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCurSel(m_DpyTopReg.ltiPara.DeOvershot_Sel);
	}

	if (nID == IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->SetCheck(m_DpyTopReg.peakingPara.H_Peaking_Fixed_Filter);
	}

	if (nID == IDC_CHECK_DPY_SHARPNESS_EN || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_DPY_SHARPNESS_EN))->SetCheck(m_DpyTopReg.para.Dpy_sharp_en);
	}

	if (nID == IDC_CHECK_PEAKLTI_PEAKING_EN || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->SetCheck(m_DpyTopReg.para.Peaking_en);
	}

	if (nID == IDC_CHECK_PEAKLTI_LTI_EN || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->SetCheck(m_DpyTopReg.para.LTI_en);
	}

	if (nID == IDC_PEAKING_LP_FILTER_PRE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->SetCheck(m_DpyTopReg.peakingPara.PreLPFilter);
	}

	if (nID == IDC_PEAKING_LP_FILTER_POST || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->SetCheck(m_DpyTopReg.peakingPara.PostLPFilter);
	}

	if(nID == IDC_RADIO_PEAKING_HP_TAP || nID == IDC_RADIO_PEAKING_HP_5_TAP || nItem ==  ID_ALL)
	{		
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_TAP))->SetCheck(0 == m_DpyTopReg.peakingPara.Peaking_HP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_5_TAP))->SetCheck(1 == m_DpyTopReg.peakingPara.Peaking_HP_Tap);	
	}

	if(nID == IDC_RADIO_PEAKING_BP_TAP || nID == IDC_RADIO_PEAKING_BP_9_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_TAP))->SetCheck(0 == m_DpyTopReg.peakingPara.Peaking_BP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_9_TAP))->SetCheck(1 == m_DpyTopReg.peakingPara.Peaking_BP_Tap);	
	}

	if(nID == IDC_RADIO_PEAKING_EP_TAP || nID == IDC_RADIO_PEAKING_EP_13_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_TAP))->SetCheck(0 == m_DpyTopReg.peakingPara.Peaking_EP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_13_TAP))->SetCheck(1 == m_DpyTopReg.peakingPara.Peaking_EP_Tap);
	}

	if (nID == IDC_DLTI_LP_FILTER_PRE || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->SetCheck(m_DpyTopReg.ltiPara.PreLPFilter);
	}

	if (nID == IDC_DLTI_LP_FILTER_POST || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->SetCheck(m_DpyTopReg.ltiPara.PostLPFilter);
	}

	if(nID == IDC_RADIO_DLTI_HP_TAP || nID == IDC_RADIO_DLTI_HP_5_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_TAP))->SetCheck(0 == m_DpyTopReg.ltiPara.DLTI_HP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_5_TAP))->SetCheck(1 == m_DpyTopReg.ltiPara.DLTI_HP_Tap);
	}

	if(nID == IDC_RADIO_DLTI_BP_TAP || nID == IDC_RADIO_DLTI_BP_9_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_TAP))->SetCheck(0 == m_DpyTopReg.ltiPara.DLTI_BP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_9_TAP))->SetCheck(1 == m_DpyTopReg.ltiPara.DLTI_BP_Tap);
	}

	if(nID == IDC_RADIO_DLTI_EP_TAP || nID == IDC_RADIO_DLTI_EP_13_TAP || nItem ==  ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_TAP))->SetCheck(0 == m_DpyTopReg.ltiPara.DLTI_EP_Tap);
		((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_13_TAP))->SetCheck(1 == m_DpyTopReg.ltiPara.DLTI_EP_Tap);
	}

	if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
	{
		((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_DpyTopReg.ltiPara.LTI_Stepness_Filter);
	}

	if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCheck(m_DpyTopReg.peakingPara.DeOvershot_Sel);
	}

	if (nID == IDC_PEAKLTI_DLTI_SELECTION || nItem == ID_ALL)
	{
		((CButton*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCheck(m_DpyTopReg.ltiPara.DeOvershot_Sel);
	}

	if(nID == IDC_SPIN_PEAKING_BP_GAIN || nID == IDC_EDIT_PEAKING_BP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_DpyTopReg.peakingData.H_Peaking_BP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_HP_GAIN || nID == IDC_EDIT_PEAKING_HP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_DpyTopReg.peakingData.H_Peaking_HP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_EP_GAIN || nID == IDC_EDIT_PEAKING_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_DpyTopReg.peakingData.H_Peaking_EP_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_NEGATIVE_GAIN || nID == IDC_EDIT_PEAKING_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_DpyTopReg.peakingData.H_Peaking_Negative_Gain);
	}
	if(nID == IDC_SPIN_LTI_NEGATIVE_GAIN || nID == IDC_EDIT_LTI_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_DpyTopReg.ltiData.H_Lti_Negative_Gain);
	}
	if(nID == IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain);
	}

	if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain);
	}

	if(nID == IDC_SPIN_2D_HP_3_TAP_GAIN || nID == IDC_EDIT_2D_HP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_HP_5_TAP_GAIN || nID == IDC_EDIT_2D_HP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_BP_7_TAP_GAIN || nID == IDC_EDIT_2D_BP_7_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain);
	}

	if(nID == IDC_SPIN_2D_BP_9_TAP_GAIN || nID == IDC_EDIT_2D_BP_9_TAP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain);
	}

	if(nID == IDC_SPIN_DLTI_HP_GAIN || nID == IDC_EDIT_DLTI_HP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DpyTopReg.ltiData.LTI_HP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_BP_GAIN || nID == IDC_EDIT_DLTI_BP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DpyTopReg.ltiData.LTI_BP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DpyTopReg.ltiData.LTI_EP_Gain);
	}

	if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DpyTopReg.ltiData.LTI_EP_Gain);
	}

	if(nID == IDC_SPIN_H_PEAKING_CORING || nID == IDC_EDIT_H_PEAKING_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_DpyTopReg.peakingData.H_Peaking_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_POST_CORING || nID == IDC_EDIT_PEAKING_POST_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_DpyTopReg.peakingData.Peaking_Post_Coring);
	}

	if(nID == IDC_SPIN_V_PEAKING_CORING || nID == IDC_EDIT_V_PEAKING_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_DpyTopReg.peakingData.V_Peaking_Coring);
	}

	if(nID == IDC_SPIN_2D_CORING || nID == IDC_EDIT_2D_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_DpyTopReg.peakingData.HP_2D_Coring);
	}

	if(nID == IDC_SPIN_DLTI_CORING || nID == IDC_EDIT_DLTI_CORING || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DpyTopReg.ltiData.DLTI_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_CLIP || nID == IDC_EDIT_PEAKING_MAX_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_DpyTopReg.peakingData.Max_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_CLIP || nID == IDC_EDIT_PEAKING_MIN_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_DpyTopReg.peakingData.Min_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MAX_CLIP || nID == IDC_EDIT_DLTI_MAX_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DpyTopReg.ltiData.Max_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MIN_CLIP || nID == IDC_EDIT_DLTI_MIN_CLIP || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DpyTopReg.ltiData.Min_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_DIFFERENT_TH || nID == IDC_EDIT_PEAKING_DIFFERENT_TH || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_DpyTopReg.peakingData.Peaking_Different_TH);
	}

	if(nID == IDC_SPIN_PEAKING_THRESHOLD || nID == IDC_EDIT_PEAKING_THRESHOLD || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_DpyTopReg.peakingData.Peaking_Threshold);
	}

	if(nID == IDC_SPIN_DLTI_THRESHOLD || nID == IDC_EDIT_DLTI_THRESHOLD || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DpyTopReg.ltiData.DLTI_Threshold);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_GAIN || nID == IDC_EDIT_PEAKING_MAX_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_DpyTopReg.peakingData.Max_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_GAIN || nID == IDC_EDIT_PEAKING_MIN_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_DpyTopReg.peakingData.Min_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MAX_GAIN || nID == IDC_EDIT_DLTI_MAX_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DpyTopReg.ltiData.Max_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MIN_GAIN || nID == IDC_EDIT_DLTI_MIN_GAIN || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DpyTopReg.ltiData.Min_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_H_RESIDUAL || nID == IDC_EDIT_PEAKING_H_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_DpyTopReg.peakingData.Peaking_H_Residual);
	}

	if(nID == IDC_SPIN_PEAKING_V_RESIDUAL || nID == IDC_EDIT_PEAKING_V_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_DpyTopReg.peakingData.Peaking_V_Residual);
	}

	if(nID == IDC_SPIN_DLTI_H_RESIDUAL || nID == IDC_EDIT_DLTI_H_RESIDUAL || nItem ==  ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DpyTopReg.ltiData.DLTI_H_Residual);
	}
}
void CDPYTopSharpnessDlg::SetValue(int nID, int nItem)
{
	int iSrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
	int iStrength = gDpyTop->m_Peaking_LTI_Strength;

	m_DpyTopReg.peakingData.xp0 = m_Peaking_Data[iSrcIdx][iStrength].xp0;
	m_DpyTopReg.peakingData.xp1 = m_Peaking_Data[iSrcIdx][iStrength].xp1;
	m_DpyTopReg.peakingData.xp2 = m_Peaking_Data[iSrcIdx][iStrength].xp2;
	m_DpyTopReg.peakingData.xp3 = m_Peaking_Data[iSrcIdx][iStrength].xp3;
	m_DpyTopReg.peakingData.yp0 = m_Peaking_Data[iSrcIdx][iStrength].yp0;
	m_DpyTopReg.peakingData.yp1 = m_Peaking_Data[iSrcIdx][iStrength].yp1;
	m_DpyTopReg.peakingData.yp2 = m_Peaking_Data[iSrcIdx][iStrength].yp2;
	m_DpyTopReg.peakingData.mp1 = m_Peaking_Data[iSrcIdx][iStrength].mp1;
	m_DpyTopReg.peakingData.mp2 = m_Peaking_Data[iSrcIdx][iStrength].mp2;

	m_DpyTopReg.ltiData.xp0 = m_LTI_Data[iSrcIdx][iStrength].xp0;
	m_DpyTopReg.ltiData.xp1 = m_LTI_Data[iSrcIdx][iStrength].xp1;
	m_DpyTopReg.ltiData.xp2 = m_LTI_Data[iSrcIdx][iStrength].xp2;
	m_DpyTopReg.ltiData.xp3 = m_LTI_Data[iSrcIdx][iStrength].xp3;
	m_DpyTopReg.ltiData.yp0 = m_LTI_Data[iSrcIdx][iStrength].yp0;
	m_DpyTopReg.ltiData.yp1 = m_LTI_Data[iSrcIdx][iStrength].yp1;
	m_DpyTopReg.ltiData.yp2 = m_LTI_Data[iSrcIdx][iStrength].yp2;
	m_DpyTopReg.ltiData.mp1 = m_LTI_Data[iSrcIdx][iStrength].mp1;
	m_DpyTopReg.ltiData.mp2 = m_LTI_Data[iSrcIdx][iStrength].mp2;

	int iType = gDpyTop->m_Peaking_Type;
	GetViewVar();
	int bRet = 0;
	if (iType == 0) {
		bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DPYTOP, BSL_CMD_WRITE_TUNING_MODULE, &(gDpyTop->m_DpyTopYReg), sizeof(DPYTOP_Y_REG));
	}
	else if (iType == 1) {
		bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DPY_SHARPNESS_TOP_CB, BSL_CMD_WRITE_TUNING_MODULE, &(gDpyTop->m_DpyTopCBReg), sizeof(DPYTOP_CB_REG));
	}
	else if (iType == 2) {
		bRet = g_CFrmConnect->m_pfWriteTuningModule(E_DPY_SHARPNESS_TOP_CR, BSL_CMD_WRITE_TUNING_MODULE, &(gDpyTop->m_DpyTopCRReg), sizeof(DPYTOP_CR_REG));
	}
	else
	{
		AfxMessageBox("Write DPY TOP Type Failed!");
		return;
	}
	if (!bRet)
	{
		AfxMessageBox("Write DPY TOP Parameter Failed!");
		return;
	}
	else 
	{
		UpdateTapSetting();
		AfxMessageBox("Write DPY TOP Parameter Successed");
	}
}

void CDPYTopSharpnessDlg::UpdateTapSetting(void)
{
	//H peaking
	H_Peaking_Tap_Num = 1;
	V_Peaking_Tap_Num = 1;
	DLTI_Tap_Num = 1;
	Peaking_2D_Tap_Num = 1;

	if(m_DpyTopReg.peakingData.H_Peaking_EP_Gain != 0)
	{
		if(m_DpyTopReg.peakingPara.Peaking_EP_Tap == EP_11_TAP)
		{
			H_Peaking_Tap_Num = 5;	
		}
		else
		{
			H_Peaking_Tap_Num = 6;	
		}
	}
	else if(m_DpyTopReg.peakingData.H_Peaking_EP_Gain == 0 && m_DpyTopReg.peakingData.H_Peaking_BP_Gain != 0)
	{
		if(m_DpyTopReg.peakingPara.Peaking_BP_Tap == BP_7_TAP)
		{
			H_Peaking_Tap_Num = 3;	
		}
		else
		{
			H_Peaking_Tap_Num = 4;	
		}
	}
	else if(m_DpyTopReg.peakingData.H_Peaking_EP_Gain == 0 && m_DpyTopReg.peakingData.H_Peaking_BP_Gain == 0 && m_DpyTopReg.peakingData.H_Peaking_HP_Gain != 0)
	{
		if(m_DpyTopReg.peakingPara.Peaking_HP_Tap == HP_3_TAP)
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
		if(m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain != 0)
		{
			H_Peaking_Tap_Num = 2;	
		}
		else
		{
			H_Peaking_Tap_Num = 1;	
		}	
	}

	// 2D
	if(m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 4;
	}
	else if(m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain == 0 && m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 3;
	}
	else if(m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain == 0 && m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain == 0 && m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 2;
	}
	else
	{
		Peaking_2D_Tap_Num = 1;
	}


	//DLTI
	if(m_DpyTopReg.ltiData.LTI_EP_Gain != 0)
	{
		if(m_DpyTopReg.ltiPara.DLTI_EP_Tap == EP_11_TAP)
		{
			DLTI_Tap_Num = 5;	
		}
		else
		{
			DLTI_Tap_Num = 6;	
		}
	}
	else if(m_DpyTopReg.ltiData.LTI_EP_Gain == 0 && m_DpyTopReg.ltiData.LTI_BP_Gain != 0)
	{
		if(m_DpyTopReg.ltiPara.DLTI_BP_Tap == BP_7_TAP)
		{
			DLTI_Tap_Num = 3;	
		}
		else
		{
			DLTI_Tap_Num = 4;	
		}
	}
	else if(m_DpyTopReg.peakingData.H_Peaking_EP_Gain == 0 && m_DpyTopReg.peakingData.H_Peaking_BP_Gain == 0 && m_DpyTopReg.peakingData.H_Peaking_HP_Gain != 0)
	{
		if(m_DpyTopReg.peakingPara.Peaking_HP_Tap == HP_3_TAP)
		{
			DLTI_Tap_Num = 1;	
		}
		else
		{
			DLTI_Tap_Num = 2;	
		}
	}

	//V Peaing
	if(m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain != 0)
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

void CDPYTopSharpnessDlg::LimitRange(int &value, int min, int max)
{
	value = (value > max) ? max : ((value < min) ? min : value);
}


BYTE CDPYTopSharpnessDlg::GetLocalValue(int nIDC)
{
	BYTE value = 0;

	switch(nIDC)
	{
	case IDC_SPIN_PEAKING_HP_GAIN:
		value = m_DpyTopReg.peakingData.H_Peaking_HP_Gain;
		break;
	case IDC_SPIN_PEAKING_BP_GAIN:
		value = m_DpyTopReg.peakingData.H_Peaking_BP_Gain;
		break;
	case IDC_SPIN_PEAKING_EP_GAIN:
		value = m_DpyTopReg.peakingData.H_Peaking_EP_Gain;
		break;
	case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
		value = m_DpyTopReg.peakingData.H_Peaking_Negative_Gain;
		break;
	case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
		value = m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain;
		break;
	case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
		value = m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain;
		break;
	case IDC_SPIN_2D_HP_3_TAP_GAIN:
		value = m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain;
		break;
	case IDC_SPIN_2D_HP_5_TAP_GAIN:
		value = m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain;
		break;
	case IDC_SPIN_2D_BP_7_TAP_GAIN:
		value = m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain;
		break;
	case IDC_SPIN_2D_BP_9_TAP_GAIN:
		value = m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain;
		break;
	case IDC_SPIN_DLTI_HP_GAIN:
		value = m_DpyTopReg.ltiData.LTI_HP_Gain;
		break;
	case IDC_SPIN_DLTI_BP_GAIN:
		value = m_DpyTopReg.ltiData.LTI_BP_Gain;
		break;
	case IDC_SPIN_DLTI_EP_GAIN:	
		value = m_DpyTopReg.ltiData.LTI_EP_Gain;
		break;
	case IDC_SPIN_LTI_NEGATIVE_GAIN:	
		value = m_DpyTopReg.ltiData.H_Lti_Negative_Gain;
		break;
	case IDC_SPIN_H_PEAKING_CORING:
		value = m_DpyTopReg.peakingData.H_Peaking_Coring;
		break;
	case IDC_SPIN_PEAKING_POST_CORING:
		value = m_DpyTopReg.peakingData.Peaking_Post_Coring;
		break;
	case IDC_SPIN_V_PEAKING_CORING:
		value = m_DpyTopReg.peakingData.V_Peaking_Coring;
		break;
	case IDC_SPIN_2D_CORING:	
		value = m_DpyTopReg.peakingData.HP_2D_Coring;
		break;
	case IDC_SPIN_DLTI_CORING:
		value = m_DpyTopReg.ltiData.DLTI_Coring;
		break;
	case IDC_SPIN_PEAKING_MAX_CLIP:
		value = m_DpyTopReg.peakingData.Max_Clip;
		break;
	case IDC_SPIN_PEAKING_MIN_CLIP:
		value = m_DpyTopReg.peakingData.Min_Clip;
		break;
	case IDC_SPIN_DLTI_MAX_CLIP:
		value = m_DpyTopReg.ltiData.Max_Clip;
		break;
	case IDC_SPIN_DLTI_MIN_CLIP:
		value = m_DpyTopReg.ltiData.Min_Clip;
		break;
	case IDC_SPIN_PEAKING_DIFFERENT_TH:	
		value = m_DpyTopReg.peakingData.Peaking_Different_TH;
		break;
	case IDC_SPIN_PEAKING_THRESHOLD:
		value = m_DpyTopReg.peakingData.Peaking_Threshold;
		break;
	case IDC_SPIN_DLTI_THRESHOLD:	
		value = m_DpyTopReg.ltiData.DLTI_Threshold;
		break;
	case IDC_SPIN_PEAKING_MAX_GAIN:
		value = m_DpyTopReg.peakingData.Max_Gain;
		break;
	case IDC_SPIN_PEAKING_MIN_GAIN:	
		value = m_DpyTopReg.peakingData.Min_Gain;
		break;
	case IDC_SPIN_DLTI_MAX_GAIN:
		value = m_DpyTopReg.ltiData.Max_Gain;
		break;
	case IDC_SPIN_DLTI_MIN_GAIN:
		value = m_DpyTopReg.ltiData.Min_Gain;
		break;
	case IDC_SPIN_PEAKING_H_RESIDUAL:
		value = m_DpyTopReg.peakingData.Peaking_H_Residual;
		break;
	case IDC_SPIN_PEAKING_V_RESIDUAL:
		value = m_DpyTopReg.peakingData.Peaking_V_Residual;
		break;
	case IDC_SPIN_DLTI_H_RESIDUAL:
		value = m_DpyTopReg.ltiData.DLTI_H_Residual;
		break;	
	default:
		break;
	}

	return value;
}


BYTE CDPYTopSharpnessDlg::GetRangeValue(int nIDC)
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


BOOL CDPYTopSharpnessDlg::UpdateValue(int nIDC, WORD value)
{
	int index = nIDC;

	switch(nIDC)
	{
	case IDC_SPIN_PEAKING_HP_GAIN:
		m_DpyTopReg.peakingData.H_Peaking_HP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_DpyTopReg.peakingData.H_Peaking_HP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_BP_GAIN:
		m_DpyTopReg.peakingData.H_Peaking_BP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_DpyTopReg.peakingData.H_Peaking_BP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_EP_GAIN:
		m_DpyTopReg.peakingData.H_Peaking_EP_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_DpyTopReg.peakingData.H_Peaking_EP_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
		m_DpyTopReg.peakingData.H_Peaking_Negative_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_DpyTopReg.peakingData.H_Peaking_Negative_Gain, FALSE);
		break;
	case IDC_SPIN_LTI_NEGATIVE_GAIN:	
		m_DpyTopReg.ltiData.H_Lti_Negative_Gain = value;
		SetDlgItemInt(IDC_EDIT_LTI_NEGATIVE_GAIN, m_DpyTopReg.ltiData.H_Lti_Negative_Gain, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
		m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_3_tap_Gain, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
		m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_DpyTopReg.peakingData.V_Peaking_BP_5_tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_HP_3_TAP_GAIN:
		m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_3_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_HP_5_TAP_GAIN:
		m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_DpyTopReg.peakingData.HP_2D_5_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_BP_7_TAP_GAIN:
		m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_7_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_2D_BP_9_TAP_GAIN:
		m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain = value;
		SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_DpyTopReg.peakingData.BP_2D_9_Tap_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_HP_GAIN:
		m_DpyTopReg.ltiData.LTI_HP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DpyTopReg.ltiData.LTI_HP_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_BP_GAIN:
		m_DpyTopReg.ltiData.LTI_BP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DpyTopReg.ltiData.LTI_BP_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_EP_GAIN:	
		m_DpyTopReg.ltiData.LTI_EP_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DpyTopReg.ltiData.LTI_EP_Gain, FALSE);
		break;
	case IDC_SPIN_H_PEAKING_CORING:
		m_DpyTopReg.peakingData.H_Peaking_Coring = value;
		SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_DpyTopReg.peakingData.H_Peaking_Coring, FALSE);
		break;
	case IDC_SPIN_PEAKING_POST_CORING:
		m_DpyTopReg.peakingData.Peaking_Post_Coring = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_DpyTopReg.peakingData.Peaking_Post_Coring, FALSE);
		break;
	case IDC_SPIN_V_PEAKING_CORING:
		m_DpyTopReg.peakingData.V_Peaking_Coring = value;
		SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_DpyTopReg.peakingData.V_Peaking_Coring, FALSE);
		break;
	case IDC_SPIN_2D_CORING:	
		m_DpyTopReg.peakingData.HP_2D_Coring = value;
		SetDlgItemInt(IDC_EDIT_2D_CORING, m_DpyTopReg.peakingData.HP_2D_Coring, FALSE);
		break;
	case IDC_SPIN_DLTI_CORING:
		m_DpyTopReg.ltiData.DLTI_Coring = value;
		SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DpyTopReg.ltiData.DLTI_Coring, FALSE);
		break;
	case IDC_SPIN_PEAKING_MAX_CLIP:
		m_DpyTopReg.peakingData.Max_Clip = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_DpyTopReg.peakingData.Max_Clip, FALSE);
		break;
	case IDC_SPIN_PEAKING_MIN_CLIP:
		m_DpyTopReg.peakingData.Min_Clip = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_DpyTopReg.peakingData.Min_Clip, FALSE);
		break;
	case IDC_SPIN_DLTI_MAX_CLIP:
		m_DpyTopReg.ltiData.Max_Clip = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DpyTopReg.ltiData.Max_Clip, FALSE);
		break;
	case IDC_SPIN_DLTI_MIN_CLIP:
		m_DpyTopReg.ltiData.Min_Clip = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DpyTopReg.ltiData.Min_Clip, FALSE);
		break;
	case IDC_SPIN_PEAKING_DIFFERENT_TH:	
		m_DpyTopReg.peakingData.Peaking_Different_TH = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_DpyTopReg.peakingData.Peaking_Different_TH, FALSE);
		break;
	case IDC_SPIN_PEAKING_THRESHOLD:
		m_DpyTopReg.peakingData.Peaking_Threshold = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_DpyTopReg.peakingData.Peaking_Threshold, FALSE);
		break;
	case IDC_SPIN_DLTI_THRESHOLD:	
		m_DpyTopReg.ltiData.DLTI_Threshold = value;
		SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DpyTopReg.ltiData.DLTI_Threshold, FALSE);
		break;
	case IDC_SPIN_PEAKING_MAX_GAIN:
		m_DpyTopReg.peakingData.Max_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_DpyTopReg.peakingData.Max_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_MIN_GAIN:	
		m_DpyTopReg.peakingData.Min_Gain = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_DpyTopReg.peakingData.Min_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_MAX_GAIN:
		m_DpyTopReg.ltiData.Max_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DpyTopReg.ltiData.Max_Gain, FALSE);
		break;
	case IDC_SPIN_DLTI_MIN_GAIN:
		m_DpyTopReg.ltiData.Min_Gain = value;
		SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DpyTopReg.ltiData.Min_Gain, FALSE);
		break;
	case IDC_SPIN_PEAKING_H_RESIDUAL:
		m_DpyTopReg.peakingData.Peaking_H_Residual = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_DpyTopReg.peakingData.Peaking_H_Residual, FALSE);
		break;
	case IDC_SPIN_PEAKING_V_RESIDUAL:
		m_DpyTopReg.peakingData.Peaking_V_Residual = value;
		SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_DpyTopReg.peakingData.Peaking_V_Residual, FALSE);
		break;
	case IDC_SPIN_DLTI_H_RESIDUAL:
		m_DpyTopReg.ltiData.DLTI_H_Residual = value;
		SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DpyTopReg.ltiData.DLTI_H_Residual, FALSE);
		break;	
	default:
		return FALSE;
	}

	Set_LocalVar_to_TableVar();
	if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) SetValue(nIDC, NULL);

	return TRUE;
}


void CDPYTopSharpnessDlg::OnDeltaposSpinPeakingLTI(NMHDR* pNMHDR, LRESULT* pResult) 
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


void CDPYTopSharpnessDlg::OnSetBindSourceIndex() 
{
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_DPY_TOP_BIND_SRCSEL);
	int nIndex = GetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~7 tables!! retry again.");
		return;
	}
	switch (m_Peaking_Type)
	{
	case 0:
		m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index] = nIndex;
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
		break;
	case 1:
		m_Peaking_DLTI_CB_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index] = nIndex;
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_CB_Src_to_Table_Map_array, TRUE);
		break;
	case 2:
		m_Peaking_DLTI_CR_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index] = nIndex;
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_CR_Src_to_Table_Map_array, TRUE);
		break;
	default:
		break;
	}
	pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);

}

void CDPYTopSharpnessDlg::OnButtonPeakingDltiGetValue() 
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

void CDPYTopSharpnessDlg::UpdateDataToUI() 
{
	Set_TableVar_to_LocalVar(FALSE);
	SetUIRelatedVar();
	Draw(e_Peaking);
	Draw(e_LTI);
	UpdateUI(0, ID_ALL);
}

void CDPYTopSharpnessDlg::OnButtonPeakingDltiSetValue() 
{

	if (!g_CFrmConnect->m_bTvConnect) 
	{
		ShowMessageBox("Please Connect TV first!!", MB_ICONERROR); 
		return;
	}

	SetValue(0, ID_ALL);
}

void CDPYTopSharpnessDlg::ExportXml(xml_node tab_node, int tabidx)
{
	for (int i = 0; i < 3; i++) {
		xml_node peaking_lti = tab_node.append_child("mode");
		GetTableVar(i, tabidx);
		switch (i)
		{
		case 0:
			peaking_lti.append_attribute("Name") = "dpy_sharpness_top";
			break;
		case 1:
			peaking_lti.append_attribute("Name") = "dpy_sharpness_top_cb";
			break;
		case 2:
			peaking_lti.append_attribute("Name") = "dpy_sharpness_top_cr";
			break;
		default:
			break;
		}
		//peaking_lti

		xml_node config = peaking_lti.append_child("config");
		config.append_attribute("mode") = "all";

		if (i == 0) {
			xml_node _2d_sel_sp = config.append_child("param");
			_2d_sel_sp.append_attribute("Name") = "dpy_sharp_en";
			_2d_sel_sp.append_attribute("DecValue") = gDpyTop->m_Peaking_Lti_Para[tabidx].Dpy_sharp_en;
		}

		xml_node peak_en = config.append_child("param");
		peak_en.append_attribute("Name") = "peak_en";
		peak_en.append_attribute("DecValue") = gDpyTop->m_Peaking_Lti_Para[tabidx].Peaking_en;

		xml_node lti_en = config.append_child("param");
		lti_en.append_attribute("Name") = "lti_en";
		lti_en.append_attribute("DecValue") = gDpyTop->m_Peaking_Lti_Para[tabidx].LTI_en;

		//peaking
		xml_node filter = peaking_lti.append_child("filter");
		filter.append_attribute("mode") = "peaking";

		config = filter.append_child("config");
		config.append_attribute("mode") = "all";

		xml_node fix_filter_mode = config.append_child("param");
		fix_filter_mode.append_attribute("Name") = "fix_filter_mode";
		fix_filter_mode.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].H_Peaking_Fixed_Filter;

		xml_node hp_tap = config.append_child("param");
		hp_tap.append_attribute("Name") = "hp_tap";
		hp_tap.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_HP_Tap;

		xml_node bp_tap = config.append_child("param");
		bp_tap.append_attribute("Name") = "bp_tap";
		bp_tap.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_BP_Tap;

		xml_node ep_tap = config.append_child("param");
		ep_tap.append_attribute("Name") = "ep_tap";
		ep_tap.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_EP_Tap;

		xml_node pre_lp_filter = config.append_child("param");
		pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
		pre_lp_filter.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].PreLPFilter;

		xml_node post_lp_filter = config.append_child("param");
		post_lp_filter.append_attribute("Name") = "post_lp_filter";
		post_lp_filter.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].PostLPFilter;

		xml_node deovsht_sel = config.append_child("param");
		deovsht_sel.append_attribute("Name") = "deovsht_sel";
		deovsht_sel.append_attribute("DecValue") = gDpyTop->m_Peaking_Filter_Para[tabidx].DeOvershot_Sel;

		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = filter.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node xp0 = config.append_child("param");
			xp0.append_attribute("Name") = "xp0";
			xp0.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].xp0;

			xml_node xp1 = config.append_child("param");
			xp1.append_attribute("Name") = "xp1";
			xp1.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].xp1;

			xml_node xp2 = config.append_child("param");
			xp2.append_attribute("Name") = "xp2";
			xp2.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].xp2;

			xml_node xp3 = config.append_child("param");
			xp3.append_attribute("Name") = "xp3";
			xp3.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].xp3;

			xml_node yp0 = config.append_child("param");
			yp0.append_attribute("Name") = "yp0";
			yp0.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].yp0;

			xml_node yp1 = config.append_child("param");
			yp1.append_attribute("Name") = "yp1";
			yp1.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].yp1;

			xml_node yp2 = config.append_child("param");
			yp2.append_attribute("Name") = "yp2";
			yp2.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].yp2;

			xml_node mp1 = config.append_child("param");
			mp1.append_attribute("Name") = "mp1";
			mp1.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].mp1;

			xml_node mp2 = config.append_child("param");
			mp2.append_attribute("Name") = "mp2";
			mp2.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].mp2;

			xml_node bp_gain = config.append_child("param");
			bp_gain.append_attribute("Name") = "bp_gain";
			bp_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_BP_Gain;

			xml_node ep_gain = config.append_child("param");
			ep_gain.append_attribute("Name") = "ep_gain";
			ep_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_EP_Gain;

			xml_node hp_gain = config.append_child("param");
			hp_gain.append_attribute("Name") = "hp_gain";
			hp_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_HP_Gain;

			xml_node neg_gain = config.append_child("param");
			neg_gain.append_attribute("Name") = "neg_gain";
			neg_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_Negative_Gain;

			xml_node _2d_hp0_gain = config.append_child("param");
			_2d_hp0_gain.append_attribute("Name") = "hp0_gain_peak2d";
			_2d_hp0_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_3_Tap_Gain;

			xml_node _2d_hp1_gain = config.append_child("param");
			_2d_hp1_gain.append_attribute("Name") = "hp1_gain_peak2d";
			_2d_hp1_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_5_Tap_Gain;

			xml_node _2d_bp0_gain = config.append_child("param");
			_2d_bp0_gain.append_attribute("Name") = "bp0_gain_peak2d";
			_2d_bp0_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].BP_2D_7_Tap_Gain;

			xml_node _2d_bp1_gain = config.append_child("param");
			_2d_bp1_gain.append_attribute("Name") = "bp1_gain_peak2d";
			_2d_bp1_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].BP_2D_9_Tap_Gain;

			xml_node _2d_coring = config.append_child("param");
			_2d_coring.append_attribute("Name") = "coring_peak2d";
			_2d_coring.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_Coring;

			xml_node hp_gain_v31 = config.append_child("param");
			hp_gain_v31.append_attribute("Name") = "hp_gain_v31";
			hp_gain_v31.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_3_tap_Gain;

			xml_node hp_gain_v51 = config.append_child("param");
			hp_gain_v51.append_attribute("Name") = "hp_gain_v51";
			hp_gain_v51.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_5_tap_Gain;

			xml_node h_peaking_coring = config.append_child("param");
			h_peaking_coring.append_attribute("Name") = "h_peaking_coring";
			h_peaking_coring.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_Coring;

			xml_node post_coring = config.append_child("param");
			post_coring.append_attribute("Name") = "post_coring";
			post_coring.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Post_Coring;

			xml_node v_peaking_coring = config.append_child("param");
			v_peaking_coring.append_attribute("Name") = "v_peaking_coring";
			v_peaking_coring.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_Coring;

			xml_node threshold = config.append_child("param");
			threshold.append_attribute("Name") = "threshold";
			threshold.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Threshold;

			xml_node max_min_hs_lr_tap = config.append_child("param");
			max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
			max_min_hs_lr_tap.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_H_Residual;

			xml_node max_min_vs_lr_tap = config.append_child("param");
			max_min_vs_lr_tap.append_attribute("Name") = "max_min_vs_lr_tap";
			max_min_vs_lr_tap.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_V_Residual;

			xml_node diff_th = config.append_child("param");
			diff_th.append_attribute("Name") = "diff_th";
			diff_th.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Different_TH;

			xml_node max_clip = config.append_child("param");
			max_clip.append_attribute("Name") = "max_clip";
			max_clip.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Max_Clip;

			xml_node min_clip = config.append_child("param");
			min_clip.append_attribute("Name") = "min_clip";
			min_clip.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Min_Clip;

			xml_node max_gain = config.append_child("param");
			max_gain.append_attribute("Name") = "max_gain";
			max_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Max_Gain;

			xml_node min_gain = config.append_child("param");
			min_gain.append_attribute("Name") = "min_gain";
			min_gain.append_attribute("DecValue") = gDpyTop->m_Peaking_Data[tabidx][modeidx].Min_Gain;
		}

		//lti
		filter = peaking_lti.append_child("filter");
		filter.append_attribute("mode") = "lti";

		config = filter.append_child("config");
		config.append_attribute("mode") = "all";

		hp_tap = config.append_child("param");
		hp_tap.append_attribute("Name") = "hp_tap";
		hp_tap.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_HP_Tap;

		bp_tap = config.append_child("param");
		bp_tap.append_attribute("Name") = "bp_tap";
		bp_tap.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_BP_Tap;

		ep_tap = config.append_child("param");
		ep_tap.append_attribute("Name") = "ep_tap";
		ep_tap.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_EP_Tap;

		pre_lp_filter = config.append_child("param");
		pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
		pre_lp_filter.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].PreLPFilter;

		post_lp_filter = config.append_child("param");
		post_lp_filter.append_attribute("Name") = "post_lp_filter";
		post_lp_filter.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].PostLPFilter;

		xml_node st_filter = config.append_child("param");
		st_filter.append_attribute("Name") = "st_filter";
		st_filter.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].LTI_Stepness_Filter;

		deovsht_sel = config.append_child("param");
		deovsht_sel.append_attribute("Name") = "deovsht_sel";
		deovsht_sel.append_attribute("DecValue") = gDpyTop->m_LTI_Filter_Para[tabidx].DeOvershot_Sel;

		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = filter.append_child("config");
			config.append_attribute("mode") = strengthlist[modeidx].c_str();

			xml_node xp0 = config.append_child("param");
			xp0.append_attribute("Name") = "xp0";
			xp0.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].xp0;

			xml_node xp1 = config.append_child("param");
			xp1.append_attribute("Name") = "xp1";
			xp1.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].xp1;

			xml_node xp2 = config.append_child("param");
			xp2.append_attribute("Name") = "xp2";
			xp2.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].xp2;

			xml_node xp3 = config.append_child("param");
			xp3.append_attribute("Name") = "xp3";
			xp3.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].xp3;

			xml_node yp0 = config.append_child("param");
			yp0.append_attribute("Name") = "yp0";
			yp0.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].yp0;

			xml_node yp1 = config.append_child("param");
			yp1.append_attribute("Name") = "yp1";
			yp1.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].yp1;

			xml_node yp2 = config.append_child("param");
			yp2.append_attribute("Name") = "yp2";
			yp2.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].yp2;

			xml_node mp1 = config.append_child("param");
			mp1.append_attribute("Name") = "mp1";
			mp1.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].mp1;

			xml_node mp2 = config.append_child("param");
			mp2.append_attribute("Name") = "mp2";
			mp2.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].mp2;

			xml_node bp_gain = config.append_child("param");
			bp_gain.append_attribute("Name") = "bp_gain";
			bp_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_BP_Gain;

			xml_node ep_gain = config.append_child("param");
			ep_gain.append_attribute("Name") = "ep_gain";
			ep_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_EP_Gain;

			xml_node hp_gain = config.append_child("param");
			hp_gain.append_attribute("Name") = "hp_gain";
			hp_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_HP_Gain;

			xml_node neg_gain = config.append_child("param");
			neg_gain.append_attribute("Name") = "neg_gain";
			neg_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].H_Lti_Negative_Gain;

			xml_node dlti_coring = config.append_child("param");
			dlti_coring.append_attribute("Name") = "dlti_coring";
			dlti_coring.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_Coring;

			xml_node dlti_threshold = config.append_child("param");
			dlti_threshold.append_attribute("Name") = "dlti_threshold";
			dlti_threshold.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_Threshold;

			xml_node max_clip = config.append_child("param");
			max_clip.append_attribute("Name") = "max_clip";
			max_clip.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].Max_Clip;

			xml_node min_clip = config.append_child("param");
			min_clip.append_attribute("Name") = "min_clip";
			min_clip.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].Min_Clip;

			xml_node max_gain = config.append_child("param");
			max_gain.append_attribute("Name") = "max_gain";
			max_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].Max_Gain;

			xml_node min_gain = config.append_child("param");
			min_gain.append_attribute("Name") = "min_gain";
			min_gain.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].Min_Gain;

			xml_node max_min_hs_lr_tap = config.append_child("param");
			max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
			max_min_hs_lr_tap.append_attribute("DecValue") = gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_H_Residual;
		}
	}
}


void CDPYTopSharpnessDlg::SetTableVar(int type, int tabidx) {
	switch (type)
	{
	case 0:
		gDpyTop->m_Peaking_Lti_Para_Y[tabidx] = gDpyTop->m_Peaking_Lti_Para[tabidx];
		gDpyTop->m_Peaking_Filter_Para_Y[tabidx] = gDpyTop->m_Peaking_Filter_Para[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data_Y[tabidx][modeidx] = gDpyTop->m_Peaking_Data[tabidx][modeidx];
			gDpyTop->m_LTI_Data_Y[tabidx][modeidx] = gDpyTop->m_LTI_Data[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para_Y[tabidx] = gDpyTop->m_LTI_Filter_Para[tabidx];
		break;
	case 1:
		gDpyTop->m_Peaking_Lti_Para_CB[tabidx] = gDpyTop->m_Peaking_Lti_Para[tabidx];
		gDpyTop->m_Peaking_Filter_Para_CB[tabidx] = gDpyTop->m_Peaking_Filter_Para[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data_CB[tabidx][modeidx] = gDpyTop->m_Peaking_Data[tabidx][modeidx];
			gDpyTop->m_LTI_Data_CB[tabidx][modeidx] = gDpyTop->m_LTI_Data[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para_CB[tabidx] = gDpyTop->m_LTI_Filter_Para[tabidx];
		break;
	case 2:
		gDpyTop->m_Peaking_Lti_Para_CR[tabidx] = gDpyTop->m_Peaking_Lti_Para[tabidx];
		gDpyTop->m_Peaking_Filter_Para_CR[tabidx] = gDpyTop->m_Peaking_Filter_Para[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data_CR[tabidx][modeidx] = gDpyTop->m_Peaking_Data[tabidx][modeidx];
			gDpyTop->m_LTI_Data_CR[tabidx][modeidx] = gDpyTop->m_LTI_Data[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para_CR[tabidx] = gDpyTop->m_LTI_Filter_Para[tabidx];
		break;
	default:
		break;
	}
}

void CDPYTopSharpnessDlg::GetTableVar(int type, int tabidx) {
	switch (type)
	{
	case 0:
		gDpyTop->m_Peaking_Lti_Para[tabidx] = gDpyTop->m_Peaking_Lti_Para_Y[tabidx];
		gDpyTop->m_Peaking_Filter_Para[tabidx] = gDpyTop->m_Peaking_Filter_Para_Y[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data[tabidx][modeidx] = gDpyTop->m_Peaking_Data_Y[tabidx][modeidx];
			gDpyTop->m_LTI_Data[tabidx][modeidx] = gDpyTop->m_LTI_Data_Y[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para[tabidx] = gDpyTop->m_LTI_Filter_Para_Y[tabidx];
		break;
	case 1:
		gDpyTop->m_Peaking_Lti_Para[tabidx] = gDpyTop->m_Peaking_Lti_Para_CB[tabidx];
		gDpyTop->m_Peaking_Filter_Para[tabidx] = gDpyTop->m_Peaking_Filter_Para_CB[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data[tabidx][modeidx] = gDpyTop->m_Peaking_Data_CB[tabidx][modeidx];
			gDpyTop->m_LTI_Data[tabidx][modeidx] = gDpyTop->m_LTI_Data_CB[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para[tabidx] = gDpyTop->m_LTI_Filter_Para_CB[tabidx];
		break;
	case 2:
		gDpyTop->m_Peaking_Lti_Para[tabidx] = gDpyTop->m_Peaking_Lti_Para_CR[tabidx];
		gDpyTop->m_Peaking_Filter_Para[tabidx] = gDpyTop->m_Peaking_Filter_Para_CR[tabidx];
		for (INT modeidx = 0; modeidx < 3; modeidx++) {
			gDpyTop->m_Peaking_Data[tabidx][modeidx] = gDpyTop->m_Peaking_Data_CR[tabidx][modeidx];
			gDpyTop->m_LTI_Data[tabidx][modeidx] = gDpyTop->m_LTI_Data_CR[tabidx][modeidx];
		}
		gDpyTop->m_LTI_Filter_Para[tabidx] = gDpyTop->m_LTI_Filter_Para_CR[tabidx];
		break;
	default:
		break;
	}
}

void CDPYTopSharpnessDlg::ImportXml(xml_node tab_node, int tabidx)
{
	//peaking_lti
	xml_node peaking_lti;
	for (int i = 0; i < 3; i++) {
		switch (i)
		{
		case 0:
			peaking_lti = tab_node.find_child_by_attribute("mode", "Name", "dpy_sharpness_top");
			break;
		case 1:
			SetTableVar(0, tabidx);
			peaking_lti = tab_node.find_child_by_attribute("mode", "Name", "dpy_sharpness_top_cb");
			break;
		case 2:
			SetTableVar(1, tabidx);
			peaking_lti = tab_node.find_child_by_attribute("mode", "Name", "dpy_sharpness_top_cr");
			break;
		default:
			break;
		}
		//config all
		xml_node peaking_lti_config = peaking_lti.first_child();

		xml_node paramnode = peaking_lti_config.first_child();
		if (i == 0) {
			gDpyTop->m_Peaking_Lti_Para[tabidx].Dpy_sharp_en = atoi(paramnode.attribute("DecValue").value());//dpy_sharp_en
			paramnode = paramnode.next_sibling();
		}
		else {
			gDpyTop->m_Peaking_Lti_Para[tabidx].Dpy_sharp_en = 0;
		}
		gDpyTop->m_Peaking_Lti_Para[tabidx].Peaking_en = atoi(paramnode.attribute("DecValue").value());//peak_en

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Lti_Para[tabidx].LTI_en = atoi(paramnode.attribute("DecValue").value());//lti_en

		//peaking
		xml_node filter = peaking_lti_config.next_sibling();

		xml_node config = filter.first_child();

		paramnode = config.first_child();
		gDpyTop->m_Peaking_Filter_Para[tabidx].H_Peaking_Fixed_Filter = atoi(paramnode.attribute("DecValue").value());//fix_filter_mode

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].Peaking_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].PreLPFilter = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].PostLPFilter = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_Filter_Para[tabidx].DeOvershot_Sel = atoi(paramnode.attribute("DecValue").value());//deovsht_sel

		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = config.next_sibling();//weak medium strong

			paramnode = config.first_child();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].xp0 = atoi(paramnode.attribute("DecValue").value());//xp0

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].xp1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].xp2 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].xp3 = atoi(paramnode.attribute("DecValue").value());//xp3

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].yp0 = atoi(paramnode.attribute("DecValue").value());//yp0

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].yp1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].yp2 = atoi(paramnode.attribute("DecValue").value());//yp2

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].mp1 = atoi(paramnode.attribute("DecValue").value());//mp1

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].mp2 = atoi(paramnode.attribute("DecValue").value());//mp2

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_BP_Gain = atoi(paramnode.attribute("DecValue").value());//bp_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_EP_Gain = atoi(paramnode.attribute("DecValue").value());//ep_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_HP_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_Negative_Gain = atoi(paramnode.attribute("DecValue").value());//neg_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_3_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp0_gain_peak2d

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_5_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp1_gain_peak2d

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].BP_2D_7_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//bp0_gain_peak2d

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].BP_2D_9_Tap_Gain = atoi(paramnode.attribute("DecValue").value());//bp1_gain_peak2d

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].HP_2D_Coring = atoi(paramnode.attribute("DecValue").value());//coring_peak2d

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_3_tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain_v31

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_BP_5_tap_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain_v51

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].H_Peaking_Coring = atoi(paramnode.attribute("DecValue").value());//h_peaking_coring

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Post_Coring = atoi(paramnode.attribute("DecValue").value());//post_coring

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].V_Peaking_Coring = atoi(paramnode.attribute("DecValue").value());//v_peaking_coring

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Threshold = atoi(paramnode.attribute("DecValue").value());//threshold

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_H_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_V_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_vs_lr_tap

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Peaking_Different_TH = atoi(paramnode.attribute("DecValue").value());//diff_th


			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Max_Clip = atoi(paramnode.attribute("DecValue").value());//max_clip

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Min_Clip = atoi(paramnode.attribute("DecValue").value());//min_clip

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Max_Gain = atoi(paramnode.attribute("DecValue").value());//max_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_Peaking_Data[tabidx][modeidx].Min_Gain = atoi(paramnode.attribute("DecValue").value());//min_gain
		}

		//lti
		filter = filter.next_sibling();

		config = filter.first_child();//all

		paramnode = config.first_child();
		gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].DLTI_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].PreLPFilter = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].PostLPFilter = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].LTI_Stepness_Filter = atoi(paramnode.attribute("DecValue").value());//st_filter

		paramnode = paramnode.next_sibling();
		gDpyTop->m_LTI_Filter_Para[tabidx].DeOvershot_Sel = atoi(paramnode.attribute("DecValue").value());//deovsht_sel

		for (INT modeidx = 0; modeidx < 3; modeidx++)
		{
			config = config.next_sibling();//weak medium strong

			paramnode = config.first_child();
			gDpyTop->m_LTI_Data[tabidx][modeidx].xp0 = atoi(paramnode.attribute("DecValue").value());//xp0

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].xp1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].xp2 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].xp3 = atoi(paramnode.attribute("DecValue").value());//xp3

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].yp0 = atoi(paramnode.attribute("DecValue").value());//yp0

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].yp1 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].yp2 = atoi(paramnode.attribute("DecValue").value());//yp2

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].mp1 = atoi(paramnode.attribute("DecValue").value());//mp1

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].mp2 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_BP_Gain = atoi(paramnode.attribute("DecValue").value());//bp_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_EP_Gain = atoi(paramnode.attribute("DecValue").value());//ep_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].LTI_HP_Gain = atoi(paramnode.attribute("DecValue").value());//hp_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].H_Lti_Negative_Gain = atoi(paramnode.attribute("DecValue").value());//neg_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_Coring = atoi(paramnode.attribute("DecValue").value());//dlti_coring

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_Threshold = atoi(paramnode.attribute("DecValue").value());//dlti_threshold

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].Max_Clip = atoi(paramnode.attribute("DecValue").value());//max_clip

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].Min_Clip = atoi(paramnode.attribute("DecValue").value());//min_clip

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].Max_Gain = atoi(paramnode.attribute("DecValue").value());//max_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].Min_Gain = atoi(paramnode.attribute("DecValue").value());//min_gain

			paramnode = paramnode.next_sibling();
			gDpyTop->m_LTI_Data[tabidx][modeidx].DLTI_H_Residual = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap
		}
	}
	SetTableVar(2, tabidx);
	if (tabidx == MAP_SRCINDEX_MAX_NUM -1) {
		int nSel = gDpyTop->m_Peaking_Type;
		int SrcIdx = gDpyTop->m_PEAKLTI_SrcIdxSel;
		GetTableVar(nSel, SrcIdx);
		Set_TableVar_to_LocalVar(FALSE);
	}
}

CString CDPYTopSharpnessDlg::GetXmlPath() {
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"), this);
	if (IDOK != dlg.DoModal())
	{
		return "";
	}
	return dlg.GetPathName();
}

void CDPYTopSharpnessDlg::OnBTNDPYTOPImportValue()
{
	char xmlPath[MAX_PATH] = "";
	if (g_CFrmConnect->m_bTvConnect) {
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING, 100, "From File");
		SubMenu.AppendMenu(MF_STRING, 101, "From Current TV");

		POINT curPos;
		::GetCursorPos(&curPos);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

		switch (nSelection)
		{
		case 100:
			strcpy(xmlPath, GetXmlPath());
			break;
		case 101:
			if (IDOK == AfxMessageBox("It will take several time, OK?", MB_OKCANCEL))
			{
				//获取当前PC的配置
				char g_szXmldic[MAX_PATH];
				GetExeFilePath(g_szXmldic, "", MAX_PATH);
				_tcscat(g_szXmldic, _T("\\template"));
				CString g_strXmldic(g_szXmldic);
				system("adb pull /mnt/vendor/enhance " + g_strXmldic);

				//检测文件是否存在
				strcpy(xmlPath, g_szXmldic);
				_tcscat(xmlPath, _T("\\enhance\\Sharpness.xml"));
				if (FILE* file = fopen(xmlPath, "r")) {
					fclose(file);
				}
				else {
					AfxMessageBox("Get TV Sharpness XML Failed!");
					return;
				}
			}
			break;
		}
	}
	else {
		strcpy(xmlPath, GetXmlPath());
	}

	USES_CONVERSION;
	xml_document doc;
	if (!doc.load_file(xmlPath)) { //加载xml文件
		AfxMessageBox(_T("Import Sharpness Parameter Fail!"));
		return;
	}

	//root
	xml_node root = doc.child("root");

	//enhance
	xml_node enhance = root.first_child();
	sharpnessVersion.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	sharpnessVersion.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	//input_mapping_table
	xml_node mode_node = root.child("mode");
	xml_node source_node;
	for(int srcidx = 0; srcidx < MAP_SRC_NUM; srcidx++)
	{
		source_node = mode_node.find_child_by_attribute("source","Name",g_szMapSrc[srcidx]);

		xml_node paramnode = source_node.first_child();//ds_sharpness
		g_pDSSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//dpy_sharpness
		g_pSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();//hor_sharpness
		g_pHSharpness->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPreDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDCTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPostDLTI->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPost2DSharp->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		g_pPeaking->m_bySrcIndex[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());

		paramnode = paramnode.next_sibling();
		gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx] = atoi(paramnode.attribute("DecValue").value());
	}

	xml_node tab_node = mode_node.next_sibling();
	for(int tabidx = 0; tabidx<MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Non_Memc");
				g_pHSharpness->ImportXml(memc_node, tabidx);			 //hor_sharpness
				g_pPeaking->ImportXml(memc_node, tabidx);              //peaking_filter
				gDpyTop->ImportXml(memc_node, tabidx);			//dpy_top
			}
			else {
				memc_node = tab_node.find_child_by_attribute("type", "Name", "Memc");
			}
			//暂时只有ds读取memc
			g_pDSSharpness->ImportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ImportXml(memc_node, tabidx, i);           //dpy_sharpness
			g_pSLRSharpness->ImportXml(memc_node, tabidx, i); 	 //slr_sharpness
		}
		tab_node = tab_node.next_sibling();
	}
	UpdateDataToUI();
	UpdateMap();
	AfxMessageBox(_T("Import Sharpness Parameter Successed!"));
}

void CDPYTopSharpnessDlg::UpdateMap() {
	CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COMBO_DPY_TOP_BIND_SRCSEL);
	CComboBox* pComboTableIndex = (CComboBox*)GetDlgItem(IDC_COMBO_PEAK_LTI_TABLE_INDEX);
	switch (m_Peaking_Type)
	{
	case 0:
		InitialComboMapSrcIndex(pComboTableIndex, m_Peaking_DLTI_Src_to_Table_Map_array, FALSE);
		pComboTableIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_Src_to_Table_Map_array, TRUE);
		pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
		SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
		break;
	case 1:
		InitialComboMapSrcIndex(pComboTableIndex, m_Peaking_DLTI_CB_Src_to_Table_Map_array, FALSE);
		pComboTableIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_CB_Src_to_Table_Map_array, TRUE);
		pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
		SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_CB_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
		break;
	case 2:
		InitialComboMapSrcIndex(pComboTableIndex, m_Peaking_DLTI_CR_Src_to_Table_Map_array, FALSE);
		pComboTableIndex->SetCurSel(m_PEAKLTI_SrcIdxSel);
		InitialComboMapSrc(pCombo, m_Peaking_DLTI_CR_Src_to_Table_Map_array, TRUE);
		pCombo->SetCurSel(m_Peaking_DLTI_Bind_Source_Index);
		SetDlgItemInt(IDC_EDIT_DPY_TOP_MAP_SOURCE_INDEX, m_Peaking_DLTI_CR_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index]);
		break;
	default:
		break;
	}
}

void CDPYTopSharpnessDlg::OnBTNDPYTOPExportValue()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("Sharpness.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Sharpness Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
	{
		AfxMessageBox(_T("Export Sharpness Parameter Fail!"));
		return;
	}
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
	declaration_node.append_attribute("version") = "1.0";
	declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "no";
	//root
	pugi::xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = sharpnessVersion.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	//input_mapping_table
	xml_node input_mapping_table_node = root.append_child("mode");
	input_mapping_table_node.append_attribute("Name")="input_mapping_table";
	xml_node source_node,param_node;

	for(int srcidx = 0; srcidx< MAP_SRC_NUM; srcidx++)
	{
		source_node = input_mapping_table_node.append_child("source");
		source_node.append_attribute("Name") = g_szMapSrc[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "ds_sharpness";
		param_node.append_attribute("DecValue") = g_pDSSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness";
		param_node.append_attribute("DecValue") = g_pSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "hor_sharpness";
		param_node.append_attribute("DecValue") = g_pHSharpness->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dcti";
		param_node.append_attribute("DecValue") = gPreDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "pre_dlti";
		param_node.append_attribute("DecValue") = gPreDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dcti";
		param_node.append_attribute("DecValue") = gPostDCTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "post_dlti";
		param_node.append_attribute("DecValue") = gPostDLTI->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "sharpness_2d";
		param_node.append_attribute("DecValue") = gPost2DSharp->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti";
		param_node.append_attribute("DecValue") = gPeakLTI->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cb";
		param_node.append_attribute("DecValue") = gPeakLTICb->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_lti_cr";
		param_node.append_attribute("DecValue") = gPeakLTICr->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "peaking_filter";
		param_node.append_attribute("DecValue") = g_pPeaking->m_bySrcIndex[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cb";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CB_Src_to_Table_Map_array[srcidx];

		param_node = source_node.append_child("param");
		param_node.append_attribute("Name") = "dpy_sharpness_top_cr";
		param_node.append_attribute("DecValue") = gDpyTop->m_Peaking_DLTI_CR_Src_to_Table_Map_array[srcidx];

	}
	xml_node tab_node;
	Set_TableVar_to_LocalVar(FALSE);
	for(int tabidx = 0; tabidx< MAP_SRCINDEX_MAX_NUM; tabidx++)
	{
		tab_node = root.append_child("table");
		tab_node.append_attribute("Name") = tablist[tabidx].c_str();
		//for memc
		xml_node memc_node;
		for (int i = 0; i < 2; i++) {
			if (i == 0) {
				memc_node = tab_node.append_child("type");//no_memec
				memc_node.append_attribute("Name") = "Non_Memc";
			}
			else {
				memc_node = tab_node.append_child("type");//memec
				memc_node.append_attribute("Name") = "Memc";
			}
			g_pDSSharpness->ExportXml(memc_node, tabidx, i);          //ds_sharpness
			g_pSharpness->ExportXml(memc_node, tabidx, i);           //dpy_sharpness
			g_pHSharpness->ExportXml(memc_node, tabidx);           //Hor_sharpness
			g_pSLRSharpness->ExportXml(memc_node, tabidx, i);         //slR_sharpness
			g_pPeaking->ExportXml(memc_node, tabidx);              //dpy_peaking
			gDpyTop->ExportXml(memc_node, tabidx);              //dpy_top
		}
	}

	//Save Xml file
	AfxMessageBox(_T("Export Sharpness Parameter Successed!"));
	doc.save_file(dlg.GetPathName());
}
