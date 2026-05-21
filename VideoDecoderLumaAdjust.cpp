// VideoDecoderLumaAdjust.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderLumaAdjust.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderLumaAdjust dialog


CVideoDecoderLumaAdjust::CVideoDecoderLumaAdjust(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderLumaAdjust::IDD, pParent)
{
	bOpenHideItem = FALSE;
	//{{AFX_DATA_INIT(CVideoDecoderLumaAdjust)
	//}}AFX_DATA_INIT
}


void CVideoDecoderLumaAdjust::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderLumaAdjust)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderLumaAdjust, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderLumaAdjust)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderLumaAdjust message handlers

BOOL CVideoDecoderLumaAdjust::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;

	switch (wNotify)
	{
	case BN_CLICKED:
			if (nCtrlID == 1)// Escape empty screen issue while cursor on EDIT/COMBO control
				return TRUE;
			
			if (nCtrlID == IDC_EdgeModifyEn || nCtrlID == IDC_3DCompensate_En_C ||
				nCtrlID == IDC_H_Col_Edge_CB_R1 ||	nCtrlID == IDC_H_Col_Edge_CB_R2 || nCtrlID ==  IDC_H_Col_Edge_CB_R3 || nCtrlID == IDC_H_Col_Edge_CB_R4 ||
				nCtrlID == IDC_H_Col_Edge_CB_R5 || nCtrlID == IDC_H_Col_Edge_CB_R6 || nCtrlID == IDC_H_Col_Edge_CB_R7 || nCtrlID == IDC_H_Col_Edge_CB_R8 ||
				nCtrlID == IDC_1D_Compensate_CB_En || nCtrlID == IDC_1D_Compensate_CB_PhaseCheck || nCtrlID == IDC_1D_Compensate_CB_High_Saturation || nCtrlID == IDC_1D_Compensate_CB_Advance_1D_judge ||
				nCtrlID == IDC_SCROLLBAR_COLOR_SATURATION_TH_1 || nCtrlID == IDC_SCROLLBAR_COLOR_SATURATION_TH_2 || nCtrlID == IDC_SCROLLBAR_NOISE_LEVEL_TH || 
				nCtrlID == IDC_CHECK_1D2D_TREND_DEBUG || nCtrlID ==  IDC_H_Col_Edge_CB_Debug || nCtrlID == IDC_1D_Compensate_CB_Debug || nCtrlID == IDC_EdgeModifyDebug || nCtrlID == IDC_V_Col_Ramp_C_Debug)
			{
				UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
			}

			if(nCtrlID == IDC_SCROLLBAR_COLOR_SATURATION_TH_1 || nCtrlID == IDC_SCROLLBAR_COLOR_SATURATION_TH_2)
			{
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
			}
			
			if(nCtrlID == IDC_SCROLLBAR_NOISE_LEVEL_TH)
			{
				Draw_Status_Normal_Pic();
				Draw_Status_Noisy_Pic();
			}

		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
			case IDC_EDIT_COLOR_SATURATION_TH_1:
				pLumaAdjust->Color_Saturation_TH_1 = GetDlgItemInt(IDC_EDIT_COLOR_SATURATION_TH_1);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_1))->SetScrollPos(pLumaAdjust->Color_Saturation_TH_1);
				LIMIT_RANGE(pLumaAdjust->Color_Saturation_TH_1, 0, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;
			case IDC_EDIT_COLOR_SATURATION_TH_2:
				pLumaAdjust->Color_Saturation_TH_2 = GetDlgItemInt(IDC_EDIT_COLOR_SATURATION_TH_2);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_2))->SetScrollPos(pLumaAdjust->Color_Saturation_TH_2);
				LIMIT_RANGE(pLumaAdjust->Color_Saturation_TH_2, 0, 255);
				Draw_Status_L_Pic();
				Draw_Status_M_Pic();
				Draw_Status_H_Pic();
				break;
			case IDC_EDIT_NOISE_LEVEL_TH:
				pLumaAdjust->Noise_Level_TH = GetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NOISE_LEVEL_TH))->SetScrollPos(pLumaAdjust->Noise_Level_TH);
				LIMIT_RANGE(pLumaAdjust->Noise_Level_TH, 0, 63);
				Draw_Status_Normal_Pic();
				Draw_Status_Noisy_Pic();
				break;
			case IDC_LumaAdjust_Trend_EB_LowSat_1D:
				pLumaAdjust->Trend_LowSat_1D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_LowSat_1D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_1D))->SetScrollPos(pLumaAdjust->Trend_LowSat_1D);
				LIMIT_RANGE(pLumaAdjust->Trend_LowSat_1D, 0, 15);
				break;
			case IDC_LumaAdjust_Trend_EB_LowSat_2D:
				pLumaAdjust->Trend_LowSat_2D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_LowSat_2D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_2D))->SetScrollPos(pLumaAdjust->Trend_LowSat_2D);
				LIMIT_RANGE(pLumaAdjust->Trend_LowSat_2D, 0, 15);
				break;
			case IDC_LumaAdjust_Trend_EB_MidSat_1D:
				pLumaAdjust->Trend_MidSat_1D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_MidSat_1D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_1D))->SetScrollPos(pLumaAdjust->Trend_MidSat_1D);
				LIMIT_RANGE(pLumaAdjust->Trend_MidSat_1D, 0, 15);
				break;
			case IDC_LumaAdjust_Trend_EB_MidSat_2D:
				pLumaAdjust->Trend_MidSat_2D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_MidSat_2D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_2D))->SetScrollPos(pLumaAdjust->Trend_MidSat_2D);
				LIMIT_RANGE(pLumaAdjust->Trend_MidSat_2D, 0, 15);
				break;
			case IDC_LumaAdjust_Trend_EB_HighSat_1D:
				pLumaAdjust->Trend_HighSat_1D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_HighSat_1D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_1D))->SetScrollPos(pLumaAdjust->Trend_HighSat_1D);
				LIMIT_RANGE(pLumaAdjust->Trend_HighSat_1D, 0, 15);
				break;
			case IDC_LumaAdjust_Trend_EB_HighSat_2D:
				pLumaAdjust->Trend_HighSat_2D = GetDlgItemInt(IDC_LumaAdjust_Trend_EB_HighSat_2D);
				((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_2D))->SetScrollPos(pLumaAdjust->Trend_HighSat_2D);
				LIMIT_RANGE(pLumaAdjust->Trend_HighSat_2D, 0, 15);
				break;
			case IDC_EdgeModify_Strength_H_val:
				pLumaAdjust->EdgeModify_Strength_H = GetDlgItemInt(IDC_EdgeModify_Strength_H_val);
				((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_H))->SetScrollPos(pLumaAdjust->EdgeModify_Strength_H);
				LIMIT_RANGE(pLumaAdjust->EdgeModify_Strength_H, 0, 3);
				break;
			case IDC_EdgeModify_Strength_V_val:
				pLumaAdjust->EdgeModify_Strength_V = GetDlgItemInt(IDC_EdgeModify_Strength_V_val);
				((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_V))->SetScrollPos(pLumaAdjust->EdgeModify_Strength_V);
				LIMIT_RANGE(pLumaAdjust->EdgeModify_Strength_V, 0, 3);
				break;
			case IDC_EdgeModify_Sensitive_val:
				pLumaAdjust->EdgeModify_Sensitive = GetDlgItemInt(IDC_EdgeModify_Sensitive_val);
				((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Sensitive))->SetScrollPos(pLumaAdjust->EdgeModify_Sensitive);
				LIMIT_RANGE(pLumaAdjust->EdgeModify_Sensitive, 0, 15);
				break;
			case IDC_3DComp_LowSat_H_val:
				pLumaAdjust->b3DComp_LowSat_H = GetDlgItemInt(IDC_3DComp_LowSat_H_val);
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_H))->SetScrollPos(pLumaAdjust->b3DComp_LowSat_H);
				LIMIT_RANGE(pLumaAdjust->b3DComp_LowSat_H, 0, 15);
				break;
			case IDC_3DComp_LowSat_V_val:
				pLumaAdjust->b3DComp_LowSat_V = GetDlgItemInt(IDC_3DComp_LowSat_V_val);\
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_V))->SetScrollPos(pLumaAdjust->b3DComp_LowSat_V);
				LIMIT_RANGE(pLumaAdjust->b3DComp_LowSat_V, 0, 15);
				break;
			case IDC_3DComp_MidSat_H_val:
				pLumaAdjust->b3DComp_MidSat_H = GetDlgItemInt(IDC_3DComp_MidSat_H_val);
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_H))->SetScrollPos(pLumaAdjust->b3DComp_MidSat_H);
				LIMIT_RANGE(pLumaAdjust->b3DComp_MidSat_H, 0, 15);
				break;
			case IDC_3DComp_MidSat_V_val:
				pLumaAdjust->b3DComp_MidSat_V = GetDlgItemInt(IDC_3DComp_MidSat_V_val);
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_V))->SetScrollPos(pLumaAdjust->b3DComp_MidSat_V);
				LIMIT_RANGE(pLumaAdjust->b3DComp_MidSat_V, 0, 15);
				break;
			case IDC_3DComp_HighSat_H_val:
				pLumaAdjust->b3DComp_HighSat_H = GetDlgItemInt(IDC_3DComp_HighSat_H_val);
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_H))->SetScrollPos(pLumaAdjust->b3DComp_HighSat_H);
				LIMIT_RANGE(pLumaAdjust->b3DComp_HighSat_H, 0, 15);
				break;
			case IDC_3DComp_HighSat_V_val:
				pLumaAdjust->b3DComp_HighSat_V = GetDlgItemInt(IDC_3DComp_HighSat_V_val);
				((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_V))->SetScrollPos(pLumaAdjust->b3DComp_HighSat_V);
				LIMIT_RANGE(pLumaAdjust->b3DComp_HighSat_V, 0, 15);
				break;
			case IDC_H_Col_Edge_EB_Normal_Hi:
				pLumaAdjust->H_Col_Edge_Normal_Hi = GetDlgItemInt(IDC_H_Col_Edge_EB_Normal_Hi);
				((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Hi))->SetScrollPos(pLumaAdjust->H_Col_Edge_Normal_Hi);
				LIMIT_RANGE(pLumaAdjust->H_Col_Edge_Normal_Hi, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_Normal_Lo:
				pLumaAdjust->H_Col_Edge_Normal_Lo = GetDlgItemInt(IDC_H_Col_Edge_EB_Normal_Lo);
				((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Lo))->SetScrollPos(pLumaAdjust->H_Col_Edge_Normal_Lo);
				LIMIT_RANGE(pLumaAdjust->H_Col_Edge_Normal_Lo, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_Noisy_Hi:
				pLumaAdjust->H_Col_Edge_Noisy_Hi = GetDlgItemInt(IDC_H_Col_Edge_EB_Noisy_Hi);
				((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Hi))->SetScrollPos(pLumaAdjust->H_Col_Edge_Noisy_Hi);
				LIMIT_RANGE(pLumaAdjust->H_Col_Edge_Noisy_Hi, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_Noisy_Lo:
				pLumaAdjust->H_Col_Edge_Noisy_Lo = GetDlgItemInt(IDC_H_Col_Edge_EB_Noisy_Lo);
				((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Lo))->SetScrollPos(pLumaAdjust->H_Col_Edge_Noisy_Lo);
				LIMIT_RANGE(pLumaAdjust->H_Col_Edge_Noisy_Lo, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_R1R4_Pdiff:
				pLumaAdjust->H_Col_Edge_R1R4_Pdiff = GetDlgItemInt(IDC_H_Col_Edge_EB_R1R4_Pdiff);
				((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_R1R4_Pdiff))->SetScrollPos(pLumaAdjust->H_Col_Edge_R1R4_Pdiff);
				LIMIT_RANGE(pLumaAdjust->H_Col_Edge_R1R4_Pdiff, 0, 255);
				break;	
			case IDC_V_Col_Ramp_EB_pdiff_val:
				pLumaAdjust->V_Col_Ramp_Pdiff = GetDlgItemInt(IDC_V_Col_Ramp_EB_pdiff_val);
				((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_pdiff))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Pdiff);
				LIMIT_RANGE(pLumaAdjust->V_Col_Ramp_Pdiff, 0, 255);
				break;
			case IDC_V_Col_Ramp_EB_ldiff_val:
				pLumaAdjust->V_Col_Ramp_Ldiff = GetDlgItemInt(IDC_V_Col_Ramp_EB_ldiff_val);
				((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_ldiff))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Ldiff);
				LIMIT_RANGE(pLumaAdjust->V_Col_Ramp_Ldiff, 0, 255);
				break;
			case IDC_V_Col_Ramp_EB_Sat_val:
				pLumaAdjust->V_Col_Ramp_Sat = GetDlgItemInt(IDC_V_Col_Ramp_EB_Sat_val);
				((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_Sat))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Sat);
				LIMIT_RANGE(pLumaAdjust->V_Col_Ramp_Sat, 0, 255);
				break;
			case IDC_H_Col_Edge_EB:
				pLumaAdjust->b1D_Comp_Cdiff = GetDlgItemInt(IDC_H_Col_Edge_EB);
				((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Cdiff))->SetScrollPos(pLumaAdjust->b1D_Comp_Cdiff);
				LIMIT_RANGE(pLumaAdjust->b1D_Comp_Cdiff, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_LowSat:
				pLumaAdjust->b1D_Comp_LowSat = GetDlgItemInt(IDC_H_Col_Edge_EB_LowSat);
				((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_LowSat))->SetScrollPos(pLumaAdjust->b1D_Comp_LowSat);
				LIMIT_RANGE(pLumaAdjust->b1D_Comp_LowSat, 0, 255);
				break;	
			case IDC_H_Col_Edge_EB_MidSat:
				pLumaAdjust->b1D_Comp_MidSat = GetDlgItemInt(IDC_H_Col_Edge_EB_MidSat);
				((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_MidSat))->SetScrollPos(pLumaAdjust->b1D_Comp_MidSat);
				LIMIT_RANGE(pLumaAdjust->b1D_Comp_MidSat, 0, 255);
				break;
			case IDC_H_Col_Edge_EB_HighSat:
				pLumaAdjust->b1D_Comp_HighSat = GetDlgItemInt(IDC_H_Col_Edge_EB_HighSat);
				((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_HighSat))->SetScrollPos(pLumaAdjust->b1D_Comp_HighSat);
				LIMIT_RANGE(pLumaAdjust->b1D_Comp_HighSat, 0, 255);
				break;
			case IDC_1D_Comp_EB_Chroma:
				pLumaAdjust->b1D_Comp_Chroma = GetDlgItemInt(IDC_1D_Comp_EB_Chroma);
				((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Chroma))->SetScrollPos(pLumaAdjust->b1D_Comp_Chroma);
				LIMIT_RANGE(pLumaAdjust->b1D_Comp_Chroma, 0, 255);
				break;	
				
		}
		
		if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
		{
			SetValue(nCtrlID, 0);
		}
		break;
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_1D2DTrend_C_Mode)
		{			
			UpdateValue(nCtrlID, ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel());
		}
		break;
	default:
		break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderLumaAdjust::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderLumaAdjust::OnInitDialog() 
{
	CDialog::OnInitDialog();
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;

	((CComboBox*)GetDlgItem(IDC_1D2DTrend_C_Mode))->SetCurSel(pLumaAdjust->Trend_Mode);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_1))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_2))->SetScrollRange(0, 255, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NOISE_LEVEL_TH))->SetScrollRange(0, 63, TRUE);	
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_1D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_2D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_1D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_2D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_1D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_2D))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_H))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_V))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Sensitive))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_H))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_V))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_H))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_V))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_H))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_V))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Hi))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Lo))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Hi))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Lo))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_R1R4_Pdiff))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Lo))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_pdiff))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_ldiff))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_Sat))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Cdiff))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_LowSat))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_MidSat))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_HighSat))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Chroma))->SetScrollRange(0, 255, TRUE);

	UpdateUI(0, ID_ALL);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderLumaAdjust::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	 int iPos = pScrollBar->GetScrollPos();
	int nIDC = pScrollBar->GetDlgCtrlID();
	
	switch(nSBCode)
	{
		case SB_LINERIGHT:
		case SB_PAGERIGHT:
			iPos+=1;
			break;
		case SB_LINELEFT:
		case SB_PAGELEFT:
			iPos-=1;
			break;
		case SB_THUMBTRACK:
			iPos=nPos;
			break;
		case SB_ENDSCROLL:
			break;
		default:
			break;
	}
	pScrollBar->SetScrollPos(iPos);
	
	if (UpdateValue(nIDC, pScrollBar->GetScrollPos()))
	{
		UpdateUI(pScrollBar->GetDlgCtrlID(), 0);
	}

	
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CVideoDecoderLumaAdjust::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	Draw_Status_L_Pic();
	Draw_Status_M_Pic();
	Draw_Status_H_Pic();
	Draw_Status_Normal_Pic();
	Draw_Status_Noisy_Pic();
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CVideoDecoderLumaAdjust::UpdateValue(int nIDC, BYTE value)
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;

	switch(nIDC)
	{
		case IDC_SCROLLBAR_COLOR_SATURATION_TH_1:
			pLumaAdjust->Color_Saturation_TH_1 = value;
			break;
		case IDC_SCROLLBAR_COLOR_SATURATION_TH_2:
			pLumaAdjust->Color_Saturation_TH_2 = value;
			break;
		case IDC_SCROLLBAR_NOISE_LEVEL_TH:
			pLumaAdjust->Noise_Level_TH = value;
			break;
		case IDC_1D2DTrend_C_Mode:
			pLumaAdjust->Trend_Mode = value;
			break;
		case IDC_CHECK_1D2D_TREND_DEBUG:
			pLumaAdjust->Trend_Debug = value;
			break;
		case IDC_Trend_HScroll_LowSat_1D:
			pLumaAdjust->Trend_LowSat_1D = value;
			break;
		case IDC_Trend_HScroll_LowSat_2D:
			pLumaAdjust->Trend_LowSat_2D = value;
			break;
		case IDC_Trend_HScroll_MidSat_1D:
			pLumaAdjust->Trend_MidSat_1D = value;
			break;
		case IDC_Trend_HScroll_MidSat_2D:
			pLumaAdjust->Trend_MidSat_2D = value;
			break;
		case IDC_Trend_HScroll_HighSat_1D:
			pLumaAdjust->Trend_HighSat_1D = value;
			break;
		case IDC_Trend_HScroll_HighSat_2D:
			pLumaAdjust->Trend_HighSat_2D = value;
			break;
		case IDC_EdgeModify_Hscroll_Strength_H:
			pLumaAdjust->EdgeModify_Strength_H = value;
			break;
		case IDC_EdgeModify_Hscroll_Strength_V:
			pLumaAdjust->EdgeModify_Strength_V= value;
			break;	
		case IDC_EdgeModify_Hscroll_Sensitive:
			pLumaAdjust->EdgeModify_Sensitive = value;
			break;	
		case IDC_3DComp_HScroll_LowSat_H:
			pLumaAdjust->b3DComp_LowSat_H = value;
			break;
		case IDC_3DComp_HScroll_LowSat_V:
			pLumaAdjust->b3DComp_LowSat_V = value;
			break;
		case IDC_3DComp_HScroll_MidSat_H:	
			pLumaAdjust->b3DComp_MidSat_H = value;
			break;
		case IDC_3DComp_HScroll_MidSat_V:
			pLumaAdjust->b3DComp_MidSat_V = value;
			break;
		case IDC_3DComp_HScroll_HighSat_H:
			pLumaAdjust->b3DComp_HighSat_H = value;
			break;
		case IDC_3DComp_HScroll_HighSat_V:
			pLumaAdjust->b3DComp_HighSat_V = value;
			break;
		case IDC_H_Col_Edge_HScroll_Normal_Hi:
			pLumaAdjust->H_Col_Edge_Normal_Hi = value;
			break;
		case IDC_H_Col_Edge_HScroll_Normal_Lo:
			pLumaAdjust->H_Col_Edge_Normal_Lo = value;
			break;
		case IDC_H_Col_Edge_HScroll_Noisy_Hi:
			pLumaAdjust->H_Col_Edge_Noisy_Hi = value;
			break;
		case IDC_H_Col_Edge_HScroll_Noisy_Lo:
			pLumaAdjust->H_Col_Edge_Noisy_Lo = value;
			break;
		case IDC_H_Col_Edge_HScroll_R1R4_Pdiff:
			pLumaAdjust->H_Col_Edge_R1R4_Pdiff = value;
			break;
		case IDC_V_Col_Ramp_HCroll_pdiff:
			pLumaAdjust->V_Col_Ramp_Pdiff = value;
			break;
		case IDC_V_Col_Ramp_HCroll_ldiff:
			pLumaAdjust->V_Col_Ramp_Ldiff = value;
			break;
		case IDC_V_Col_Ramp_HCroll_Sat:
			pLumaAdjust->V_Col_Ramp_Sat= value;
			break;
		case IDC_1D_Comp_HScroll_Cdiff:
			pLumaAdjust->b1D_Comp_Cdiff= value;
			break;
		case IDC_1D_Comp_HScroll_LowSat:
			pLumaAdjust->b1D_Comp_LowSat= value;
			break;
		case IDC_1D_Comp_HScroll_MidSat:
			pLumaAdjust->b1D_Comp_MidSat= value;
			break;
		case IDC_1D_Comp_HScroll_HighSat:	
			pLumaAdjust->b1D_Comp_HighSat= value;
			break;
		case IDC_1D_Comp_HScroll_Chroma:
			pLumaAdjust->b1D_Comp_Chroma= value;
			break;
		case IDC_EdgeModifyEn:
			pLumaAdjust->EdgeModifyEn= value;
			break;
		case IDC_3DCompensate_En_C:
			pLumaAdjust->b3DCompensate_En_C= value;
			break;
		case IDC_H_Col_Edge_CB_R1:
			pLumaAdjust->H_Col_Edge_R1= value;
			break;
		case IDC_H_Col_Edge_CB_R2:
			pLumaAdjust->H_Col_Edge_R2= value;
			break;
		case IDC_H_Col_Edge_CB_R3:
			pLumaAdjust->H_Col_Edge_R3= value;
			break;
		case IDC_H_Col_Edge_CB_R4:
			pLumaAdjust->H_Col_Edge_R4= value;
			break;
		case IDC_H_Col_Edge_CB_R5:
			pLumaAdjust->H_Col_Edge_R5= value;
			break;
		case IDC_H_Col_Edge_CB_R6:
			pLumaAdjust->H_Col_Edge_R6= value;
			break;
		case IDC_H_Col_Edge_CB_R7:
			pLumaAdjust->H_Col_Edge_R7= value;
			break;
		case IDC_H_Col_Edge_CB_R8:
			pLumaAdjust->H_Col_Edge_R8= value;
			break;
		case IDC_1D_Compensate_CB_En:
			pLumaAdjust->b1D_Compensate_En= value;
			break;
		case IDC_1D_Compensate_CB_PhaseCheck:
			pLumaAdjust->b1D_Compensate_PhaseCheck= value;
			break;
		case IDC_1D_Compensate_CB_High_Saturation:
			pLumaAdjust->b1D_Compensate_High_Saturation= value;
			break;
		case IDC_1D_Compensate_CB_Advance_1D_judge:	
			pLumaAdjust->b1D_Compensate_Advance_1D_judge= value;
			break;
		case IDC_H_Col_Edge_CB_Debug:	
			pLumaAdjust->H_Col_Edge_Debug= value;
			break;
		case IDC_1D_Compensate_CB_Debug:	
			pLumaAdjust->b1D_Compensate_Debug= value;
			break;
		case IDC_EdgeModifyDebug:	
			pLumaAdjust->EdgeModify_Debug= value;
			break;	
		case IDC_V_Col_Ramp_C_Debug:	
			pLumaAdjust->V_Col_Ramp_Debug= value;
			break;
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}
	
	return TRUE;
}

