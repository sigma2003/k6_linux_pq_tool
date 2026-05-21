// VideoDecoderNewSub5Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub5Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub5Dlg dialog


CVideoDecoderNewSub5Dlg::CVideoDecoderNewSub5Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub5Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub5Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub5Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub5Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub5Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub5Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub5Dlg message handlers

BOOL CVideoDecoderNewSub5Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE debugOpt = 0xff;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_DEBUG_ST_IMG_WHOLE)
		{
			debugOpt = DEBUG_ST_IMG_WHOLE;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_DYST_BALANCE_WHOLE)
		{
			debugOpt = DEBUG_DYST_BALANCE_WHOLE;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_DYST_BALANCE_LOCAL)
		{
			debugOpt = DEBUG_DYST_BALANCE_LOCAL;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_DYST_BALANCE_COLOR)
		{
			debugOpt = DEBUG_DYST_BALANCE_COLOR;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_NETRED_FREQ_DETECT)
		{
			debugOpt = DEBUG_NETRED_FREQ_DETECT;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_NETRED_POINT_CIRCULAR)
		{
			debugOpt = DEBUG_NETRED_POINT_CIRCULAR;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_NETRED_DC_VARIATION)
		{
			debugOpt = DEBUG_NETRED_DC_VARIATION;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_NETRED_COLOR_LESS)
		{
			debugOpt = DEBUG_NETRED_COLOR_LESS;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_ST_NOISE_REDUCE)
		{
			debugOpt = DEBUG_ST_NOISE_REDUCE;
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
		else if (nCtrlID == IDC_CHECK_DERING_FILTER_FORCE_ALL)
		{
			UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
		}
		else if (nCtrlID == IDC_CHECK_DERING_FILTER_HIGHLIGHT)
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
			case IDC_EDIT_DERING_FILTER_VAR_SCALE:
				pDebugMode->Dering_Filter_Var_Scale = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_SCALE);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_SCALE))->SetScrollPos(pDebugMode->Dering_Filter_Var_Scale);
				break;
			case IDC_EDIT_DERING_FILTER_VAR_GAIN_W:
				pDebugMode->Dering_Filter_Var_Gain_W = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_W);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_W))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_W);
				break;
			case IDC_EDIT_DERING_FILTER_VAR_GAIN_B:
				pDebugMode->Dering_Filter_Var_Gain_B = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_B);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_B))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_B);
				break;
                case IDC_EDIT_DERING_FILTER_VAR_GAIN_M:
				pDebugMode->Dering_Filter_Var_Gain_M = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_M);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_M))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_M);
				break;                
			case IDC_EDIT_DERING_FILTER_FILTER_GAIN_W:
				pDebugMode->Dering_Filter_Filter_Gain_W = GetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_W);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_W))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_W);
				break;
			case IDC_EDIT_DERING_FILTER_FILTER_GAIN_B:
				pDebugMode->Dering_Filter_Filter_Gain_B = GetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_B);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_B))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_B);
				break;
			case IDC_EDIT_DERING_FILTER_FILTER_GAIN_M:
				pDebugMode->Dering_Filter_Filter_Gain_M = GetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_M);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_M))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_M);
				break;
			case IDC_EDIT_DERING_C_DIFF_TH:
				pDebugMode->Dering_Filter_C_Diff_TH = GetDlgItemInt(IDC_EDIT_DERING_C_DIFF_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH))->SetScrollPos(pDebugMode->Dering_Filter_C_Diff_TH);
				break;
                    case IDC_EDIT_DERING_C_DIFF_TH_LO:
				pDebugMode->Dering_Filter_C_Diff_TH_Lo = GetDlgItemInt(IDC_EDIT_DERING_C_DIFF_TH_LO);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH_LO))->SetScrollPos(pDebugMode->Dering_Filter_C_Diff_TH_Lo);
				break;
			case IDC_EDIT_DERING_FILTER_VAR_TH_EN:
				pDebugMode->Dering_Filter_Var_TH_EN = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_TH_EN);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_EN))->SetScrollPos(pDebugMode->Dering_Filter_Var_TH_EN);
				break;
			case IDC_EDIT_DERING_FILTER_VAR_TH_IIR:
				pDebugMode->Dering_Filter_Var_TH_IIR = GetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_TH_IIR);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_IIR))->SetScrollPos(pDebugMode->Dering_Filter_Var_TH_IIR);
				break;
			case IDC_EDIT_DERING_FILTER_MOT_DLY:
				pDebugMode->Dering_Filter_Mot_DLY = GetDlgItemInt(IDC_EDIT_DERING_FILTER_MOT_DLY);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_MOT_DLY))->SetScrollPos(pDebugMode->Dering_Filter_Mot_DLY);
				break;
			case IDC_EDIT_DERING_FILTER_B_M_TH:
				pDebugMode->Dering_Filter_B_M_TH = GetDlgItemInt(IDC_EDIT_DERING_FILTER_B_M_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_B_M_TH))->SetScrollPos(pDebugMode->Dering_Filter_B_M_TH);
				break;
                   case IDC_EDIT_DERING_FILTER_M_W_TH:
				pDebugMode->Dering_Filter_M_W_TH = GetDlgItemInt(IDC_EDIT_DERING_FILTER_M_W_TH);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_M_W_TH))->SetScrollPos(pDebugMode->Dering_Filter_M_W_TH);
				break;
			case IDC_EDIT_DERING_FILTER_DIFF_TH_S:
				pDebugMode->Dering_Filter_Diff_TH_S = GetDlgItemInt(IDC_EDIT_DERING_FILTER_DIFF_TH_S);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_S))->SetScrollPos(pDebugMode->Dering_Filter_Diff_TH_S);
				break;
			case IDC_EDIT_DERING_FILTER_DIFF_TH_L:
				pDebugMode->Dering_Filter_Diff_TH_L = GetDlgItemInt(IDC_EDIT_DERING_FILTER_DIFF_TH_L);
				((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_L))->SetScrollPos(pDebugMode->Dering_Filter_Diff_TH_L);
				break;	
		}
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub5Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub5Dlg::UpdateValue(int nIDC, BYTE value)
{
	int i;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;
	BYTE debugValue[DEBUG_OPTION_NUM][3] = {{0x11,0,0},{4,0,0},{1,1,0},{1,0,0},{7,0,0},{0xb,0,0},
		{0x1e,0,0},{0xa,0,0},{0xc,0,0},{5,0,2},{5,0,0},{2,0,0},{5,0,1},{0,0,0}};

	switch(nIDC)
	{
	case IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE:
		pDebugMode->debug_dyst_whole_balance = value;
		break;
	case IDC_SCROLLBAR_DEBUG_ST_NOISE_REDUCE:
		pDebugMode->debug_st_noise_reduce = value;
		break;
	case IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION:
		pDebugMode->debug_misc_env_variation = value;
		break;
	case IDC_RADIO_DEBUG_FORMAL:
		pDebugMode->debug_mode_option = value;
		for(i=0; i<3; i++)
		{
			pDebugMode->debug_mode_adjust_value[i] = debugValue[value][i];
		}
		break;
	case IDC_SCROLLBAR_DERING_FILTER_VAR_SCALE:
		pDebugMode->Dering_Filter_Var_Scale = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_W:
		pDebugMode->Dering_Filter_Var_Gain_W = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_B:
		pDebugMode->Dering_Filter_Var_Gain_B = value;
		break;
    case IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_M:
		pDebugMode->Dering_Filter_Var_Gain_M = value;
		break;        
	case IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_W:
		pDebugMode->Dering_Filter_Filter_Gain_W = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_B:
		pDebugMode->Dering_Filter_Filter_Gain_B = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_M:
		pDebugMode->Dering_Filter_Filter_Gain_M = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH:
		pDebugMode->Dering_Filter_C_Diff_TH = value;
		break;
      case IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH_LO:
		pDebugMode->Dering_Filter_C_Diff_TH_Lo = value;
		break;  
	case IDC_SCROLLBAR_DERING_FILTER_VAR_TH_EN:
		pDebugMode->Dering_Filter_Var_TH_EN = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_VAR_TH_IIR:
		pDebugMode->Dering_Filter_Var_TH_IIR = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_MOT_DLY:
		pDebugMode->Dering_Filter_Mot_DLY = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_B_M_TH:
		pDebugMode->Dering_Filter_B_M_TH = value;
		break;
      case IDC_SCROLLBAR_DERING_FILTER_M_W_TH:
		pDebugMode->Dering_Filter_M_W_TH = value;
		break; 
	case IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_S:
		pDebugMode->Dering_Filter_Diff_TH_S = value;
		break;
	case IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_L:	
		pDebugMode->Dering_Filter_Diff_TH_L = value;
		break;
	case IDC_CHECK_DERING_FILTER_FORCE_ALL:
		pDebugMode->Dering_Filter_Force_All = value;
		break;
	case IDC_CHECK_DERING_FILTER_HIGHLIGHT:
		pDebugMode->Dering_Filter_Highlight = value;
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

void CVideoDecoderNewSub5Dlg::SetValue(int nIDC, int nItem)
{
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;

	if (nIDC == IDC_RADIO_DEBUG_FORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(DEBUG_MARK_MODE_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_MARK_MODE_ADDR1, 3, 7)+(pDebugMode->debug_mode_adjust_value[0]<<3));
		g_CFrmConnect->WriteRegByAddr(DEBUG_MARK_MODE_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_MARK_MODE_ADDR2, 4, 4)+(pDebugMode->debug_mode_adjust_value[1]<<4));
		g_CFrmConnect->WriteRegByAddr(DEBUG_MARK_MODE_ADDR3, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_MARK_MODE_ADDR3, 6, 7)+(pDebugMode->debug_mode_adjust_value[2]<<6));
	}
	if (pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE)
	{
		g_CFrmConnect->WriteRegByAddr(DEBUG_DYST_BALANCE_WHOLE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_DYST_BALANCE_WHOLE_ADDR, 5, 7)+(pDebugMode->debug_dyst_whole_balance<<5));
	}
	else if (pDebugMode->debug_mode_option == DEBUG_ST_NOISE_REDUCE)
	{
		g_CFrmConnect->WriteRegByAddr(DEBUG_ST_NOISE_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_ST_NOISE_REDUCE_ADDR, 4, 7)+(pDebugMode->debug_st_noise_reduce<<4));
	}
	else if (pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION)
	{
		g_CFrmConnect->WriteRegByAddr(DEBUG_MISC_ENV_VARIATION_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(DEBUG_MISC_ENV_VARIATION_ADDR, 0, 4)+pDebugMode->debug_misc_env_variation);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_SCALE || nIDC == IDC_EDIT_DERING_FILTER_VAR_SCALE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_VAR_SCALE, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_VAR_SCALE)&0xf0)+pDebugMode->Dering_Filter_Var_Scale);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_W || nIDC == IDC_EDIT_DERING_FILTER_VAR_GAIN_W || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_W, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_W)&0xf0)+pDebugMode->Dering_Filter_Var_Gain_W);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_B || nIDC == IDC_EDIT_DERING_FILTER_VAR_GAIN_B || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_B, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_B)&0xf0)+pDebugMode->Dering_Filter_Var_Gain_B);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_M || nIDC == IDC_EDIT_DERING_FILTER_VAR_GAIN_M || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_M, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_M)&0xf0)+pDebugMode->Dering_Filter_Var_Gain_M);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_W || nIDC == IDC_EDIT_DERING_FILTER_FILTER_GAIN_W || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_W, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_W)&0x0f)+(pDebugMode->Dering_Filter_Filter_Gain_W<<4));
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_B || nIDC == IDC_EDIT_DERING_FILTER_FILTER_GAIN_B || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_B, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_B)&0x0f)+(pDebugMode->Dering_Filter_Filter_Gain_B<<4));
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_M || nIDC == IDC_EDIT_DERING_FILTER_FILTER_GAIN_M || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_GAIN_M, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_GAIN_M)&0x0f)+(pDebugMode->Dering_Filter_Filter_Gain_M<<4));
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH || nIDC == IDC_EDIT_DERING_C_DIFF_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_C_DIFF_TH, pDebugMode->Dering_Filter_C_Diff_TH);
	}
    if (nIDC == IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH_LO || nIDC == IDC_EDIT_DERING_C_DIFF_TH_LO|| nItem == ITEM_ALL)
    {
        g_CFrmConnect->WriteByteByAddr(DERING_FILTER_C_DIFF_TH_LO, pDebugMode->Dering_Filter_C_Diff_TH_Lo);
    }
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_TH_EN || nIDC == IDC_EDIT_DERING_FILTER_VAR_TH_EN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_VAR_TH_EN, pDebugMode->Dering_Filter_Var_TH_EN);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_VAR_TH_IIR || nIDC == IDC_EDIT_DERING_FILTER_VAR_TH_IIR || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_VAR_TH_IIR, pDebugMode->Dering_Filter_Var_TH_IIR);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_MOT_DLY || nIDC == IDC_EDIT_DERING_FILTER_MOT_DLY || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_MOT_DLY, pDebugMode->Dering_Filter_Mot_DLY);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_B_M_TH || nIDC == IDC_EDIT_DERING_FILTER_B_M_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_B_W_TH, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_B_W_TH)&0xf0)+(pDebugMode->Dering_Filter_B_M_TH));
	}
      if (nIDC == IDC_SCROLLBAR_DERING_FILTER_M_W_TH || nIDC == IDC_EDIT_DERING_FILTER_M_W_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_B_W_TH, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_B_W_TH)&0x0f)+(pDebugMode->Dering_Filter_M_W_TH<<4));
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_S || nIDC == IDC_EDIT_DERING_FILTER_DIFF_TH_S || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_DIFF_TH_S, pDebugMode->Dering_Filter_Diff_TH_S);
	}
	if (nIDC == IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_L || nIDC == IDC_EDIT_DERING_FILTER_DIFF_TH_L || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_DIFF_TH_L, pDebugMode->Dering_Filter_Diff_TH_L);
	}
	if (nIDC == IDC_CHECK_DERING_FILTER_FORCE_ALL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_MISC_ADDR, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_MISC_ADDR)&0xf7)+(pDebugMode->Dering_Filter_Force_All<<3));
	}
	if (nIDC == IDC_CHECK_DERING_FILTER_HIGHLIGHT || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(DERING_FILTER_MISC_ADDR, (g_CFrmConnect->ReadByteByAddr(DERING_FILTER_MISC_ADDR)&0xfb)+(pDebugMode->Dering_Filter_Highlight<<2));
		
	}
}

