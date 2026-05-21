// VideoDecoderNewSub9Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub9Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub9Dlg dialog


CVideoDecoderNewSub9Dlg::CVideoDecoderNewSub9Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub9Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub9Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub9Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub9Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub9Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub9Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub9Dlg message handlers

BOOL CVideoDecoderNewSub9Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE value;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			 if (nCtrlID == IDC_COMBO_CBCR_DELAY_STAGE_2_MODE)
			{			
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				pColorSharp->CbCr_Delay_Satge_2_Mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}
			break;
	
		case BN_CLICKED:
			if(nCtrlID ==IDC_CHECK_UV_INTERVAL_ENABLE)
			{
				ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;
				pAdvAdj->uv_interval_enable = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
				{
					g_CFrmConnect->WriteRegByAddr(ADVADJ_UV_INTERVAL_ENABLE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(ADVADJ_UV_INTERVAL_ENABLE_ADDR, 7, 7)+(pAdvAdj->uv_interval_enable<<7));
				}
			}
			
			if(nCtrlID ==IDC_CHECK_COLOR_BYP_BW)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				pColorSharp->bByp_BW_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
				{
					g_CFrmConnect->WriteRegByAddr(COLOR_BYP_BW_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_BYP_BW_ADDR, 3, 3)+(pColorSharp->bByp_BW_en<<3));
				}
			}

			if(nCtrlID ==IDC_CHECK_COLOR_AXIS_SW)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				pColorSharp->bAxis_SW_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
				{
					g_CFrmConnect->WriteRegByAddr(COLOR_BYP_BW_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_BYP_BW_ADDR, 2, 2)+(pColorSharp->bAxis_SW_en<<2));
				}
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_YC_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xf7) + (value<<3);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_GN_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xef) + (value<<4);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_RB_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xdf) + (value<<5);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_CY_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xfe) + (value);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_MG_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xfd) + (value<<1);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}

			if(nCtrlID ==IDC_CHECK_CBCR_DELAY_STAGE_2_BR_ENABLE)
			{
				COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
				value = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
				pColorSharp->CbCr_Delay_Satge_2_Enable = (pColorSharp->CbCr_Delay_Satge_2_Enable & 0xfb) + (value<<2);
				
				if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync) SetValue(nCtrlID, 0);
			}
			
			break;
		case EN_CHANGE:
			break;
		default:
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub9Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub9Dlg::UpdateValue(int nIDC, BYTE value)
{
	COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
	BYTE colorThird[5][2] = {{0,0},{1,0},{1,1},{1,2},{1,3}};

	switch(nIDC)
	{		
	case IDC_SCROLLBAR_COLOR_SHARP_CB_FIRST:
		pColorSharp->color_cb_first = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_CR_FIRST:
		pColorSharp->color_cr_first = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_CB_SECOND:
		pColorSharp->color_cb_second = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_CR_SECOND:
		pColorSharp->color_cr_second = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_CB_THIRD:
		pColorSharp->color_cb_third_option = value;
		pColorSharp->color_cb_third_value[0] = colorThird[value][0];
		pColorSharp->color_cb_third_value[1] = colorThird[value][1];
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_CR_THIRD:
		pColorSharp->color_cr_third_option = value;
		pColorSharp->color_cr_third_value[0] = colorThird[value][0];
		pColorSharp->color_cr_third_value[1] = colorThird[value][1];
		break;
	case IDC_SCROLLBAR_UVDELAY_CB_SLOPE:
		pColorSharp->uvdelay_cb_slope = value;
		break;
	case IDC_SCROLLBAR_UVDELAY_CB_INTERVAL:
		pColorSharp->uvdelay_cb_interval = value;
		break;
	case IDC_SCROLLBAR_UVDELAY_CR_SLOPE:
		pColorSharp->uvdelay_cr_slope = value;
		break;
	case IDC_SCROLLBAR_UVDELAY_CR_INTERVAL:
		pColorSharp->uvdelay_cr_interval = value;
		break;
	case IDC_SCROLLBAR_COLOR_CB_SIG_WIDTH:
		pColorSharp->color_cb_sig_width = value;
		break;
	case IDC_SCROLLBAR_COLOR_CR_SIG_WIDTH:
		pColorSharp->color_cr_sig_width = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M:
		pColorSharp->uvdelay_scene_cross_cb_G2M = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G:
		pColorSharp->uvdelay_scene_cross_cb_M2G = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C:
		pColorSharp->uvdelay_scene_cross_cb_Y2C = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y:
		pColorSharp->uvdelay_scene_cross_cb_C2Y = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B:
		pColorSharp->uvdelay_scene_cross_cb_R2B = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R:
		pColorSharp->uvdelay_scene_cross_cb_B2R = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M:
		pColorSharp->uvdelay_scene_cross_cr_G2M = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G:
		pColorSharp->uvdelay_scene_cross_cr_M2G = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C:
		pColorSharp->uvdelay_scene_cross_cr_Y2C = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y:
		pColorSharp->uvdelay_scene_cross_cr_C2Y = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B:
		pColorSharp->uvdelay_scene_cross_cr_R2B = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R:
		pColorSharp->uvdelay_scene_cross_cr_B2R = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_DBG_PIXEL_DELAY:
		pColorSharp->uvdelay_dbg_pixel_delay = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_LOW_SATURATION_SCENE:
		pColorSharp->color_low_saturation_scene = value;
		break;
	case IDC_SCROLLBAR_COLOR_SHARP_BYP_BW_LENGTH:
		pColorSharp->byp_bw_length = value;
		break;
	case IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_COLOR_RANGE:
		pColorSharp->CbCr_Delay_Satge_2_Color_Range = value;
		break;
	case IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_THRESHOLD:
		pColorSharp->CbCr_Delay_Satge_2_Threshold = value;
		break;	
	default:
		return FALSE;
	}

	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(nIDC, 0);
	}

	return TRUE;
}

