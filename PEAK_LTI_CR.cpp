/*
*SPDX-FileContributor:  PEAK_LTI_CR implementation, modify the read/write register address and function.
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "PEAK_LTI_CR.h"
#include "PEAK_LTI_CB.h"
#include "SharpnessLib.h" 
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern PEAK_LTI_CR *gPeakLTICr;
extern PEAK_LTI_CB *gPeakLTICb;
extern int nSharpness_Strength;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI_CR dialog


PEAK_LTI_CR::PEAK_LTI_CR(CWnd* pParent /*=NULL*/)
	: CDialog(PEAK_LTI_CR::IDD, pParent)
{
    gPeakLTICr = (PEAK_LTI_CR *)this;
    InitialMapSrcIndex(m_Peaking_DLTI_Src_to_Table_Map_array);
    m_Peaking_DLTI_Bind_Source_Index = MAP_SRC_DTV_SD;
    m_Peaking_DLTI_Table_Index = m_Peaking_DLTI_Src_to_Table_Map_array[m_Peaking_DLTI_Bind_Source_Index];

    m_PeakIngLTISync = FALSE;
    colorref[0] = RGB(120,120,255);
    colorref[1] = RGB(255,0,0);
    colorref[2] = RGB(0,255,0);
    //{{AFX_DATA_INIT(PEAK_LTI_CR)
    m_Peaking_en = FALSE;
    m_LTI_en = FALSE;
    m_PeakIngLTISync = FALSE;
    m_Peaking_LP_Filter_Pre = FALSE;
    m_Peaking_LP_Filter_Post = FALSE;
    m_Peaking_DLTI_Table_Index = 0;
    m_2D_Sharp_Sel = 0;
    m_DLTI_Pre_LP_Filter = FALSE;
    m_DLTI_Post_LP_Filter = FALSE;
    m_DLTI_EP_Tap = EP_11_TAP;
    m_DLTI_BP_Tap = BP_7_TAP;
    m_DLTI_HP_Tap = HP_3_TAP;
    m_Peaking_BP_Tap = BP_7_TAP;
    m_Peaking_EP_Tap = EP_11_TAP;
    m_Peaking_HP_Tap = HP_3_TAP;
    m_H_Peaking_HP_Gain = 0;
    m_H_Peaking_EP_Gain = 0;
    m_H_Peaking_BP_Gain = 0;
    m_H_Peaking_Negative_Gain = 0;
    m_DLTI_BP_Gain = 0;
    m_DLTI_EP_Gain = 0;
    m_DLTI_HP_Gain = 0;
    m_V_Peaking_BP_3_Tap_Gain = 0;
    m_V_Peaking_BP_5_Tap_Gain = 0;
    m_2D_Coring = 0;
    m_2D_HP_3_Tap_Gain = 0;
    m_2D_HP_5_Tap_Gain = 0;
    m_2D_BP_7_Tap_Gain = 0;
    m_2D_BP_9_Tap_Gain = 0;
    m_H_Peaking_Coring = 0;
    m_V_Peaking_Coring = 0;
    m_DLTI_Coring = 0;
    m_Peaking_Threshold = 0;
    m_DLTI_Threshold = 0;
    m_Peaking_Post_Coring = 0;
    m_Peaking_Max_Clip = 0;
    m_Peaking_Max_Gain = 0;
    m_Peaking_Min_Gain = 0;
    m_Peaking_Min_Clip = 0;
    m_Peaking_H_Residual = 0;
    m_Peaking_V_Residual = 0;
    m_Peaking_Different_TH = 0;
    m_DLTI_Stepness_Filter = 0;
    m_DeOvershot_Peaking_Sel = 0;
    m_DeOvershot_DLTI_Sel = 0;
    m_DLTI_H_Residual = 0;
    m_Peaking_LTI_Strength = STRENGTH_50_PERCENT;
    m_Peaking_DLTI_Bind_Source_Index = 0;
    m_H_Peaking_Fixed_Filter = FALSE;
    m_DLTI_Max_Clip = 0;
    m_DLTI_Max_Gain = 0;
    m_DLTI_Min_Clip = 0;
    m_DLTI_Min_Gain = 0;
    m_PEAKLTI_SrcIdxSel = 0;
	m_H_Lti_Negative_Gain = 0;
	//}}AFX_DATA_INIT
    
    //initial value
    m_PEAKLTI_SrcIdxSel = 0;
    nSharpness_Strength=m_Peaking_LTI_Strength;
    InitTableVar();    
}


void PEAK_LTI_CR::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
    //{{AFX_DATA_MAP(PEAK_LTI_CR)
    DDX_Check(pDX, IDC_CHECK_PEAKLTI_PEAKING_EN, m_Peaking_en);
    DDX_Check(pDX, IDC_CHECK_PEAKLTI_LTI_EN, m_LTI_en);
    DDX_Check(pDX, IDC_CHECK_PEAKING_LTI_SYNC, m_PeakIngLTISync);
    DDX_Check(pDX, IDC_PEAKING_LP_FILTER_PRE, m_Peaking_LP_Filter_Pre);
    DDX_Check(pDX, IDC_PEAKING_LP_FILTER_POST, m_Peaking_LP_Filter_Post);
    DDX_CBIndex(pDX, IDC_COMBO_PEAK_LTI_TABLE_INDEX, m_Peaking_DLTI_Table_Index);
    DDX_CBIndex(pDX, IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT, m_2D_Sharp_Sel);
    DDX_Check(pDX, IDC_DLTI_LP_FILTER_PRE, m_DLTI_Pre_LP_Filter);
    DDX_Check(pDX, IDC_DLTI_LP_FILTER_POST, m_DLTI_Post_LP_Filter);
    DDX_Radio(pDX, IDC_RADIO_DLTI_EP_TAP, m_DLTI_EP_Tap);
    DDX_Radio(pDX, IDC_RADIO_DLTI_BP_TAP, m_DLTI_BP_Tap);
    DDX_Radio(pDX, IDC_RADIO_DLTI_HP_TAP, m_DLTI_HP_Tap);
    DDX_Radio(pDX, IDC_RADIO_PEAKING_BP_TAP, m_Peaking_BP_Tap);
    DDX_Radio(pDX, IDC_RADIO_PEAKING_EP_TAP, m_Peaking_EP_Tap);
    DDX_Radio(pDX, IDC_RADIO_PEAKING_HP_TAP, m_Peaking_HP_Tap);
    DDX_Text(pDX, IDC_EDIT_PEAKING_HP_GAIN, m_H_Peaking_HP_Gain);
    DDV_MinMaxInt(pDX, m_H_Peaking_HP_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_PEAKING_EP_GAIN, m_H_Peaking_EP_Gain);
    DDV_MinMaxInt(pDX, m_H_Peaking_EP_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_PEAKING_BP_GAIN, m_H_Peaking_BP_Gain);
    DDV_MinMaxInt(pDX, m_H_Peaking_BP_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_H_Peaking_Negative_Gain);
    DDV_MinMaxInt(pDX, m_H_Peaking_Negative_Gain, 0, 15);   
    DDX_Text(pDX, IDC_EDIT_DLTI_BP_GAIN, m_DLTI_BP_Gain);
    DDX_Text(pDX, IDC_EDIT_DLTI_EP_GAIN, m_DLTI_EP_Gain);
    DDX_Text(pDX, IDC_EDIT_DLTI_HP_GAIN, m_DLTI_HP_Gain);
    DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_V_Peaking_BP_3_Tap_Gain);
    DDV_MinMaxInt(pDX, m_V_Peaking_BP_3_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_V_Peaking_BP_5_Tap_Gain);
    DDV_MinMaxInt(pDX, m_V_Peaking_BP_5_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_2D_CORING, m_2D_Coring);
    DDV_MinMaxUInt(pDX, m_2D_Coring, 0, 255);
    DDX_Text(pDX, IDC_EDIT_2D_HP_3_TAP_GAIN, m_2D_HP_3_Tap_Gain);
    DDV_MinMaxUInt(pDX, m_2D_HP_3_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_2D_HP_5_TAP_GAIN, m_2D_HP_5_Tap_Gain);
    DDV_MinMaxUInt(pDX, m_2D_HP_5_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_2D_BP_7_TAP_GAIN, m_2D_BP_7_Tap_Gain);
    DDV_MinMaxUInt(pDX, m_2D_BP_7_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_2D_BP_9_TAP_GAIN, m_2D_BP_9_Tap_Gain);
    DDV_MinMaxUInt(pDX, m_2D_BP_9_Tap_Gain, 0, 15);
    DDX_Text(pDX, IDC_EDIT_H_PEAKING_CORING, m_H_Peaking_Coring);
    DDV_MinMaxInt(pDX, m_H_Peaking_Coring, 0, 255);
    DDX_Text(pDX, IDC_EDIT_V_PEAKING_CORING, m_V_Peaking_Coring);
    DDV_MinMaxInt(pDX, m_V_Peaking_Coring, 0, 255);
    DDX_Text(pDX, IDC_EDIT_DLTI_CORING, m_DLTI_Coring);
    DDV_MinMaxInt(pDX, m_DLTI_Coring, 0, 255);
    DDX_Text(pDX, IDC_EDIT_PEAKING_THRESHOLD, m_Peaking_Threshold);
    DDV_MinMaxInt(pDX, m_Peaking_Threshold, 0, 127);
    DDX_Text(pDX, IDC_EDIT_DLTI_THRESHOLD, m_DLTI_Threshold);
    DDV_MinMaxInt(pDX, m_DLTI_Threshold, 0, 127);
    DDX_Text(pDX, IDC_EDIT_PEAKING_POST_CORING, m_Peaking_Post_Coring);
    DDV_MinMaxInt(pDX, m_Peaking_Post_Coring, 0, 255);
    DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_CLIP, m_Peaking_Max_Clip);
    DDV_MinMaxInt(pDX, m_Peaking_Max_Clip, 0, 255);
    DDX_Text(pDX, IDC_EDIT_PEAKING_MAX_GAIN, m_Peaking_Max_Gain);
    DDV_MinMaxInt(pDX, m_Peaking_Max_Gain, 0, 7);
    DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_GAIN, m_Peaking_Min_Gain);
    DDV_MinMaxInt(pDX, m_Peaking_Min_Gain, 0, 7);
    DDX_Text(pDX, IDC_EDIT_PEAKING_MIN_CLIP, m_Peaking_Min_Clip);
    DDV_MinMaxInt(pDX, m_Peaking_Min_Clip, 0, 255);
    DDX_Text(pDX, IDC_EDIT_PEAKING_H_RESIDUAL, m_Peaking_H_Residual);
    DDV_MinMaxInt(pDX, m_Peaking_H_Residual, 0, 6);
    DDX_Text(pDX, IDC_EDIT_PEAKING_V_RESIDUAL, m_Peaking_V_Residual);
    DDV_MinMaxUInt(pDX, m_Peaking_V_Residual, 0, 3);
    DDX_Text(pDX, IDC_EDIT_PEAKING_DIFFERENT_TH, m_Peaking_Different_TH);
    DDV_MinMaxUInt(pDX, m_Peaking_Different_TH, 0, 255);
    DDX_CBIndex(pDX, IDC_PEAKLTI_STEPNESS_FILTER, m_DLTI_Stepness_Filter);
    DDX_CBIndex(pDX, IDC_PEAKLTI_PEAKING_SELECTION, m_DeOvershot_Peaking_Sel);
    DDX_CBIndex(pDX, IDC_PEAKLTI_DLTI_SELECTION, m_DeOvershot_DLTI_Sel);
    DDX_Text(pDX, IDC_EDIT_DLTI_H_RESIDUAL, m_DLTI_H_Residual);
    DDV_MinMaxUInt(pDX, m_DLTI_H_Residual, 0, 3);
    DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_STRENGTH, m_Peaking_LTI_Strength);
    DDX_CBIndex(pDX, IDC_COMBO_PEAKING_DLTI_BIND_SRCSEL, m_Peaking_DLTI_Bind_Source_Index);
    DDX_Check(pDX, IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER, m_H_Peaking_Fixed_Filter);
    DDX_Text(pDX, IDC_EDIT_DLTI_MAX_CLIP, m_DLTI_Max_Clip);
    DDV_MinMaxInt(pDX, m_DLTI_Max_Clip, 0, 255);
    DDX_Text(pDX, IDC_EDIT_DLTI_MAX_GAIN, m_DLTI_Max_Gain);
    DDV_MinMaxInt(pDX, m_DLTI_Max_Gain, 0, 7);
    DDX_Text(pDX, IDC_EDIT_DLTI_MIN_CLIP, m_DLTI_Min_Clip);
    DDV_MinMaxInt(pDX, m_DLTI_Min_Clip, 0, 255);
    DDX_Text(pDX, IDC_EDIT_DLTI_MIN_GAIN, m_DLTI_Min_Gain);
    DDV_MinMaxInt(pDX, m_DLTI_Min_Gain, 0, 7);
	DDX_Text(pDX, IDC_EDIT_LTI_CR_NEGATIVE_GAIN, m_H_Lti_Negative_Gain);
	DDV_MinMaxInt(pDX, m_H_Lti_Negative_Gain, 0, 15);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PEAK_LTI_CR, CDialog)
	//{{AFX_MSG_MAP(PEAK_LTI_CR)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_GET_VALUE, OnButtonPeakingDltiCrGetValue)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_SET_VALUE, OnButtonPeakingDltiCrSetValue)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_HP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_H_RESIDUAL, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_BP_7_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_BP_9_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_CORING, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_HP_3_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_2D_HP_5_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_BP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_CORING, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_EP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_H_RESIDUAL, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_HP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MAX_CLIP, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MAX_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MIN_CLIP, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_MIN_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DLTI_THRESHOLD, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_H_PEAKING_CORING, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_BP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_DIFFERENT_TH, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_EP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MAX_CLIP, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MAX_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MIN_CLIP, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_MIN_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_NEGATIVE_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_POST_CORING, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_THRESHOLD, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_PEAKING_V_RESIDUAL, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN, OnDeltaposSpinPeakingLtiCr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_PEAKING_CORING, OnDeltaposSpinPeakingLtiCr)
	ON_BN_CLICKED(IDC_BUTTON_PEAKING_DLTI_BIND_INDEX, OnSetBindSourceIndex)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_LTI_CR_NEGATIVE_GAIN, OnDeltaposSpinPeakingLtiCr)	
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PEAK_LTI_CR message handlers

