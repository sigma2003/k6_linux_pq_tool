// VideoDecoderNewSub4Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub4Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub4Dlg dialog


CVideoDecoderNewSub4Dlg::CVideoDecoderNewSub4Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub4Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub4Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub4Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub4Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub4Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub4Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub4Dlg message handlers

BOOL CVideoDecoderNewSub4Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE debugOpt = 0xff;
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].miscControl;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_DEBUG_ST_IMG_WHOLE)
		{
			debugOpt = DEBUG_ST_IMG_WHOLE;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_ENV_VARIATION)
		{
			debugOpt = DEBUG_MISC_ENV_VARIATION;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_EDGE_DETECT)
		{
			debugOpt = DEBUG_MISC_EDGE_DETECT;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_PLANE_DETECT)
		{
			debugOpt = DEBUG_MISC_PLANE_DETECT;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ)
		{
			debugOpt = DEBUG_MISC_RING_LINEAR_ADJ;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_FORMAL)
		{
			debugOpt = DEBUG_FORMAL;
		}
		else if(nCtrlID == IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE)
		{
			UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
		}
		
		if (debugOpt != 0xff)
		{
			g_pVideoDecoder->SetDebugMode(debugOpt);
		}
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
			case IDC_EDIT_FALSE_COLOR_REDUCTION_LUMA_TH:
				pMiscCtrl->bFalse_Color_Reduction_Luma_TH = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_LUMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_LUMA_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Luma_TH);
				break;
			case IDC_EDIT_FALSE_COLOR_REDUCTION_CHROMA_TH:
				pMiscCtrl->bFalse_Color_Reduction_Chroma_TH = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CHROMA_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CHROMA_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Chroma_TH);
				break;	
			case IDC_EDIT_FALSE_COLOR_REDUCTION_L_VAR_SCALE:
				pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_L_VAR_SCALE);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_L_VAR_SCALE))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale);
				break;	
			case IDC_EDIT_FALSE_COLOR_REDUCTION_C_VAR_SCALE:
				pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_C_VAR_SCALE);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_C_VAR_SCALE))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale);
				break;
			case IDC_EDIT_FALSE_COLOR_REDUCTION_CB_GAIN:
				pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CB_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Cb_Gain);
				break;
			case IDC_EDIT_FALSE_COLOR_REDUCTION_CR_GAIN:
				pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CR_GAIN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Cr_Gain);
				break;	
			case IDC_EDIT_FALSE_COLOR_REDUCTION_MOT_DLY:
				pMiscCtrl->bFalse_Color_Reduction_Mot_DLY = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_MOT_DLY);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_MOT_DLY))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Mot_DLY);
				break;
			case IDC_EDIT_FALSE_COLOR_REDUCTION_CONER_DIFF_TH:
				pMiscCtrl->bFalse_Color_Coner_Diff_TH = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CONER_DIFF_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CONER_DIFF_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Coner_Diff_TH);
				break;
			case IDC_EDIT_FALSE_COLOR_REDUCTION_HOR_C_TH:
				pMiscCtrl->bFalse_Color_Hor_C_TH = GetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_HOR_C_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_HOR_C_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Hor_C_TH);
				break;	
		}
		break;
	case CBN_SELCHANGE:
		if(nCtrlID == IDC_COMBO_FASLE_COLOR_REDUCTION_MODE)
		{
			UpdateValue(nCtrlID, ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel());
		}
			
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub4Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub4Dlg::UpdateValue(int nIDC, BYTE value)
{
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].miscControl;

	switch(nIDC)
	{
	case IDC_SCROLLBAR_EDGE_DETECT_STD:
		pMiscCtrl->edge_detect_std = value;
		break;
	case IDC_SCROLLBAR_EDGE_DETECT_COEF:
		pMiscCtrl->edge_detect_coef = value;
		break;
	case IDC_SCROLLBAR_PLANE_DETECT_STD:
		pMiscCtrl->plane_detect_std = value;
		break;
	case IDC_SCROLLBAR_PLANE_DETECT_COEF:
		pMiscCtrl->plane_detect_coef = value;
		break;
	case IDC_SCROLLBAR_ENV_VARIATION_STD:
		pMiscCtrl->env_variation_std = value;
		break;
	case IDC_SCROLLBAR_ENV_VARIATION_COEF:
		pMiscCtrl->env_variation_coef = value;
		break;
	case IDC_SCROLLBAR_DY_COMPENSATION_IF:
		pMiscCtrl->dy_compensation_if = value;
		break;
	case IDC_SCROLLBAR_DY_COMPENSATION_FSC:
		pMiscCtrl->dy_compensation_fsc = value;
		break;
	case IDC_SCROLLBAR_DY_COMPENSATION_SIMULARITY:
		pMiscCtrl->dy_compensation_simularity = value;
		break;
	case IDC_SCROLLBAR_ST_LOW_FREQ_DOWN:
		pMiscCtrl->st_low_freq_down = value;
		break;
	case IDC_SCROLLBAR_ST_LOW_FREQ_UP:
		pMiscCtrl->st_low_freq_up = value;
		break;
	case IDC_SCROLLBAR_ST_WHOLE_FREQ_DOWN:
		pMiscCtrl->st_whole_freq_down = value;
		break;
	case IDC_SCROLLBAR_ST_WHOLE_FREQ_UP:
		pMiscCtrl->st_whole_freq_up = value;
		break;
	case IDC_COMBO_FASLE_COLOR_REDUCTION_MODE:
		pMiscCtrl->bFalse_Color_Reduction_Mode = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_LUMA_TH:
		pMiscCtrl->bFalse_Color_Reduction_Luma_TH = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CHROMA_TH:
		pMiscCtrl->bFalse_Color_Reduction_Chroma_TH = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_L_VAR_SCALE:
		pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_C_VAR_SCALE:	
		pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN:
		pMiscCtrl->bFalse_Color_Reduction_Cb_Gain = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN:
		pMiscCtrl->bFalse_Color_Reduction_Cr_Gain = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_MOT_DLY:
		pMiscCtrl->bFalse_Color_Reduction_Mot_DLY = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CONER_DIFF_TH:
		pMiscCtrl->bFalse_Color_Coner_Diff_TH = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_HOR_C_TH:
		pMiscCtrl->bFalse_Color_Hor_C_TH = value;
		break;	
	case IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE:
		pMiscCtrl->bFalse_Color_Blend_Mode = value;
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

void CVideoDecoderNewSub4Dlg::SetValue(int nIDC, int nItem)
{
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].miscControl;
	BYTE value;

	if (nIDC == IDC_SCROLLBAR_EDGE_DETECT_STD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_EDGE_DETECT_STD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_EDGE_DETECT_STD_ADDR, 0, 7)+pMiscCtrl->edge_detect_std);
	}
	if (nIDC == IDC_SCROLLBAR_EDGE_DETECT_COEF || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_EDGE_DETECT_COEF_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_EDGE_DETECT_COEF_ADDR, 0, 4)+pMiscCtrl->edge_detect_coef);
	}
	if (nIDC == IDC_SCROLLBAR_PLANE_DETECT_STD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_PLANE_DETECT_STD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_PLANE_DETECT_STD_ADDR, 0, 7)+pMiscCtrl->plane_detect_std);
	}
	if (nIDC == IDC_SCROLLBAR_PLANE_DETECT_COEF || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_PLANE_DETECT_COEF_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_PLANE_DETECT_COEF_ADDR, 0, 4)+pMiscCtrl->plane_detect_coef);
	}
	if (nIDC == IDC_SCROLLBAR_ENV_VARIATION_STD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ENV_VARIATION_STD_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ENV_VARIATION_STD_ADDR, 0, 6)+pMiscCtrl->env_variation_std);
	}
	if (nIDC == IDC_SCROLLBAR_ENV_VARIATION_COEF || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ENV_VARIATION_COEF_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ENV_VARIATION_COEF_ADDR, 0, 4)+pMiscCtrl->env_variation_coef);
	}
	if (nIDC == IDC_SCROLLBAR_DY_COMPENSATION_IF || nItem == ITEM_ALL)
	{
		value = pMiscCtrl->dy_compensation_if;
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_IF_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_IF_ADDR1, 0, 3)+value);
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_IF_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_IF_ADDR2, 0, 3)+value);
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_IF_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_IF_ADDR2, 4, 7)+(value<<4));
		g_CFrmConnect->WriteByteByAddr(MISC_DY_COMPENSATION_IF_ADDR3, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_IF_ADDR3, 4, 7)+(((16-value)<<4)&0xff));
	}
	if (nIDC == IDC_SCROLLBAR_DY_COMPENSATION_FSC || nItem == ITEM_ALL)
	{
		value = pMiscCtrl->dy_compensation_fsc;
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_FSC_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_FSC_ADDR1, 4, 7)+(value<<4));
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_FSC_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_FSC_ADDR1, 0, 3)+(16-value));
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_FSC_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_FSC_ADDR2, 4, 7)+(value<<4));
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_FSC_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_FSC_ADDR2, 0, 3)+(16-value));
	}
	if (nIDC == IDC_SCROLLBAR_DY_COMPENSATION_SIMULARITY || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_DY_COMPENSATION_SIMULARITY_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_DY_COMPENSATION_SIMULARITY_ADDR, 0, 4)+pMiscCtrl->dy_compensation_simularity);
	}
	if (nIDC == IDC_SCROLLBAR_ST_LOW_FREQ_DOWN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ST_LOW_FREQ_DOWN_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ST_LOW_FREQ_DOWN_ADDR, 0, 7)+pMiscCtrl->st_low_freq_down);
	}
	if (nIDC == IDC_SCROLLBAR_ST_LOW_FREQ_UP || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ST_LOW_FREQ_UP_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ST_LOW_FREQ_UP_ADDR, 0, 7)+pMiscCtrl->st_low_freq_up);
	}
	if (nIDC == IDC_SCROLLBAR_ST_WHOLE_FREQ_DOWN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ST_WHOLE_FREQ_DOWN_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ST_WHOLE_FREQ_DOWN_ADDR, 0, 7)+pMiscCtrl->st_whole_freq_down);
	}
	if (nIDC == IDC_SCROLLBAR_ST_WHOLE_FREQ_UP || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(MISC_ST_WHOLE_FREQ_UP_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(MISC_ST_WHOLE_FREQ_UP_ADDR, 0, 7)+pMiscCtrl->st_whole_freq_up);
	}
	if (nIDC == IDC_COMBO_FASLE_COLOR_REDUCTION_MODE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_MODE_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_MODE_ADDR)&0xf8)+pMiscCtrl->bFalse_Color_Reduction_Mode);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_LUMA_TH || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_LUMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_LUMA_TH_ADDR, pMiscCtrl->bFalse_Color_Reduction_Luma_TH);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CHROMA_TH || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CHROMA_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CHROMA_TH_ADDR, pMiscCtrl->bFalse_Color_Reduction_Chroma_TH);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_L_VAR_SCALE || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_L_VAR_SCALE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR)&0x0f)+(pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale<<4));
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_C_VAR_SCALE || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_C_VAR_SCALE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_VAR_SCALE_ADDR)&0xf0)+pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale);
	}

	if(g_nChipID >= CHIP_ID_8506)
	{
		if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CB_GAIN || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0x8f)+(pMiscCtrl->bFalse_Color_Reduction_Cb_Gain<<4));
		}
		if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CR_GAIN || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0xf8)+pMiscCtrl->bFalse_Color_Reduction_Cr_Gain);
		}
		if (nIDC == IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE  || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0x7f)+(pMiscCtrl->bFalse_Color_Blend_Mode<<7));
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0xf7)+(pMiscCtrl->bFalse_Color_Blend_Mode<<3));
		}
		
	}
	else
	{
		if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CB_GAIN || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0x0f)+(pMiscCtrl->bFalse_Color_Reduction_Cb_Gain<<4));
		}
		if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CR_GAIN || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_FALSE_COLOR_REDUCTION_CBCR_GAIN_ADDR)&0xf0)+pMiscCtrl->bFalse_Color_Reduction_Cr_Gain);
		}
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_MOT_DLY || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_MOT_DLY || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_MOT_DLY_ADDR, pMiscCtrl->bFalse_Color_Reduction_Mot_DLY);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CONER_DIFF_TH || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_CONER_DIFF_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CONER_DIFF_TH_ADDR, pMiscCtrl->bFalse_Color_Coner_Diff_TH);
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_HOR_C_TH || nIDC == IDC_EDIT_FALSE_COLOR_REDUCTION_HOR_C_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_FALSE_COLOR_REDUCTION_CONER_HOR_C_TH_ADDR, pMiscCtrl->bFalse_Color_Hor_C_TH);
	}
}

