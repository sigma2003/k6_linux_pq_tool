// VideoDecoderNewSub3Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub3Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub3Dlg dialog


CVideoDecoderNewSub3Dlg::CVideoDecoderNewSub3Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub3Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub3Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	bOpenHideItem = TRUE;
}

void CVideoDecoderNewSub3Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub3Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub3Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub3Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub3Dlg message handlers

void CVideoDecoderNewSub3Dlg::SetEnterDYSTValue(BYTE dystOpt)
{
	if (dystOpt < TEST_DYST_NUM)
	{
		UpdateValue(IDC_RADIO_TEST_ENTER_FORMAL, dystOpt);
		UpdateUI();
	}
}

BOOL CVideoDecoderNewSub3Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	COMB_FILTER_ADJUST *pFilterAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].filterAdjust;
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE dystOpt = 0xff, debugOpt = 0xff;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_TEST_ENTER_FORMAL)
		{
			dystOpt = TEST_ENTER_NORMAL;
		}
		else if (nCtrlID == IDC_RADIO_TEST_ENTER_ST)
		{
			dystOpt = TEST_ENTER_ST;
		}
		else if (nCtrlID == IDC_RADIO_TEST_ENTER_DY)
		{
			dystOpt = TEST_ENTER_DY;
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
		else if (nCtrlID == IDC_RADIO_DEBUG_FORMAL)
		{
			debugOpt = DEBUG_FORMAL;
		}
		else if (nCtrlID == IDC_CHECK_POST_MODIFICATION_EN_1D)
		{
			pFilterAdj->Post_Modification_En_1D = ((CButton*)GetDlgItem(IDC_CHECK_POST_MODIFICATION_EN_1D))->GetCheck() ? TRUE : FALSE;

			if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
			{
				SetValue(nCtrlID, 0);
			}
		}
		else if (nCtrlID == IDC_CHECK_POST_MODIFICATION_EN_2D)
		{
			pFilterAdj->Post_Modification_En_2D = ((CButton*)GetDlgItem(IDC_CHECK_POST_MODIFICATION_EN_2D))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
			{
				SetValue(nCtrlID, 0);
			}
		}
		if (dystOpt != 0xff)
		{
			SetEnterDYSTValue(dystOpt);
		}
		else if (debugOpt != 0xff)
		{
			g_pVideoDecoder->SetDebugMode(debugOpt);
		}
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub3Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub3Dlg::UpdateValue(int nIDC, BYTE value)
{
	COMB_FILTER_ADJUST *pFilterAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].filterAdjust;
	BYTE dystValue[TEST_DYST_NUM][2] = {{0x14,0x10},{0x14,0x20},{0,0}};

	switch(nIDC)
	{
	case IDC_SCROLLBAR_DYST_BALANCE_WHOLE:
		pFilterAdj->dyst_balance_whole = value;
		break;
	case IDC_SCROLLBAR_DYST_BALANCE_LOCAL:
		pFilterAdj->dyst_balance_local = value;
		break;
	case IDC_SCROLLBAR_DYST_BALANCE_DY_THRESHOLD:
		pFilterAdj->dyst_balance_dy_threshold = value;
		break;
	case IDC_SCROLLBAR_DYST_BALANCE_DY_WEIGHTED:
		pFilterAdj->dyst_balance_dy_weighted = value;
		break;
	case IDC_SCROLLBAR_DYST_BALANCE_COLOR:
		pFilterAdj->dyst_balance_color = value;
		break;
	case IDC_SCROLLBAR_NET_REDUCE_FREQ_DETECT:
		pFilterAdj->net_reduce_freq_detect = value;
		break;
	case IDC_SCROLLBAR_NET_REDUCE_POINT_CIRCULAR:
		pFilterAdj->net_reduce_point_circular = value;
		break;	
	case IDC_SCROLLBAR_NET_REDUCE_DC_VARIATION:
		pFilterAdj->net_reduce_dc_variation = value;
		break;
	case IDC_SCROLLBAR_NET_REDUCE_COLOR_LESS:
		pFilterAdj->net_reduce_color_less = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_FILTER_HORIZONTAL:
		pFilterAdj->non3d_comb_filter_horizontal = value;
		break;
	case IDC_SCROLLBAR_NON3D_COMB_FILTER_VERTICAL:
		pFilterAdj->non3d_comb_filter_vertical = value;
		break;
	case IDC_SCROLLBAR_NON3D_SIG_VERTICAL_BRIGHT:
		pFilterAdj->non3d_sig_vertical_bright = value;
		break;
	case IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_THICK:
		pFilterAdj->non3d_sig_vertical_color_thick = value;
		break;
	case IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_VAR:
		pFilterAdj->non3d_sig_vertical_color_var = value;
		break;	
	case IDC_SCROLLBAR_NON3D_SIG_HORIZONTAL_DETAIL:
		pFilterAdj->non3d_sig_horizontal_detail = value;
		break;
	case IDC_CHECK_POST_MODIFICATION_EN_1D:
		pFilterAdj->Post_Modification_En_1D = value;
		break;
	case IDC_CHECK_POST_MODIFICATION_EN_2D:
		pFilterAdj->Post_Modification_En_2D = value;
		break;	
	case IDC_SCROLLBAR_POST_MODIFICATION_VER_LUMA_CHANGE:
		pFilterAdj->Post_Modification_Ver_Luma_Change = value;
		break;
	case IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_SATURATION:
		pFilterAdj->Post_Modification_Ver_Chroma_Saturation = value;
		break;
	case IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_CHANGE:
		pFilterAdj->Post_Modification_Ver_Chroma_Change = value;
		break;
	case IDC_SCROLLBAR_POST_MODIFICATION_HOR_LUMA_DETAIL:
		pFilterAdj->Post_Modification_Hor_Luma_Detail = value;
		break;	
	case IDC_RADIO_TEST_ENTER_FORMAL:
		pFilterAdj->test_enter_dyst_option = value;
		//pFilterAdj->test_enter_dyst_value[0] = dystValue[value][0];
		//pFilterAdj->test_enter_dyst_value[1] = dystValue[value][1];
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

void CVideoDecoderNewSub3Dlg::SetValue(int nIDC, int nItem)
{
	COMB_FILTER_ADJUST *pFilterAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].filterAdjust;

	if (nIDC == IDC_SCROLLBAR_DYST_BALANCE_WHOLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_WHOLE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_WHOLE_ADDR, 0, 4)+pFilterAdj->dyst_balance_whole);
	}

	if(g_nChipID < CHIP_ID_8506)
	{
		if (nIDC == IDC_SCROLLBAR_DYST_BALANCE_LOCAL || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_LOCAL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_LOCAL_ADDR, 0, 7)+pFilterAdj->dyst_balance_local);
		}
		if (nIDC == IDC_SCROLLBAR_DYST_BALANCE_COLOR || nItem == ITEM_ALL)
		{
			g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_COLOR_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_COLOR_ADDR, 0, 6)+pFilterAdj->dyst_balance_color);
		}
	}
	if (nIDC == IDC_SCROLLBAR_DYST_BALANCE_DY_THRESHOLD || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR1, 0, 7)+pFilterAdj->dyst_balance_dy_threshold);
		g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_DY_THRESHOLD_ADDR2, 0, 7)+pFilterAdj->dyst_balance_dy_threshold);
	}
	if (nIDC == IDC_SCROLLBAR_DYST_BALANCE_DY_WEIGHTED || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_DYST_BALANCE_DY_WEIGHTED_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_DYST_BALANCE_DY_WEIGHTED_ADDR, 0, 6)+pFilterAdj->dyst_balance_dy_weighted);
	}
	
	if (nIDC == IDC_SCROLLBAR_NET_REDUCE_FREQ_DETECT || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_FREQ_DETECT_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_FREQ_DETECT_ADDR1, 0, 7)+pFilterAdj->net_reduce_freq_detect);
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_FREQ_DETECT_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_FREQ_DETECT_ADDR2, 0, 0)+((pFilterAdj->net_reduce_freq_detect == 0) ? 0 : 1));
	}
	if (nIDC == IDC_SCROLLBAR_NET_REDUCE_POINT_CIRCULAR || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR1, 0, 6)+pFilterAdj->net_reduce_point_circular);
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_POINT_CIRCULAR_ADDR2, 0, 6)+pFilterAdj->net_reduce_point_circular);
	}
	if (nIDC == IDC_SCROLLBAR_NET_REDUCE_DC_VARIATION || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_DC_VARIATION_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_DC_VARIATION_ADDR, 0, 6)+pFilterAdj->net_reduce_dc_variation);
	}
	if (nIDC == IDC_SCROLLBAR_NET_REDUCE_COLOR_LESS || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NET_REDUCE_COLOR_LESS_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NET_REDUCE_COLOR_LESS_ADDR, 0, 6)+pFilterAdj->net_reduce_color_less);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_FILTER_HORIZONTAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR1, 0, 6)+pFilterAdj->non3d_comb_filter_horizontal);
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_COMB_FILTER_HORIZONTAL_ADDR2, 0, 6)+(64-pFilterAdj->non3d_comb_filter_horizontal*2));
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_COMB_FILTER_VERTICAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR1, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR1, 0, 6)+pFilterAdj->non3d_comb_filter_vertical);
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_COMB_FILTER_VERTICAL_ADDR2, 0, 6)+(64-pFilterAdj->non3d_comb_filter_vertical*2));
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_SIG_VERTICAL_BRIGHT || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_SIG_VERTICAL_BRIGHT_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_SIG_VERTICAL_BRIGHT_ADDR, 0, 7)+pFilterAdj->non3d_sig_vertical_bright);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_THICK || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_SIG_VERTICAL_COLOR_THICK_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_SIG_VERTICAL_COLOR_THICK_ADDR, 0, 7)+pFilterAdj->non3d_sig_vertical_color_thick);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_VAR || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_SIG_VERTICAL_COLOR_VAR_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_SIG_VERTICAL_COLOR_VAR_ADDR, 0, 5)+pFilterAdj->non3d_sig_vertical_color_var);
	}
	if (nIDC == IDC_SCROLLBAR_NON3D_SIG_HORIZONTAL_DETAIL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(FILTER_NON3D_SIG_HORIZONTAL_DETAIL_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_NON3D_SIG_HORIZONTAL_DETAIL_ADDR, 0, 7)+pFilterAdj->non3d_sig_horizontal_detail);
	}
	if (nIDC == IDC_RADIO_TEST_ENTER_FORMAL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_TEST_ENTER_DYST_ADDR2, g_CFrmConnect->ReadMaskByAddrInverse(FILTER_TEST_ENTER_DYST_ADDR2, 4,5)+ (pFilterAdj->test_enter_dyst_option<<4));
	}
	if (nIDC == IDC_SCROLLBAR_POST_MODIFICATION_VER_LUMA_CHANGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_VER_LUMA_CHANGE_ADDR, pFilterAdj->Post_Modification_Ver_Luma_Change);
	}
	if (nIDC == IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_SATURATION || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_VER_CHROMA_SATURATION_ADDR, pFilterAdj->Post_Modification_Ver_Chroma_Saturation);
	}
	if (nIDC == IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_CHANGE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_VER_CHROMA_CHANGE_ADDR, pFilterAdj->Post_Modification_Ver_Chroma_Change);
	}
	if (nIDC == IDC_SCROLLBAR_POST_MODIFICATION_HOR_LUMA_DETAIL || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_HOR_LUMA_DETAIL_ADDR, pFilterAdj->Post_Modification_Hor_Luma_Detail);
	}
	if (nIDC == IDC_CHECK_POST_MODIFICATION_EN_1D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_EN_1D_ADDR, (g_CFrmConnect->ReadByteByAddr(FILTER_POST_MODIFICATION_EN_1D_ADDR)&0xef)+(pFilterAdj->Post_Modification_En_1D<<4));
	}
	if (nIDC == IDC_CHECK_POST_MODIFICATION_EN_2D || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(FILTER_POST_MODIFICATION_EN_2D_ADDR, (g_CFrmConnect->ReadByteByAddr(FILTER_POST_MODIFICATION_EN_2D_ADDR)&0xfe)+pFilterAdj->Post_Modification_En_2D);
	}

}