void CVideoDecoderLumaAdjust::SetValue(int nIDC, int nItem)
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;

	//Color Saturation
	if (nIDC == IDC_EDIT_COLOR_SATURATION_TH_1 || nIDC == IDC_SCROLLBAR_COLOR_SATURATION_TH_1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_COLOR_SATURATION_TH_1_ADDR, pLumaAdjust->Color_Saturation_TH_1);
	}
	if (nIDC == IDC_EDIT_COLOR_SATURATION_TH_2 || nIDC == IDC_SCROLLBAR_COLOR_SATURATION_TH_2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_COLOR_SATURATION_TH_2_ADDR, pLumaAdjust->Color_Saturation_TH_2);
	}

	//Noise Level
	if (nIDC == IDC_SCROLLBAR_NOISE_LEVEL_TH || nIDC == IDC_EDIT_NOISE_LEVEL_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_NOISE_LEVEL_TH_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(LUMAADJ_NOISE_LEVEL_TH_ADDR, 0, 5)+pLumaAdjust->Noise_Level_TH);
	}

	// 1D / 2D Trend
	//Mode
	if (nIDC == IDC_1D2DTrend_C_Mode || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MODE_ADDR)&0xf0)+pLumaAdjust->Trend_Mode);
	}
	//Debug
	if (nIDC == IDC_CHECK_1D2D_TREND_DEBUG || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_DEBUG_ADDR)&0x07)+(pLumaAdjust->Trend_Debug ? 0xa8:0));
	}
	//Low Sat
	if (nIDC == IDC_Trend_HScroll_LowSat_1D || nIDC == IDC_LumaAdjust_Trend_EB_LowSat_1D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_LOWSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_LOWSAT_ADDR)&0xf0)+pLumaAdjust->Trend_LowSat_1D);
	}
	if (nIDC == IDC_Trend_HScroll_LowSat_2D || nIDC == IDC_LumaAdjust_Trend_EB_LowSat_2D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_LOWSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_LOWSAT_ADDR)&0x0f)+(pLumaAdjust->Trend_LowSat_2D<<4));
	}
	//Mid Sat
	if (nIDC == IDC_Trend_HScroll_MidSat_1D || nIDC == IDC_LumaAdjust_Trend_EB_MidSat_1D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MIDSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MIDSAT_ADDR)&0xf0)+pLumaAdjust->Trend_MidSat_1D);
	}
	if (nIDC == IDC_Trend_HScroll_MidSat_2D || nIDC == IDC_LumaAdjust_Trend_EB_MidSat_2D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MIDSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MIDSAT_ADDR)&0x0f)+(pLumaAdjust->Trend_MidSat_2D<<4));
	}
	//High Sat
	if (nIDC == IDC_Trend_HScroll_HighSat_1D || nIDC == IDC_LumaAdjust_Trend_EB_HighSat_1D ||nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_HIGHSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_HIGHSAT_ADDR)&0xf0)+pLumaAdjust->Trend_HighSat_1D);
	}
	if (nIDC == IDC_Trend_HScroll_HighSat_2D || nIDC == IDC_LumaAdjust_Trend_EB_HighSat_2D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_HIGHSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_HIGHSAT_ADDR)&0x0f)+(pLumaAdjust->Trend_HighSat_2D<<4));
	}

	//Edge Modify
	//Enable
	if (nIDC == IDC_EdgeModifyEn || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_EDGEMODIFY_EN_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_EDGEMODIFY_EN_ADDR)&0xbf)+(pLumaAdjust->EdgeModifyEn<<6));
	}	
	//Debug
	if (nIDC == IDC_EdgeModifyDebug || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MODE_ADDR)&0xf0)+(pLumaAdjust->EdgeModify_Debug ? 0x9 : 0));
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_DEBUG_ADDR)&0x07)+(pLumaAdjust->EdgeModify_Debug ? 0xa8 : 0));
	}
	if (nIDC == IDC_EdgeModify_Hscroll_Strength_H || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_EDGEMODIFY_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_EDGEMODIFY_ADDR)&0x3f)+(pLumaAdjust->EdgeModify_Strength_H<<6));
	}
	if (nIDC == IDC_EdgeModify_Hscroll_Strength_V || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_EDGEMODIFY_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_EDGEMODIFY_ADDR)&0xcf)+(pLumaAdjust->EdgeModify_Strength_V<<4));
	}
	if (nIDC == IDC_EdgeModify_Hscroll_Sensitive || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_EDGEMODIFY_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_EDGEMODIFY_ADDR)&0xf0)+pLumaAdjust->EdgeModify_Sensitive);
	}


	// 3D compensate
	//En
	if (nIDC == IDC_3DCompensate_En_C || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_EN_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_EN_ADDR)&0xfd)+(pLumaAdjust->b3DCompensate_En_C<<1));
	}		
	//Low Sat
	if (nIDC == IDC_3DComp_HScroll_LowSat_H || nIDC == IDC_3DComp_LowSat_H_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR)&0xf0)+pLumaAdjust->b3DComp_LowSat_H);
	}
	if (nIDC == IDC_3DComp_HScroll_LowSat_V || nIDC == IDC_3DComp_LowSat_V_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_LOWSAT_ADDR)&0x0f)+(pLumaAdjust->b3DComp_LowSat_V<<4));
	}
	//Mid Sat
	if (nIDC == IDC_3DComp_HScroll_MidSat_H || nIDC == IDC_3DComp_MidSat_H_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR)&0xf0)+pLumaAdjust->b3DComp_MidSat_H);
	}
	if (nIDC == IDC_3DComp_HScroll_MidSat_V || nIDC == IDC_3DComp_MidSat_V_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_MIDSAT_ADDR)&0x0f)+(pLumaAdjust->b3DComp_MidSat_V<<4));
	}
	//High Sat
	if (nIDC == IDC_3DComp_HScroll_HighSat_H || nIDC == IDC_3DComp_HighSat_H_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR)&0xf0)+pLumaAdjust->b3DComp_HighSat_H);
	}
	if (nIDC == IDC_3DComp_HScroll_HighSat_V || nIDC == IDC_3DComp_HighSat_V_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_3D_COMPENSATE_HIGHSAT_ADDR)&0x0f)+(pLumaAdjust->b3DComp_HighSat_V<<4));
	}

	//Hor col Edge Det
	//R1 ~ R8
	if (nIDC == IDC_H_Col_Edge_CB_R1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR,( g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xfe)+pLumaAdjust->H_Col_Edge_R1);	
	}
	if (nIDC == IDC_H_Col_Edge_CB_R2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR,( g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xfd)+(pLumaAdjust->H_Col_Edge_R2<<1));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R3 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR,( g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xfb)+(pLumaAdjust->H_Col_Edge_R3<<2));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R4 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xf7)+(pLumaAdjust->H_Col_Edge_R4<<3));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R5 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xef)+(pLumaAdjust->H_Col_Edge_R5<<4));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R6 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xdf)+(pLumaAdjust->H_Col_Edge_R6<<5));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R7 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0xbf)+(pLumaAdjust->H_Col_Edge_R7<<6));
	}
	if (nIDC == IDC_H_Col_Edge_CB_R8 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R_ADDR)&0x7f)+(pLumaAdjust->H_Col_Edge_R8<<7));
	}

	//Debug
	if (nIDC == IDC_H_Col_Edge_CB_Debug || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MODE_ADDR)&0xf0)+(pLumaAdjust->H_Col_Edge_Debug ? 0x7 : 0));
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_DEBUG_ADDR)&0x07)+(pLumaAdjust->H_Col_Edge_Debug ? 0xa8 : 0));
	}
	
	// Normal
	if (nIDC == IDC_H_Col_Edge_HScroll_Normal_Hi || nIDC == IDC_H_Col_Edge_EB_Normal_Hi || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_NORMAL_HI_ADDR, pLumaAdjust->H_Col_Edge_Normal_Hi);
	}
	if (nIDC == IDC_H_Col_Edge_HScroll_Normal_Lo || nIDC == IDC_H_Col_Edge_EB_Normal_Lo || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_NORMAL_LO_ADDR, pLumaAdjust->H_Col_Edge_Normal_Lo);
	}

	// Noisy
	if (nIDC == IDC_H_Col_Edge_HScroll_Noisy_Hi || nIDC == IDC_H_Col_Edge_EB_Noisy_Hi || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_NOISY_HI_ADDR, pLumaAdjust->H_Col_Edge_Noisy_Hi);
	}
	if (nIDC == IDC_H_Col_Edge_HScroll_Noisy_Lo || nIDC == IDC_H_Col_Edge_EB_Noisy_Lo || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_NOISY_LO_ADDR, pLumaAdjust->H_Col_Edge_Noisy_Lo);
	}

	// R1 & R4
	if (nIDC == IDC_H_Col_Edge_HScroll_R1R4_Pdiff || nIDC == IDC_H_Col_Edge_EB_R1R4_Pdiff || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_HOR_COL_EDGE_DET_R1R4_ADDR, pLumaAdjust->H_Col_Edge_R1R4_Pdiff);
	}

	//Ver Col Ramp Det
	//Debug
	if (nIDC == IDC_V_Col_Ramp_C_Debug || nItem == ITEM_ALL)
	{
		//g_CFrmConnect->WriteRegByAddr(LUMAADJ_EDGEMODIFY_EN_ADDR, pLumaAdjust->V_Col_Ramp_Debug ? 0xeb : 0);
		//g_CFrmConnect->WriteRegByAddr(LUMAADJ_TREND_MODE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(LUMAADJ_TREND_MODE_ADDR, 0, 3)+(pLumaAdjust->V_Col_Ramp_Debug ? 0x6 : 0));
		//g_CFrmConnect->WriteByteByAddr(LUMAADJ_VER_COL_RAMP_DET_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_VER_COL_RAMP_DET_DEBUG_ADDR)&0xdf)+(pLumaAdjust->V_Col_Ramp_Debug<<5));
	}
	if (nIDC == IDC_V_Col_Ramp_HCroll_pdiff || nIDC == IDC_V_Col_Ramp_EB_pdiff_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_VER_COL_RAMP_DET_P_DIFF_ADDR, pLumaAdjust->V_Col_Ramp_Pdiff);
	}
	if (nIDC == IDC_V_Col_Ramp_HCroll_ldiff || nIDC == IDC_V_Col_Ramp_EB_ldiff_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_VER_COL_RAMP_DET_L_DIFF_ADDR, pLumaAdjust->V_Col_Ramp_Ldiff);
	}
	if (nIDC == IDC_V_Col_Ramp_HCroll_Sat || nIDC == IDC_V_Col_Ramp_EB_Sat_val || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_VER_COL_RAMP_DET_SAT_ADDR, pLumaAdjust->V_Col_Ramp_Sat);
	}
	
	// 1D Compensate
	//EN
	if (nIDC == IDC_1D_Compensate_CB_En || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR)&0xfe)+pLumaAdjust->b1D_Compensate_En);
	}
	//Debug
	if (nIDC == IDC_1D_Compensate_CB_Debug || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_MODE_ADDR)&0xf0)+(pLumaAdjust->b1D_Compensate_Debug ? 0x8 : 0));
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_TREND_DEBUG_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_TREND_DEBUG_ADDR)&0x07)+(pLumaAdjust->b1D_Compensate_Debug ? 0xa8 : 0));
	}
	if (nIDC == IDC_1D_Compensate_CB_Advance_1D_judge || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR)&0xfd)+(pLumaAdjust->b1D_Compensate_Advance_1D_judge<<1));
	}
	if (nIDC == IDC_1D_Compensate_CB_PhaseCheck || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR)&0xfb)+(pLumaAdjust->b1D_Compensate_PhaseCheck<<2));
	}
	if (nIDC == IDC_1D_Compensate_CB_High_Saturation || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR, (g_CFrmConnect->ReadByteByAddr(LUMAADJ_1D_COMPENSATE_ADDR)&0xf7)+(pLumaAdjust->b1D_Compensate_High_Saturation<<3));
	}

	//C-Diff
	if (nIDC == IDC_1D_Comp_HScroll_Cdiff || nIDC == IDC_H_Col_Edge_EB || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_C_DIFF_ADDR, pLumaAdjust->b1D_Comp_Cdiff);
	}

	//Sat
	if (nIDC == IDC_1D_Comp_HScroll_LowSat || nIDC == IDC_H_Col_Edge_EB_LowSat || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_LOWSAT_ADDR, pLumaAdjust->b1D_Comp_LowSat);
	}
	if (nIDC == IDC_1D_Comp_HScroll_MidSat || nIDC == IDC_H_Col_Edge_EB_MidSat || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_MIDSAT_ADDR,pLumaAdjust->b1D_Comp_MidSat);
	}
	if (nIDC == IDC_1D_Comp_HScroll_HighSat || nIDC == IDC_H_Col_Edge_EB_HighSat || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_HIGHSAT_ADDR, pLumaAdjust->b1D_Comp_HighSat);
	}

	//Chroma
	if (nIDC == IDC_1D_Comp_HScroll_Chroma || nIDC == IDC_1D_Comp_EB_Chroma || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(LUMAADJ_1D_COMPENSATE_CHROMA_ADDR, pLumaAdjust->b1D_Comp_Chroma);
	}



}

