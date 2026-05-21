// VideoDecoderNewSub7Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub7Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub7Dlg dialog


CVideoDecoderNewSub7Dlg::CVideoDecoderNewSub7Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub7Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub7Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CVideoDecoderNewSub7Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub7Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub7Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub7Dlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub7Dlg message handlers
BOOL CVideoDecoderNewSub7Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BOOL bUpdateUI = TRUE;
	SECAM_ADJUST *pSECAMAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SECAMAdjust;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_LOW_ADD_DETAIL || nCtrlID == IDC_RADIO_HIGH_ADD_DETAIL)
		{
			g_pVideoDecoder->m_dlgSub1.UpdateValue(nCtrlID, 0);
		}
		else if (nCtrlID == IDC_RADIO_LOW_DELETE_RING || nCtrlID == IDC_RADIO_HIGH_DELETE_RING)
		{
			g_pVideoDecoder->m_dlgSub1.UpdateValue(nCtrlID, 0x03);
		}
		else if (nCtrlID == IDC_RADIO_SECAM_MID_COLBAR_ADD_DETAIL || nCtrlID == IDC_RADIO_SECAM_MID_NORMAL_ADD_DETAIL)
		{
			UpdateValue(nCtrlID, 0);
		}
		else if (nCtrlID == IDC_RADIO_SECAM_MID_COLBAR_DELETE_RING || nCtrlID == IDC_RADIO_SECAM_MID_NORMAL_DELETE_RING)
		{
			UpdateValue(nCtrlID, 0x03);
		}
		else if (nCtrlID == IDC_CHECK_SECAM_VIRTICAL_FILTER_EN)
		{
			UpdateValue(nCtrlID, ((CButton*)GetDlgItem(nCtrlID))->GetCheck());
		}
		else
		{
			bUpdateUI = FALSE;
		}
		if (bUpdateUI)
		{
			UpdateUI();
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub7Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub7Dlg::UpdateValue(int nIDC, BYTE value)
{
	SECAM_ADJUST *pSECAMAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SECAMAdjust;

	switch(nIDC)
	{
	case IDC_SCROLLBAR_SECAM_FILTER1:
		pSECAMAdj->filter1_value = (value<0x80) ? (0x7f-value) : value;
		break;
	case IDC_SCROLLBAR_SECAM_FILTER2:
		pSECAMAdj->filter2_value = (value<0x80) ? (0x7f-value) : value;
		break;
	case IDC_SCROLLBAR_SECAM_FILTER3:
		pSECAMAdj->filter3_value = (value<0x80) ? (0x7f-value) : value;
		break;
	case IDC_SCROLLBAR_SECAM_NET_DETAIL_VAR:
		pSECAMAdj->net_detail_var = value;
		break;
	case IDC_RADIO_SECAM_MID_COLBAR_ADD_DETAIL:
	case IDC_RADIO_SECAM_MID_COLBAR_DELETE_RING:
		pSECAMAdj->mid_colorbar_ring_reduce_value = value;
		break;
	case IDC_SCROLLBAR_MID_COLBAR_BLACK_RING_REDUCE:
		pSECAMAdj->mid_colorbar_black_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_MID_COLBAR_WHITE_RING_REDUCE:
		pSECAMAdj->mid_colorbar_white_ring_reduce = value;
		break;
	case IDC_RADIO_SECAM_MID_NORMAL_ADD_DETAIL:
	case IDC_RADIO_SECAM_MID_NORMAL_DELETE_RING:
		pSECAMAdj->mid_normal_ring_reduce_value = value;
		break;
	case IDC_SCROLLBAR_MID_NORMAL_BLACK_RING_REDUCE:
		pSECAMAdj->mid_normal_black_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_MID_NORMAL_WHITE_RING_REDUCE:
		pSECAMAdj->mid_normal_white_ring_reduce = value;
		break;
	case IDC_CHECK_SECAM_VIRTICAL_FILTER_EN:
		pSECAMAdj->bSECAM_Virtical_Filter_En = value;			
		break;
	case IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH:	
	case IDC_EDIT_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH:
		pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH = value;
		break;
	case IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH:	
	case IDC_EDIT_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH2:
		pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH = value;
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

void CVideoDecoderNewSub7Dlg::SetValue(int nIDC, int nItem)
{
	SECAM_ADJUST *pSECAMAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SECAMAdjust;

	if (nIDC == IDC_SCROLLBAR_SECAM_FILTER1 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_FILTER1_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_FILTER1_ADDR, 0, 7)+pSECAMAdj->filter1_value);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_FILTER2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_FILTER2_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_FILTER2_ADDR, 0, 7)+pSECAMAdj->filter2_value);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_FILTER3 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_FILTER3_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_FILTER3_ADDR, 0, 7)+pSECAMAdj->filter3_value);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_NET_DETAIL_VAR || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_NET_DETAIL_VAR_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_NET_DETAIL_VAR_ADDR, 4, 5)+(pSECAMAdj->net_detail_var<<4));
	}
	if (nIDC == IDC_RADIO_SECAM_MID_COLBAR_ADD_DETAIL || nIDC == IDC_RADIO_SECAM_MID_COLBAR_DELETE_RING || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_COLBAR_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_COLBAR_RING_REDUCE_ADDR, 0, 1)+pSECAMAdj->mid_colorbar_ring_reduce_value);
	}
	if (nIDC == IDC_SCROLLBAR_MID_COLBAR_BLACK_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_COLBAR_BLACK_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_COLBAR_BLACK_RING_REDUCE_ADDR, 0, 3)+pSECAMAdj->mid_colorbar_black_ring_reduce);
	}
	if (nIDC == IDC_SCROLLBAR_MID_COLBAR_WHITE_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_COLBAR_WHITE_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_COLBAR_WHITE_RING_REDUCE_ADDR, 4, 7)+(pSECAMAdj->mid_colorbar_white_ring_reduce<<4));
	}
	if (nIDC == IDC_RADIO_SECAM_MID_NORMAL_ADD_DETAIL || nIDC == IDC_RADIO_SECAM_MID_NORMAL_DELETE_RING || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_NORMAL_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_NORMAL_RING_REDUCE_ADDR, 6, 7)+(pSECAMAdj->mid_normal_ring_reduce_value<<6));
	}
	if (nIDC == IDC_SCROLLBAR_MID_NORMAL_BLACK_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_NORMAL_BLACK_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_NORMAL_BLACK_RING_REDUCE_ADDR, 0, 3)+pSECAMAdj->mid_normal_black_ring_reduce);
	}
	if (nIDC == IDC_SCROLLBAR_MID_NORMAL_WHITE_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(SECAM_MID_NORMAL_WHITE_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(SECAM_MID_NORMAL_WHITE_RING_REDUCE_ADDR, 4, 7)+(pSECAMAdj->mid_normal_white_ring_reduce<<4));
	}
	if (nIDC == IDC_CHECK_SECAM_VIRTICAL_FILTER_EN || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_SECAM_VIRTICAL_FILTER_ADDR, (g_CFrmConnect->ReadByteByAddr(MISC_SECAM_VIRTICAL_FILTER_ADDR)&0xfe)+pSECAMAdj->bSECAM_Virtical_Filter_En);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH || nIDC == IDC_EDIT_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_SECAM_VIRTICAL_FILTER_FIELD_DIFF_THADDR, pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH);
	}
	if (nIDC == IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH || nIDC == IDC_EDIT_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH2 || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(MISC_SECAM_VIRTICAL_FILTER_FRAME_DIFF_THADDR, pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH);
	}
}