void CVideoDecoderNewSub4Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[curTiming].miscControl;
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
	iPos = pScrollBar->GetScrollPos();

	switch(nIDC)
	{
	case IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION:
		g_pVideoDecoder->m_dlgSub5.UpdateValue(nIDC, iPos);
		g_pVideoDecoder->UpdateAllUI();
		return;
	default:
	
		break;
	}

	if (UpdateValue(nIDC, iPos))
	{
		UpdateUI();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderNewSub4Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].miscControl;

	//edge
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_DETECT_STD))->SetScrollRange(1, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_DETECT_COEF))->SetScrollRange(1, 16, TRUE);
	//plane
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PLANE_DETECT_STD))->SetScrollRange(1, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PLANE_DETECT_COEF))->SetScrollRange(1, 16, TRUE);
	//environment
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ENV_VARIATION_STD))->SetScrollRange(1, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ENV_VARIATION_COEF))->SetScrollRange(1, 16, TRUE);
	//compensation
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_IF))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_FSC))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_SIMULARITY))->SetScrollRange(1, 16, TRUE);
	//st freq
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_DOWN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_UP))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_DOWN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_UP))->SetScrollRange(0, 255, TRUE);
	//debug mode
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollRange(0, 16, TRUE);
	//Flase Color Reduction
	((CComboBox*)GetDlgItem(IDC_COMBO_FASLE_COLOR_REDUCTION_MODE))->SetCurSel(pMiscCtrl->bFalse_Color_Reduction_Mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_LUMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CHROMA_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_L_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_C_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	if(g_nChipID >= CHIP_ID_8506)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN))->SetScrollRange(0, 7, TRUE);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN))->SetScrollRange(0, 7, TRUE);

	}
	else
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN))->SetScrollRange(0, 8, TRUE);
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN))->SetScrollRange(0, 8, TRUE);

	}
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_MOT_DLY))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CONER_DIFF_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_HOR_C_TH))->SetScrollRange(0, 255, TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub4Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	MISC_CONTROL *pMiscCtrl = &g_pVideoDecoder->m_svdBase.timing[curTiming].miscControl;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode;
	BYTE colSys = g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode.debug_color_sys;
	BOOL bShow = FALSE;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	//edge
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_DETECT_STD))->SetScrollPos(pMiscCtrl->edge_detect_std, TRUE);
	SetDlgItemInt(IDC_EDIT_EDGE_DETECT_STD, pMiscCtrl->edge_detect_std, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_EDGE_DETECT_COEF))->SetScrollPos(pMiscCtrl->edge_detect_coef, TRUE);
	SetDlgItemInt(IDC_EDIT_EDGE_DETECT_COEF, pMiscCtrl->edge_detect_coef, FALSE);
	//plane
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PLANE_DETECT_STD))->SetScrollPos(pMiscCtrl->plane_detect_std, TRUE);
	SetDlgItemInt(IDC_EDIT_PLANE_DETECT_STD, pMiscCtrl->plane_detect_std, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_PLANE_DETECT_COEF))->SetScrollPos(pMiscCtrl->plane_detect_coef, TRUE);
	SetDlgItemInt(IDC_EDIT_PLANE_DETECT_COEF, pMiscCtrl->plane_detect_coef, FALSE);
	//environment
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ENV_VARIATION_STD))->SetScrollPos(pMiscCtrl->env_variation_std, TRUE);
	SetDlgItemInt(IDC_EDIT_ENV_VARIATION_STD, pMiscCtrl->env_variation_std, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ENV_VARIATION_COEF))->SetScrollPos(pMiscCtrl->env_variation_coef, TRUE);
	SetDlgItemInt(IDC_EDIT_ENV_VARIATION_COEF, pMiscCtrl->env_variation_coef, FALSE);
	//compensation
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_IF))->SetScrollPos(pMiscCtrl->dy_compensation_if, TRUE);
	SetDlgItemInt(IDC_EDIT_DY_COMPENSATION_IF, pMiscCtrl->dy_compensation_if, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_FSC))->SetScrollPos(pMiscCtrl->dy_compensation_fsc, TRUE);
	SetDlgItemInt(IDC_EDIT_DY_COMPENSATION_FSC, pMiscCtrl->dy_compensation_fsc, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_SIMULARITY))->SetScrollPos(pMiscCtrl->dy_compensation_simularity, TRUE);
	SetDlgItemInt(IDC_EDIT_DY_COMPENSATION_SIMULARITY, pMiscCtrl->dy_compensation_simularity, FALSE);
	//st freq
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_DOWN))->SetScrollPos(pMiscCtrl->st_low_freq_down, TRUE);
	SetDlgItemInt(IDC_EDIT_ST_LOW_FREQ_DOWN, pMiscCtrl->st_low_freq_down, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_UP))->SetScrollPos(pMiscCtrl->st_low_freq_up, TRUE);
	SetDlgItemInt(IDC_EDIT_ST_LOW_FREQ_UP, pMiscCtrl->st_low_freq_up, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_DOWN))->SetScrollPos(pMiscCtrl->st_whole_freq_down, TRUE);
	SetDlgItemInt(IDC_EDIT_ST_WHOLE_FREQ_DOWN, pMiscCtrl->st_whole_freq_down, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_UP))->SetScrollPos(pMiscCtrl->st_whole_freq_up, TRUE);
	SetDlgItemInt(IDC_EDIT_ST_WHOLE_FREQ_UP, pMiscCtrl->st_whole_freq_up, FALSE);
	//debug mode
	GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);
	if (pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollPos(pDebugMode->debug_misc_env_variation, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_MISC_ENV_VARIATION, pDebugMode->debug_misc_env_variation, FALSE);
	}
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_ST_IMG_WHOLE))->SetCheck(pDebugMode->debug_mode_option == DEBUG_ST_IMG_WHOLE);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_ENV_VARIATION))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_EDGE_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_EDGE_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_PLANE_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_PLANE_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_RING_LINEAR_ADJ);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_FORMAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_FORMAL);

	//AV NTSC443 & PAL 60 gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC443 && colSys != COLOR_SYS_PAL60) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_443_AV_IN && curTiming != PAL_60_AV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_IF)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DY_COMPENSATION_IF)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_FSC)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DY_COMPENSATION_FSC)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_DY_COMPENSATION_SIMULARITY)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DY_COMPENSATION_SIMULARITY)->EnableWindow(bShow);

	GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_DOWN)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_ST_LOW_FREQ_DOWN)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_ST_LOW_FREQ_UP)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_ST_LOW_FREQ_UP)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_DOWN)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_ST_WHOLE_FREQ_DOWN)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_ST_WHOLE_FREQ_UP)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_ST_WHOLE_FREQ_UP)->EnableWindow(bShow);
	//~AV NTSC443 & PAL 60 gray

	//False Color Reduction 
	((CComboBox*)GetDlgItem(IDC_COMBO_FASLE_COLOR_REDUCTION_MODE))->SetCurSel(pMiscCtrl->bFalse_Color_Reduction_Mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_LUMA_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Luma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_LUMA_TH, pMiscCtrl->bFalse_Color_Reduction_Luma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CHROMA_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Chroma_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CHROMA_TH, pMiscCtrl->bFalse_Color_Reduction_Chroma_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_L_VAR_SCALE))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_L_VAR_SCALE, pMiscCtrl->bFalse_Color_Reduction_L_Var_Scale, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_C_VAR_SCALE))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_C_VAR_SCALE, pMiscCtrl->bFalse_Color_Reduction_C_Var_Scale, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CB_GAIN))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Cb_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CB_GAIN, pMiscCtrl->bFalse_Color_Reduction_Cb_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CR_GAIN))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Cr_Gain, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CR_GAIN, pMiscCtrl->bFalse_Color_Reduction_Cr_Gain, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_MOT_DLY))->SetScrollPos(pMiscCtrl->bFalse_Color_Reduction_Mot_DLY, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_MOT_DLY, pMiscCtrl->bFalse_Color_Reduction_Mot_DLY, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_CONER_DIFF_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Coner_Diff_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_CONER_DIFF_TH, pMiscCtrl->bFalse_Color_Coner_Diff_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_REDUCTION_HOR_C_TH))->SetScrollPos(pMiscCtrl->bFalse_Color_Hor_C_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_REDUCTION_HOR_C_TH, pMiscCtrl->bFalse_Color_Hor_C_TH, FALSE);

	if(g_nChipID >= CHIP_ID_8506)
	{
		GetDlgItem(IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE)->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE))->SetCheck((pMiscCtrl->bFalse_Color_Blend_Mode));
	}
	else
	{
		GetDlgItem(IDC_CHECK_FALSE_COLOR_REDUCTION_BLEND_MODE)->ShowWindow(FALSE);
	}

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