void CVideoDecoderLumaAdjust::UpdateUI(int nID, int nItem)
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	if (nID == IDC_SCROLLBAR_COLOR_SATURATION_TH_1 ||  nID == IDC_EDIT_COLOR_SATURATION_TH_1 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_1))->SetScrollPos(pLumaAdjust->Color_Saturation_TH_1, TRUE);
		SetDlgItemInt(IDC_EDIT_COLOR_SATURATION_TH_1, pLumaAdjust->Color_Saturation_TH_1, FALSE);
	}

	if (nID == IDC_SCROLLBAR_COLOR_SATURATION_TH_2 ||  nID == IDC_EDIT_COLOR_SATURATION_TH_2 || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SATURATION_TH_2))->SetScrollPos(pLumaAdjust->Color_Saturation_TH_2, TRUE);
		SetDlgItemInt(IDC_EDIT_COLOR_SATURATION_TH_2, pLumaAdjust->Color_Saturation_TH_2, FALSE);
	}

	if (nID == IDC_SCROLLBAR_NOISE_LEVEL_TH ||  nID == IDC_EDIT_NOISE_LEVEL_TH || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NOISE_LEVEL_TH))->SetScrollPos(pLumaAdjust->Noise_Level_TH, TRUE);
		SetDlgItemInt(IDC_EDIT_NOISE_LEVEL_TH, pLumaAdjust->Noise_Level_TH, FALSE);
	}

	if (nID == IDC_Trend_HScroll_LowSat_1D ||  nID == IDC_LumaAdjust_Trend_EB_LowSat_1D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_1D))->SetScrollPos(pLumaAdjust->Trend_LowSat_1D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_LowSat_1D, pLumaAdjust->Trend_LowSat_1D, FALSE);
	}

	if (nID == IDC_Trend_HScroll_LowSat_2D ||  nID == IDC_LumaAdjust_Trend_EB_LowSat_2D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_LowSat_2D))->SetScrollPos(pLumaAdjust->Trend_LowSat_2D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_LowSat_2D, pLumaAdjust->Trend_LowSat_2D, FALSE);
	}

	if (nID == IDC_Trend_HScroll_MidSat_1D ||  nID == IDC_LumaAdjust_Trend_EB_MidSat_1D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_1D))->SetScrollPos(pLumaAdjust->Trend_MidSat_1D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_MidSat_1D, pLumaAdjust->Trend_MidSat_1D, FALSE);
	}

	if (nID == IDC_Trend_HScroll_MidSat_2D ||  nID == IDC_LumaAdjust_Trend_EB_MidSat_2D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_MidSat_2D))->SetScrollPos(pLumaAdjust->Trend_MidSat_2D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_MidSat_2D, pLumaAdjust->Trend_MidSat_2D, FALSE);
	}

	if (nID == IDC_Trend_HScroll_HighSat_1D ||  nID == IDC_LumaAdjust_Trend_EB_HighSat_1D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_1D))->SetScrollPos(pLumaAdjust->Trend_HighSat_1D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_HighSat_1D, pLumaAdjust->Trend_HighSat_1D, FALSE);
	}

	if (nID == IDC_Trend_HScroll_HighSat_2D ||  nID == IDC_LumaAdjust_Trend_EB_HighSat_2D || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_Trend_HScroll_HighSat_2D))->SetScrollPos(pLumaAdjust->Trend_HighSat_2D, TRUE);
		SetDlgItemInt(IDC_LumaAdjust_Trend_EB_HighSat_2D, pLumaAdjust->Trend_HighSat_2D, FALSE);
	}

	if (nID == IDC_EdgeModify_Hscroll_Strength_H ||  nID == IDC_EdgeModify_Strength_H_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_H))->SetScrollPos(pLumaAdjust->EdgeModify_Strength_H, TRUE);
		SetDlgItemInt(IDC_EdgeModify_Strength_H_val, pLumaAdjust->EdgeModify_Strength_H, FALSE);
	}

	if (nID == IDC_EdgeModify_Hscroll_Strength_V ||  nID == IDC_EdgeModify_Strength_V_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Strength_V))->SetScrollPos(pLumaAdjust->EdgeModify_Strength_V, TRUE);
		SetDlgItemInt(IDC_EdgeModify_Strength_V_val, pLumaAdjust->EdgeModify_Strength_V, FALSE);
	}

	if (nID == IDC_EdgeModify_Hscroll_Sensitive ||  nID == IDC_EdgeModify_Sensitive_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_EdgeModify_Hscroll_Sensitive))->SetScrollPos(pLumaAdjust->EdgeModify_Sensitive, TRUE);
		SetDlgItemInt(IDC_EdgeModify_Sensitive_val, pLumaAdjust->EdgeModify_Sensitive, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_LowSat_H ||  nID == IDC_3DComp_LowSat_H_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_H))->SetScrollPos(pLumaAdjust->b3DComp_LowSat_H, TRUE);
		SetDlgItemInt(IDC_3DComp_LowSat_H_val, pLumaAdjust->b3DComp_LowSat_H, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_LowSat_V ||  nID == IDC_3DComp_LowSat_V_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_LowSat_V))->SetScrollPos(pLumaAdjust->b3DComp_LowSat_V, TRUE);
		SetDlgItemInt(IDC_3DComp_LowSat_V_val, pLumaAdjust->b3DComp_LowSat_V, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_MidSat_H ||  nID == IDC_3DComp_MidSat_H_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_H))->SetScrollPos(pLumaAdjust->b3DComp_MidSat_H, TRUE);
		SetDlgItemInt(IDC_3DComp_MidSat_H_val, pLumaAdjust->b3DComp_MidSat_H, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_MidSat_V ||  nID == IDC_3DComp_MidSat_V_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_MidSat_V))->SetScrollPos(pLumaAdjust->b3DComp_MidSat_V, TRUE);
		SetDlgItemInt(IDC_3DComp_MidSat_V_val, pLumaAdjust->b3DComp_MidSat_V, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_HighSat_H ||  nID == IDC_3DComp_HighSat_H_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_H))->SetScrollPos(pLumaAdjust->b3DComp_HighSat_H, TRUE);
		SetDlgItemInt(IDC_3DComp_HighSat_H_val, pLumaAdjust->b3DComp_HighSat_H, FALSE);
	}

	if (nID == IDC_3DComp_HScroll_HighSat_V ||  nID == IDC_3DComp_HighSat_V_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_3DComp_HScroll_HighSat_V))->SetScrollPos(pLumaAdjust->b3DComp_HighSat_V, TRUE);
		SetDlgItemInt(IDC_3DComp_HighSat_V_val, pLumaAdjust->b3DComp_HighSat_V, FALSE);
	}

	if (nID == IDC_H_Col_Edge_HScroll_Normal_Hi ||  nID == IDC_H_Col_Edge_EB_Normal_Hi || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Hi))->SetScrollPos(pLumaAdjust->H_Col_Edge_Normal_Hi, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_Normal_Hi, pLumaAdjust->H_Col_Edge_Normal_Hi, FALSE);
	}

	if (nID == IDC_H_Col_Edge_HScroll_Normal_Lo ||  nID == IDC_H_Col_Edge_EB_Normal_Lo || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Normal_Lo))->SetScrollPos(pLumaAdjust->H_Col_Edge_Normal_Lo, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_Normal_Lo, pLumaAdjust->H_Col_Edge_Normal_Lo, FALSE);
	}

	if (nID == IDC_H_Col_Edge_HScroll_Noisy_Hi ||  nID == IDC_H_Col_Edge_EB_Noisy_Hi || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Hi))->SetScrollPos(pLumaAdjust->H_Col_Edge_Noisy_Hi, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_Noisy_Hi, pLumaAdjust->H_Col_Edge_Noisy_Hi, FALSE);
	}

	if (nID == IDC_H_Col_Edge_HScroll_Noisy_Lo ||  nID == IDC_H_Col_Edge_EB_Noisy_Lo || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_Noisy_Lo))->SetScrollPos(pLumaAdjust->H_Col_Edge_Noisy_Lo, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_Noisy_Lo, pLumaAdjust->H_Col_Edge_Noisy_Lo, FALSE);
	}

	if (nID == IDC_H_Col_Edge_HScroll_R1R4_Pdiff ||  nID == IDC_H_Col_Edge_EB_R1R4_Pdiff || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_H_Col_Edge_HScroll_R1R4_Pdiff))->SetScrollPos(pLumaAdjust->H_Col_Edge_R1R4_Pdiff, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_R1R4_Pdiff, pLumaAdjust->H_Col_Edge_R1R4_Pdiff, FALSE);
	}

	if (nID == IDC_V_Col_Ramp_HCroll_pdiff ||  nID == IDC_V_Col_Ramp_EB_pdiff_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_pdiff))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Pdiff, TRUE);
		SetDlgItemInt(IDC_V_Col_Ramp_EB_pdiff_val, pLumaAdjust->V_Col_Ramp_Pdiff, FALSE);
	}

	if (nID == IDC_V_Col_Ramp_HCroll_ldiff ||  nID == IDC_V_Col_Ramp_EB_ldiff_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_ldiff))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Ldiff, TRUE);
		SetDlgItemInt(IDC_V_Col_Ramp_EB_ldiff_val, pLumaAdjust->V_Col_Ramp_Ldiff, FALSE);
	}

	if (nID == IDC_V_Col_Ramp_HCroll_Sat ||  nID == IDC_V_Col_Ramp_EB_Sat_val || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_V_Col_Ramp_HCroll_Sat))->SetScrollPos(pLumaAdjust->V_Col_Ramp_Sat, TRUE);
		SetDlgItemInt(IDC_V_Col_Ramp_EB_Sat_val, pLumaAdjust->V_Col_Ramp_Sat, FALSE);
	}

	if (nID == IDC_1D_Comp_HScroll_Cdiff ||  nID == IDC_H_Col_Edge_EB || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Cdiff))->SetScrollPos(pLumaAdjust->b1D_Comp_Cdiff, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB, pLumaAdjust->b1D_Comp_Cdiff, FALSE);
	}

	if (nID == IDC_1D_Comp_HScroll_LowSat ||  nID == IDC_H_Col_Edge_EB_LowSat || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_LowSat))->SetScrollPos(pLumaAdjust->b1D_Comp_LowSat, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_LowSat, pLumaAdjust->b1D_Comp_LowSat, FALSE);
	}

	if (nID == IDC_1D_Comp_HScroll_MidSat ||  nID == IDC_H_Col_Edge_EB_MidSat || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_MidSat))->SetScrollPos(pLumaAdjust->b1D_Comp_MidSat, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_MidSat, pLumaAdjust->b1D_Comp_MidSat, FALSE);
	}

	if (nID == IDC_1D_Comp_HScroll_HighSat ||  nID == IDC_H_Col_Edge_EB_HighSat || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_HighSat))->SetScrollPos(pLumaAdjust->b1D_Comp_HighSat, TRUE);
		SetDlgItemInt(IDC_H_Col_Edge_EB_HighSat, pLumaAdjust->b1D_Comp_HighSat, FALSE);
	}

	if (nID == IDC_1D_Comp_HScroll_Chroma ||  nID == IDC_1D_Comp_EB_Chroma || nItem == ID_ALL)
	{
		((CScrollBar*)GetDlgItem(IDC_1D_Comp_HScroll_Chroma))->SetScrollPos(pLumaAdjust->b1D_Comp_Chroma, TRUE);
		SetDlgItemInt(IDC_1D_Comp_EB_Chroma, pLumaAdjust->b1D_Comp_Chroma, FALSE);
	}
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		pLumaAdjust->Color_Saturation_21C_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_COLOR_SATURATION_ADDR);
		pLumaAdjust->Noise_Level_23E_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_NOISE_LEVEL_23E_STATUS_ADDR);
	}

	if (nID == IDC_EDIT_LUMA_ADJUST_21C_STATUS || nItem == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_LUMA_ADJUST_21C_STATUS, pLumaAdjust->Color_Saturation_21C_Status, FALSE);
	}

	if (nID == IDC_EDIT_LUMA_ADJUST_23E_STATUS || nItem == ID_ALL)
	{
		SetDlgItemInt(IDC_EDIT_LUMA_ADJUST_23E_STATUS, pLumaAdjust->Noise_Level_23E_Status, FALSE);
	}

	((CButton*)GetDlgItem(IDC_EdgeModifyEn))->SetCheck((pLumaAdjust->EdgeModifyEn));
	((CButton*)GetDlgItem(IDC_3DCompensate_En_C))->SetCheck((pLumaAdjust->b3DCompensate_En_C));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R1))->SetCheck((pLumaAdjust->H_Col_Edge_R1));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R2))->SetCheck((pLumaAdjust->H_Col_Edge_R2));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R3))->SetCheck((pLumaAdjust->H_Col_Edge_R3));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R4))->SetCheck((pLumaAdjust->H_Col_Edge_R4));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R5))->SetCheck((pLumaAdjust->H_Col_Edge_R5));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R6))->SetCheck((pLumaAdjust->H_Col_Edge_R6));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R7))->SetCheck((pLumaAdjust->H_Col_Edge_R7));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_R8))->SetCheck((pLumaAdjust->H_Col_Edge_R8));
	((CButton*)GetDlgItem(IDC_1D_Compensate_CB_En))->SetCheck((pLumaAdjust->b1D_Compensate_En));
	((CButton*)GetDlgItem(IDC_1D_Compensate_CB_PhaseCheck))->SetCheck((pLumaAdjust->b1D_Compensate_PhaseCheck));
	((CButton*)GetDlgItem(IDC_1D_Compensate_CB_High_Saturation))->SetCheck((pLumaAdjust->b1D_Compensate_High_Saturation));
	((CButton*)GetDlgItem(IDC_1D_Compensate_CB_Advance_1D_judge))->SetCheck((pLumaAdjust->b1D_Compensate_Advance_1D_judge));
	((CButton*)GetDlgItem(IDC_CHECK_1D2D_TREND_DEBUG))->SetCheck((pLumaAdjust->Trend_Debug));
	((CButton*)GetDlgItem(IDC_H_Col_Edge_CB_Debug))->SetCheck((pLumaAdjust->H_Col_Edge_Debug));
	((CButton*)GetDlgItem(IDC_1D_Compensate_CB_Debug))->SetCheck((pLumaAdjust->b1D_Compensate_Debug));
	((CButton*)GetDlgItem(IDC_V_Col_Ramp_C_Debug))->SetCheck((pLumaAdjust->V_Col_Ramp_Debug));
	((CButton*)GetDlgItem(IDC_EdgeModifyDebug))->SetCheck((pLumaAdjust->EdgeModify_Debug));

	GetDlgItem(IDC_EdgeModifyDebug)->ShowWindow(bOpenHideItem);
	GetDlgItem(IDC_V_Col_Ramp_C_Debug)->ShowWindow(bOpenHideItem);
	
	if (nItem == ID_ALL)
	{
		Draw_Status_L_Pic();
		Draw_Status_M_Pic();
		Draw_Status_H_Pic();
		Draw_Status_Normal_Pic();
		Draw_Status_Noisy_Pic();
	}
	g_pVideoDecoder->m_bSVDSync = bSyncTemp;

}

