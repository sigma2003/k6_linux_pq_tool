// VideoDecoderNewSub8Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub8Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub8Dlg dialog


CVideoDecoderNewSub8Dlg::CVideoDecoderNewSub8Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub8Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub8Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub8Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub8Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub8Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub8Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub8Dlg message handlers

BOOL CVideoDecoderNewSub8Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_REDUCE_WRONG_COLOR_ENABLE ||
			nCtrlID == IDC_CHECK_DC3D_COLOR_FREQ_ENABLE || nCtrlID == IDC_CHECK_FALSE_COLOR_COMPEN_ENABLE)
		{
			UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
		}
		else if (nCtrlID == IDC_CHECK_DC3D_COLOR_CONTI_EDGE)
		{
			UpdateValue(nCtrlID, (((CButton*)GetDlgItem(nCtrlID))->GetCheck()) ? 0x30 : 0);
		}
		else if (nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NORMAL || nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NSTD || nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NORMAL ||
			nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NSTD || nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NORMAL || nCtrlID == IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NSTD)
		{
			UpdateValue(nCtrlID, (((CButton*)GetDlgItem(nCtrlID))->GetCheck()) ? 0x03 : 0x01);
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub8Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub8Dlg::UpdateValue(int nIDC, BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;

	switch(nIDC)
	{
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW_BOUND:
		pAdvAdj->non3d_comb_color_low_bound = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW:
		pAdvAdj->non3d_comb_color_low = value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NORMAL:
		pAdvAdj->non3d_comb_color_low_thick_normal= value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NSTD:
		pAdvAdj->non3d_comb_color_low_thick_nstd = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_MID:
		pAdvAdj->non3d_comb_color_mid = value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NORMAL:
		pAdvAdj->non3d_comb_color_mid_thick_normal = value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NSTD:
		pAdvAdj->non3d_comb_color_mid_thick_nstd= value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH_BOUND:
		pAdvAdj->non3d_comb_color_high_bound = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH:
		pAdvAdj->non3d_comb_color_high = value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NORMAL:
		pAdvAdj->non3d_comb_color_high_thick_normal = value;
		break;
	case IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NSTD:
		pAdvAdj->non3d_comb_color_high_thick_nstd = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_LESS:
		pAdvAdj->non3d_comb_color_less = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_COLOR_NORMAL:
		pAdvAdj->non3d_comb_color_normal = value;
		break;
	case IDC_SCROLLBAR_SW_ST_NOISE_SMALL:
		pAdvAdj->sw_st_noise_small = value;
		break;
	case IDC_SCROLLBAR_SW_ST_NOISE_MID:
		pAdvAdj->sw_st_noise_mid = value;
		break;
	case IDC_SCROLLBAR_SW_ST_NOISE_BIG:
		pAdvAdj->sw_st_noise_big = value;
		break;
	case IDC_SCROLLBAR_SW_ST_NOISE_STRONG:
		pAdvAdj->sw_st_noise_strong = value;
		break;
	case IDC_SCROLLBAR_SW_COLOR_NOISE_SMALL:
		pAdvAdj->sw_color_noise_small = value;
		break;
	case IDC_SCROLLBAR_SW_COLOR_NOISE_MID:
		pAdvAdj->sw_color_noise_mid = value;
		break;
	case IDC_SCROLLBAR_SW_COLOR_NOISE_BIG:
		pAdvAdj->sw_color_noise_big = value;
		break;
	case IDC_SCROLLBAR_SW_COLOR_NOISE_STRONG:
		pAdvAdj->sw_color_noise_strong = value;
		break;
	case IDC_SCROLLBAR_DC3D_NORMAL_COLOR_TH:
		pAdvAdj->dc3d_normal_color_threshold = value;
		break;
	case IDC_SCROLLBAR_DC3D_COLORLESS_TH:
		pAdvAdj->dc3d_colorless_threshold = value;
		break;
	case IDC_CHECK_DC3D_COLOR_CONTI_EDGE:
		pAdvAdj->dc3d_color_conti_edge = value;
		break;
	case IDC_SCROLLBAR_DC3D_COLOR_LOW_FREQ:
		pAdvAdj->dc3d_color_low_freq = value;
		break;
	case IDC_SCROLLBAR_DC3D_COLOR_HIGH_FREQ:
		pAdvAdj->dc3d_color_high_freq = value;
		break;
	case IDC_CHECK_DC3D_COLOR_FREQ_ENABLE:
		pAdvAdj->dc3d_color_freq_enable = value;
		break;
	case IDC_SCROLLBAR_SW_COLORFUL_ADJ:
		pAdvAdj->sw_colorful_adj = value;
		break;
	case IDC_CHECK_REDUCE_WRONG_COLOR_ENABLE:
		pAdvAdj->reduce_wrong_color_enable = value;
		break;
	case IDC_SCROLLBAR_SECAM_COLOR_AVERAGE_AMPLITUDE:
		pAdvAdj->secam_color_average_amplitude = value;
		break;
	case IDC_SCROLLBAR_SECAM_COLOR_IMMEDIATE_AMPLITUDE:
		pAdvAdj->secam_color_immediate_amplitude = value;
		break;
	case IDC_SCROLLBAR_SECAM_COLOR_DY_AVERAGE_AMPLITUDE:
		pAdvAdj->secam_color_dy_average_amplitude = value;
		break;
	case IDC_SCROLLBAR_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE:
		pAdvAdj->secam_color_dy_immediate_amplitude = value;
		break;
	case IDC_CHECK_FALSE_COLOR_COMPEN_ENABLE:
		pAdvAdj->false_color_compen_enable = value;
		break;
	case IDC_SCROLLBAR_FALSE_COLOR_COMPEN_INTENSITY:
		pAdvAdj->false_color_compen_intensity = value;
		break;
	case IDC_SCROLLBAR_NTSC_MOTION_STATIC_LACK_COLOR:
		pAdvAdj->ntsc_motion_static_lack_color = value;
		break;
	case IDC_SCROLLBAR_NTSC_MOTION_STATIC_NORMAL:
		pAdvAdj->ntsc_motion_static_normal = value;
		break;
	case IDC_SCROLLBAR_NTSC_LACK_COLOR_CHROMA_CHANGE:
		pAdvAdj->ntsc_lack_color_chroma_change = value;
		break;
	case IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_COUNTER:
		pAdvAdj->ntsc_lack_color_flat_counter = value;
		break;
	case IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_TH:
		pAdvAdj->ntsc_lack_color_flat_th = value;
		break;
	case IDC_SCROLLBAR_NTSC_NORMAL_CHROMA_CHANGE:
		pAdvAdj->ntsc_normal_chroma_change = value;
		break;
	case IDC_SCROLLBAR_NTSC_NORMAL_FLAT_COUNTER:
		pAdvAdj->ntsc_normal_flat_counter = value;
		break;
	case IDC_SCROLLBAR_NTSC_NORMAL_FLAT_TH:
		pAdvAdj->ntsc_normal_flat_th = value;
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

void CVideoDecoderNewSub8Dlg::SetValue(int nIDC, int nItem)
{
	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;

	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW_BOUND || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_BOUND_ADDR, pAdvAdj->non3d_comb_color_low_bound);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_ADDR, pAdvAdj->non3d_comb_color_low);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR)&0xfc)+pAdvAdj->non3d_comb_color_low_thick_normal);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NSTD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_LOW_THICK_ADDR)&0x3f)+(pAdvAdj->non3d_comb_color_low_thick_nstd<<6));
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_MID || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_MID_ADDR, pAdvAdj->non3d_comb_color_mid);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR)&0xfc)+pAdvAdj->non3d_comb_color_mid_thick_normal);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NSTD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_MID_THICK_ADDR)&0x3f)+(pAdvAdj->non3d_comb_color_mid_thick_nstd<<6));
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH_BOUND || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_BOUND_ADDR, pAdvAdj->non3d_comb_color_high_bound);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_ADDR, pAdvAdj->non3d_comb_color_high);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR)&0xfc)+pAdvAdj->non3d_comb_color_high_thick_normal);
	}
	if (nIDC == IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NSTD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NON3D_COMB_COLOR_HIGH_THICK_ADDR)&0x3f)+(pAdvAdj->non3d_comb_color_high_thick_nstd<<6));
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_LESS || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_LESS_ADDR, pAdvAdj->non3d_comb_color_less);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_COLOR_NORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NON3D_COMB_COLOR_NORMAL_ADDR, pAdvAdj->non3d_comb_color_normal);
	}
	if (nIDC == IDC_SCROLLBAR_SW_ST_NOISE_SMALL || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)	
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_SMALL_NEW_ADDR, pAdvAdj->sw_st_noise_small);
            }
            else
            {
		    g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_SMALL_ADDR, pAdvAdj->sw_st_noise_small);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_ST_NOISE_MID || nItem == ITEM_ALL)
	{
	      if(g_nChipID >= CHIP_ID_8503E)	
	      {
	          g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_MID_NEW_ADDR, pAdvAdj->sw_st_noise_mid);
	      }
            else
            {
		    g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_MID_ADDR, pAdvAdj->sw_st_noise_mid);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_ST_NOISE_BIG || nItem == ITEM_ALL)
	{
	    if(g_nChipID >= CHIP_ID_8503E)
	    {
	        g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_BIG_NEW_ADDR, pAdvAdj->sw_st_noise_big);
	    }
          else
          {
               g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_BIG_ADDR, pAdvAdj->sw_st_noise_big);
           }
	}
	if (nIDC == IDC_SCROLLBAR_SW_ST_NOISE_STRONG || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_STRONG_NEW_ADDR, pAdvAdj->sw_st_noise_strong);
            }
            else
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_ST_NOISE_STRONG_ADDR, pAdvAdj->sw_st_noise_strong);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_COLOR_NOISE_SMALL || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_SMALL_NEW_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_SW_COLOR_NOISE_SMALL_NEW_ADDR)&0x80) +pAdvAdj->sw_color_noise_small);
            }
            else
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_SMALL_ADDR, pAdvAdj->sw_color_noise_small);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_COLOR_NOISE_MID || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_MID_NEW_ADDR, pAdvAdj->sw_color_noise_mid);
            }
            else
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_MID_ADDR, pAdvAdj->sw_color_noise_mid);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_COLOR_NOISE_BIG || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_BIG_NEW_ADDR, pAdvAdj->sw_color_noise_big);
            }
            else
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_BIG_ADDR, pAdvAdj->sw_color_noise_big);
            }
	}
	if (nIDC == IDC_SCROLLBAR_SW_COLOR_NOISE_STRONG || nItem == ITEM_ALL)
	{
            if(g_nChipID >= CHIP_ID_8503E)
            {
                g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_STRONG_NEW_ADDR, pAdvAdj->sw_color_noise_strong);
            }
            else
            {
               g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLOR_NOISE_STRONG_ADDR, pAdvAdj->sw_color_noise_strong);
            }
	}
	if (nIDC == IDC_SCROLLBAR_DC3D_NORMAL_COLOR_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_NORMAL_COLOR_THRESHOLD_ADDR,pAdvAdj->dc3d_normal_color_threshold);
	}
	if (nIDC == IDC_SCROLLBAR_DC3D_COLORLESS_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_COLORLESS_THRESHOLD_ADDR, pAdvAdj->dc3d_colorless_threshold);
	}
	if (nIDC == IDC_CHECK_DC3D_COLOR_CONTI_EDGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_COLOR_CONTI_EDGE_ADDR, pAdvAdj->dc3d_color_conti_edge);
	}
	if (nIDC == IDC_SCROLLBAR_DC3D_COLOR_LOW_FREQ || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_COLOR_LOW_FREQ_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_DC3D_COLOR_LOW_FREQ_ADDR)&0x80)+pAdvAdj->dc3d_color_low_freq);
	}
	if (nIDC == IDC_SCROLLBAR_DC3D_COLOR_HIGH_FREQ || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_COLOR_HIGH_FREQ_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_DC3D_COLOR_HIGH_FREQ_ADDR)&0x80)+pAdvAdj->dc3d_color_high_freq);
	}
	if (nIDC == IDC_CHECK_DC3D_COLOR_FREQ_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_DC3D_COLOR_FREQ_ENABLE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_DC3D_COLOR_FREQ_ENABLE_ADDR)&0x7f)+(pAdvAdj->dc3d_color_freq_enable<<7));
	}
	if (nIDC == IDC_SCROLLBAR_SW_COLORFUL_ADJ || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_SW_COLORFUL_ADJ_ADDR, pAdvAdj->sw_colorful_adj);
	}
	if (nIDC == IDC_CHECK_REDUCE_WRONG_COLOR_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_REDUCE_WRONG_COLOR_ENABLE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_REDUCE_WRONG_COLOR_ENABLE_ADDR)&0xbf)+(pAdvAdj->reduce_wrong_color_enable<<6));
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_COLOR_AVERAGE_AMPLITUDE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_SECAM_COLOR_AVERAGE_AMPLITUDE_ADDR, pAdvAdj->secam_color_average_amplitude);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_COLOR_IMMEDIATE_AMPLITUDE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_SECAM_COLOR_IMMEDIATE_AMPLITUDE_ADDR, pAdvAdj->secam_color_immediate_amplitude);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_COLOR_DY_AVERAGE_AMPLITUDE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_SECAM_COLOR_DY_AVERAGE_AMPLITUDE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_SECAM_COLOR_DY_AVERAGE_AMPLITUDE_ADDR)&0xf0)+pAdvAdj->secam_color_dy_average_amplitude);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE_ADDR)&0x07)+(pAdvAdj->secam_color_dy_immediate_amplitude<<4));
	}
	if (nIDC == IDC_CHECK_FALSE_COLOR_COMPEN_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_FALSE_COLOR_COMPEN_ENABLE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_FALSE_COLOR_COMPEN_ENABLE_ADDR)&0x7f)+(pAdvAdj->false_color_compen_enable<<7));
	}
	if (nIDC == IDC_SCROLLBAR_FALSE_COLOR_COMPEN_INTENSITY || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_FALSE_COLOR_COMPEN_INTENSITY_ADDR,(g_CFrmConnect->ReadByteByAddr(ADVADJ_FALSE_COLOR_COMPEN_INTENSITY_ADDR)&0xf0)+pAdvAdj->false_color_compen_intensity);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_MOTION_STATIC_LACK_COLOR || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_MOTION_STATIC_LACK_COLOR_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_MOTION_STATIC_LACK_COLOR_ADDR)&0xe0)+pAdvAdj->ntsc_motion_static_lack_color);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_MOTION_STATIC_NORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_MOTION_STATIC_NORMAL_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_MOTION_STATIC_NORMAL_ADDR)&0xe0)+pAdvAdj->ntsc_motion_static_normal);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_LACK_COLOR_CHROMA_CHANGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_LACK_COLOR_CHROMA_CHANGE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_LACK_COLOR_CHROMA_CHANGE_ADDR)&0x80)+pAdvAdj->ntsc_lack_color_chroma_change);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_COUNTER || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_LACK_COLOR_FLAT_COUNTER_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_LACK_COLOR_FLAT_COUNTER_ADDR)&0xf0)+pAdvAdj->ntsc_lack_color_flat_counter);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_LACK_COLOR_FLAT_TH_ADDR, pAdvAdj->ntsc_lack_color_flat_th);
		
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_NORMAL_CHROMA_CHANGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_NORMAL_CHROMA_CHANGE_ADDR, (g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_NORMAL_CHROMA_CHANGE_ADDR)&0x80)+pAdvAdj->ntsc_normal_chroma_change);		
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_NORMAL_FLAT_COUNTER || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_NORMAL_FLAT_COUNTER_ADDR,(g_CFrmConnect->ReadByteByAddr(ADVADJ_NTSC_NORMAL_FLAT_COUNTER_ADDR)&0xf0)+pAdvAdj->ntsc_normal_flat_counter);
	}
	if (nIDC == IDC_SCROLLBAR_NTSC_NORMAL_FLAT_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(ADVADJ_NTSC_NORMAL_FLAT_TH_ADDR, pAdvAdj->ntsc_normal_flat_th);
	}
}