void CVideoDecoderNewSub9Dlg::SetValue(int nIDC, int nItem)
{
	COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;
	BYTE value;

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CB_FIRST || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CB_FIRST_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CB_FIRST_ADDR, 4, 6)+(pColorSharp->color_cb_first<<4));
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CR_FIRST || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CR_FIRST_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CR_FIRST_ADDR, 4, 6)+(pColorSharp->color_cr_first<<4));
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CB_SECOND|| nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CB_SECOND_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CB_SECOND_ADDR1, 0, 7)+pColorSharp->color_cb_second);
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CR_SECOND|| nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CR_SECOND_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CR_SECOND_ADDR1, 0, 7)+pColorSharp->color_cr_second);
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CB_THIRD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CBCR_THIRD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CBCR_THIRD_ADDR, 4, 4)+(pColorSharp->color_cb_third_value[0]<<4));
		g_CFrmConnect->WriteRegByAddr(COLOR_CBCR_THIRD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CBCR_THIRD_ADDR, 0, 1)+pColorSharp->color_cb_third_value[1]);
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_CR_THIRD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_CBCR_THIRD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CBCR_THIRD_ADDR, 5, 5)+(pColorSharp->color_cr_third_value[0]<<5));
		g_CFrmConnect->WriteRegByAddr(COLOR_CBCR_THIRD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_CBCR_THIRD_ADDR, 2, 3)+(pColorSharp->color_cr_third_value[1]<<2));
	}
	if (nIDC == IDC_SCROLLBAR_UVDELAY_CB_SLOPE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_SLOPE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_SLOPE_ADDR, 2, 3)+(pColorSharp->uvdelay_cb_slope<<2));
	}

	if (nIDC == IDC_SCROLLBAR_UVDELAY_CB_SLOPE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_SLOPE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_SLOPE_ADDR, 2, 3)+(pColorSharp->uvdelay_cb_slope<<2));
	}
	if (nIDC == IDC_SCROLLBAR_UVDELAY_CR_SLOPE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_SLOPE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_SLOPE_ADDR, 0, 1)+pColorSharp->uvdelay_cr_slope);
	}
	
	/*
	if (nIDC == IDC_SCROLLBAR_UVDELAY_CB_INTERVAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 4, 6)+(pColorSharp->uvdelay_cb_interval<<4));
	}
	if (nIDC == IDC_SCROLLBAR_UVDELAY_CR_INTERVAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 0, 2)+pColorSharp->uvdelay_cr_interval);
	}*/
	
	if (nIDC == IDC_SCROLLBAR_COLOR_CB_SIG_WIDTH || nItem == ITEM_ALL)
	{
		value = pColorSharp->color_cb_sig_width;
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CB_WIDTH_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CB_WIDTH_ADDR1, 0, 3)+value);
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CB_WIDTH_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CB_WIDTH_ADDR1, 4, 7)+(value<<4));
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CB_WIDTH_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CB_WIDTH_ADDR2, 4, 7)+(value<<4));
	}
	if (nIDC == IDC_SCROLLBAR_COLOR_CR_SIG_WIDTH || nItem == ITEM_ALL)
	{
		value = pColorSharp->color_cr_sig_width;
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CR_WIDTH_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CR_WIDTH_ADDR1, 0, 3)+value);
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CR_WIDTH_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CR_WIDTH_ADDR1, 4, 7)+(value<<4));
		g_CFrmConnect->WriteRegByAddr(COLOR_SIG_CR_WIDTH_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_SIG_CR_WIDTH_ADDR2, 0, 3)+value);
	}

	if(nIDC ==IDC_CHECK_UV_INTERVAL_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(ADVADJ_UV_INTERVAL_ENABLE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(ADVADJ_UV_INTERVAL_ENABLE_ADDR, 7, 7)+(pAdvAdj->uv_interval_enable<<7));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M  || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_G2M<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G  || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_M2G<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C  || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_Y2C<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_C2Y<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B  || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_R2B<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, 4, 6)+(pColorSharp->uvdelay_scene_cross_cb_B2R<<4));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_G2M));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_M2G_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_M2G));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_Y2C_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_Y2C));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_C2Y_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_C2Y));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_R2B_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_R2B));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R || nIDC == IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R ||nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_UVDELAY_CBCR_INTERVAL_B2R_ADDR, 0, 2)+(pColorSharp->uvdelay_scene_cross_cr_B2R));
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_DBG_PIXEL_DELAY ||  nIDC == IDC_EDIT_COLOR_UV_DELAY_DBG_PIXEL_DELAY || nItem == ITEM_ALL)
	{
		if(pColorSharp->uvdelay_dbg_pixel_delay == 0)
		{
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0xf7);
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0x7f);
		}
		else if(pColorSharp->uvdelay_dbg_pixel_delay == 1)
		{
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, (g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0xf7)+0x08);
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0x7f);
		}
		else if(pColorSharp->uvdelay_dbg_pixel_delay == 2)
		{
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0xf7);
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR,(g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0x7f)+0x80);
		}
		else if(pColorSharp->uvdelay_dbg_pixel_delay == 3)
		{
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR, (g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0xf7)+0x08);
			g_CFrmConnect->WriteByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR,(g_CFrmConnect->ReadByteByAddr(COLOR_UVDELAY_CBCR_INTERVAL_ADDR)&0x7f)+0x80);
		}
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_LOW_SATURATION_SCENE || nIDC == IDC_EDIT_COLOR_LOW_SATURATION_SCENE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(COLOR_LOW_SATURATION_SCENE_ADDR, pColorSharp->color_low_saturation_scene);
	}

	if (nIDC == IDC_SCROLLBAR_COLOR_SHARP_BYP_BW_LENGTH || nIDC == IDC_EDIT_COLOR_BYP_BW_LENGTH|| nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_BYP_BW_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_BYP_BW_ADDR, 0, 1)+(pColorSharp->byp_bw_length));
	}

	if(nIDC ==IDC_CHECK_COLOR_BYP_BW || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_BYP_BW_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_BYP_BW_ADDR, 3, 3)+(pColorSharp->bByp_BW_en<<3));
	}

	if(nIDC ==IDC_CHECK_COLOR_AXIS_SW || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(COLOR_BYP_BW_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(COLOR_BYP_BW_ADDR, 2, 2)+(pColorSharp->bAxis_SW_en<<2));
	}

	if(nIDC ==IDC_COMBO_CBCR_DELAY_STAGE_2_MODE || nItem == ITEM_ALL)
	{
		if(pColorSharp->CbCr_Delay_Satge_2_Mode == 1)
		{
			value = 0xb; // normal
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 2)
		{
			value = 0x10; // Debug Y-C
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 3)
		{
			value = 0xf; // Debug G-M
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 4)
		{
			value = 0xe; //Debug R-B
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 5)
		{
			value = 0x13; //Debug C-Y
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 6)
		{
			value = 0x12;//Debug M-G
		}
		else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 7)
		{
			value = 0x11;//Debug B-R
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 8)
		{
			value = 0x1;//Cb Lead 4
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 9)
		{
			value = 0x2;//Cb Lead 3
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 10)
		{
			value = 0x3;//Cb Lead 2
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 11)
		{
			value = 0x4;//Cb Lead 1
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 12)
		{
			value = 0x6;//Cb Delay 1
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 13)
		{
			value = 0x7;//Cb Delay 2
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 14)
		{
			value = 0x8;//Cb Delay 3
		}
             else if(pColorSharp->CbCr_Delay_Satge_2_Mode == 15)
		{
			value = 0x9;//Cb Delay 4
		}
		else
		{
			value = 0; //Disable
		}
		g_CFrmConnect->WriteByteByAddr(CBCR_DELAY_STAGE_2_MODE_ADDR, value);
	}

	if(nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_YC_ENABLE || nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_GN_ENABLE || nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_RB_ENABLE ||
		 nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_CY_ENABLE || nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_MG_ENABLE || nIDC ==IDC_CHECK_CBCR_DELAY_STAGE_2_BR_ENABLE ||nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CBCR_DELAY_STAGE_2_ENABLE_ADDR, (g_CFrmConnect->ReadByteByAddr(CBCR_DELAY_STAGE_2_ENABLE_ADDR)&0xc0)+pColorSharp->CbCr_Delay_Satge_2_Enable);
	}

	if (nIDC == IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_COLOR_RANGE || nIDC == IDC_EDIT_CBCR_DELAY_STAGE_2_COLOR_RANGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CBCR_DELAY_STAGE_2_COLOR_RANGE_ADDR, pColorSharp->CbCr_Delay_Satge_2_Color_Range);
	}

	if (nIDC == IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_THRESHOLD || nIDC == IDC_EDIT_CBCR_DELAY_STAGE_2_THRESHOLD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(CBCR_DELAY_STAGE_2_THRESHOLD_ADDR, (g_CFrmConnect->ReadByteByAddr(CBCR_DELAY_STAGE_2_THRESHOLD_ADDR)&0x80)+pColorSharp->CbCr_Delay_Satge_2_Threshold);
	}

}