void CVideoDecoderLumaAdjust::Draw_Status_L_Pic()
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_L));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		if(pLumaAdjust->Color_Saturation_21C_Status <= pLumaAdjust->Color_Saturation_TH_1) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,255,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderLumaAdjust::Draw_Status_M_Pic()
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_M));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		pLumaAdjust->Color_Saturation_21C_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_COLOR_SATURATION_ADDR);
		if((pLumaAdjust->Color_Saturation_21C_Status > pLumaAdjust->Color_Saturation_TH_1) && (pLumaAdjust->Color_Saturation_21C_Status < pLumaAdjust->Color_Saturation_TH_2)) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,191,255));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderLumaAdjust::Draw_Status_H_Pic()
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;
	//int i21CValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_STATUS_H));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	

	if (g_CFrmConnect->m_bTvConnect)
	{
		pLumaAdjust->Color_Saturation_21C_Status = g_CFrmConnect->ReadByteByAddr(LUMAADJ_COLOR_SATURATION_ADDR);
		if(pLumaAdjust->Color_Saturation_21C_Status >= pLumaAdjust->Color_Saturation_TH_2 && pLumaAdjust->Color_Saturation_TH_2 != 0) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,60,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}


void CVideoDecoderLumaAdjust::Draw_Status_Normal_Pic()
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;
	int i23eValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_NORMAL));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i23eValue = g_CFrmConnect->ReadByteByAddr(LUMAADJ_NOISE_LEVEL_23E_STATUS_ADDR);
		if(i23eValue <= pLumaAdjust->Noise_Level_TH) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(0,255,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderLumaAdjust::Draw_Status_Noisy_Pic()
{
	LUMA_ADJUST *pLumaAdjust = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].lumaadjust;
	int i23eValue;
	CMemDCEx MemDC(GetDlgItem(IDC_FRAME_NOISY));
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetCoord(0,0, 100, 100);	
	
	if (g_CFrmConnect->m_bTvConnect)
	{
		i23eValue = g_CFrmConnect->ReadByteByAddr(LUMAADJ_NOISE_LEVEL_23E_STATUS_ADDR);
		if(i23eValue > pLumaAdjust->Noise_Level_TH) 
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,60,0));
		}
		else
		{
			MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
		}
	}
	else
	{
		MemDC.FillSolidRect(0,0,100, 100,RGB(255,255,255));
	}
	
}

void CVideoDecoderLumaAdjust::OpenHideItem()
{
	bOpenHideItem = TRUE;
	UpdateUI(0, ID_ALL);
}