BOOL PEAK_LTI_CR::OnCommand(WPARAM wParam, LPARAM lParam) 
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
            m_DLTI_Stepness_Filter = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
            Set_LocalVar_to_TableVar();
        }
        else if(nCtrlID == IDC_PEAKLTI_PEAKING_SELECTION)
        {
            m_DeOvershot_Peaking_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
            Set_LocalVar_to_TableVar();
        }
        else if(nCtrlID == IDC_PEAKLTI_DLTI_SELECTION)
        {
            m_DeOvershot_DLTI_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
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
            m_2D_Sharp_Sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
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
                        m_H_Peaking_Fixed_Filter = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKING_LTI_SYNC)
			{
				m_PeakIngLTISync = ((CButton*)GetDlgItem(IDC_CHECK_PEAKING_LTI_SYNC))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKLTI_PEAKING_EN)
			{
				m_Peaking_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->GetCheck() ? TRUE : FALSE;
			}
			else if (nCtrlID == IDC_CHECK_PEAKLTI_LTI_EN)
			{
				m_LTI_en = ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_PEAKING_LP_FILTER_PRE)
			{
				m_Peaking_LP_Filter_Pre = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_PEAKING_LP_FILTER_POST)
			{
				m_Peaking_LP_Filter_Post = ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_DLTI_LP_FILTER_PRE)
			{
				m_DLTI_Pre_LP_Filter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_DLTI_LP_FILTER_POST)
			{
				m_DLTI_Post_LP_Filter = ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->GetCheck() ? TRUE : FALSE;
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP || nCtrlID == IDC_RADIO_PEAKING_HP_5_TAP )
			{
				if(nCtrlID == IDC_RADIO_PEAKING_HP_TAP)
				{
					m_Peaking_HP_Tap = HP_3_TAP;
				}
				else
				{
					m_Peaking_HP_Tap = HP_5_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP || nCtrlID == IDC_RADIO_PEAKING_BP_9_TAP)
			{
				if(nCtrlID == IDC_RADIO_PEAKING_BP_TAP)
				{
					m_Peaking_BP_Tap = BP_7_TAP;
				}
				else
				{
					m_Peaking_BP_Tap = BP_9_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP || nCtrlID == IDC_RADIO_PEAKING_EP_13_TAP)
			{
				if(nCtrlID == IDC_RADIO_PEAKING_EP_TAP)
				{
					m_Peaking_EP_Tap = EP_11_TAP;
				}
				else
				{
					m_Peaking_EP_Tap = EP_13_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_HP_TAP || nCtrlID == IDC_RADIO_DLTI_HP_5_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_HP_TAP)
				{
					m_DLTI_HP_Tap = HP_3_TAP;
				}
				else
				{
					m_DLTI_HP_Tap = HP_5_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_BP_TAP || nCtrlID == IDC_RADIO_DLTI_BP_9_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_BP_TAP)
				{
					m_DLTI_BP_Tap = BP_7_TAP;
				}
				else
				{
					m_DLTI_BP_Tap = BP_9_TAP;
				}
			}
			else if(nCtrlID == IDC_RADIO_DLTI_EP_TAP || nCtrlID == IDC_RADIO_DLTI_EP_13_TAP)
			{
				if(nCtrlID == IDC_RADIO_DLTI_EP_TAP)
				{
					m_DLTI_EP_Tap = EP_11_TAP;
				}
				else
				{
					m_DLTI_EP_Tap = EP_13_TAP;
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
			
			//if (Connect && m_PeakIngLTISync) 
			{
				//SetValue(nCtrlID, NULL);
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

void PEAK_LTI_CR::OnButtonPeakingDltiCrGetValue() 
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

void PEAK_LTI_CR::OnButtonPeakingDltiCrSetValue() 
{
    if (!g_CFrmConnect->m_bTvConnect) 
    {
        ShowMessageBox("Please Connect TV first!!", MB_ICONERROR); 
        return;
    }
	
    SetValue(0, ID_ALL);
	
}

void PEAK_LTI_CR::OnDeltaposSpinPeakingLtiCr(NMHDR* pNMHDR, LRESULT* pResult) 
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

BOOL PEAK_LTI_CR::OnInitDialog() 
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
    ((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT))->SetCurSel(m_2D_Sharp_Sel);

    nIDC = IDC_SPIN_PEAKING_HP_GAIN;
    ((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
    nIDC = IDC_SPIN_PEAKING_BP_GAIN;
    ((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
    nIDC = IDC_SPIN_PEAKING_EP_GAIN;
    ((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
    nIDC = IDC_SPIN_PEAKING_NEGATIVE_GAIN;
    ((CSpinButtonCtrl*)GetDlgItem(nIDC))->SetRange(0, GetRangeValue(nIDC));
    nIDC = IDC_SPIN_LTI_CR_NEGATIVE_GAIN;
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

void PEAK_LTI_CR::OnLButtonUp(UINT nFlags, CPoint point) 
{
    m_bMouseDown_Peak = FALSE;
    m_bMouseDown_LTI = FALSE;
	
    CDialog::OnLButtonUp(nFlags, point);
}

void PEAK_LTI_CR::OnLButtonDown(UINT nFlags, CPoint point) 
{
    if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
        SelectPt(point);
	
    CDialog::OnLButtonDown(nFlags, point);
}

void PEAK_LTI_CR::OnMouseMove(UINT nFlags, CPoint point) 
{
    if (m_rect_Peaking.PtInRect(point)||m_rect_LTI.PtInRect(point))
        MovePoint(point);	
	
        CDialog::OnMouseMove(nFlags, point);
}

void PEAK_LTI_CR::OnPaint() 
{
    CPaintDC dc(this); // device context for painting
    UpdateUI(0, ID_ALL);
    Draw(e_Peaking);
    Draw(e_LTI);
}

void PEAK_LTI_CR::OnSetBindSourceIndex() 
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

BOOL PEAK_LTI_CR::PreTranslateMessage(MSG* pMsg) 
{
    if(pMsg->wParam==VK_RETURN)
    {
        Data_SetDlgItemToValue(::GetDlgCtrlID(pMsg->hwnd), TRUE);
        return true;
    }	
    return CDialog::PreTranslateMessage(pMsg);
}

void PEAK_LTI_CR::InitTableVar(void)
{
    int xDist, Ydist;
    int i, j;

    for(i = 0; i < MAP_SRCINDEX_MAX_NUM; i++)
    {
        gPeakLTICr->m_Peaking_LTI[i].Sharp_Select = 0;
        gPeakLTICr->m_Peaking_LTI[i].Peaking_en = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].LTI_en = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].H_Peaking_Fixed_Filter = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].PreLPFilter[e_Peaking] = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].PreLPFilter[e_LTI] = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].PostLPFilter[e_Peaking] = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].PostLPFilter[e_LTI] = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].Peaking_HP_Tap = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].Peaking_BP_Tap = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].Peaking_EP_Tap = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].DLTI_HP_Tap = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].DLTI_BP_Tap = FALSE;
        gPeakLTICr->m_Peaking_LTI[i].DLTI_EP_Tap = FALSE;
        
        for(j = 0; j < STRENGTH_INDEX_NUM; j++)
        {
            gPeakLTICr->m_Peaking_LTI[i].xp0[e_Peaking][j] = 25;
            gPeakLTICr->m_Peaking_LTI[i].xp1[e_Peaking][j] = 50;
            gPeakLTICr->m_Peaking_LTI[i].xp2[e_Peaking][j] = 75;
            gPeakLTICr->m_Peaking_LTI[i].xp3[e_Peaking][j] = 100;
            gPeakLTICr->m_Peaking_LTI[i].yp0[e_Peaking][j] = 25;
            gPeakLTICr->m_Peaking_LTI[i].yp1[e_Peaking][j] = 50;
            gPeakLTICr->m_Peaking_LTI[i].yp2[e_Peaking][j] = 40;
            xDist = gPeakLTICr->m_Peaking_LTI[i].xp1[e_Peaking][j] - gPeakLTICr->m_Peaking_LTI[i].xp0[e_Peaking][j];
            Ydist = gPeakLTICr->m_Peaking_LTI[i].yp1[e_Peaking][j] - gPeakLTICr->m_Peaking_LTI[i].yp0[e_Peaking][j];
            gPeakLTICr->m_Peaking_LTI[i].mp1[e_Peaking][j] = ComputeSlope(xDist<<2, Ydist<<6);

            xDist = gPeakLTICr->m_Peaking_LTI[i].xp3[e_Peaking][j] - gPeakLTICr->m_Peaking_LTI[i].xp2[e_Peaking][j];
            Ydist = gPeakLTICr->m_Peaking_LTI[i].yp1[e_Peaking][j] - gPeakLTICr->m_Peaking_LTI[i].yp2[e_Peaking][j];
            gPeakLTICr->m_Peaking_LTI[i].mp2[e_Peaking][j] = ComputeSlope(xDist<<2, Ydist<<6);

            gPeakLTICr->m_Peaking_LTI[i].xp0[e_LTI][j]= 25;
            gPeakLTICr->m_Peaking_LTI[i].xp1[e_LTI][j]= 50;
            gPeakLTICr->m_Peaking_LTI[i].xp2[e_LTI][j]= 75;
            gPeakLTICr->m_Peaking_LTI[i].xp3[e_LTI][j]= 100;
            gPeakLTICr->m_Peaking_LTI[i].yp0[e_LTI][j] = 25;
            gPeakLTICr->m_Peaking_LTI[i].yp1[e_LTI][j] = 50;
            gPeakLTICr->m_Peaking_LTI[i].yp2[e_LTI][j] = 40;

            xDist = gPeakLTICr->m_Peaking_LTI[i].xp1[e_LTI][j]  - gPeakLTICr->m_Peaking_LTI[i].xp0[e_LTI][j];
            Ydist = gPeakLTICr->m_Peaking_LTI[i].yp1[e_LTI][j] - gPeakLTICr->m_Peaking_LTI[i].yp0[e_LTI][j] ;
            gPeakLTICr->m_Peaking_LTI[i].mp1[e_LTI][j] = ComputeSlope(xDist<<2, Ydist<<6);

            xDist = gPeakLTICr->m_Peaking_LTI[i].xp3[e_LTI][j] - gPeakLTICr->m_Peaking_LTI[i].xp2[e_LTI][j];
            Ydist = gPeakLTICr->m_Peaking_LTI[i].yp1[e_LTI][j] - gPeakLTICr->m_Peaking_LTI[i].yp2[e_LTI][j];
            gPeakLTICr->m_Peaking_LTI[i].mp2[e_LTI][j] = ComputeSlope(xDist<<2, Ydist<<6);

            gPeakLTICr->m_Peaking_LTI[i].H_Peaking_HP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].H_Peaking_BP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].H_Peaking_EP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].H_Peaking_Negative_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].H_Lti_Negative_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].V_Peaking_BP_3_tap_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].V_Peaking_BP_5_tap_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].H_Peaking_Coring[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Peaking_Post_Coring[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].V_Peaking_Coring[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Peaking_Threshold[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].LTI_HP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].LTI_BP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].LTI_EP_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].LTI_Stepness_Filter = 0;
            gPeakLTICr->m_Peaking_LTI[i].DLTI_Coring[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].DLTI_Threshold[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].DeOvershot_Sel[e_Peaking] = FALSE;
            gPeakLTICr->m_Peaking_LTI[i].DeOvershot_Sel[e_LTI] = FALSE;
            gPeakLTICr->m_Peaking_LTI[i].Max_Clip[e_Peaking][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Max_Clip[e_LTI][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Max_Gain[e_Peaking][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Max_Gain[e_LTI][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Min_Clip[e_Peaking][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Min_Clip[e_LTI][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Min_Gain[e_Peaking][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Min_Gain[e_LTI][j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Peaking_H_Residual[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Peaking_V_Residual[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].Peaking_Different_TH[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].DLTI_H_Residual[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].HP_2D_3_Tap_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].HP_2D_5_Tap_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].HP_2D_Coring[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].BP_2D_7_Tap_Gain[j] = 0;
            gPeakLTICr->m_Peaking_LTI[i].BP_2D_9_Tap_Gain[j] = 0;
        }
    }

    m_nPtSelLTI = 0;
    m_nPtSelPeaking = 0;
	
}


void PEAK_LTI_CR::UpdateUI(int nID, int nItem)
{
    CComboBox* pPeakingDLTISharpModeSel = (CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT);

    Set_TableVar_to_LocalVar();
    
    if (nID == IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT || nItem == ID_ALL)
    {
        ((CComboBox*)GetDlgItem(IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT))->SetCurSel(m_2D_Sharp_Sel);
    }

    if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
    {
        ((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_DLTI_Stepness_Filter);
    }

    if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
    {
        ((CComboBox*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCurSel(m_DeOvershot_Peaking_Sel);
    }

    if (nID == IDC_PEAKLTI_DLTI_SELECTION ||  nID == IDC_EDIT_COLOR_SATURATION_TH_1 || nItem == ID_ALL)
    {
        ((CComboBox*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCurSel(m_DeOvershot_DLTI_Sel);
    }

    if (nID == IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER))->SetCheck(m_H_Peaking_Fixed_Filter);
    }

    if (nID == IDC_CHECK_PEAKLTI_PEAKING_EN || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_PEAKING_EN))->SetCheck(m_Peaking_en);
    }

    if (nID == IDC_CHECK_PEAKLTI_LTI_EN || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_CHECK_PEAKLTI_LTI_EN))->SetCheck(m_LTI_en);
    }

    if (nID == IDC_PEAKING_LP_FILTER_PRE || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_PRE))->SetCheck(m_Peaking_LP_Filter_Pre);
    }

    if (nID == IDC_PEAKING_LP_FILTER_POST || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_PEAKING_LP_FILTER_POST))->SetCheck(m_Peaking_LP_Filter_Post);
    }

    if(nID == IDC_RADIO_PEAKING_HP_TAP || nID == IDC_RADIO_PEAKING_HP_5_TAP || nItem ==  ID_ALL)
    {		
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_TAP))->SetCheck(0 == m_Peaking_HP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_HP_5_TAP))->SetCheck(1 == m_Peaking_HP_Tap);	
    }

    if(nID == IDC_RADIO_PEAKING_BP_TAP || nID == IDC_RADIO_PEAKING_BP_9_TAP || nItem ==  ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_TAP))->SetCheck(0 == m_Peaking_BP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_BP_9_TAP))->SetCheck(1 == m_Peaking_BP_Tap);	
    }

    if(nID == IDC_RADIO_PEAKING_EP_TAP || nID == IDC_RADIO_PEAKING_EP_13_TAP || nItem ==  ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_TAP))->SetCheck(0 == m_Peaking_EP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_PEAKING_EP_13_TAP))->SetCheck(1 == m_Peaking_EP_Tap);
    }

    if (nID == IDC_DLTI_LP_FILTER_PRE || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_PRE))->SetCheck(m_DLTI_Pre_LP_Filter);
    }

    if (nID == IDC_DLTI_LP_FILTER_POST || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_DLTI_LP_FILTER_POST))->SetCheck(m_DLTI_Post_LP_Filter);
    }

    if(nID == IDC_RADIO_DLTI_HP_TAP || nID == IDC_RADIO_DLTI_HP_5_TAP || nItem ==  ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_TAP))->SetCheck(0 == m_DLTI_HP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_HP_5_TAP))->SetCheck(1 == m_DLTI_HP_Tap);
    }

    if(nID == IDC_RADIO_DLTI_BP_TAP || nID == IDC_RADIO_DLTI_BP_9_TAP || nItem ==  ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_TAP))->SetCheck(0 == m_DLTI_BP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_BP_9_TAP))->SetCheck(1 == m_DLTI_BP_Tap);
    }

    if(nID == IDC_RADIO_DLTI_EP_TAP || nID == IDC_RADIO_DLTI_EP_13_TAP || nItem ==  ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_TAP))->SetCheck(0 == m_DLTI_EP_Tap);
        ((CButton*)GetDlgItem(IDC_RADIO_DLTI_EP_13_TAP))->SetCheck(1 == m_DLTI_EP_Tap);
    }

    if (nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem == ID_ALL)
    {
        ((CComboBox*)GetDlgItem(IDC_PEAKLTI_STEPNESS_FILTER))->SetCurSel(m_DLTI_Stepness_Filter);
    }

    if (nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_PEAKLTI_PEAKING_SELECTION))->SetCheck(m_DeOvershot_Peaking_Sel);
    }

    if (nID == IDC_PEAKLTI_DLTI_SELECTION || nItem == ID_ALL)
    {
        ((CButton*)GetDlgItem(IDC_PEAKLTI_DLTI_SELECTION))->SetCheck(m_DeOvershot_DLTI_Sel);
    }

    if(nID == IDC_SPIN_PEAKING_BP_GAIN || nID == IDC_EDIT_PEAKING_BP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_H_Peaking_BP_Gain);
    }

    if(nID == IDC_SPIN_PEAKING_HP_GAIN || nID == IDC_EDIT_PEAKING_HP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_H_Peaking_HP_Gain);
    }

    if(nID == IDC_SPIN_PEAKING_EP_GAIN || nID == IDC_EDIT_PEAKING_EP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_H_Peaking_EP_Gain);
    }

    if(nID == IDC_SPIN_PEAKING_NEGATIVE_GAIN || nID == IDC_EDIT_PEAKING_NEGATIVE_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_H_Peaking_Negative_Gain);
    }

    if(nID == IDC_SPIN_LTI_CR_NEGATIVE_GAIN || nID == IDC_EDIT_LTI_CR_NEGATIVE_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_LTI_CR_NEGATIVE_GAIN, m_H_Lti_Negative_Gain);
    }    

    if(nID == IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_V_Peaking_BP_3_Tap_Gain);
    }

    if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_V_Peaking_BP_5_Tap_Gain);
    }

    if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_V_Peaking_BP_5_Tap_Gain);
    }

    if(nID == IDC_SPIN_2D_HP_3_TAP_GAIN || nID == IDC_EDIT_2D_HP_3_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_2D_HP_3_Tap_Gain);
    }

    if(nID == IDC_SPIN_2D_HP_5_TAP_GAIN || nID == IDC_EDIT_2D_HP_5_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_2D_HP_5_Tap_Gain);
    }

    if(nID == IDC_SPIN_2D_BP_7_TAP_GAIN || nID == IDC_EDIT_2D_BP_7_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_2D_BP_7_Tap_Gain);
    }

    if(nID == IDC_SPIN_2D_BP_9_TAP_GAIN || nID == IDC_EDIT_2D_BP_9_TAP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_2D_BP_9_Tap_Gain);
    }

    if(nID == IDC_SPIN_DLTI_HP_GAIN || nID == IDC_EDIT_DLTI_HP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DLTI_HP_Gain);
    }

    if(nID == IDC_SPIN_DLTI_BP_GAIN || nID == IDC_EDIT_DLTI_BP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DLTI_BP_Gain);
    }

    if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DLTI_EP_Gain);
    }

    if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DLTI_EP_Gain);
    }

    if(nID == IDC_SPIN_H_PEAKING_CORING || nID == IDC_EDIT_H_PEAKING_CORING || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_H_Peaking_Coring);
    }

    if(nID == IDC_SPIN_PEAKING_POST_CORING || nID == IDC_EDIT_PEAKING_POST_CORING || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_Peaking_Post_Coring);
    }

    if(nID == IDC_SPIN_V_PEAKING_CORING || nID == IDC_EDIT_V_PEAKING_CORING || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_V_Peaking_Coring);
    }

    if(nID == IDC_SPIN_2D_CORING || nID == IDC_EDIT_2D_CORING || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_2D_CORING, m_2D_Coring);
    }

    if(nID == IDC_SPIN_DLTI_CORING || nID == IDC_EDIT_DLTI_CORING || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DLTI_Coring);
    }

    if(nID == IDC_SPIN_PEAKING_MAX_CLIP || nID == IDC_EDIT_PEAKING_MAX_CLIP || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_Peaking_Max_Clip);
    }

    if(nID == IDC_SPIN_PEAKING_MIN_CLIP || nID == IDC_EDIT_PEAKING_MIN_CLIP || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_Peaking_Min_Clip);
    }

    if(nID == IDC_SPIN_DLTI_MAX_CLIP || nID == IDC_EDIT_DLTI_MAX_CLIP || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DLTI_Max_Clip);
    }

    if(nID == IDC_SPIN_DLTI_MIN_CLIP || nID == IDC_EDIT_DLTI_MIN_CLIP || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DLTI_Min_Clip);
    }

    if(nID == IDC_SPIN_PEAKING_DIFFERENT_TH || nID == IDC_EDIT_PEAKING_DIFFERENT_TH || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_Peaking_Different_TH);
    }

    if(nID == IDC_SPIN_PEAKING_THRESHOLD || nID == IDC_EDIT_PEAKING_THRESHOLD || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_Peaking_Threshold);
    }

    if(nID == IDC_SPIN_DLTI_THRESHOLD || nID == IDC_EDIT_DLTI_THRESHOLD || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DLTI_Threshold);
    }

    if(nID == IDC_SPIN_PEAKING_MAX_GAIN || nID == IDC_EDIT_PEAKING_MAX_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_Peaking_Max_Gain);
    }

    if(nID == IDC_SPIN_PEAKING_MIN_GAIN || nID == IDC_EDIT_PEAKING_MIN_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_Peaking_Min_Gain);
    }

    if(nID == IDC_SPIN_DLTI_MAX_GAIN || nID == IDC_EDIT_DLTI_MAX_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DLTI_Max_Gain);
    }

    if(nID == IDC_SPIN_DLTI_MIN_GAIN || nID == IDC_EDIT_DLTI_MIN_GAIN || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DLTI_Min_Gain);
    }

    if(nID == IDC_SPIN_PEAKING_H_RESIDUAL || nID == IDC_EDIT_PEAKING_H_RESIDUAL || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_Peaking_H_Residual);
    }

    if(nID == IDC_SPIN_PEAKING_V_RESIDUAL || nID == IDC_EDIT_PEAKING_V_RESIDUAL || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_Peaking_V_Residual);
    }

    if(nID == IDC_SPIN_DLTI_H_RESIDUAL || nID == IDC_EDIT_DLTI_H_RESIDUAL || nItem ==  ID_ALL)
    {
        SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DLTI_H_Residual);
    }
}