void CVideoDecoderNewSub9Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int nIDC = pScrollBar->GetDlgCtrlID();
	BOOL bSetVal = TRUE;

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
		UpdateUI();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderNewSub9Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_FIRST))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_FIRST))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_SECOND))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_SECOND))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_THIRD))->SetScrollRange(0, 4, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_THIRD))->SetScrollRange(0, 4, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_SLOPE))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_SLOPE))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_INTERVAL))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_INTERVAL))->SetScrollRange(0, 7, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_CB_SIG_WIDTH))->SetScrollRange(0, 9, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_CR_SIG_WIDTH))->SetScrollRange(0, 9, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R))->SetScrollRange(0, 7, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_DBG_PIXEL_DELAY))->SetScrollRange(0, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_LOW_SATURATION_SCENE))->SetScrollRange(0, 100, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_BYP_BW_LENGTH))->SetScrollRange(0, 3, TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_COLOR_BYP_BW))->SetCheck(pColorSharp->bByp_BW_en);
	((CButton*)GetDlgItem(IDC_CHECK_COLOR_AXIS_SW))->SetCheck(pColorSharp->bAxis_SW_en);

	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;
	((CButton*)GetDlgItem(IDC_CHECK_UV_INTERVAL_ENABLE))->SetCheck(pAdvAdj->uv_interval_enable);

	/*
	if(g_nChipID >= CHIP_ID_8503)
	{
		GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_SLOPE)->ShowWindow(FALSE);
		GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_SLOPE)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC_COLOR_SHARP_UV_DELAY)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC_COLOR_SHARP_UV_DELAY_CB)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC_COLOR_SHARP_UV_DELAY_CR)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC_COLOR_SHARP_UV_DELAY_SLOPE)->ShowWindow(FALSE);
		GetDlgItem(IDC_STATIC_COLOR_SHARP_UV_DELAY_GAP)->ShowWindow(FALSE);
		GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_INTERVAL)->ShowWindow(FALSE);
		GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_INTERVAL)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDIT_UVDELAY_CB_SLOPE)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDIT_UVDELAY_CR_SLOPE)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDIT_UVDELAY_CB_INTERVAL)->ShowWindow(FALSE);
		GetDlgItem(IDC_EDIT_UVDELAY_CR_INTERVAL)->ShowWindow(FALSE);
	}
	*/

	((CComboBox*)GetDlgItem(IDC_COMBO_CBCR_DELAY_STAGE_2_MODE))->SetCurSel(pColorSharp->CbCr_Delay_Satge_2_Mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_COLOR_RANGE))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_THRESHOLD))->SetScrollRange(0, 125, TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_YC_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x08)>>3);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_GN_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x10)>>4);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_RB_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x20)>>5);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_CY_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x01));
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_MG_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x02)>>1);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_BR_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x04)>>2);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub9Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	COLOR_SHARP *pColorSharp = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].colorSharp;
	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_FIRST))->SetScrollPos(pColorSharp->color_cb_first, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CB_FIRST, pColorSharp->color_cb_first, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_FIRST))->SetScrollPos(pColorSharp->color_cr_first, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CR_FIRST, pColorSharp->color_cr_first, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_SECOND))->SetScrollPos(pColorSharp->color_cb_second, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CB_SECOND, pColorSharp->color_cb_second, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_SECOND))->SetScrollPos(pColorSharp->color_cr_second, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CR_SECOND, pColorSharp->color_cr_second, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CB_THIRD))->SetScrollPos(pColorSharp->color_cb_third_option, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CB_THIRD, pColorSharp->color_cb_third_option, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_CR_THIRD))->SetScrollPos(pColorSharp->color_cr_third_option, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_CR_THIRD, pColorSharp->color_cr_third_option, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_SLOPE))->SetScrollPos(pColorSharp->uvdelay_cb_slope, TRUE);
	SetDlgItemInt(IDC_EDIT_UVDELAY_CB_SLOPE, pColorSharp->uvdelay_cb_slope, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_SLOPE))->SetScrollPos(pColorSharp->uvdelay_cr_slope, TRUE);
	SetDlgItemInt(IDC_EDIT_UVDELAY_CR_SLOPE, pColorSharp->uvdelay_cr_slope, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CB_INTERVAL))->SetScrollPos(pColorSharp->uvdelay_cb_interval, TRUE);
	SetDlgItemInt(IDC_EDIT_UVDELAY_CB_INTERVAL, pColorSharp->uvdelay_cb_interval, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_UVDELAY_CR_INTERVAL))->SetScrollPos(pColorSharp->uvdelay_cr_interval, TRUE);
	SetDlgItemInt(IDC_EDIT_UVDELAY_CR_INTERVAL, pColorSharp->uvdelay_cr_interval, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_CB_SIG_WIDTH))->SetScrollPos(pColorSharp->color_cb_sig_width, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_CB_SIG_WIDTH, pColorSharp->color_cb_sig_width, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_CR_SIG_WIDTH))->SetScrollPos(pColorSharp->color_cr_sig_width, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_CR_SIG_WIDTH, pColorSharp->color_cr_sig_width, FALSE);

	((CButton*)GetDlgItem(IDC_CHECK_UV_INTERVAL_ENABLE))->SetCheck(pAdvAdj->uv_interval_enable);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_G2M, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_M2G, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_Y2C, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_C2Y, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_R2B, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cb_B2R, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_G2M, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_M2G, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_Y2C, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_C2Y, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_R2B, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R))->SetScrollPos(pColorSharp->uvdelay_scene_cross_cr_B2R, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_G_TO_M, pColorSharp->uvdelay_scene_cross_cb_G2M, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_M_TO_G, pColorSharp->uvdelay_scene_cross_cb_M2G, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_Y_TO_C, pColorSharp->uvdelay_scene_cross_cb_Y2C, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_C_TO_Y, pColorSharp->uvdelay_scene_cross_cb_C2Y, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_R_TO_B, pColorSharp->uvdelay_scene_cross_cb_R2B, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CB_B_TO_R, pColorSharp->uvdelay_scene_cross_cb_B2R, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_G_TO_M, pColorSharp->uvdelay_scene_cross_cr_G2M, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_M_TO_G, pColorSharp->uvdelay_scene_cross_cr_M2G, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_Y_TO_C, pColorSharp->uvdelay_scene_cross_cr_Y2C, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_C_TO_Y, pColorSharp->uvdelay_scene_cross_cr_C2Y, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_R_TO_B, pColorSharp->uvdelay_scene_cross_cr_R2B, FALSE);
	SetDlgItemInt(IDC_EDIT_COLOR_SHARP_UV_DELAY_SCENE_CROSS_CR_B_TO_R, pColorSharp->uvdelay_scene_cross_cr_B2R, FALSE);


	((CComboBox*)GetDlgItem(IDC_COMBO_CBCR_DELAY_STAGE_2_MODE))->SetCurSel(pColorSharp->CbCr_Delay_Satge_2_Mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_COLOR_RANGE))->SetScrollPos(pColorSharp->CbCr_Delay_Satge_2_Color_Range, TRUE);
	SetDlgItemInt(IDC_EDIT_CBCR_DELAY_STAGE_2_COLOR_RANGE, pColorSharp->CbCr_Delay_Satge_2_Color_Range, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_CBCR_DELAY_STAGE_2_THRESHOLD))->SetScrollPos(pColorSharp->CbCr_Delay_Satge_2_Threshold, TRUE);
	SetDlgItemInt(IDC_EDIT_CBCR_DELAY_STAGE_2_THRESHOLD, pColorSharp->CbCr_Delay_Satge_2_Threshold, FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_YC_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x08)>>3);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_GN_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x10)>>4);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_RB_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x20)>>5);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_CY_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x01));
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_MG_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x02)>>1);
	((CButton*)GetDlgItem(IDC_CHECK_CBCR_DELAY_STAGE_2_BR_ENABLE))->SetCheck((pColorSharp->CbCr_Delay_Satge_2_Enable&0x04)>>2);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_UV_DELAY_DBG_PIXEL_DELAY))->SetScrollPos(pColorSharp->uvdelay_dbg_pixel_delay, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_UV_DELAY_DBG_PIXEL_DELAY, pColorSharp->uvdelay_dbg_pixel_delay, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_LOW_SATURATION_SCENE))->SetScrollPos(pColorSharp->color_low_saturation_scene, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_LOW_SATURATION_SCENE, pColorSharp->color_low_saturation_scene, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_COLOR_SHARP_BYP_BW_LENGTH))->SetScrollPos(pColorSharp->byp_bw_length, TRUE);
	SetDlgItemInt(IDC_EDIT_COLOR_BYP_BW_LENGTH, pColorSharp->byp_bw_length, FALSE);
	
	((CButton*)GetDlgItem(IDC_CHECK_COLOR_BYP_BW))->SetCheck(pColorSharp->bByp_BW_en);
	((CButton*)GetDlgItem(IDC_CHECK_COLOR_AXIS_SW))->SetCheck(pColorSharp->bAxis_SW_en);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