void CVideoDecoderNewSub3Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	iPos = pScrollBar->GetScrollPos();

	switch(nIDC)
	{
		case IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE:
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

BOOL CVideoDecoderNewSub3Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	//dyst balance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_WHOLE))->SetScrollRange(1, 10, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_LOCAL))->SetScrollRange(1, 20, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_THRESHOLD))->SetScrollRange(5, 30, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_WEIGHTED))->SetScrollRange(10, 120, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_COLOR))->SetScrollRange(0, 25, TRUE);
	//net reduce
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_FREQ_DETECT))->SetScrollRange(0, 40, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_POINT_CIRCULAR))->SetScrollRange(30, 120, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_DC_VARIATION))->SetScrollRange(10, 120, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_COLOR_LESS))->SetScrollRange(0, 40, TRUE);
	//non3d comb filter
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_HORIZONTAL))->SetScrollRange(1, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_VERTICAL))->SetScrollRange(1, 16, TRUE);
	//non3d signal
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_BRIGHT))->SetScrollRange(0, 64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_THICK))->SetScrollRange(0, 64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_VAR))->SetScrollRange(0, 63, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_HORIZONTAL_DETAIL))->SetScrollRange(0, 64, TRUE);
	//debug mode
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE))->SetScrollRange(0, 4, TRUE);

	//Post modification
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_LUMA_CHANGE))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_SATURATION))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_CHANGE))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_HOR_LUMA_DETAIL))->SetScrollRange(0, 255, TRUE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub3Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	COMB_FILTER_ADJUST *pFilterAdj = &g_pVideoDecoder->m_svdBase.timing[curTiming].filterAdjust;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode;
	BYTE colSys = g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode.debug_color_sys;
	BOOL bShow = FALSE;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	//dyst balance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_WHOLE))->SetScrollPos(pFilterAdj->dyst_balance_whole, TRUE);
	SetDlgItemInt(IDC_EDIT_DYST_BALANCE_WHOLE, pFilterAdj->dyst_balance_whole, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_LOCAL))->SetScrollPos(pFilterAdj->dyst_balance_local, TRUE);
	SetDlgItemInt(IDC_EDIT_DYST_BALANCE_LOCAL, pFilterAdj->dyst_balance_local, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_THRESHOLD))->SetScrollPos(pFilterAdj->dyst_balance_dy_threshold, TRUE);
	SetDlgItemInt(IDC_EDIT_DYST_BALANCE_DY_THRESHOLD, pFilterAdj->dyst_balance_dy_threshold, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_WEIGHTED))->SetScrollPos(pFilterAdj->dyst_balance_dy_weighted, TRUE);
	SetDlgItemInt(IDC_EDIT_DYST_BALANCE_DY_WEIGHTED, pFilterAdj->dyst_balance_dy_weighted, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_COLOR))->SetScrollPos(pFilterAdj->dyst_balance_color, TRUE);
	SetDlgItemInt(IDC_EDIT_DYST_BALANCE_COLOR, pFilterAdj->dyst_balance_color, FALSE);
	//net reduce
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_FREQ_DETECT))->SetScrollPos(pFilterAdj->net_reduce_freq_detect, TRUE);
	SetDlgItemInt(IDC_EDIT_NET_REDUCE_FREQ_DETECT, pFilterAdj->net_reduce_freq_detect, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_POINT_CIRCULAR))->SetScrollPos(pFilterAdj->net_reduce_point_circular, TRUE);
	SetDlgItemInt(IDC_EDIT_NET_REDUCE_POINT_CIRCULAR, pFilterAdj->net_reduce_point_circular, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_DC_VARIATION))->SetScrollPos(pFilterAdj->net_reduce_dc_variation, TRUE);
	SetDlgItemInt(IDC_EDIT_NET_REDUCE_DC_VARIATION, pFilterAdj->net_reduce_dc_variation, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_COLOR_LESS))->SetScrollPos(pFilterAdj->net_reduce_color_less, TRUE);
	SetDlgItemInt(IDC_EDIT_NET_REDUCE_COLOR_LESS, pFilterAdj->net_reduce_color_less, FALSE);
	//non3d comb filter
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_HORIZONTAL))->SetScrollPos(pFilterAdj->non3d_comb_filter_horizontal, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_FILTER_HORIZONTAL, pFilterAdj->non3d_comb_filter_horizontal, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_VERTICAL))->SetScrollPos(pFilterAdj->non3d_comb_filter_vertical, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_COMB_FILTER_VERTICAL, pFilterAdj->non3d_comb_filter_vertical, FALSE);
	//non3d signal
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_BRIGHT))->SetScrollPos(pFilterAdj->non3d_sig_vertical_bright, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_SIG_VERTICAL_BRIGHT, pFilterAdj->non3d_sig_vertical_bright, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_THICK))->SetScrollPos(pFilterAdj->non3d_sig_vertical_color_thick, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_SIG_VERTICAL_COLOR_THICK, pFilterAdj->non3d_sig_vertical_color_thick, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_VAR))->SetScrollPos(pFilterAdj->non3d_sig_vertical_color_var, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_SIG_VERTICAL_COLOR_VAR, pFilterAdj->non3d_sig_vertical_color_var, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_HORIZONTAL_DETAIL))->SetScrollPos(pFilterAdj->non3d_sig_horizontal_detail, TRUE);
	SetDlgItemInt(IDC_EDIT_NON3D_SIG_HORIZONTAL_DETAIL, pFilterAdj->non3d_sig_horizontal_detail, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_LUMA_CHANGE))->SetScrollPos(pFilterAdj->Post_Modification_Ver_Luma_Change, TRUE);
	SetDlgItemInt(IDC_EDIT_POST_MODIFICATION_VER_LUMA_CHANGE, pFilterAdj->Post_Modification_Ver_Luma_Change, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_SATURATION))->SetScrollPos(pFilterAdj->Post_Modification_Ver_Chroma_Saturation, TRUE);
	SetDlgItemInt(IDC_EDIT_POST_MODIFICATION_VER_CHROMA_SATURATION, pFilterAdj->Post_Modification_Ver_Chroma_Saturation, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_VER_CHROMA_CHANGE))->SetScrollPos(pFilterAdj->Post_Modification_Ver_Chroma_Change, TRUE);
	SetDlgItemInt(IDC_EDIT_POST_MODIFICATION_VER_CHROMA_CHANGE, pFilterAdj->Post_Modification_Ver_Chroma_Change, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_POST_MODIFICATION_HOR_LUMA_DETAIL))->SetScrollPos(pFilterAdj->Post_Modification_Hor_Luma_Detail, TRUE);
	SetDlgItemInt(IDC_EDIT_POST_MODIFICATION_HOR_LUMA_DETAIL, pFilterAdj->Post_Modification_Hor_Luma_Detail, FALSE);

	((CButton*)GetDlgItem(IDC_RADIO_TEST_ENTER_FORMAL))->SetCheck(pFilterAdj->test_enter_dyst_option == TEST_ENTER_NORMAL);
	((CButton*)GetDlgItem(IDC_RADIO_TEST_ENTER_ST))->SetCheck(pFilterAdj->test_enter_dyst_option == TEST_ENTER_ST);
	((CButton*)GetDlgItem(IDC_RADIO_TEST_ENTER_DY))->SetCheck(pFilterAdj->test_enter_dyst_option == TEST_ENTER_DY);
	((CButton*)GetDlgItem(IDC_CHECK_POST_MODIFICATION_EN_1D))->SetCheck(pFilterAdj->Post_Modification_En_1D);
	((CButton*)GetDlgItem(IDC_CHECK_POST_MODIFICATION_EN_2D))->SetCheck(pFilterAdj->Post_Modification_En_2D);

	//debug mode
	GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_DYST_BALANCE_WHOLE)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE ? SW_SHOW : SW_HIDE);
	if (pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_DYST_BALANCE_WHOLE))->SetScrollPos(pDebugMode->debug_dyst_whole_balance, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_DYST_BALANCE_WHOLE, pDebugMode->debug_dyst_whole_balance, FALSE);
	}
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_WHOLE))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_WHOLE);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_LOCAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_LOCAL);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_COLOR))->SetCheck(pDebugMode->debug_mode_option == DEBUG_DYST_BALANCE_COLOR);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_FREQ_DETECT))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_FREQ_DETECT);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_POINT_CIRCULAR))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_POINT_CIRCULAR);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_DC_VARIATION))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_DC_VARIATION);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_NETRED_COLOR_LESS))->SetCheck(pDebugMode->debug_mode_option == DEBUG_NETRED_COLOR_LESS);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_FORMAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_FORMAL);

	//NTSC & AV NTSC443 & AV PAL60 gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC && colSys != COLOR_SYS_NTSC443 && colSys != COLOR_SYS_PAL60) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_M_AV_IN && curTiming != NTSC_443_AV_IN && curTiming != PAL_60_AV_IN && curTiming != NTSC_M_TV_IN && curTiming != NTSC_M_SV_IN) ? TRUE : FALSE;

	bShow = bOpenHideItem ? bShow : FALSE;
	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_THRESHOLD)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_DY_THRESHOLD)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_DY_WEIGHTED)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_DY_WEIGHTED)->EnableWindow(bShow);
	//~NTSC & AV NTSC443 & AV PAL60 gray

	//PAL & AV NTSC443 & AV PAL60 gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC443 && colSys != COLOR_SYS_PAL && colSys != COLOR_SYS_PALM && colSys != COLOR_SYS_PALN && colSys != COLOR_SYS_PAL60) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_443_AV_IN && curTiming != PAL_IBGHD_AV_IN && curTiming != PAL_60_AV_IN && curTiming != PAL_IBGHD_TV_IN && curTiming != PAL_IBGHD_SV_IN
		&& curTiming != PAL_M_AV_IN && curTiming != PAL_M_TV_IN && curTiming != PAL_M_SV_IN && curTiming != PAL_N_AV_IN && curTiming != PAL_N_TV_IN && curTiming != PAL_N_SV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_LOCAL)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_LOCAL)->EnableWindow(bShow);
	//GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_COLOR)->EnableWindow(bOpenHideItem ? bShow : FALSE);
	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_COLOR)->EnableWindow(TRUE);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_COLOR)->EnableWindow(TRUE);
	//~PAL & AV NTSC443 & AV PAL60 gray

	//AV NTSC443 & AV PAL60 gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC443 && colSys != COLOR_SYS_PAL60) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_443_AV_IN && curTiming != PAL_60_AV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_WHOLE)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_WHOLE)->EnableWindow(bShow);

	GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_HORIZONTAL)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NON3D_COMB_FILTER_HORIZONTAL)->EnableWindow(bShow);

	GetDlgItem(IDC_RADIO_TEST_ENTER_FORMAL)->EnableWindow(bShow);
	GetDlgItem(IDC_RADIO_TEST_ENTER_ST)->EnableWindow(bShow);
	GetDlgItem(IDC_RADIO_TEST_ENTER_DY)->EnableWindow(bShow);

	bShow = bOpenHideItem ? bShow : FALSE;
	GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_FREQ_DETECT)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NET_REDUCE_FREQ_DETECT)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_POINT_CIRCULAR)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NET_REDUCE_POINT_CIRCULAR)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_DC_VARIATION)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NET_REDUCE_DC_VARIATION)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_NET_REDUCE_COLOR_LESS)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NET_REDUCE_COLOR_LESS)->EnableWindow(bShow);
	//~AV NTSC443 & AV PAL60 gray

	//PAL gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_PAL && colSys != COLOR_SYS_PALM && colSys != COLOR_SYS_PALN) ? TRUE : FALSE;
	else
		bShow = (curTiming != PAL_IBGHD_AV_IN && curTiming != PAL_IBGHD_TV_IN && curTiming != PAL_IBGHD_SV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_NON3D_COMB_FILTER_VERTICAL)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_NON3D_COMB_FILTER_VERTICAL)->EnableWindow(bShow);
	//~PAL gray

	//NTSC gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_M_AV_IN && curTiming != NTSC_M_TV_IN && curTiming != NTSC_M_SV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_WHOLE)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_WHOLE)->EnableWindow(bShow);
	//~NTSC gray

	//Hide Item
	GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_BRIGHT)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_EDIT_NON3D_SIG_VERTICAL_BRIGHT)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_THICK)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_EDIT_NON3D_SIG_VERTICAL_COLOR_THICK)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_VERTICAL_COLOR_VAR)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_EDIT_NON3D_SIG_VERTICAL_COLOR_VAR)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_SCROLLBAR_NON3D_SIG_HORIZONTAL_DETAIL)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_EDIT_NON3D_SIG_HORIZONTAL_DETAIL)->EnableWindow(bOpenHideItem);

	GetDlgItem(IDC_RADIO_DEBUG_DYST_BALANCE_COLOR)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_RADIO_DEBUG_NETRED_FREQ_DETECT)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_RADIO_DEBUG_NETRED_POINT_CIRCULAR)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_RADIO_DEBUG_NETRED_DC_VARIATION)->EnableWindow(bOpenHideItem);
	GetDlgItem(IDC_RADIO_DEBUG_NETRED_COLOR_LESS)->EnableWindow(bOpenHideItem);
	//~Hide Item

	if(g_nChipID < CHIP_ID_8506)
	{
		bShow = TRUE;
	}
	else
	{
		bShow = FALSE;
	}
	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_LOCAL)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_LOCAL)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_DYST_BALANCE_COLOR)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_DYST_BALANCE_COLOR)->EnableWindow(bShow);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

void CVideoDecoderNewSub3Dlg::OpenHideItem()
{
	bOpenHideItem = TRUE;
	UpdateUI();
}