void CVideoDecoderNewSub5Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		g_pVideoDecoder->UpdateAllUI();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderNewSub5Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;

	((CProgressCtrl*)GetDlgItem(IDC_PROGRESS_NOISE_STATUS))->SetRange(0, 100);	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE))->SetScrollRange(0, 4, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_ST_NOISE_REDUCE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_SCALE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_W))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_B))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_M))->SetScrollRange(0, 15, TRUE);    
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_W))->SetScrollRange(1, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_B))->SetScrollRange(1, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_M))->SetScrollRange(1, 8, TRUE);    
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH))->SetScrollRange(0, 255, TRUE);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH_LO))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_EN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_IIR))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_MOT_DLY))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_B_M_TH))->SetScrollRange(0, 15, TRUE);
      ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_M_W_TH))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_S))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_L))->SetScrollRange(0, 255, TRUE);
	((CButton*)GetDlgItem(IDC_CHECK_DERING_FILTER_FORCE_ALL))->SetCheck(pDebugMode->Dering_Filter_Force_All);
	((CButton*)GetDlgItem(IDC_CHECK_DERING_FILTER_HIGHLIGHT))->SetCheck(pDebugMode->Dering_Filter_Highlight);
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub5Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;
	BYTE chLock = 0, vLock = 0, hLock = 0, noSig = 1, accnSTD = 0, vnSTD = 0, hnSTD = 0;
	BYTE noColSV = 0, noColAV = 0, det625 = 0, noiseVal = 0, colSys;

	g_pVideoDecoder->m_bSVDSync = FALSE;
	pDebugMode->debug_color_sys = colSys = g_pVideoDecoder->GetColorSys();

	if (g_CFrmConnect->m_bTvConnect)
	{
		chLock = g_CFrmConnect->ReadMaskByAddr(DEBUG_LOCK_STATUS_ADDR, 3, 3)>>3;
		vLock = g_CFrmConnect->ReadMaskByAddr(DEBUG_LOCK_STATUS_ADDR, 2, 2)>>2;
		hLock = g_CFrmConnect->ReadMaskByAddr(DEBUG_LOCK_STATUS_ADDR, 1, 1)>>1;
		noSig = g_CFrmConnect->ReadMaskByAddr(DEBUG_LOCK_STATUS_ADDR, 0, 0);
		accnSTD = g_CFrmConnect->ReadMaskByAddr(DEBUG_ACCNONSTD_STATUS_ADDR, 7, 7)>>7;
		vnSTD = g_CFrmConnect->ReadMaskByAddr(DEBUG_VHNONSTD_STATUS_ADDR, 2, 2)>>2;
		hnSTD = g_CFrmConnect->ReadMaskByAddr(DEBUG_VHNONSTD_STATUS_ADDR, 1, 1)>>1;
		noColSV = g_CFrmConnect->ReadMaskByAddr(DEBUG_NOCOLOR_STATUS_ADDR, 6, 6)>>6;
		noColAV = g_CFrmConnect->ReadMaskByAddr(DEBUG_NOCOLOR_STATUS_ADDR, 5, 5)>>5;
		det625 = g_CFrmConnect->ReadMaskByAddr(DEBUG_COLOR_SYS_ADDR1, 4, 4)>>4;
		noiseVal = g_CFrmConnect->ReadMaskByAddr(DEBUG_NOISE_STATUS_ADDR, 0, 7);
	}
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_CHLOCK))->SetBackgroundColor(FALSE, chLock ? RGB(0, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_CHLOCK, "C");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_VLOCK))->SetBackgroundColor(FALSE, vLock ? RGB(0, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_VLOCK, "V");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_HLOCK))->SetBackgroundColor(FALSE, hLock ? RGB(0, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_HLOCK, "H");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_NOSIG))->SetBackgroundColor(FALSE, noSig ? RGB(0, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_NOSIG, "No Sig");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_ACCNSTD))->SetBackgroundColor(FALSE, accnSTD ? RGB(255, 0, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_ACCNSTD, "FNSTD");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_VNSTD))->SetBackgroundColor(FALSE, vnSTD ? RGB(255, 0, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_VNSTD, "VNSTD");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_HNSTD))->SetBackgroundColor(FALSE, hnSTD ? RGB(255, 0, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_HNSTD, "HNSTD");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_NOCOLSV))->SetBackgroundColor(FALSE, noColSV ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_NOCOLSV, "noColSV");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_NOCOLAV))->SetBackgroundColor(FALSE, noColAV ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_NOCOLAV, "noColAV");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DET625))->SetBackgroundColor(FALSE, det625 ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DET625, "625");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DETSECAM))->SetBackgroundColor(FALSE, (colSys == COLOR_SYS_SECAM) ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DETSECAM, "SECAM");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DETPAL))->SetBackgroundColor(FALSE, (colSys == COLOR_SYS_PAL || colSys == COLOR_SYS_PALM || colSys == COLOR_SYS_PALN) ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DETPAL, "PAL");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DETPAL60))->SetBackgroundColor(FALSE, (colSys == COLOR_SYS_PAL60) ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DETPAL60, "PAL60");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DETNTSC))->SetBackgroundColor(FALSE, (colSys == COLOR_SYS_NTSC) ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DETNTSC, "NTSC");
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_DEBUG_DETNTSC443))->SetBackgroundColor(FALSE, (colSys == COLOR_SYS_NTSC443) ? RGB(255, 255, 0) : RGB(0, 0, 0));
	SetDlgItemText(IDC_RICHEDIT_DEBUG_DETNTSC443, "N443");

	((CProgressCtrl*)GetDlgItem(IDC_PROGRESS_NOISE_STATUS))->SetPos(noiseVal*100/255);
	SetDlgItemInt(IDC_EDIT_NOISE_STATUS, noiseVal, FALSE);

	GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_DYST_BALANCE_WHOLE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_SCROLLBAR_DEBUG_ST_NOISE_REDUCE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_ST_NOISE_REDUCE ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_ST_NOISE_REDUCE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_ST_NOISE_REDUCE ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);

	if (pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE))->SetScrollPos(pDebugMode->debug_dyst_whole_balance, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_DYST_BALANCE_WHOLE, pDebugMode->debug_dyst_whole_balance, FALSE);
	}
	else if (pDebugMode->debug_mode_option == DEBUG_ST_NOISE_REDUCE)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_ST_NOISE_REDUCE))->SetScrollPos(pDebugMode->debug_st_noise_reduce, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_ST_NOISE_REDUCE, pDebugMode->debug_st_noise_reduce, FALSE);
	}
	else if (pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollPos(pDebugMode->debug_misc_env_variation, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_MISC_ENV_VARIATION, pDebugMode->debug_misc_env_variation, FALSE);
	}

	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_ST_IMG_WHOLE))->SetCheck(pDebugMode->debug_mode_option == DEBUG_ST_IMG_WHOLE);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_WHOLE))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_LOCAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_LOCAL);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_COLOR))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_COLOR);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_FREQ_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_FREQ_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_POINT_CIRCULAR))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_POINT_CIRCULAR);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_DC_VARIATION))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_DC_VARIATION);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_COLOR_LESS))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_COLOR_LESS);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_ST_NOISE_REDUCE))->SetCheck(pDebugMode->debug_mode_option == DEBUG_ST_NOISE_REDUCE);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_ENV_VARIATION))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_EDGE_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_EDGE_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_PLANE_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_PLANE_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_RING_LINEAR_ADJ);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_FORMAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_FORMAL);

	//Dering Filter
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_SCALE))->SetScrollPos(pDebugMode->Dering_Filter_Var_Scale, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_SCALE, pDebugMode->Dering_Filter_Var_Scale, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_W))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_W, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_W, pDebugMode->Dering_Filter_Var_Gain_W, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_B))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_B, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_B, pDebugMode->Dering_Filter_Var_Gain_B, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_GAIN_M))->SetScrollPos(pDebugMode->Dering_Filter_Var_Gain_M, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_GAIN_M, pDebugMode->Dering_Filter_Var_Gain_M, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_W))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_W, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_W, pDebugMode->Dering_Filter_Filter_Gain_W, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_B))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_B, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_B, pDebugMode->Dering_Filter_Filter_Gain_B, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_GAIN_M))->SetScrollPos(pDebugMode->Dering_Filter_Filter_Gain_M, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_FILTER_GAIN_M, pDebugMode->Dering_Filter_Filter_Gain_M, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH))->SetScrollPos(pDebugMode->Dering_Filter_C_Diff_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_C_DIFF_TH, pDebugMode->Dering_Filter_C_Diff_TH, FALSE);
    ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_FILTER_C_DIFF_TH_LO))->SetScrollPos(pDebugMode->Dering_Filter_C_Diff_TH_Lo, TRUE);
    SetDlgItemInt(IDC_EDIT_DERING_C_DIFF_TH_LO, pDebugMode->Dering_Filter_C_Diff_TH_Lo, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_EN))->SetScrollPos(pDebugMode->Dering_Filter_Var_TH_EN, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_TH_EN, pDebugMode->Dering_Filter_Var_TH_EN, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_VAR_TH_IIR))->SetScrollPos(pDebugMode->Dering_Filter_Var_TH_IIR, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_VAR_TH_IIR, pDebugMode->Dering_Filter_Var_TH_IIR, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_MOT_DLY))->SetScrollPos(pDebugMode->Dering_Filter_Mot_DLY, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_MOT_DLY, pDebugMode->Dering_Filter_Mot_DLY, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_B_M_TH))->SetScrollPos(pDebugMode->Dering_Filter_B_M_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_B_M_TH, pDebugMode->Dering_Filter_B_M_TH, FALSE);
      ((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_M_W_TH))->SetScrollPos(pDebugMode->Dering_Filter_M_W_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_M_W_TH, pDebugMode->Dering_Filter_M_W_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_S))->SetScrollPos(pDebugMode->Dering_Filter_Diff_TH_S, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_DIFF_TH_S, pDebugMode->Dering_Filter_Diff_TH_S, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DERING_FILTER_DIFF_TH_L))->SetScrollPos(pDebugMode->Dering_Filter_Diff_TH_L, TRUE);
	SetDlgItemInt(IDC_EDIT_DERING_FILTER_DIFF_TH_L, pDebugMode->Dering_Filter_Diff_TH_L, FALSE);

	((CButton*)GetDlgItem(IDC_CHECK_DERING_FILTER_FORCE_ALL))->SetCheck(pDebugMode->Dering_Filter_Force_All);
	((CButton*)GetDlgItem(IDC_CHECK_DERING_FILTER_HIGHLIGHT))->SetCheck(pDebugMode->Dering_Filter_Highlight);
	
	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