void PEAK_LTI_CR::SetValue(int nID, int nItem)
{
	int xDist, Ydist;
	int iSrcIdx = gPeakLTICr->m_PEAKLTI_SrcIdxSel;
	int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;

	if(nID == IDC_CHECK_PEAKING_LTI_SYNC)
	{
		nItem = ID_ALL;
	}

	if(nID == IDC_COMBO_PEAKING_LTI_2D_SHARPNESS_SELECT || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_slr_2d_sel_sp, (g_CFrmConnect->ReadByteByAddr(reg_slr_2d_sel_sp)&0xfe) + m_2D_Sharp_Sel);
	}

	if(nID == IDC_FRAME_PEAK_LTI_PEAKING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp0_peak_cr, PeakingX[iStrength][0]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp1_peak_cr, PeakingX[iStrength][1]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp2_peak_cr, PeakingX[iStrength][2]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp3_peak_cr, PeakingX[iStrength][3]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp0_peak_cr, PeakingY[iStrength][0]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp1_peak_cr, PeakingY[iStrength][1]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp2_peak_cr, PeakingY[iStrength][3]);

		xDist = PeakingX[iStrength][1] - PeakingX[iStrength][0];
		Ydist = PeakingY[iStrength][1] - PeakingY[iStrength][0];
		g_CFrmConnect->WriteRegByAddr(reg_sharpness_mp1_peak_cr, ComputeSlope(xDist<<2, Ydist<<6));

		xDist = PeakingX[iStrength][3] - PeakingX[iStrength][2];
		Ydist = PeakingY[iStrength][1] - PeakingY[iStrength][3];
		g_CFrmConnect->WriteRegByAddr(reg_sharpness_mp2_peak_cr, ComputeSlope(xDist<<2, Ydist<<6));
	}

	if(nID == IDC_FRAME_PEAK_LTI_LTI || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp0_lti_cr, LtiX[iStrength][0]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp1_lti_cr, LtiX[iStrength][1]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp2_lti_cr, LtiX[iStrength][2]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_xp3_lti_cr, LtiX[iStrength][3]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp0_lti_cr, LtiY[iStrength][0]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp1_lti_cr, LtiY[iStrength][1]);
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_yp2_lti_cr, LtiY[iStrength][3]);

		xDist = LtiX[iStrength][1] - LtiX[iStrength][0];
		Ydist = LtiY[iStrength][1] - LtiY[iStrength][0];
		g_CFrmConnect->WriteRegByAddr(reg_sharpness_mp1_lti_cr, ComputeSlope(xDist<<2, Ydist<<6));

		xDist = LtiX[iStrength][3] - LtiX[iStrength][2];
		Ydist = LtiY[iStrength][1] - LtiY[iStrength][3];
		g_CFrmConnect->WriteRegByAddr(reg_sharpness_mp2_lti_cr, ComputeSlope(xDist<<2, Ydist<<6));
	}


	if(nID == IDC_CHECK_PEAKLTI_H_PEAKING_FIXED_FILTER || nItem ==  ID_ALL)
	{
		//HW ask to set d75f = 0 while enabled in tool, and set d75f to 0 while enabled in tool
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_filter_mode_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_filter_mode_peak1d)&0xfb)+((!m_H_Peaking_Fixed_Filter)<<2));
	}

	if(nID == IDC_CHECK_PEAKLTI_PEAKING_EN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_slr_sharpness_peak_en, (g_CFrmConnect->ReadByteByAddr(reg_slr_sharpness_peak_en)&0xfb)+(m_Peaking_en<<2));
	}

	if(nID == IDC_CHECK_PEAKLTI_LTI_EN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_slr_sharpness_lti_en, (g_CFrmConnect->ReadByteByAddr(reg_slr_sharpness_lti_en)&0xfb)+(m_LTI_en<<2));
	}

	if(nID == IDC_PEAKING_LP_FILTER_PRE || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_low_pass_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_low_pass_peak1d)&0xfb)+(m_Peaking_LP_Filter_Pre<<2));
	}

	if(nID == IDC_PEAKING_LP_FILTER_POST || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_abs_lp_en_peak, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_abs_lp_en_peak)&0xfb)+(m_Peaking_LP_Filter_Post<<2));
	}

	if(nID == IDC_RADIO_PEAKING_HP_TAP || nID == IDC_RADIO_PEAKING_HP_5_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_hp_sel_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hp_sel_peak1d)&0xfb)+(m_Peaking_HP_Tap<<2));
	}

	if(nID == IDC_RADIO_PEAKING_BP_TAP || nID == IDC_RADIO_PEAKING_BP_9_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_bp_sel_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_bp_sel_peak1d)&0xfb)+(m_Peaking_BP_Tap<<2));
	}

	if(nID == IDC_RADIO_PEAKING_EP_TAP || nID == IDC_RADIO_PEAKING_EP_13_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ep_sel_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ep_sel_peak1d)&0xfb)+(m_Peaking_EP_Tap<<2));
	}

	if(nID == IDC_DLTI_LP_FILTER_PRE || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_low_pass_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_low_pass_lti)&0xfb)+(m_DLTI_Pre_LP_Filter<<2));
	}

	if(nID == IDC_DLTI_LP_FILTER_POST || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_abs_lp_en_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_abs_lp_en_lti)&0xfb)+(m_DLTI_Post_LP_Filter<<2));
	}

	if(nID == IDC_RADIO_DLTI_HP_TAP || nID == IDC_RADIO_DLTI_HP_5_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_hp_sel_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hp_sel_lti)&0xfb)+(m_DLTI_HP_Tap<<2));
	}

	if(nID == IDC_RADIO_DLTI_BP_TAP || nID == IDC_RADIO_DLTI_BP_9_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_bp_sel_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_bp_sel_lti)&0xfb)+(m_DLTI_BP_Tap<<2));
	}

	if(nID == IDC_RADIO_DLTI_EP_TAP || nID == IDC_RADIO_DLTI_EP_13_TAP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ep_sel_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ep_sel_lti)&0xfb)+(m_DLTI_EP_Tap<<2));
	}

	if(nID == IDC_PEAKLTI_STEPNESS_FILTER || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_st_sel, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_st_sel)&0xcf)+(m_DLTI_Stepness_Filter<<4));
	}

	if(nID == IDC_PEAKLTI_PEAKING_SELECTION || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_deovst_new_method_peak, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_deovst_new_method_peak)&0xfb)+(m_DeOvershot_Peaking_Sel<<2));
	}

	if(nID == IDC_PEAKLTI_DLTI_SELECTION || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_deovst_new_method_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_deovst_new_method_lti)&0xfb)+(m_DeOvershot_DLTI_Sel<<2));
	}

	if(nID == IDC_SPIN_PEAKING_HP_GAIN || nID == IDC_EDIT_PEAKING_HP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_peak1d)&0x0f)+(m_H_Peaking_HP_Gain<<4));
	}

	if(nID == IDC_SPIN_PEAKING_BP_GAIN || nID == IDC_EDIT_PEAKING_BP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_bp_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp_peak1d)&0x0f)+(m_H_Peaking_BP_Gain<<4));
	}

	if(nID == IDC_SPIN_PEAKING_EP_GAIN || nID == IDC_EDIT_PEAKING_EP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_ep_peak1d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_ep_peak1d)&0x0f)+(m_H_Peaking_EP_Gain<<4));
	}

	if(nID == IDC_SPIN_PEAKING_NEGATIVE_GAIN || nID == IDC_EDIT_PEAKING_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_neg_peak, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_neg_peak)&0x0f)+(m_H_Peaking_Negative_Gain<<4));
	}

	if(nID == IDC_SPIN_LTI_CR_NEGATIVE_GAIN || nID == IDC_EDIT_LTI_CR_NEGATIVE_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_lti_gain_neg_peak, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_lti_gain_neg_peak)&0x0f)+(m_H_Lti_Negative_Gain<<4));
	}    

	if(nID == IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp_v31, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_v31)&0x0f)+(m_V_Peaking_BP_3_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN || nID == IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp_v51, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_v51)&0x0f)+(m_V_Peaking_BP_5_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_2D_HP_3_TAP_GAIN || nID == IDC_EDIT_2D_HP_3_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp0_peak2d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp0_peak2d)&0x0f)+(m_2D_HP_3_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_2D_HP_5_TAP_GAIN || nID == IDC_EDIT_2D_HP_5_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp1_peak2d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp1_peak2d)&0x0f)+(m_2D_HP_5_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_2D_BP_7_TAP_GAIN || nID == IDC_EDIT_2D_BP_7_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_bp0_peak2d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp0_peak2d)&0x0f)+(m_2D_BP_7_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_2D_BP_9_TAP_GAIN || nID == IDC_EDIT_2D_BP_9_TAP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_bp1_peak2d, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp1_peak2d)&0x0f)+(m_2D_BP_9_Tap_Gain<<4));
	}

	if(nID == IDC_SPIN_DLTI_HP_GAIN || nID == IDC_EDIT_DLTI_HP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_hp_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_lti)&0x0f)+(m_DLTI_HP_Gain<<4));
	}

	if(nID == IDC_SPIN_DLTI_BP_GAIN || nID == IDC_EDIT_DLTI_BP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_bp_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp_lti)&0x0f)+(m_DLTI_BP_Gain<<4));
	}

	if(nID == IDC_SPIN_DLTI_EP_GAIN || nID == IDC_EDIT_DLTI_EP_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_gain_ep_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_ep_lti)&0x0f)+(m_DLTI_EP_Gain<<4));
	}

	if(nID == IDC_SPIN_H_PEAKING_CORING || nID == IDC_EDIT_H_PEAKING_CORING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_coring_peak1d_cr, m_H_Peaking_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_POST_CORING || nID == IDC_EDIT_PEAKING_POST_CORING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_coring_peak_cr, m_Peaking_Post_Coring);
	}

	if(nID == IDC_SPIN_V_PEAKING_CORING || nID == IDC_EDIT_V_PEAKING_CORING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_coring_peakv_cr, m_V_Peaking_Coring);
	}

	if(nID == IDC_SPIN_2D_CORING || nID == IDC_EDIT_2D_CORING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_coring_peak2d_cr, m_2D_Coring);
	}

	if(nID == IDC_SPIN_DLTI_CORING || nID == IDC_EDIT_DLTI_CORING || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_coring_lti_cr, m_DLTI_Coring);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_CLIP || nID == IDC_EDIT_PEAKING_MAX_CLIP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_over_max_peak_cr, m_Peaking_Max_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_CLIP || nID == IDC_EDIT_PEAKING_MIN_CLIP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_over_min_peak_cr, m_Peaking_Min_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MAX_CLIP || nID == IDC_EDIT_DLTI_MAX_CLIP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_over_max_lti_cr, m_DLTI_Max_Clip);
	}

	if(nID == IDC_SPIN_DLTI_MIN_CLIP || nID == IDC_EDIT_DLTI_MIN_CLIP || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_over_min_lti_cr, m_DLTI_Min_Clip);
	}

	if(nID == IDC_SPIN_PEAKING_DIFFERENT_TH || nID == IDC_EDIT_PEAKING_DIFFERENT_TH || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_adjcent_diff_th_cr, m_Peaking_Different_TH);
	}

	if(nID == IDC_SPIN_PEAKING_THRESHOLD || nID == IDC_EDIT_PEAKING_THRESHOLD || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_hi_coring_peak_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hi_coring_peak_cr)&0x80)+m_Peaking_Threshold);
	}

	if(nID == IDC_SPIN_DLTI_THRESHOLD || nID == IDC_EDIT_DLTI_THRESHOLD || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_hi_coring_lti_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hi_coring_lti_cr)&0x80)+m_DLTI_Threshold);
	}

	if(nID == IDC_SPIN_PEAKING_MAX_GAIN || nID == IDC_EDIT_PEAKING_MAX_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ovst_gain_max_peak_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_max_peak_cr)&0xf8)+m_Peaking_Max_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_MIN_GAIN || nID == IDC_EDIT_PEAKING_MIN_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ovst_gain_min_peak_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_min_peak_cr)&0xf8)+m_Peaking_Min_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MAX_GAIN || nID == IDC_EDIT_DLTI_MAX_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ovst_gain_max_lti_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_max_lti_cr)&0xf8)+m_DLTI_Max_Gain);
	}

	if(nID == IDC_SPIN_DLTI_MIN_GAIN || nID == IDC_EDIT_DLTI_MIN_GAIN || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_ovst_gain_min_lti_cr, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_min_lti_cr)&0xf8)+m_DLTI_Min_Gain);
	}

	if(nID == IDC_SPIN_PEAKING_H_RESIDUAL || nID == IDC_EDIT_PEAKING_H_RESIDUAL || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_hs_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_hs_lr_tap)&0xc7)+(m_Peaking_H_Residual<<3));
	}

	if(nID == IDC_SPIN_PEAKING_V_RESIDUAL || nID == IDC_EDIT_PEAKING_V_RESIDUAL || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_vs_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_vs_lr_tap)&0xf3)+(m_Peaking_V_Residual<<2));
	}

	if(nID == IDC_SPIN_DLTI_H_RESIDUAL || nID == IDC_EDIT_DLTI_H_RESIDUAL || nItem ==  ID_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_hs_lr_tap_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_hs_lr_tap_lti)&0xc7)+(m_DLTI_H_Residual<<3));
	}

	UpdateTapSetting();

}