void CVideoDecoderNewSub8Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

BOOL CVideoDecoderNewSub8Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	//non3d comb
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW_BOUND))->SetScrollRange(1, 100, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_MID))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH_BOUND))->SetScrollRange(1, 100, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LESS))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_NORMAL))->SetScrollRange(1, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLORFUL_ADJ))->SetScrollRange(0, 100, TRUE);
	//sw st noise adj
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_SMALL))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_MID))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_BIG))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_STRONG))->SetScrollRange(0, 255, TRUE);

	//sw color noise adj
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_SMALL))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_MID))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_BIG))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_STRONG))->SetScrollRange(0, 255, TRUE);

	//dc3d color threshold
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_NORMAL_COLOR_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLORLESS_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLOR_LOW_FREQ))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLOR_HIGH_FREQ))->SetScrollRange(0, 127, TRUE);

	//secam color
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_AVERAGE_AMPLITUDE))->SetScrollRange(8, 60, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_IMMEDIATE_AMPLITUDE))->SetScrollRange(4, 50, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_DY_AVERAGE_AMPLITUDE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE))->SetScrollRange(0, 15, TRUE);

	//false color compensation
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_COMPEN_INTENSITY))->SetScrollRange(0, 15, TRUE);

	//NTSC motion/static
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_MOTION_STATIC_LACK_COLOR))->SetScrollRange(1, 10, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_MOTION_STATIC_NORMAL))->SetScrollRange(1, 10, TRUE);

	//NTSC chroma motion SW
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_CHROMA_CHANGE))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_COUNTER))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_CHROMA_CHANGE))->SetScrollRange(0, 127, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_FLAT_COUNTER))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_FLAT_TH))->SetScrollRange(0, 255, TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub8Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	ADV_ADJUST *pAdvAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].advAdjust;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	//non3d comb
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW_BOUND))->SetScrollPos(pAdvAdj->non3d_comb_color_low_bound, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_LOW_BOUND, pAdvAdj->non3d_comb_color_low_bound, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LOW))->SetScrollPos(pAdvAdj->non3d_comb_color_low, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_LOW, pAdvAdj->non3d_comb_color_low, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_MID))->SetScrollPos(pAdvAdj->non3d_comb_color_mid, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_MID, pAdvAdj->non3d_comb_color_mid, FALSE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_MID_BOUND1, pAdvAdj->non3d_comb_color_low_bound, FALSE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_MID_BOUND2, pAdvAdj->non3d_comb_color_high_bound, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH_BOUND))->SetScrollPos(pAdvAdj->non3d_comb_color_high_bound, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_HIGH_BOUND, pAdvAdj->non3d_comb_color_high_bound, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_HIGH))->SetScrollPos(pAdvAdj->non3d_comb_color_high, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_HIGH, pAdvAdj->non3d_comb_color_high, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_LESS))->SetScrollPos(pAdvAdj->non3d_comb_color_less, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_LESS, pAdvAdj->non3d_comb_color_less, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_COLOR_NORMAL))->SetScrollPos(pAdvAdj->non3d_comb_color_normal, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_COLOR_NORMAL, pAdvAdj->non3d_comb_color_normal, FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NORMAL))->SetCheck((pAdvAdj->non3d_comb_color_low_thick_normal == 0x03));
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_LOW_THICK_NSTD))->SetCheck((pAdvAdj->non3d_comb_color_low_thick_nstd == 0x03));
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NORMAL))->SetCheck((pAdvAdj->non3d_comb_color_mid_thick_normal == 0x03));
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_MID_THICK_NSTD))->SetCheck((pAdvAdj->non3d_comb_color_mid_thick_nstd == 0x03));
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NORMAL))->SetCheck((pAdvAdj->non3d_comb_color_high_thick_normal == 0x03));
	((CButton*)GetDlgItem(IDC_CHECK_NON3D_COMB_COLOR_HIGH_THICK_NSTD))->SetCheck((pAdvAdj->non3d_comb_color_high_thick_nstd == 0x03));

	//sw st noise adj
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_SMALL))->SetScrollPos(pAdvAdj->sw_st_noise_small, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_ST_NOISE_SMALL, pAdvAdj->sw_st_noise_small, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_MID))->SetScrollPos(pAdvAdj->sw_st_noise_mid, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_ST_NOISE_MID, pAdvAdj->sw_st_noise_mid, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_BIG))->SetScrollPos(pAdvAdj->sw_st_noise_big, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_ST_NOISE_BIG, pAdvAdj->sw_st_noise_big, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_ST_NOISE_STRONG))->SetScrollPos(pAdvAdj->sw_st_noise_strong, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_ST_NOISE_STRONG, pAdvAdj->sw_st_noise_strong, FALSE);

	//sw color noise adj
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_SMALL))->SetScrollPos(pAdvAdj->sw_color_noise_small, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_COLOR_NOISE_SMALL, pAdvAdj->sw_color_noise_small, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_MID))->SetScrollPos(pAdvAdj->sw_color_noise_mid, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_COLOR_NOISE_MID, pAdvAdj->sw_color_noise_mid, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_BIG))->SetScrollPos(pAdvAdj->sw_color_noise_big, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_COLOR_NOISE_BIG, pAdvAdj->sw_color_noise_big, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLOR_NOISE_STRONG))->SetScrollPos(pAdvAdj->sw_color_noise_strong, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_COLOR_NOISE_STRONG, pAdvAdj->sw_color_noise_strong, FALSE);

	//dc3d color threshold
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_NORMAL_COLOR_TH))->SetScrollPos(pAdvAdj->dc3d_normal_color_threshold, TRUE);
	SetDlgItemInt(IDC_EDIT_DC3D_NORMAL_COLOR_TH, pAdvAdj->dc3d_normal_color_threshold, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLORLESS_TH))->SetScrollPos(pAdvAdj->dc3d_colorless_threshold, TRUE);
	SetDlgItemInt(IDC_EDIT_DC3D_COLORLESS_TH, pAdvAdj->dc3d_colorless_threshold, FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DC3D_COLOR_CONTI_EDGE))->SetCheck((pAdvAdj->dc3d_color_conti_edge == 0x30));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLOR_LOW_FREQ))->SetScrollPos(pAdvAdj->dc3d_color_low_freq, TRUE);
	SetDlgItemInt(IDC_EDIT_DC3D_COLOR_LOW_FREQ, pAdvAdj->dc3d_color_low_freq, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DC3D_COLOR_HIGH_FREQ))->SetScrollPos(pAdvAdj->dc3d_color_high_freq, TRUE);
	SetDlgItemInt(IDC_EDIT_DC3D_COLOR_HIGH_FREQ, pAdvAdj->dc3d_color_high_freq, FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_DC3D_COLOR_FREQ_ENABLE))->SetCheck(pAdvAdj->dc3d_color_freq_enable);

	//secam color
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_AVERAGE_AMPLITUDE))->SetScrollPos(pAdvAdj->secam_color_average_amplitude, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_COLOR_AVERAGE_AMPLITUDE, pAdvAdj->secam_color_average_amplitude, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_IMMEDIATE_AMPLITUDE))->SetScrollPos(pAdvAdj->secam_color_immediate_amplitude, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_COLOR_IMMEDIATE_AMPLITUDE, pAdvAdj->secam_color_immediate_amplitude, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_DY_AVERAGE_AMPLITUDE))->SetScrollPos(pAdvAdj->secam_color_dy_average_amplitude, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_COLOR_DY_AVERAGE_AMPLITUDE, pAdvAdj->secam_color_dy_average_amplitude, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE))->SetScrollPos(pAdvAdj->secam_color_dy_immediate_amplitude, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_COLOR_DY_IMMEDIATE_AMPLITUDE, pAdvAdj->secam_color_dy_immediate_amplitude, FALSE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SW_COLORFUL_ADJ))->SetScrollPos(pAdvAdj->sw_colorful_adj, TRUE);
	SetDlgItemInt(IDC_EDIT_SW_COLORFUL_ADJ, pAdvAdj->sw_colorful_adj, FALSE);
	//((CButton*)GetDlgItem(IDC_CHECK_UV_INTERVAL_ENABLE))->SetCheck(pAdvAdj->uv_interval_enable);
	((CButton*)GetDlgItem(IDC_CHECK_REDUCE_WRONG_COLOR_ENABLE))->SetCheck(pAdvAdj->reduce_wrong_color_enable);

	//false color compensation
	((CButton*)GetDlgItem(IDC_CHECK_FALSE_COLOR_COMPEN_ENABLE))->SetCheck(pAdvAdj->false_color_compen_enable);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_FALSE_COLOR_COMPEN_INTENSITY))->SetScrollPos(pAdvAdj->false_color_compen_intensity, TRUE);
	SetDlgItemInt(IDC_EDIT_FALSE_COLOR_COMPEN_INTENSITY, pAdvAdj->false_color_compen_intensity, FALSE);

	//NTSC motion/static
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_MOTION_STATIC_LACK_COLOR))->SetScrollPos(pAdvAdj->ntsc_motion_static_lack_color, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_MOTION_STATIC_LACK_COLOR, pAdvAdj->ntsc_motion_static_lack_color, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_MOTION_STATIC_NORMAL))->SetScrollPos(pAdvAdj->ntsc_motion_static_normal, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_MOTION_STATIC_NORMAL, pAdvAdj->ntsc_motion_static_normal, FALSE);

	//NTSC chroma motion SW
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_CHROMA_CHANGE))->SetScrollPos(pAdvAdj->ntsc_lack_color_chroma_change, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_LACK_COLOR_CHROMA_CHANGE, pAdvAdj->ntsc_lack_color_chroma_change, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_COUNTER))->SetScrollPos(pAdvAdj->ntsc_lack_color_flat_counter, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_LACK_COLOR_FLAT_COUNTER, pAdvAdj->ntsc_lack_color_flat_counter, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_LACK_COLOR_FLAT_TH))->SetScrollPos(pAdvAdj->ntsc_lack_color_flat_th, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_LACK_COLOR_FLAT_TH, pAdvAdj->ntsc_lack_color_flat_th, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_CHROMA_CHANGE))->SetScrollPos(pAdvAdj->ntsc_normal_chroma_change, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_NORMAL_CHROMA_CHANGE, pAdvAdj->ntsc_normal_chroma_change, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_FLAT_COUNTER))->SetScrollPos(pAdvAdj->ntsc_normal_flat_counter, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_NORMAL_FLAT_COUNTER, pAdvAdj->ntsc_normal_flat_counter, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NTSC_NORMAL_FLAT_TH))->SetScrollPos(pAdvAdj->ntsc_normal_flat_th, TRUE);
	SetDlgItemInt(IDC_EDIT_NTSC_NORMAL_FLAT_TH, pAdvAdj->ntsc_normal_flat_th, FALSE);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