void CVideoDecoderNewSub7Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE:
	case IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE:
	case IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE:
	case IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE:
		if (g_pVideoDecoder->m_dlgSub1.UpdateValue(nIDC, iPos))
		{
			UpdateUI();
		}
		break;
	case IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH:
	case IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH:	
			UpdateValue(nIDC, iPos);
			UpdateUI();
		break;	
	default:
		if (UpdateValue(nIDC, iPos))
		{
			UpdateUI();
		}
		break;
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CVideoDecoderNewSub7Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	SECAM_ADJUST *pSECAMAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SECAMAdjust;

	//ring reduce
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_COLBAR_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_COLBAR_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_NORMAL_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_NORMAL_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	//filter
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER1))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER2))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER3))->SetScrollRange(0, 255, TRUE);
	//net & detail
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_NET_DETAIL_VAR))->SetScrollRange(0, 3, TRUE);

	//SECAM Virtical Filter
	((CButton*)GetDlgItem(IDC_CHECK_SECAM_VIRTICAL_FILTER_EN))->SetCheck(pSECAMAdj->bSECAM_Virtical_Filter_En);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH))->SetScrollRange(0, 255, TRUE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub7Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
	SECAM_ADJUST *pSECAMAdj = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SECAMAdjust;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	//ring reduce
	((CButton*)GetDlgItem(IDC_RADIO_LOW_ADD_DETAIL))->SetCheck((pImageEnhance->low_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_LOW_DELETE_RING))->SetCheck((pImageEnhance->low_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE))->SetScrollPos(pImageEnhance->low_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_LOW_BLACK_RING_REDUCE, pImageEnhance->low_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE))->SetScrollPos(pImageEnhance->low_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_LOW_WHITE_RING_REDUCE, pImageEnhance->low_white_ring_reduce, FALSE);
	((CButton*)GetDlgItem(IDC_RADIO_HIGH_ADD_DETAIL))->SetCheck((pImageEnhance->high_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_HIGH_DELETE_RING))->SetCheck((pImageEnhance->high_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE))->SetScrollPos(pImageEnhance->high_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_HIGH_BLACK_RING_REDUCE, pImageEnhance->high_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE))->SetScrollPos(pImageEnhance->high_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_HIGH_WHITE_RING_REDUCE, pImageEnhance->high_white_ring_reduce, FALSE);

	//filter
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER1))->SetScrollPos((pSECAMAdj->filter1_value<0x80) ? (0x7f-pSECAMAdj->filter1_value) : pSECAMAdj->filter1_value, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_FILTER1, (pSECAMAdj->filter1_value<0x80) ? (0x7f-pSECAMAdj->filter1_value) : pSECAMAdj->filter1_value, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER2))->SetScrollPos((pSECAMAdj->filter2_value<0x80) ? (0x7f-pSECAMAdj->filter2_value) : pSECAMAdj->filter2_value, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_FILTER2, (pSECAMAdj->filter2_value<0x80) ? (0x7f-pSECAMAdj->filter2_value) : pSECAMAdj->filter2_value, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_FILTER3))->SetScrollPos((pSECAMAdj->filter3_value<0x80) ? (0x7f-pSECAMAdj->filter3_value) : pSECAMAdj->filter3_value, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_FILTER3, (pSECAMAdj->filter3_value<0x80) ? (0x7f-pSECAMAdj->filter3_value) : pSECAMAdj->filter3_value, FALSE);
	//net & detail
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_NET_DETAIL_VAR))->SetScrollPos(pSECAMAdj->net_detail_var, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_NET_DETAIL_VAR, pSECAMAdj->net_detail_var, FALSE);

	((CButton*)GetDlgItem(IDC_RADIO_SECAM_MID_COLBAR_ADD_DETAIL))->SetCheck((pSECAMAdj->mid_colorbar_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_SECAM_MID_COLBAR_DELETE_RING))->SetCheck((pSECAMAdj->mid_colorbar_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_COLBAR_BLACK_RING_REDUCE))->SetScrollPos(pSECAMAdj->mid_colorbar_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_COLBAR_BLACK_RING_REDUCE, pSECAMAdj->mid_colorbar_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_COLBAR_WHITE_RING_REDUCE))->SetScrollPos(pSECAMAdj->mid_colorbar_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_COLBAR_WHITE_RING_REDUCE, pSECAMAdj->mid_colorbar_white_ring_reduce, FALSE);
	((CButton*)GetDlgItem(IDC_RADIO_SECAM_MID_NORMAL_ADD_DETAIL))->SetCheck((pSECAMAdj->mid_normal_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_SECAM_MID_NORMAL_DELETE_RING))->SetCheck((pSECAMAdj->mid_normal_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_NORMAL_BLACK_RING_REDUCE))->SetScrollPos(pSECAMAdj->mid_normal_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_NORMAL_BLACK_RING_REDUCE, pSECAMAdj->mid_normal_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_NORMAL_WHITE_RING_REDUCE))->SetScrollPos(pSECAMAdj->mid_normal_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_NORMAL_WHITE_RING_REDUCE, pSECAMAdj->mid_normal_white_ring_reduce, FALSE);

	//SECAM Virtical Filter
	((CButton*)GetDlgItem(IDC_CHECK_SECAM_VIRTICAL_FILTER_EN))->SetCheck(pSECAMAdj->bSECAM_Virtical_Filter_En);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH))->SetScrollPos(pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_VIRTICAL_FILTER_FIELD_DIFF_TH, pSECAMAdj->bSECAM_Virtical_Filter_Field_Diff_TH, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH))->SetScrollPos(pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH, TRUE);
	SetDlgItemInt(IDC_EDIT_SECAM_VIRTICAL_FILTER_FRAME_DIFF_TH2, pSECAMAdj->bSECAM_Virtical_Filter_Frame_Diff_TH, FALSE);
	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