void PEAK_LTI_CR::UpdateTapSetting(void)
{
	//H peaking
	H_Peaking_Tap_Num = 1;
	V_Peaking_Tap_Num = 1;
	DLTI_Tap_Num = 1;
	Peaking_2D_Tap_Num = 1;

	if(m_H_Peaking_EP_Gain != 0)
	{
		if(m_Peaking_EP_Tap == EP_11_TAP)
		{
			H_Peaking_Tap_Num = 5;	
		}
		else
		{
			H_Peaking_Tap_Num = 6;	
		}
	}
	else if(m_H_Peaking_EP_Gain == 0 && m_H_Peaking_BP_Gain != 0)
	{
		if(m_Peaking_BP_Tap == BP_7_TAP)
		{
			H_Peaking_Tap_Num = 3;	
		}
		else
		{
			H_Peaking_Tap_Num = 4;	
		}
	}
	else if(m_H_Peaking_EP_Gain == 0 && m_H_Peaking_BP_Gain == 0 && m_H_Peaking_HP_Gain != 0)
	{
		if(m_Peaking_HP_Tap == HP_3_TAP)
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
		if(m_2D_HP_5_Tap_Gain != 0)
		{
			H_Peaking_Tap_Num = 2;	
		}
		else
		{
			H_Peaking_Tap_Num = 1;	
		}	
	}

	// 2D
	if(m_2D_BP_9_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 4;
	}
	else if(m_2D_BP_9_Tap_Gain == 0 && m_2D_BP_7_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 3;
	}
	else if(m_2D_BP_9_Tap_Gain == 0 && m_2D_BP_7_Tap_Gain == 0 && m_2D_HP_5_Tap_Gain != 0)
	{
		Peaking_2D_Tap_Num = 2;
	}
	else
	{
		Peaking_2D_Tap_Num = 1;
	}


	//DLTI
	if(m_DLTI_EP_Gain != 0)
	{
		if(m_DLTI_EP_Tap == EP_11_TAP)
		{
			DLTI_Tap_Num = 5;	
		}
		else
		{
			DLTI_Tap_Num = 6;	
		}
	}
	else if(m_DLTI_EP_Gain == 0 && m_DLTI_BP_Gain != 0)
	{
		if(m_DLTI_BP_Tap == BP_7_TAP)
		{
			DLTI_Tap_Num = 3;	
		}
		else
		{
			DLTI_Tap_Num = 4;	
		}
	}
	else if(m_H_Peaking_EP_Gain == 0 && m_H_Peaking_BP_Gain == 0 && m_H_Peaking_HP_Gain != 0)
	{
		if(m_Peaking_HP_Tap == HP_3_TAP)
		{
			DLTI_Tap_Num = 1;	
		}
		else
		{
			DLTI_Tap_Num = 2;	
		}
	}

	//V Peaing
	if(m_V_Peaking_BP_5_Tap_Gain != 0)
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

	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_lr_tap)&0xf8)+((H_Peaking_Tap_Num > Peaking_2D_Tap_Num)? H_Peaking_Tap_Num : Peaking_2D_Tap_Num));
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_h_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_h_lr_tap)&0xf8)+((H_Peaking_Tap_Num > Peaking_2D_Tap_Num)? H_Peaking_Tap_Num : Peaking_2D_Tap_Num));
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_v_lr_tap, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_v_lr_tap)&0xfc)+V_Peaking_Tap_Num);
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_lr_tap_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_lr_tap_lti)&0xf8)+DLTI_Tap_Num);
	g_CFrmConnect->WriteByteByAddr(reg_sharpness_max_min_h_lr_tap_lti, (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_h_lr_tap_lti)&0xf8)+DLTI_Tap_Num);

}

void PEAK_LTI_CR::Draw(BOOL index) 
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

void PEAK_LTI_CR::DrawFG(CMemDCEx &MemDC,BOOL index)
{
    int i,j;
    int x[4],y[4];
    int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;
	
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

void PEAK_LTI_CR::DrawBG(CMemDCEx &MemDC)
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


void PEAK_LTI_CR::Set_TableVar_to_LocalVar(void)
{
	int SrcIdx = gPeakLTICr->m_PEAKLTI_SrcIdxSel;
	int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;
	m_2D_Sharp_Sel = gPeakLTICr->m_Peaking_LTI[SrcIdx].Sharp_Select;

	PeakingX[iStrength][0] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp0[e_Peaking][iStrength];
	PeakingX[iStrength][1] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp1[e_Peaking][iStrength];
	PeakingX[iStrength][2] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp2[e_Peaking][iStrength];
	PeakingX[iStrength][3] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp3[e_Peaking][iStrength];
	PeakingY[iStrength][0] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp0[e_Peaking][iStrength];
	PeakingY[iStrength][1] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp1[e_Peaking][iStrength];
	PeakingY[iStrength][2] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp1[e_Peaking][iStrength];
	PeakingY[iStrength][3] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp2[e_Peaking][iStrength];

	LtiX[iStrength][0] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp0[e_LTI][iStrength];
	LtiX[iStrength][1] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp1[e_LTI][iStrength];
	LtiX[iStrength][2] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp2[e_LTI][iStrength];
	LtiX[iStrength][3] = gPeakLTICr->m_Peaking_LTI[SrcIdx].xp3[e_LTI][iStrength];
	LtiY[iStrength][0] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp0[e_LTI][iStrength];
	LtiY[iStrength][1] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp1[e_LTI][iStrength];
	LtiY[iStrength][2] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp1[e_LTI][iStrength];
	LtiY[iStrength][3] = gPeakLTICr->m_Peaking_LTI[SrcIdx].yp2[e_LTI][iStrength];

	//Peaking
	m_Peaking_en = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_en;
	m_H_Peaking_Fixed_Filter = !(gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_Fixed_Filter);
	gPeakLTICr->m_H_Peaking_HP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_HP_Gain[iStrength];
	gPeakLTICr->m_H_Peaking_BP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_BP_Gain[iStrength];
	gPeakLTICr->m_H_Peaking_EP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_EP_Gain[iStrength];
	gPeakLTICr->m_H_Peaking_Negative_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_Negative_Gain[iStrength];

	gPeakLTICr->m_Peaking_HP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_HP_Tap;
	gPeakLTICr->m_Peaking_BP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_BP_Tap;
	gPeakLTICr->m_Peaking_EP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_EP_Tap;
	
	gPeakLTICr->m_V_Peaking_BP_3_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].V_Peaking_BP_3_tap_Gain[iStrength];
	gPeakLTICr->m_V_Peaking_BP_5_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].V_Peaking_BP_5_tap_Gain[iStrength];

	gPeakLTICr->m_Peaking_LP_Filter_Pre = gPeakLTICr->m_Peaking_LTI[SrcIdx].PreLPFilter[e_Peaking];
	gPeakLTICr->m_Peaking_LP_Filter_Post = gPeakLTICr->m_Peaking_LTI[SrcIdx].PostLPFilter[e_Peaking];

	gPeakLTICr->m_H_Peaking_Coring = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Peaking_Coring[iStrength];
	gPeakLTICr->m_Peaking_Post_Coring = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_Post_Coring[iStrength];
	gPeakLTICr->m_V_Peaking_Coring = gPeakLTICr->m_Peaking_LTI[SrcIdx].V_Peaking_Coring[iStrength];
	gPeakLTICr->m_Peaking_Threshold = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_Threshold[iStrength];
	m_2D_HP_3_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].HP_2D_3_Tap_Gain[iStrength];
	m_2D_HP_5_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].HP_2D_5_Tap_Gain[iStrength];
	m_2D_Coring = gPeakLTICr->m_Peaking_LTI[SrcIdx].HP_2D_Coring[iStrength];
	m_2D_BP_7_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].BP_2D_7_Tap_Gain[iStrength];
	m_2D_BP_9_Tap_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].BP_2D_9_Tap_Gain[iStrength];


	//DLTI
	m_LTI_en = gPeakLTICr->m_Peaking_LTI[SrcIdx].LTI_en;
	gPeakLTICr->m_DLTI_HP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].LTI_HP_Gain[iStrength];
	gPeakLTICr->m_DLTI_BP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].LTI_BP_Gain[iStrength];
	gPeakLTICr->m_DLTI_EP_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].LTI_EP_Gain[iStrength];
	gPeakLTICr->m_H_Lti_Negative_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].H_Lti_Negative_Gain[iStrength];    

	gPeakLTICr->m_DLTI_HP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_HP_Tap;
	gPeakLTICr->m_DLTI_BP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_BP_Tap;
	gPeakLTICr->m_DLTI_EP_Tap = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_EP_Tap;

	gPeakLTICr->m_DLTI_Pre_LP_Filter = gPeakLTICr->m_Peaking_LTI[SrcIdx].PreLPFilter[e_LTI];
	gPeakLTICr->m_DLTI_Post_LP_Filter = gPeakLTICr->m_Peaking_LTI[SrcIdx].PostLPFilter[e_LTI];

	gPeakLTICr->m_DLTI_Stepness_Filter = gPeakLTICr->m_Peaking_LTI[SrcIdx].LTI_Stepness_Filter;
	gPeakLTICr->m_DLTI_Coring = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_Coring[iStrength];
	gPeakLTICr->m_DLTI_Threshold = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_Threshold[iStrength];

	m_DeOvershot_Peaking_Sel = gPeakLTICr->m_Peaking_LTI[SrcIdx].DeOvershot_Sel[e_Peaking];
	m_DeOvershot_DLTI_Sel = gPeakLTICr->m_Peaking_LTI[SrcIdx].DeOvershot_Sel[e_LTI];

	m_Peaking_Max_Clip = gPeakLTICr->m_Peaking_LTI[SrcIdx].Max_Clip[e_Peaking][iStrength];
	m_Peaking_Max_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].Max_Gain[e_Peaking][iStrength];
	m_Peaking_Min_Clip = gPeakLTICr->m_Peaking_LTI[SrcIdx].Min_Clip[e_Peaking][iStrength];
	m_Peaking_Min_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].Min_Gain[e_Peaking][iStrength];

	m_DLTI_Max_Clip = gPeakLTICr->m_Peaking_LTI[SrcIdx].Max_Clip[e_LTI][iStrength];
	m_DLTI_Max_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].Max_Gain[e_LTI][iStrength];
	m_DLTI_Min_Clip = gPeakLTICr->m_Peaking_LTI[SrcIdx].Min_Clip[e_LTI][iStrength];
	m_DLTI_Min_Gain = gPeakLTICr->m_Peaking_LTI[SrcIdx].Min_Gain[e_LTI][iStrength];

	m_Peaking_H_Residual = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_H_Residual[iStrength];
	m_Peaking_V_Residual = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_V_Residual[iStrength];
	m_Peaking_Different_TH = gPeakLTICr->m_Peaking_LTI[SrcIdx].Peaking_Different_TH[iStrength];
	m_DLTI_H_Residual = gPeakLTICr->m_Peaking_LTI[SrcIdx].DLTI_H_Residual[iStrength];
	
}


void PEAK_LTI_CR::Set_LocalVar_to_TableVar(void)
{
	int iSrcIdx = gPeakLTICr->m_PEAKLTI_SrcIdxSel;
	int xDist, Ydist;
	int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;
	m_Peaking_LTI[iSrcIdx].Sharp_Select = m_2D_Sharp_Sel;

	m_Peaking_LTI[iSrcIdx].xp0[e_Peaking][iStrength]= PeakingX[iStrength][0];
	m_Peaking_LTI[iSrcIdx].xp1[e_Peaking][iStrength]= PeakingX[iStrength][1];
	m_Peaking_LTI[iSrcIdx].xp2[e_Peaking][iStrength]= PeakingX[iStrength][2];
	m_Peaking_LTI[iSrcIdx].xp3[e_Peaking][iStrength]= PeakingX[iStrength][3];
	m_Peaking_LTI[iSrcIdx].yp0[e_Peaking][iStrength]= PeakingY[iStrength][0];
	m_Peaking_LTI[iSrcIdx].yp1[e_Peaking][iStrength]= PeakingY[iStrength][1];
	m_Peaking_LTI[iSrcIdx].yp2[e_Peaking][iStrength]= PeakingY[iStrength][3];
	
	xDist = PeakingX[iStrength][1] - PeakingX[iStrength][0];
	Ydist = PeakingY[iStrength][1] - PeakingY[iStrength][0];
	
	m_Peaking_LTI[iSrcIdx].mp1[e_Peaking][iStrength] = ComputeSlope(xDist<<2, Ydist<<6);
	
	xDist = PeakingX[iStrength][3] - PeakingX[iStrength][2];
	Ydist = PeakingY[iStrength][2] - PeakingY[iStrength][3];
	m_Peaking_LTI[iSrcIdx].mp2[e_Peaking][iStrength] = ComputeSlope(xDist<<2, Ydist<<6);

	m_Peaking_LTI[iSrcIdx].xp0[e_LTI][iStrength] = LtiX[iStrength][0];
	m_Peaking_LTI[iSrcIdx].xp1[e_LTI][iStrength] = LtiX[iStrength][1];
	m_Peaking_LTI[iSrcIdx].xp2[e_LTI][iStrength] = LtiX[iStrength][2];
	m_Peaking_LTI[iSrcIdx].xp3[e_LTI][iStrength] = LtiX[iStrength][3];
	m_Peaking_LTI[iSrcIdx].yp0[e_LTI][iStrength] = LtiY[iStrength][0];
	m_Peaking_LTI[iSrcIdx].yp1[e_LTI][iStrength] = LtiY[iStrength][1];
	m_Peaking_LTI[iSrcIdx].yp2[e_LTI][iStrength] = LtiY[iStrength][3];
	
	xDist = LtiX[iStrength][1] - LtiX[iStrength][0];
	Ydist = LtiY[iStrength][1] - LtiY[iStrength][0];
	m_Peaking_LTI[iSrcIdx].mp1[e_LTI][iStrength] = ComputeSlope(xDist<<2, Ydist<<6);
	
	xDist = LtiX[iStrength][3] - LtiX[iStrength][2];
	Ydist = LtiY[iStrength][2] - LtiY[iStrength][3];
	m_Peaking_LTI[iSrcIdx].mp2[e_LTI][iStrength] = ComputeSlope(xDist<<2, Ydist<<6);

	m_Peaking_LTI[iSrcIdx].Peaking_en = m_Peaking_en;
	m_Peaking_LTI[iSrcIdx].LTI_en = m_LTI_en;
	m_Peaking_LTI[iSrcIdx].H_Peaking_Fixed_Filter = !(m_H_Peaking_Fixed_Filter);
	m_Peaking_LTI[iSrcIdx].H_Peaking_HP_Gain[iStrength] = m_H_Peaking_HP_Gain;
	m_Peaking_LTI[iSrcIdx].H_Peaking_BP_Gain[iStrength] = m_H_Peaking_BP_Gain;
	m_Peaking_LTI[iSrcIdx].H_Peaking_EP_Gain[iStrength] = m_H_Peaking_EP_Gain;
	m_Peaking_LTI[iSrcIdx].H_Peaking_Negative_Gain[iStrength] = m_H_Peaking_Negative_Gain;
	m_Peaking_LTI[iSrcIdx].H_Lti_Negative_Gain[iStrength] = m_H_Lti_Negative_Gain;
	m_Peaking_LTI[iSrcIdx].V_Peaking_BP_3_tap_Gain[iStrength] = m_V_Peaking_BP_3_Tap_Gain;
	m_Peaking_LTI[iSrcIdx].V_Peaking_BP_5_tap_Gain[iStrength] = m_V_Peaking_BP_5_Tap_Gain;
	m_Peaking_LTI[iSrcIdx].PreLPFilter[e_Peaking] = m_Peaking_LP_Filter_Pre;
	m_Peaking_LTI[iSrcIdx].PreLPFilter[e_LTI] = m_DLTI_Pre_LP_Filter;
	m_Peaking_LTI[iSrcIdx].PostLPFilter[e_Peaking] = m_Peaking_LP_Filter_Post;
	m_Peaking_LTI[iSrcIdx].PostLPFilter[e_LTI] = m_DLTI_Post_LP_Filter;
	m_Peaking_LTI[iSrcIdx].Peaking_HP_Tap = m_Peaking_HP_Tap;
	m_Peaking_LTI[iSrcIdx].Peaking_BP_Tap = m_Peaking_BP_Tap;
	m_Peaking_LTI[iSrcIdx].Peaking_EP_Tap = m_Peaking_EP_Tap;
	m_Peaking_LTI[iSrcIdx].H_Peaking_Coring[iStrength] = m_H_Peaking_Coring;
	m_Peaking_LTI[iSrcIdx].Peaking_Post_Coring[iStrength] = m_Peaking_Post_Coring;
	m_Peaking_LTI[iSrcIdx].V_Peaking_Coring[iStrength] = m_V_Peaking_Coring;
	m_Peaking_LTI[iSrcIdx].Peaking_Threshold[iStrength] = m_Peaking_Threshold;
	m_Peaking_LTI[iSrcIdx].DLTI_HP_Tap = m_DLTI_HP_Tap;
	m_Peaking_LTI[iSrcIdx].DLTI_BP_Tap = m_DLTI_BP_Tap;
	m_Peaking_LTI[iSrcIdx].DLTI_EP_Tap = m_DLTI_EP_Tap;
	m_Peaking_LTI[iSrcIdx].LTI_HP_Gain[iStrength] = m_DLTI_HP_Gain;
	m_Peaking_LTI[iSrcIdx].LTI_BP_Gain[iStrength] = m_DLTI_BP_Gain;
	m_Peaking_LTI[iSrcIdx].LTI_EP_Gain[iStrength] = m_DLTI_EP_Gain;
	m_Peaking_LTI[iSrcIdx].LTI_Stepness_Filter = m_DLTI_Stepness_Filter;
	m_Peaking_LTI[iSrcIdx].DLTI_Coring[iStrength] = m_DLTI_Coring;
	m_Peaking_LTI[iSrcIdx].DLTI_Threshold[iStrength] = m_DLTI_Threshold;
	m_Peaking_LTI[iSrcIdx].DeOvershot_Sel[e_Peaking] = m_DeOvershot_Peaking_Sel;
	m_Peaking_LTI[iSrcIdx].DeOvershot_Sel[e_LTI] = m_DeOvershot_DLTI_Sel;
	m_Peaking_LTI[iSrcIdx].Max_Clip[e_Peaking][iStrength] = m_Peaking_Max_Clip;
	m_Peaking_LTI[iSrcIdx].Max_Clip[e_LTI][iStrength] = m_DLTI_Max_Clip;
	m_Peaking_LTI[iSrcIdx].Max_Gain[e_Peaking][iStrength] = m_Peaking_Max_Gain;
	m_Peaking_LTI[iSrcIdx].Max_Gain[e_LTI][iStrength] = m_DLTI_Max_Gain;
	m_Peaking_LTI[iSrcIdx].Min_Clip[e_Peaking][iStrength] = m_Peaking_Min_Clip;
	m_Peaking_LTI[iSrcIdx].Min_Clip[e_LTI][iStrength] = m_DLTI_Min_Clip;
	m_Peaking_LTI[iSrcIdx].Min_Gain[e_Peaking][iStrength] = m_Peaking_Min_Gain;
	m_Peaking_LTI[iSrcIdx].Min_Gain[e_LTI][iStrength] = m_DLTI_Min_Gain;
	m_Peaking_LTI[iSrcIdx].Peaking_H_Residual[iStrength] = m_Peaking_H_Residual;
	m_Peaking_LTI[iSrcIdx].Peaking_V_Residual[iStrength] = m_Peaking_V_Residual;
	m_Peaking_LTI[iSrcIdx].Peaking_Different_TH[iStrength] = m_Peaking_Different_TH;
	m_Peaking_LTI[iSrcIdx].DLTI_H_Residual[iStrength] = m_DLTI_H_Residual;
	m_Peaking_LTI[iSrcIdx].HP_2D_3_Tap_Gain[iStrength] = m_2D_HP_3_Tap_Gain;
	m_Peaking_LTI[iSrcIdx].HP_2D_5_Tap_Gain[iStrength] = m_2D_HP_5_Tap_Gain;
	m_Peaking_LTI[iSrcIdx].HP_2D_Coring[iStrength] = m_2D_Coring;
	m_Peaking_LTI[iSrcIdx].BP_2D_7_Tap_Gain[iStrength] = m_2D_BP_7_Tap_Gain;
	m_Peaking_LTI[iSrcIdx].BP_2D_9_Tap_Gain[iStrength] = m_2D_BP_9_Tap_Gain;
	
}

void PEAK_LTI_CR::InitFromVIPTable(BOOL bFrom_VIP_Table)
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
}


void PEAK_LTI_CR::GetVarFromHw(void)
{
	int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;

	// Get data from HW register
	gPeakLTICr->PeakingX[iStrength][0] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp0_peak_cr);
	gPeakLTICr->PeakingX[iStrength][1] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp1_peak_cr);
	gPeakLTICr->PeakingX[iStrength][2] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp2_peak_cr);
	gPeakLTICr->PeakingX[iStrength][3] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp3_peak_cr);
	gPeakLTICr->PeakingY[iStrength][0] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp0_peak_cr);
	gPeakLTICr->PeakingY[iStrength][1] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp1_peak_cr);
	gPeakLTICr->PeakingY[iStrength][2] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp1_peak_cr);
	gPeakLTICr->PeakingY[iStrength][3] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp2_peak_cr);

	gPeakLTICr->LtiX[iStrength][0] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp0_lti_cr);
	gPeakLTICr->LtiX[iStrength][1] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp1_lti_cr);
	gPeakLTICr->LtiX[iStrength][2] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp2_lti_cr);
	gPeakLTICr->LtiX[iStrength][3] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_xp3_lti_cr);
	gPeakLTICr->LtiY[iStrength][0] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp0_lti_cr);
	gPeakLTICr->LtiY[iStrength][1] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp1_lti_cr);
	gPeakLTICr->LtiY[iStrength][2] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp1_lti_cr);
	gPeakLTICr->LtiY[iStrength][3] = g_CFrmConnect->ReadByteByAddr(reg_sharpness_yp2_lti_cr);

	m_2D_Sharp_Sel = g_CFrmConnect->ReadByteByAddr(reg_slr_2d_sel_sp) & 0x1;
	m_H_Peaking_Fixed_Filter = !(g_CFrmConnect->ReadByteByAddr(reg_sharpness_filter_mode_peak1d) & 0x4 );
	m_Peaking_en = (g_CFrmConnect->ReadByteByAddr(reg_slr_sharpness_peak_en) & 0x04)>>2;
	m_LTI_en = (g_CFrmConnect->ReadByteByAddr(reg_slr_sharpness_lti_en) & 0x04)>>2;
	m_Peaking_LP_Filter_Pre = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_low_pass_peak1d) & 0x04)>>2;
	m_Peaking_LP_Filter_Post = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_abs_lp_en_peak) & 0x04)>>2;
	m_Peaking_HP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hp_sel_peak1d) & 0x04)>>2;
	m_Peaking_BP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_bp_sel_peak1d) & 0x04)>>2;
	m_Peaking_EP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ep_sel_peak1d) & 0x04)>>2;
	m_DLTI_Pre_LP_Filter = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_low_pass_lti) & 0x04)>>2;
	m_DLTI_Post_LP_Filter = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_abs_lp_en_lti) & 0x04)>>2;
	m_DLTI_HP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_hp_sel_lti) & 0x04)>>2;
	m_DLTI_BP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_bp_sel_lti) & 0x04)>>2;
	m_DLTI_EP_Tap = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_ep_sel_lti) & 0x04)>>2;
	m_DLTI_Stepness_Filter = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_st_sel) & 0x30)>>4;
	m_DeOvershot_Peaking_Sel = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_deovst_new_method_peak) & 0x04)>>2;
	m_DeOvershot_DLTI_Sel = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_deovst_new_method_lti) & 0x04)>>2;
	m_H_Peaking_HP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_peak1d) & 0xf0)>>4;
	m_H_Peaking_BP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp_peak1d) & 0xf0)>>4;
	m_H_Peaking_EP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_ep_peak1d) & 0xf0)>>4;
	m_H_Peaking_Negative_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_neg_peak) & 0xf0)>>4;
	m_H_Lti_Negative_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_lti_gain_neg_peak) & 0xf0)>>4;
	m_V_Peaking_BP_3_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_v31) & 0xf0)>>4;
	m_V_Peaking_BP_5_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_v51) & 0xf0)>>4;
	m_2D_HP_3_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp0_peak2d) & 0xf0)>>4;
	m_2D_HP_5_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp1_peak2d) & 0xf0)>>4;
	m_2D_BP_7_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp0_peak2d) & 0xf0)>>4;
	m_2D_BP_9_Tap_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp1_peak2d) & 0xf0)>>4;
	m_DLTI_HP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_hp_lti) & 0xf0)>>4;
	m_DLTI_BP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_bp_lti) & 0xf0)>>4;
	m_DLTI_EP_Gain = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_gain_ep_lti) & 0xf0)>>4;
	m_H_Peaking_Coring = g_CFrmConnect->ReadByteByAddr(reg_sharpness_coring_peak1d_cr);
	m_Peaking_Post_Coring = g_CFrmConnect->ReadByteByAddr(reg_sharpness_coring_peak_cr);
	m_V_Peaking_Coring = g_CFrmConnect->ReadByteByAddr(reg_sharpness_coring_peakv_cr);
	m_2D_Coring = g_CFrmConnect->ReadByteByAddr(reg_sharpness_coring_peak2d_cr);
	m_DLTI_Coring = g_CFrmConnect->ReadByteByAddr(reg_sharpness_coring_lti_cr);
	m_Peaking_Max_Clip = g_CFrmConnect->ReadByteByAddr(reg_sharpness_over_max_peak_cr);
	m_Peaking_Min_Clip = g_CFrmConnect->ReadByteByAddr(reg_sharpness_over_min_peak_cr);
	m_DLTI_Max_Clip = g_CFrmConnect->ReadByteByAddr(reg_sharpness_over_max_lti_cr);
	m_DLTI_Min_Clip = g_CFrmConnect->ReadByteByAddr(reg_sharpness_over_min_lti_cr);
	m_Peaking_Different_TH = g_CFrmConnect->ReadByteByAddr(reg_sharpness_adjcent_diff_th_cr);
	m_Peaking_Threshold = g_CFrmConnect->ReadByteByAddr(reg_sharpness_hi_coring_peak_cr)&0x7f;
	m_DLTI_Threshold = g_CFrmConnect->ReadByteByAddr(reg_sharpness_hi_coring_lti_cr)&0x7f;
	m_Peaking_Max_Gain = g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_max_peak_cr)&0x7;
	m_Peaking_Min_Gain = g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_min_peak_cr)&0x7;
	m_DLTI_Max_Gain = g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_max_lti_cr)&0x7;
	m_DLTI_Min_Gain = g_CFrmConnect->ReadByteByAddr(reg_sharpness_ovst_gain_min_lti_cr)&0x7;
	m_Peaking_H_Residual = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_hs_lr_tap)&0x38)>>3;
	m_Peaking_V_Residual = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_vs_lr_tap)&0xc)>>2;
	m_DLTI_H_Residual = (g_CFrmConnect->ReadByteByAddr(reg_sharpness_max_min_hs_lr_tap_lti)&0x38)>>3;	
}

BYTE PEAK_LTI_CR::GetLocalValue(int nIDC)
{
    BYTE value = 0;

    switch(nIDC)
    {
        case IDC_SPIN_PEAKING_HP_GAIN:
            value = m_H_Peaking_HP_Gain;
            break;
        case IDC_SPIN_PEAKING_BP_GAIN:
            value = m_H_Peaking_BP_Gain;
            break;
        case IDC_SPIN_PEAKING_EP_GAIN:
            value = m_H_Peaking_EP_Gain;
            break;
        case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
            value = m_H_Peaking_Negative_Gain;
            break;
        case IDC_SPIN_LTI_CR_NEGATIVE_GAIN:	
            value = m_H_Lti_Negative_Gain;
            break;            
        case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
            value = m_V_Peaking_BP_3_Tap_Gain;
            break;
        case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
            value = m_V_Peaking_BP_5_Tap_Gain;
            break;
        case IDC_SPIN_2D_HP_3_TAP_GAIN:
            value = m_2D_HP_3_Tap_Gain;
            break;
        case IDC_SPIN_2D_HP_5_TAP_GAIN:
            value = m_2D_HP_5_Tap_Gain;
            break;
        case IDC_SPIN_2D_BP_7_TAP_GAIN:
            value = m_2D_BP_7_Tap_Gain;
            break;
        case IDC_SPIN_2D_BP_9_TAP_GAIN:
            value = m_2D_BP_9_Tap_Gain;
            break;
        case IDC_SPIN_DLTI_HP_GAIN:
            value = m_DLTI_HP_Gain;
            break;
        case IDC_SPIN_DLTI_BP_GAIN:
            value = m_DLTI_BP_Gain;
            break;
        case IDC_SPIN_DLTI_EP_GAIN:	
            value = m_DLTI_EP_Gain;
            break;
        case IDC_SPIN_H_PEAKING_CORING:
            value = m_H_Peaking_Coring;
            break;
        case IDC_SPIN_PEAKING_POST_CORING:
            value = m_Peaking_Post_Coring;
            break;
        case IDC_SPIN_V_PEAKING_CORING:
            value = m_V_Peaking_Coring;
            break;
        case IDC_SPIN_2D_CORING:	
            value = m_2D_Coring;
            break;
        case IDC_SPIN_DLTI_CORING:
            value = m_DLTI_Coring;
            break;
        case IDC_SPIN_PEAKING_MAX_CLIP:
            value = m_Peaking_Max_Clip;
            break;
        case IDC_SPIN_PEAKING_MIN_CLIP:
            value = m_Peaking_Min_Clip;
            break;
        case IDC_SPIN_DLTI_MAX_CLIP:
            value = m_DLTI_Max_Clip;
            break;
        case IDC_SPIN_DLTI_MIN_CLIP:
            value = m_DLTI_Min_Clip;
            break;
        case IDC_SPIN_PEAKING_DIFFERENT_TH:	
            value = m_Peaking_Different_TH;
            break;
        case IDC_SPIN_PEAKING_THRESHOLD:
            value = m_Peaking_Threshold;
            break;
        case IDC_SPIN_DLTI_THRESHOLD:	
            value = m_DLTI_Threshold;
            break;
        case IDC_SPIN_PEAKING_MAX_GAIN:
            value = m_Peaking_Max_Gain;
            break;
        case IDC_SPIN_PEAKING_MIN_GAIN:	
            value = m_Peaking_Min_Gain;
            break;
        case IDC_SPIN_DLTI_MAX_GAIN:
            value = m_DLTI_Max_Gain;
            break;
        case IDC_SPIN_DLTI_MIN_GAIN:
            value = m_DLTI_Min_Gain;
            break;
        case IDC_SPIN_PEAKING_H_RESIDUAL:
            value = m_Peaking_H_Residual;
            break;
        case IDC_SPIN_PEAKING_V_RESIDUAL:
            value = m_Peaking_V_Residual;
            break;
        case IDC_SPIN_DLTI_H_RESIDUAL:
            value = m_DLTI_H_Residual;
            break;	
        default:
            break;
    }

    return value;
}


BOOL PEAK_LTI_CR::UpdateValue(int nIDC, WORD value)
{
    int index = nIDC;
    int SrcIdx = gPeakLTICr->m_PEAKLTI_SrcIdxSel;
    int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;

    switch(nIDC)
    {
        case IDC_SPIN_PEAKING_HP_GAIN:
            m_H_Peaking_HP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].H_Peaking_HP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_H_Peaking_HP_Gain, FALSE);
            break;
        case IDC_SPIN_PEAKING_BP_GAIN:
            m_H_Peaking_BP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].H_Peaking_BP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_H_Peaking_BP_Gain, FALSE);
            break;
        case IDC_SPIN_PEAKING_EP_GAIN:
            m_H_Peaking_EP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].H_Peaking_EP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_H_Peaking_EP_Gain, FALSE);
            break;
        case IDC_SPIN_PEAKING_NEGATIVE_GAIN:	
            m_H_Peaking_Negative_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].H_Peaking_Negative_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_H_Peaking_Negative_Gain, FALSE);
            break;
        case IDC_SPIN_LTI_CR_NEGATIVE_GAIN:	
            m_H_Lti_Negative_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].H_Lti_Negative_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_LTI_CR_NEGATIVE_GAIN, m_H_Lti_Negative_Gain, FALSE);
            break;            
        case IDC_SPIN_V_PEAKING_BP_3_TAP_GAIN:
            m_V_Peaking_BP_3_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].V_Peaking_BP_3_tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_V_Peaking_BP_3_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_V_PEAKING_BP_5_TAP_GAIN:
            m_V_Peaking_BP_5_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].V_Peaking_BP_5_tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_V_Peaking_BP_5_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_2D_HP_3_TAP_GAIN:
            m_2D_HP_3_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].HP_2D_3_Tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_2D_HP_3_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_2D_HP_5_TAP_GAIN:
            m_2D_HP_5_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].HP_2D_5_Tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_2D_HP_5_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_2D_BP_7_TAP_GAIN:
            m_2D_BP_7_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].BP_2D_7_Tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_2D_BP_7_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_2D_BP_9_TAP_GAIN:
            m_2D_BP_9_Tap_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].BP_2D_9_Tap_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_2D_BP_9_Tap_Gain, FALSE);
            break;
        case IDC_SPIN_DLTI_HP_GAIN:
            m_DLTI_HP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].LTI_HP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DLTI_HP_Gain, FALSE);
            break;
        case IDC_SPIN_DLTI_BP_GAIN:
            m_DLTI_BP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].LTI_BP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DLTI_BP_Gain, FALSE);
            break;
        case IDC_SPIN_DLTI_EP_GAIN:	
            m_DLTI_EP_Gain = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].LTI_EP_Gain[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DLTI_EP_Gain, FALSE);
            break;
        case IDC_SPIN_H_PEAKING_CORING:
            m_H_Peaking_Coring = value;
            SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_H_Peaking_Coring, FALSE);
            break;
        case IDC_SPIN_PEAKING_POST_CORING:
            m_Peaking_Post_Coring = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_Peaking_Post_Coring, FALSE);
            break;
        case IDC_SPIN_V_PEAKING_CORING:
            m_V_Peaking_Coring = value;
            SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_V_Peaking_Coring, FALSE);
            break;
        case IDC_SPIN_2D_CORING:	
            m_2D_Coring = value;
            SetDlgItemInt(IDC_EDIT_2D_CORING, m_2D_Coring, FALSE);
            break;
        case IDC_SPIN_DLTI_CORING:
            m_DLTI_Coring = value;
            SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DLTI_Coring, FALSE);
            break;
        case IDC_SPIN_PEAKING_MAX_CLIP:
            m_Peaking_Max_Clip = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_Peaking_Max_Clip, FALSE);
            break;
        case IDC_SPIN_PEAKING_MIN_CLIP:
            m_Peaking_Min_Clip = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_Peaking_Min_Clip, FALSE);
            break;
        case IDC_SPIN_DLTI_MAX_CLIP:
            m_DLTI_Max_Clip = value;
            SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DLTI_Max_Clip, FALSE);
            break;
        case IDC_SPIN_DLTI_MIN_CLIP:
            m_DLTI_Min_Clip = value;
            SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DLTI_Min_Clip, FALSE);
            break;
        case IDC_SPIN_PEAKING_DIFFERENT_TH:	
            m_Peaking_Different_TH = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_Peaking_Different_TH, FALSE);
            break;
        case IDC_SPIN_PEAKING_THRESHOLD:
            m_Peaking_Threshold = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_Peaking_Threshold, FALSE);
            break;
        case IDC_SPIN_DLTI_THRESHOLD:	
            m_DLTI_Threshold = value;
            SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DLTI_Threshold, FALSE);
            break;
        case IDC_SPIN_PEAKING_MAX_GAIN:
            m_Peaking_Max_Gain = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_Peaking_Max_Gain, FALSE);
            break;
        case IDC_SPIN_PEAKING_MIN_GAIN:	
            m_Peaking_Min_Gain = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_Peaking_Min_Gain, FALSE);
            break;
        case IDC_SPIN_DLTI_MAX_GAIN:
            m_DLTI_Max_Gain = value;
            SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DLTI_Max_Gain, FALSE);
            break;
        case IDC_SPIN_DLTI_MIN_GAIN:
            m_DLTI_Min_Gain = value;
            SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DLTI_Min_Gain, FALSE);
            break;
        case IDC_SPIN_PEAKING_H_RESIDUAL:
            m_Peaking_H_Residual = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].Peaking_H_Residual[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_Peaking_H_Residual, FALSE);
            break;
        case IDC_SPIN_PEAKING_V_RESIDUAL:
            m_Peaking_V_Residual = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].Peaking_V_Residual[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_Peaking_V_Residual, FALSE);
            break;
        case IDC_SPIN_DLTI_H_RESIDUAL:
            m_DLTI_H_Residual = value;
            gPeakLTICb->m_Peaking_LTI[SrcIdx].DLTI_H_Residual[iStrength] = value;
            SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DLTI_H_Residual, FALSE);
            break;	
        default:
            return FALSE;
}

    Set_LocalVar_to_TableVar();
    if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) SetValue(nIDC, NULL);

    return TRUE;
}

void PEAK_LTI_CR::LimitRange(int &value, int min, int max)
{
	value = (value > max) ? max : ((value < min) ? min : value);
}


BYTE PEAK_LTI_CR::GetRangeValue(int nIDC)
{
    BYTE range = 0;
    
    switch(nIDC)
    {
        case IDC_SPIN_PEAKING_HP_GAIN:
        case IDC_SPIN_PEAKING_BP_GAIN:
        case IDC_SPIN_PEAKING_EP_GAIN:
        case IDC_SPIN_PEAKING_NEGATIVE_GAIN:
        case IDC_SPIN_LTI_CR_NEGATIVE_GAIN:            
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


void PEAK_LTI_CR::SelectPt(CPoint point)
{
    CCalcDCValue calcDC_PEAKING(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
    CCalcDCValue calcDC_LTI(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
    calcDC_PEAKING.SetCoord(-20, -20, 280, 280);
    calcDC_LTI.SetCoord(-20, -20, 280, 280);

    DPOINT dpointPeaking = calcDC_PEAKING.PointToValue(point, TRUE);
    DPOINT dpointLti = calcDC_LTI.PointToValue(point, TRUE);
    int dTolerance = 10;
    int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;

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


void PEAK_LTI_CR::MovePoint(CPoint point)
{
    CCalcDCValue Peaking_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_PEAKING));
    Peaking_calcDC.SetCoord(-20, -20, 280, 280);
    DPOINT Peaking_dpoint = Peaking_calcDC.PointToValue(point, TRUE);

    CCalcDCValue Lti_calcDC(GetDlgItem(IDC_FRAME_PEAK_LTI_LTI));
    Lti_calcDC.SetCoord(-20, -20, 280, 280);
    DPOINT Lti_dpoint = Lti_calcDC.PointToValue(point, TRUE);
    int iStrength = gPeakLTICr->m_Peaking_LTI_Strength;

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
        SetValue(IDC_FRAME_PEAK_LTI_PEAKING, NULL);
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
        SetValue(IDC_FRAME_PEAK_LTI_LTI, NULL);
        Draw(e_LTI);
    }
	
}


void PEAK_LTI_CR::Data_SetDlgItemToValue(int nCtrlID,int bSetAll)
{
    if(nCtrlID==IDC_EDIT_PEAKING_HP_GAIN|| bSetAll)
    {
        m_H_Peaking_HP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN); 
        LIMIT_RANGE(m_H_Peaking_HP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_PEAKING_HP_GAIN, m_H_Peaking_HP_Gain);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_BP_GAIN|| bSetAll)
    {
        m_H_Peaking_BP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN); 
        LIMIT_RANGE(m_H_Peaking_BP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_PEAKING_BP_GAIN, m_H_Peaking_BP_Gain);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_EP_GAIN|| bSetAll)
    {
        m_H_Peaking_EP_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN);
        LIMIT_RANGE(m_H_Peaking_EP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_PEAKING_EP_GAIN, m_H_Peaking_EP_Gain);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_NEGATIVE_GAIN|| bSetAll)
    {
        m_H_Peaking_Negative_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN);
        LIMIT_RANGE(m_H_Peaking_Negative_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_PEAKING_NEGATIVE_GAIN, m_H_Peaking_Negative_Gain);
    }

    if(nCtrlID==IDC_EDIT_LTI_CR_NEGATIVE_GAIN|| bSetAll)
    {
        m_H_Lti_Negative_Gain = GetDlgItemInt(IDC_EDIT_LTI_CR_NEGATIVE_GAIN);
        LIMIT_RANGE(m_H_Lti_Negative_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_LTI_CR_NEGATIVE_GAIN, m_H_Lti_Negative_Gain);
    }    

    if(nCtrlID==IDC_EDIT_2D_HP_3_TAP_GAIN|| bSetAll)
    {
        m_2D_HP_3_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN);
        LIMIT_RANGE(m_2D_HP_3_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_2D_HP_3_TAP_GAIN, m_2D_HP_3_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_2D_HP_5_TAP_GAIN|| bSetAll)
    {
        m_2D_HP_5_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN);
        LIMIT_RANGE(m_2D_HP_5_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_2D_HP_5_TAP_GAIN, m_2D_HP_5_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_2D_BP_7_TAP_GAIN|| bSetAll)
    {
        m_2D_BP_7_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN);
        LIMIT_RANGE(m_2D_BP_7_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_2D_BP_7_TAP_GAIN, m_2D_BP_7_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_2D_BP_9_TAP_GAIN|| bSetAll)
    {
        m_2D_BP_9_Tap_Gain = GetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN);
        LIMIT_RANGE(m_2D_BP_9_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_2D_BP_9_TAP_GAIN, m_2D_BP_9_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_2D_CORING|| bSetAll)
    {
        m_2D_Coring = GetDlgItemInt(IDC_EDIT_2D_CORING);
        LIMIT_RANGE(m_2D_Coring, 0, 255);
        SetDlgItemInt(IDC_EDIT_2D_CORING, m_2D_Coring);
    }

    if(nCtrlID==IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN|| bSetAll)
    {
        m_V_Peaking_BP_3_Tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN);
        LIMIT_RANGE(m_V_Peaking_BP_3_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_3_TAP_GAIN, m_V_Peaking_BP_3_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN|| bSetAll)
    {
        m_V_Peaking_BP_5_Tap_Gain = GetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN);
        LIMIT_RANGE(m_V_Peaking_BP_5_Tap_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_V_PEAKING_BP_5_TAP_GAIN, m_V_Peaking_BP_5_Tap_Gain);
    }

    if(nCtrlID==IDC_EDIT_H_PEAKING_CORING|| bSetAll)
    {
        m_H_Peaking_Coring = GetDlgItemInt(IDC_EDIT_H_PEAKING_CORING);
        LIMIT_RANGE(m_H_Peaking_Coring, 0, 255);
        SetDlgItemInt(IDC_EDIT_H_PEAKING_CORING, m_H_Peaking_Coring);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_POST_CORING|| bSetAll)
    {
        m_Peaking_Post_Coring = GetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING);
        LIMIT_RANGE(m_Peaking_Post_Coring, 0, 255);	
        SetDlgItemInt(IDC_EDIT_PEAKING_POST_CORING, m_Peaking_Post_Coring);
    }

    if(nCtrlID==IDC_EDIT_V_PEAKING_CORING|| bSetAll)
    {
        m_V_Peaking_Coring = GetDlgItemInt(IDC_EDIT_V_PEAKING_CORING);
        LIMIT_RANGE(m_V_Peaking_Coring, 0, 255);
        SetDlgItemInt(IDC_EDIT_V_PEAKING_CORING, m_V_Peaking_Coring);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_THRESHOLD|| bSetAll)
    {
        m_Peaking_Threshold = GetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD);
        LIMIT_RANGE(m_Peaking_Threshold, 0, 127);
        SetDlgItemInt(IDC_EDIT_PEAKING_THRESHOLD, m_Peaking_Threshold);
    }

    if(nCtrlID==IDC_EDIT_DLTI_HP_GAIN|| bSetAll)
    {
        m_DLTI_HP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN);
        LIMIT_RANGE(m_DLTI_HP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_DLTI_HP_GAIN, m_DLTI_HP_Gain);
    }

    if(nCtrlID==IDC_EDIT_DLTI_BP_GAIN|| bSetAll)
    {
        m_DLTI_BP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN);
        LIMIT_RANGE(m_DLTI_BP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_DLTI_BP_GAIN, m_DLTI_BP_Gain);
    }

    if(nCtrlID==IDC_EDIT_DLTI_EP_GAIN|| bSetAll)
    {
        m_DLTI_EP_Gain = GetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN);
        LIMIT_RANGE(m_DLTI_EP_Gain, 0, 15);
        SetDlgItemInt(IDC_EDIT_DLTI_EP_GAIN, m_DLTI_EP_Gain);
    }

    if(nCtrlID==IDC_EDIT_DLTI_CORING|| bSetAll)
    {
        m_DLTI_Coring = GetDlgItemInt(IDC_EDIT_DLTI_CORING);
        LIMIT_RANGE(m_DLTI_Coring, 0, 255);
        SetDlgItemInt(IDC_EDIT_DLTI_CORING, m_DLTI_Coring);
    }

    if(nCtrlID==IDC_EDIT_DLTI_THRESHOLD|| bSetAll)
    {
        m_DLTI_Threshold = GetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD);
        LIMIT_RANGE(m_DLTI_Threshold, 0, 127);
        SetDlgItemInt(IDC_EDIT_DLTI_THRESHOLD, m_DLTI_Threshold);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_MAX_CLIP|| bSetAll)
    {
        m_Peaking_Max_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP);
        LIMIT_RANGE(m_Peaking_Max_Clip, 0, 255);
        SetDlgItemInt(IDC_EDIT_PEAKING_MAX_CLIP, m_Peaking_Max_Clip);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_MAX_GAIN|| bSetAll)
    {
        m_Peaking_Max_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN);
        LIMIT_RANGE(m_Peaking_Max_Gain, 0, 7);
        SetDlgItemInt(IDC_EDIT_PEAKING_MAX_GAIN, m_Peaking_Max_Gain);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_MIN_CLIP|| bSetAll)
    {
        m_Peaking_Min_Clip = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP);
        LIMIT_RANGE(m_Peaking_Min_Clip, 0, 255);
        SetDlgItemInt(IDC_EDIT_PEAKING_MIN_CLIP, m_Peaking_Min_Clip);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_MIN_GAIN|| bSetAll)
    {
        m_Peaking_Min_Gain = GetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN);
        LIMIT_RANGE(m_Peaking_Min_Gain, 0, 7);	
        SetDlgItemInt(IDC_EDIT_PEAKING_MIN_GAIN, m_Peaking_Min_Gain);
    }

    if(nCtrlID==IDC_EDIT_DLTI_MAX_CLIP|| bSetAll)
    {
        m_DLTI_Max_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP);
        LIMIT_RANGE(m_DLTI_Max_Clip, 0, 255);	
        SetDlgItemInt(IDC_EDIT_DLTI_MAX_CLIP, m_DLTI_Max_Clip);
    }

    if(nCtrlID==IDC_EDIT_DLTI_MIN_CLIP|| bSetAll)
    {
        m_DLTI_Min_Clip = GetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP);
        LIMIT_RANGE(m_DLTI_Min_Clip, 0, 255);	
        SetDlgItemInt(IDC_EDIT_DLTI_MIN_CLIP, m_DLTI_Min_Clip);
    }

    if(nCtrlID==IDC_EDIT_DLTI_MAX_GAIN|| bSetAll)
    {
        m_DLTI_Max_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN);
        LIMIT_RANGE(m_DLTI_Max_Gain, 0, 7);
        SetDlgItemInt(IDC_EDIT_DLTI_MAX_GAIN, m_DLTI_Max_Gain);
    }

    if(nCtrlID==IDC_EDIT_DLTI_MIN_GAIN|| bSetAll)
    {
        m_DLTI_Min_Gain = GetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN);
        LIMIT_RANGE(m_DLTI_Min_Gain, 0, 7);
        SetDlgItemInt(IDC_EDIT_DLTI_MIN_GAIN, m_DLTI_Min_Gain);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_H_RESIDUAL|| bSetAll)
    {
        m_Peaking_H_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL);
        LIMIT_RANGE(m_Peaking_H_Residual, 0, 6);	
        SetDlgItemInt(IDC_EDIT_PEAKING_H_RESIDUAL, m_Peaking_H_Residual);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_V_RESIDUAL|| bSetAll)
    {
        m_Peaking_V_Residual = GetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL);
        LIMIT_RANGE(m_Peaking_V_Residual, 0, 3);
        SetDlgItemInt(IDC_EDIT_PEAKING_V_RESIDUAL, m_Peaking_V_Residual);
    }

    if(nCtrlID==IDC_EDIT_PEAKING_DIFFERENT_TH|| bSetAll)
    {
        m_Peaking_Different_TH = GetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH);
        LIMIT_RANGE(m_Peaking_Different_TH, 0, 255);
        SetDlgItemInt(IDC_EDIT_PEAKING_DIFFERENT_TH, m_Peaking_Different_TH);
    }

    if(nCtrlID==IDC_EDIT_DLTI_H_RESIDUAL|| bSetAll)
    {
        m_DLTI_H_Residual = GetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL);
        LIMIT_RANGE(m_DLTI_H_Residual, 0, 6);	
        SetDlgItemInt(IDC_EDIT_DLTI_H_RESIDUAL, m_DLTI_H_Residual);
    }

    Set_LocalVar_to_TableVar();

    if (g_CFrmConnect->m_bTvConnect && m_PeakIngLTISync) 
    {
        SetValue(nCtrlID, NULL);
    }
}

void PEAK_LTI_CR::UpdateDataToUI() 
{
	Set_TableVar_to_LocalVar();
	Draw(e_Peaking);
	Draw(e_LTI);
	UpdateUI(0, ID_ALL);
}

void PEAK_LTI_CR::ExportXml(xml_node tab_node, int tabidx)
{
	//peaking_lti_cr
	xml_node peaking_lti_cr = tab_node.append_child("mode");
	peaking_lti_cr.append_attribute("Name") = "peaking_lti_cr";

	xml_node config = peaking_lti_cr.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node peak_en = config.append_child("param");
	peak_en.append_attribute("Name") = "peak_en";
	peak_en.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_en;
	
	xml_node lti_en = config.append_child("param");
	lti_en.append_attribute("Name") = "lti_en";
	lti_en.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].LTI_en;

	xml_node filter_mode = config.append_child("param");
	filter_mode.append_attribute("Name") = "filter_mode";
	filter_mode.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Sharp_Select;

	//peaking
	xml_node filter = peaking_lti_cr.append_child("filter");
	filter.append_attribute("mode") = "peaking";

	config = filter.append_child("config");
	config.append_attribute("mode") = "all";

	xml_node fix_filter_mode = config.append_child("param");
	fix_filter_mode.append_attribute("Name") = "fix_filter_mode";
	fix_filter_mode.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Fixed_Filter;

	xml_node hp_tap = config.append_child("param");
	hp_tap.append_attribute("Name") = "hp_tap";
	hp_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_HP_Tap;

	xml_node bp_tap = config.append_child("param");
	bp_tap.append_attribute("Name") = "bp_tap";
	bp_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_BP_Tap;

	xml_node ep_tap = config.append_child("param");
	ep_tap.append_attribute("Name") = "ep_tap";
	ep_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_EP_Tap;

	xml_node pre_lp_filter = config.append_child("param");
	pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
	pre_lp_filter.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].PreLPFilter[e_Peaking];

	xml_node post_lp_filter = config.append_child("param");
	post_lp_filter.append_attribute("Name") = "post_lp_filter";
	post_lp_filter.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].PostLPFilter[e_Peaking];

	xml_node deovsht_sel = config.append_child("param");
	deovsht_sel.append_attribute("Name") = "deovsht_sel";
	deovsht_sel.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DeOvershot_Sel[e_Peaking];
	
	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = filter.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		xml_node xp0 = config.append_child("param");
		xp0.append_attribute("Name") = "xp0";
		xp0.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp0[e_Peaking][modeidx];

		xml_node xp1 = config.append_child("param");
		xp1.append_attribute("Name") = "xp1";
		xp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp1[e_Peaking][modeidx];

		xml_node xp2 = config.append_child("param");
		xp2.append_attribute("Name") = "xp2";
		xp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp2[e_Peaking][modeidx];

		xml_node xp3 = config.append_child("param");
		xp3.append_attribute("Name") = "xp3";
		xp3.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp3[e_Peaking][modeidx];

		xml_node yp0 = config.append_child("param");
		yp0.append_attribute("Name") = "yp0";
		yp0.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp0[e_Peaking][modeidx];
		
		xml_node yp1 = config.append_child("param");
		yp1.append_attribute("Name") = "yp1";
		yp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp1[e_Peaking][modeidx];
		
		xml_node yp2 = config.append_child("param");
		yp2.append_attribute("Name") = "yp2";
		yp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp2[e_Peaking][modeidx];

		xml_node mp1 = config.append_child("param");
		mp1.append_attribute("Name") = "mp1";
		mp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].mp1[e_Peaking][modeidx];
		
		xml_node mp2 = config.append_child("param");
		mp2.append_attribute("Name") = "mp2";
		mp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].mp2[e_Peaking][modeidx];

		xml_node bp_gain = config.append_child("param");
		bp_gain.append_attribute("Name") = "bp_gain";
		bp_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_BP_Gain[modeidx];
		
		xml_node ep_gain = config.append_child("param");
		ep_gain.append_attribute("Name") = "ep_gain";
		ep_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_EP_Gain[modeidx];
		
		xml_node hp_gain = config.append_child("param");
		hp_gain.append_attribute("Name") = "hp_gain";
		hp_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_HP_Gain[modeidx];
		
		xml_node neg_gain = config.append_child("param");
		neg_gain.append_attribute("Name") = "neg_gain";
		neg_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Negative_Gain[modeidx];

		xml_node _2d_hp0_gain = config.append_child("param");
		_2d_hp0_gain.append_attribute("Name") = "hp0_gain_peak2d";
		_2d_hp0_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_3_Tap_Gain[modeidx];
		
		xml_node _2d_hp1_gain = config.append_child("param");
		_2d_hp1_gain.append_attribute("Name") = "hp1_gain_peak2d";
		_2d_hp1_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_5_Tap_Gain[modeidx];
		
		xml_node _2d_bp0_gain = config.append_child("param");
		_2d_bp0_gain.append_attribute("Name") = "bp0_gain_peak2d";
		_2d_bp0_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].BP_2D_7_Tap_Gain[modeidx];
		
		xml_node _2d_bp1_gain = config.append_child("param");
		_2d_bp1_gain.append_attribute("Name") = "bp1_gain_peak2d";
		_2d_bp1_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].BP_2D_9_Tap_Gain[modeidx];

		xml_node _2d_coring = config.append_child("param");
		_2d_coring.append_attribute("Name") = "coring_peak2d";
		_2d_coring.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_Coring[modeidx];

		xml_node hp_gain_v31 = config.append_child("param");
		hp_gain_v31.append_attribute("Name") = "hp_gain_v31";
		hp_gain_v31.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_BP_3_tap_Gain[modeidx];
		
		xml_node hp_gain_v51 = config.append_child("param");
		hp_gain_v51.append_attribute("Name") = "hp_gain_v51";
		hp_gain_v51.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_BP_5_tap_Gain[modeidx];
		
		xml_node h_peaking_coring = config.append_child("param");
		h_peaking_coring.append_attribute("Name") = "h_peaking_coring";
		h_peaking_coring.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Coring[modeidx];
		
		xml_node post_coring = config.append_child("param");
		post_coring.append_attribute("Name") = "post_coring";
		post_coring.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Post_Coring[modeidx];
		
		xml_node v_peaking_coring = config.append_child("param");
		v_peaking_coring.append_attribute("Name") = "v_peaking_coring";
		v_peaking_coring.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_Coring[modeidx];

		xml_node threshold = config.append_child("param");
		threshold.append_attribute("Name") = "threshold";
		threshold.append_attribute("DecValue") =  gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Threshold[modeidx];
		
		xml_node max_min_hs_lr_tap = config.append_child("param");
		max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
		max_min_hs_lr_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_H_Residual[modeidx];
		
		xml_node max_min_vs_lr_tap = config.append_child("param");
		max_min_vs_lr_tap.append_attribute("Name") = "max_min_vs_lr_tap";
		max_min_vs_lr_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_V_Residual[modeidx];
		
		xml_node diff_th = config.append_child("param");
		diff_th.append_attribute("Name") = "diff_th";
		diff_th.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Different_TH[modeidx];
		
		xml_node max_clip = config.append_child("param");
		max_clip.append_attribute("Name") = "max_clip";
		max_clip.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Max_Clip[e_Peaking][modeidx];

		xml_node min_clip = config.append_child("param");
		min_clip.append_attribute("Name") = "min_clip";
		min_clip.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Min_Clip[e_Peaking][modeidx];
		
		xml_node max_gain = config.append_child("param");
		max_gain.append_attribute("Name") = "max_gain";
		max_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Max_Gain[e_Peaking][modeidx];
		
		xml_node min_gain = config.append_child("param");
		min_gain.append_attribute("Name") = "min_gain";
		min_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Min_Gain[e_Peaking][modeidx];	
	}

	//lti
	filter = peaking_lti_cr.append_child("filter");
	filter.append_attribute("mode") = "lti";
	
	config = filter.append_child("config");
	config.append_attribute("mode") = "all";

	hp_tap = config.append_child("param");
	hp_tap.append_attribute("Name") = "hp_tap";
	hp_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_HP_Tap;
	
	bp_tap = config.append_child("param");
	bp_tap.append_attribute("Name") = "bp_tap";
	bp_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_BP_Tap;

	ep_tap = config.append_child("param");
	ep_tap.append_attribute("Name") = "ep_tap";
	ep_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_EP_Tap;

	pre_lp_filter = config.append_child("param");
	pre_lp_filter.append_attribute("Name") = "pre_lp_filter";
	pre_lp_filter.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].PreLPFilter[e_LTI];

	post_lp_filter = config.append_child("param");
	post_lp_filter.append_attribute("Name") = "post_lp_filter";
	post_lp_filter.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].PostLPFilter[e_LTI];

	xml_node st_filter = config.append_child("param");
	st_filter.append_attribute("Name") = "st_filter";
	st_filter.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].LTI_Stepness_Filter;

	deovsht_sel = config.append_child("param");
	deovsht_sel.append_attribute("Name") = "deovsht_sel";
	deovsht_sel.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DeOvershot_Sel[e_LTI];

	for(INT modeidx = 0; modeidx< 3; modeidx++)
	{
		config = filter.append_child("config");
		config.append_attribute("mode") = strengthlist[modeidx].c_str();

		xml_node xp0 = config.append_child("param");
		xp0.append_attribute("Name") = "xp0";
		xp0.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp0[e_LTI][modeidx];

		xml_node xp1 = config.append_child("param");
		xp1.append_attribute("Name") = "xp1";
		xp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp1[e_LTI][modeidx];

		xml_node xp2 = config.append_child("param");
		xp2.append_attribute("Name") = "xp2";
		xp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp2[e_LTI][modeidx];

		xml_node xp3 = config.append_child("param");
		xp3.append_attribute("Name") = "xp3";
		xp3.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].xp3[e_LTI][modeidx];
		
		xml_node yp0 = config.append_child("param");
		yp0.append_attribute("Name") = "yp0";
		yp0.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp0[e_LTI][modeidx];
		
		xml_node yp1 = config.append_child("param");
		yp1.append_attribute("Name") = "yp1";
		yp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp1[e_LTI][modeidx];

		xml_node yp2 = config.append_child("param");
		yp2.append_attribute("Name") = "yp2";
		yp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].yp2[e_LTI][modeidx];

		xml_node mp1 = config.append_child("param");
		mp1.append_attribute("Name") = "mp1";
		mp1.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].mp1[e_LTI][modeidx];
		
		xml_node mp2 = config.append_child("param");
		mp2.append_attribute("Name") = "mp2";
		mp2.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].mp2[e_LTI][modeidx];

		xml_node bp_gain = config.append_child("param");
		bp_gain.append_attribute("Name") = "bp_gain";
		bp_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].LTI_BP_Gain[modeidx];
		
		xml_node ep_gain = config.append_child("param");
		ep_gain.append_attribute("Name") = "ep_gain";
		ep_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].LTI_EP_Gain[modeidx];
		
		xml_node hp_gain = config.append_child("param");
		hp_gain.append_attribute("Name") = "hp_gain";
		hp_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].LTI_HP_Gain[modeidx];
		
		xml_node neg_gain = config.append_child("param");
		neg_gain.append_attribute("Name") = "neg_gain";
		neg_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].H_Lti_Negative_Gain[modeidx];

		xml_node dlti_coring = config.append_child("param");
		dlti_coring.append_attribute("Name") ="dlti_coring";
		dlti_coring.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_Coring[modeidx];

		xml_node dlti_threshold = config.append_child("param");
		dlti_threshold.append_attribute("Name") = "dlti_threshold";
		dlti_threshold.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_Threshold[modeidx];

		xml_node max_clip = config.append_child("param");
		max_clip.append_attribute("Name") = "max_clip";
		max_clip.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Max_Clip[e_LTI][modeidx];
		
		xml_node min_clip = config.append_child("param");
		min_clip.append_attribute("Name") = "min_clip";
		min_clip.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Min_Clip[e_LTI][modeidx];
		
		xml_node max_gain = config.append_child("param");
		max_gain.append_attribute("Name") = "max_gain";
		max_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Max_Gain[e_LTI][modeidx];
		
		xml_node min_gain = config.append_child("param");
		min_gain.append_attribute("Name") = "min_gain";
		min_gain.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].Min_Gain[e_LTI][modeidx];
		
		xml_node max_min_hs_lr_tap = config.append_child("param");
		max_min_hs_lr_tap.append_attribute("Name") = "max_min_hs_lr_tap";
		max_min_hs_lr_tap.append_attribute("DecValue") = gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_H_Residual[modeidx];
	}
}

void PEAK_LTI_CR::ImportXml(xml_node tab_node, int tabidx)
{
	//peaking_lti_cr
	xml_node peaking_lti_cr = tab_node.find_child_by_attribute("mode", "Name", "peaking_lti_cr");

	//config
	xml_node peaking_lti_cr_config = peaking_lti_cr.first_child();

	xml_node paramnode = peaking_lti_cr_config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_en = atoi(paramnode.attribute("DecValue").value());//peak_en

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].LTI_en = atoi(paramnode.attribute("DecValue").value());//lti_en

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].Sharp_Select = atoi(paramnode.attribute("DecValue").value());//filter_mode

	//peaking
	xml_node filter = peaking_lti_cr_config.next_sibling();

	xml_node config = filter.first_child();

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Fixed_Filter = atoi(paramnode.attribute("DecValue").value());//fix_filter_mode

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].PreLPFilter[e_Peaking] = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].PostLPFilter[e_Peaking] = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].DeOvershot_Sel[e_Peaking] = atoi(paramnode.attribute("DecValue").value());//deovsht_sel
	
	INT modeidx;
	for(modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();//weak medium strong

		paramnode = config.first_child();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp0[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp0

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp1[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp1

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp2[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp3[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp3

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp0[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp0
			
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp1[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp1
			
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp2[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].mp1[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//mp1
			
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].mp2[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//mp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_BP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//bp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_EP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//ep_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_HP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Negative_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//neg_gain

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_3_Tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp0_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_5_Tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp1_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].BP_2D_7_Tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//bp0_gain_peak2d
			
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].BP_2D_9_Tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//bp1_gain_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].HP_2D_Coring[modeidx] = atoi(paramnode.attribute("DecValue").value());//coring_peak2d

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_BP_3_tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp_gain_v31
			
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_BP_5_tap_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp_gain_v51

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].H_Peaking_Coring[modeidx] = atoi(paramnode.attribute("DecValue").value());//h_peaking_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Post_Coring[modeidx] = atoi(paramnode.attribute("DecValue").value());//post_coring

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].V_Peaking_Coring[modeidx] = atoi(paramnode.attribute("DecValue").value());//v_peaking_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Threshold[modeidx] = atoi(paramnode.attribute("DecValue").value());//threshold

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_H_Residual[modeidx] = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_V_Residual[modeidx] = atoi(paramnode.attribute("DecValue").value());//max_min_vs_lr_tap
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Peaking_Different_TH[modeidx] = atoi(paramnode.attribute("DecValue").value());//diff_th
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Max_Clip[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//max_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Min_Clip[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//min_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Max_Gain[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//max_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Min_Gain[e_Peaking][modeidx] = atoi(paramnode.attribute("DecValue").value());//min_gain
	}

	//lti
	filter = filter.next_sibling();
	
	config = filter.first_child();

	paramnode = config.first_child();
	gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_HP_Tap = atoi(paramnode.attribute("DecValue").value());//hp_tap

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_BP_Tap = atoi(paramnode.attribute("DecValue").value());//bp_tap

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_EP_Tap = atoi(paramnode.attribute("DecValue").value());//ep_tap

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].PreLPFilter[e_LTI] = atoi(paramnode.attribute("DecValue").value());//pre_lp_filter
	
	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].PostLPFilter[e_LTI] = atoi(paramnode.attribute("DecValue").value());//post_lp_filter

	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].LTI_Stepness_Filter = atoi(paramnode.attribute("DecValue").value());//st_filter
	
	paramnode = paramnode.next_sibling();
	gPeakLTICr->m_Peaking_LTI[tabidx].DeOvershot_Sel[e_LTI] = atoi(paramnode.attribute("DecValue").value());//deovsht_sel

	for(modeidx = 0; modeidx< 3; modeidx++)
	{
		config = config.next_sibling();
		
		paramnode = config.first_child();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp0[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp0

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp1[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp1

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp2[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].xp3[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//xp3

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp0[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp0
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp1[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp1
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].yp2[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//yp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].mp1[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//mp1
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].mp2[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//mp2

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].LTI_BP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//bp_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].LTI_EP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//ep_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].LTI_HP_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//hp_gain

		paramnode = paramnode.next_sibling();
		gPeakLTICb->m_Peaking_LTI[tabidx].H_Lti_Negative_Gain[modeidx] = atoi(paramnode.attribute("DecValue").value());//neg_gain

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_Coring[modeidx] = atoi(paramnode.attribute("DecValue").value());//dlti_coring
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_Threshold[modeidx] = atoi(paramnode.attribute("DecValue").value());//dlti_threshold

		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Max_Clip[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//max_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Min_Clip[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//min_clip
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Max_Gain[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//max_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].Min_Gain[e_LTI][modeidx] = atoi(paramnode.attribute("DecValue").value());//min_gain
		
		paramnode = paramnode.next_sibling();
		gPeakLTICr->m_Peaking_LTI[tabidx].DLTI_H_Residual[modeidx] = atoi(paramnode.attribute("DecValue").value());//max_min_hs_lr_tap
	}
}