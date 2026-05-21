// VideoDecoderNewSub1Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub1Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CFrmConnect* g_CFrmConnect;
extern CVideoDecoderDlg *g_pVideoDecoder;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub1Dlg dialog


CVideoDecoderNewSub1Dlg::CVideoDecoderNewSub1Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub1Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub1Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nSetPtSel_VD1 = 0xff;
	m_bDropStart_VD1 = FALSE;
	m_bMovePt_VD1 = FALSE;
}


void CVideoDecoderNewSub1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub1Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub1Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub1Dlg)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub1Dlg message handlers

void CVideoDecoderNewSub1Dlg::SetModifiedValue()
{
	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;

		g_CFrmConnect->WriteRegByAddr(IMAGE_RING_LINEAR_ADDR+m_nSetPtSel_VD1, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_RING_LINEAR_ADDR+m_nSetPtSel_VD1, 0, 7)+pImageEnhance->ring_linear_value[pImageEnhance->ring_linear_case == 5 ? 1 : 0][m_nSetPtSel_VD1]);
	}
}

void CVideoDecoderNewSub1Dlg::SetRingLinearValue(BYTE ringCase)
{
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;

	if (ringCase == 6)
	{
		if (pImageEnhance->ring_linear_case != 5)
		{
			memcpy(pImageEnhance->ring_linear_value[1], pImageEnhance->ring_linear_value[0], sizeof(BYTE)*RING_LINEAR_ITEM);
		}
		return;
	}
	if (ringCase < RING_LINEAR_CASE)
	{
		UpdateValue(IDC_RING_LINEAR_CURVE, ringCase);
		UpdateUI();
	}
}

BOOL CVideoDecoderNewSub1Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE ringCase = 0xff, debugOpt = 0xff;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE0)
		{
			ringCase = 0;
		}
		else if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE1)
		{
			ringCase = 1;
		}
		else if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE2)
		{
			ringCase = 2;
		}
		else if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE3)
		{
			ringCase = 3;
		}
		else if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE4)
		{
			ringCase = 4;
		}
		else if (nCtrlID == IDC_RADIO_RING_LINEAR_CASE5)
		{
			ringCase = 5;
		}
		else if (nCtrlID == IDC_BUTTON_RING_LINEAR_COPY)
		{
			ringCase = 6;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ1)
		{
			debugOpt = DEBUG_MISC_RING_LINEAR_ADJ;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_FORMAL)
		{
			debugOpt = DEBUG_FORMAL;
		}
		else if (nCtrlID == IDC_RADIO_LOW_ADD_DETAIL || nCtrlID == IDC_RADIO_MID_ADD_DETAIL || nCtrlID == IDC_RADIO_HIGH_ADD_DETAIL)
		{
			UpdateValue(nCtrlID, 0);
			UpdateUI();
		}
		else if (nCtrlID == IDC_RADIO_LOW_DELETE_RING || nCtrlID == IDC_RADIO_MID_DELETE_RING || nCtrlID == IDC_RADIO_HIGH_DELETE_RING)
		{
			UpdateValue(nCtrlID, 0x03);
			UpdateUI();
		}
		if (ringCase != 0xff)
		{
			SetRingLinearValue(ringCase);
		}
		else if (debugOpt != 0xff)
		{
			g_pVideoDecoder->SetDebugMode(debugOpt);
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CVideoDecoderNewSub1Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		m_nSetPtSel_VD1 = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_DOWN || pMsg->wParam == VK_UP)
		{
			if (m_nSetPtSel_VD1 != 0xff)
			{
				IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
				int value = (pMsg->wParam == VK_DOWN) ? -1 : 1;

				if (pImageEnhance->ring_linear_case == 5)
				{
					pImageEnhance->ring_linear_value[1][m_nSetPtSel_VD1] += value;
					DrawRingLinearCurve();
					SetModifiedValue();
					return TRUE;
				}
			}
		}
		else if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub1Dlg::UpdateValue(int nIDC, BYTE value)
{
	int i;
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
	BYTE ringValue[RING_LINEAR_CASE-1][RING_LINEAR_ITEM] =
		{{0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80},
		{0x80,0x7e,0x7c,0x7a,0x78,0x76,0x74,0x72,0x70,0x6e,0x6c,0x6a,0x68,0x66,0x64,0x62,0x60},
		{0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40},
		{0x80,0x7a,0x74,0x6e,0x68,0x62,0x5c,0x56,0x50,0x4a,0x44,0x3e,0x38,0x32,0x2c,0x26,0x20},
		{0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40,0x38,0x30,0x28,0x20,0x18,0x10,0x08,0x00}};

	switch(nIDC)
	{
	case IDC_RADIO_LOW_ADD_DETAIL:
	case IDC_RADIO_LOW_DELETE_RING:
		pImageEnhance->low_ring_reduce_value = value;
		break;
	case IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE:
		pImageEnhance->low_black_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE:
		pImageEnhance->low_white_ring_reduce = value;
		break;
	case IDC_RADIO_MID_ADD_DETAIL:
	case IDC_RADIO_MID_DELETE_RING:
		pImageEnhance->mid_ring_reduce_value = value;
		break;
	case IDC_SCROLLBAR_MID_BLACK_RING_REDUCE:
		pImageEnhance->mid_black_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_MID_WHITE_RING_REDUCE:
		pImageEnhance->mid_white_ring_reduce = value;
		break;
	case IDC_RADIO_HIGH_ADD_DETAIL:
	case IDC_RADIO_HIGH_DELETE_RING:
		pImageEnhance->high_ring_reduce_value = value;
		break;
	case IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE:
		pImageEnhance->high_black_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE:
		pImageEnhance->high_white_ring_reduce = value;
		break;
	case IDC_SCROLLBAR_BLACK_ST_ENHANCE:
		pImageEnhance->black_st_enhance = value;
		break;
	case IDC_SCROLLBAR_WHITE_ST_ENHANCE:
		pImageEnhance->white_st_enhance = value;
		break;
	case IDC_SCROLLBAR_BLACK_DY_ENHANCE:
		pImageEnhance->black_dy_enhance = value;
		break;	
	case IDC_SCROLLBAR_WHITE_DY_ENHANCE:
		pImageEnhance->white_dy_enhance = value;
		break;
	case IDC_RING_LINEAR_CURVE:
		pImageEnhance->ring_linear_case = value;
		for(i=0; i<RING_LINEAR_ITEM; i++)
		{
			pImageEnhance->ring_linear_value[value == 5 ? 1 : 0][i] = ((value == 5) ? pImageEnhance->ring_linear_value[1][i] : ringValue[value][i]);
		}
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

void CVideoDecoderNewSub1Dlg::SetValue(int nIDC, int nItem)
{
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;

	if (nIDC == IDC_RADIO_LOW_ADD_DETAIL || nIDC == IDC_RADIO_LOW_DELETE_RING || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_LOW_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_LOW_RING_REDUCE_ADDR, 0, 1)+pImageEnhance->low_ring_reduce_value);
	}
	if (nIDC == IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_LOW_BLACK_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_LOW_BLACK_RING_REDUCE_ADDR, 0, 3)+pImageEnhance->low_black_ring_reduce);
	}
	if (nIDC == IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_LOW_WHITE_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_LOW_WHITE_RING_REDUCE_ADDR, 4, 7)+(pImageEnhance->low_white_ring_reduce<<4));
	}
	if (nIDC == IDC_RADIO_MID_ADD_DETAIL || nIDC == IDC_RADIO_MID_DELETE_RING || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_MID_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_MID_RING_REDUCE_ADDR, 0, 1)+pImageEnhance->mid_ring_reduce_value);
	}
	if (nIDC == IDC_SCROLLBAR_MID_BLACK_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_MID_BLACK_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_MID_BLACK_RING_REDUCE_ADDR, 0, 3)+pImageEnhance->mid_black_ring_reduce);
	}
	if (nIDC == IDC_SCROLLBAR_MID_WHITE_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_MID_WHITE_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_MID_WHITE_RING_REDUCE_ADDR, 4, 7)+(pImageEnhance->mid_white_ring_reduce<<4));
	}
	if (nIDC == IDC_RADIO_HIGH_ADD_DETAIL || nIDC == IDC_RADIO_HIGH_DELETE_RING || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_HIGH_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_HIGH_RING_REDUCE_ADDR, 2, 3)+(pImageEnhance->high_ring_reduce_value<<2));
	}
	if (nIDC == IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_HIGH_BLACK_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_HIGH_BLACK_RING_REDUCE_ADDR, 0, 3)+pImageEnhance->high_black_ring_reduce);
	}
	if (nIDC == IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_HIGH_WHITE_RING_REDUCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_HIGH_WHITE_RING_REDUCE_ADDR, 4, 7)+(pImageEnhance->high_white_ring_reduce<<4));
	}
	if (nIDC == IDC_SCROLLBAR_BLACK_ST_ENHANCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_BLACK_ST_ENHANCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_BLACK_ST_ENHANCE_ADDR, 0, 3)+pImageEnhance->black_st_enhance);
	}
	if (nIDC == IDC_SCROLLBAR_WHITE_ST_ENHANCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_WHITE_ST_ENHANCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_WHITE_ST_ENHANCE_ADDR, 4, 7)+(pImageEnhance->white_st_enhance<<4));
	}
	if (nIDC == IDC_SCROLLBAR_BLACK_DY_ENHANCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_BLACK_DY_ENHANCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_BLACK_DY_ENHANCE_ADDR, 0, 3)+pImageEnhance->black_dy_enhance);
	}
	if (nIDC == IDC_SCROLLBAR_WHITE_DY_ENHANCE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteRegByAddr(IMAGE_WHITE_DY_ENHANCE_ADDR, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_WHITE_DY_ENHANCE_ADDR, 4, 7)+(pImageEnhance->white_dy_enhance<<4));
	}
	if (nIDC == IDC_RING_LINEAR_CURVE || nItem == ITEM_ALL)
	{
		for(int i=0; i<RING_LINEAR_ITEM; i++)
		{
			g_CFrmConnect->WriteRegByAddr(IMAGE_RING_LINEAR_ADDR+i, g_CFrmConnect->ReadMaskByAddrInverse(IMAGE_RING_LINEAR_ADDR+i, 0, 7)+pImageEnhance->ring_linear_value[pImageEnhance->ring_linear_case == 5 ? 1 : 0][i]);
		}
	}
}

void CVideoDecoderNewSub1Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		UpdateUI();
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CVideoDecoderNewSub1Dlg::HideControl()
{
	if(g_tooltype==TYPE_BASIC)
	{
		GetDlgItem(IDC_STATIC_GROUP1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_BLACK)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_WHITE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_COMMAND)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_WEAK)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_STRONG)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_BLACK_ST_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_WHITE_ST_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_BLACK_ST_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_WHITE_ST_ENHANCE)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_GROUP2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_BLACK1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_WHITE1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_COMMAND2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_WEAK1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_STRONG1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_BLACK_DY_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_WHITE_DY_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_BLACK_DY_ENHANCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_WHITE_DY_ENHANCE)->ShowWindow(SW_HIDE);	

		GetDlgItem(IDC_STATIC_GROUP3)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_DEBUG_FORMAL)->ShowWindow(SW_HIDE);

		GetDlgItem(IDC_STATIC_GROUP5)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT3)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT4)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT5)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT6)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT7)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT8)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT9)->ShowWindow(SW_HIDE);	
		GetDlgItem(IDC_STATIC_TEXT10)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT11)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT12)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT13)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT14)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT15)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_LOW_DELETE_RING)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_LOW_ADD_DETAIL)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_LOW_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);	
		GetDlgItem(IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_LOW_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_MID_DELETE_RING)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_MID_ADD_DETAIL)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_MID_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_MID_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_MID_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_MID_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);	
		GetDlgItem(IDC_RADIO_HIGH_DELETE_RING)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_HIGH_ADD_DETAIL)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_HIGH_BLACK_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_HIGH_WHITE_RING_REDUCE)->ShowWindow(SW_HIDE);
	}
}

BOOL CVideoDecoderNewSub1Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_RING_LINEAR_CURVE)->GetWindowRect(&m_rectRingLinear);
	this->ScreenToClient(&m_rectRingLinear);

	//Draw background
	int i;
	CRect rect;
	CDC* pDC = GetDlgItem(IDC_RING_LINEAR_CURVE)->GetDC();

	GetDlgItem(IDC_RING_LINEAR_CURVE)->GetClientRect(&rect);

	m_MemDCBK_VD1.DeleteDC();
	m_MemDCBK_VD1.CreateCompatibleDC(pDC);
	m_MemBitmapBK_VD1.DeleteObject();
	m_MemBitmapBK_VD1.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_MemDCBK_VD1.SelectObject(&m_MemBitmapBK_VD1);

	//Create pen and brush
	CPen penGrayVirtual(PS_SOLID, 1, RGB(208, 208, 216));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushWhite(RGB(255, 255, 255));

	//Draw entire region
	CPen* pPenOld = m_MemDCBK_VD1.SelectObject(&penSys);
	CBrush* pBrushOld = m_MemDCBK_VD1.SelectObject(&brushWhite);

	m_MemDCBK_VD1.Rectangle(rect.left, rect.top, rect.right, rect.bottom);
	m_MemDCBK_VD1.SelectObject(pBrushOld);
	m_MemDCBK_VD1.SelectObject(pPenOld);

	// Draw Virtual Line
	m_MemDCBK_VD1.SetBkMode(TRANSPARENT);
	pPenOld = m_MemDCBK_VD1.SelectObject(&penGrayVirtual);
	for (i=1; i<RING_LINEAR_ITEM; i++)
	{
		m_MemDCBK_VD1.MoveTo(rect.right*i/(RING_LINEAR_ITEM-1), rect.top);
		m_MemDCBK_VD1.LineTo(rect.right*i/(RING_LINEAR_ITEM-1), rect.bottom);
	}

	//for (i=1; i<0xff; i++)
	{
		m_MemDCBK_VD1.MoveTo(rect.left, rect.bottom*128/(0xff-1));
		m_MemDCBK_VD1.LineTo(rect.right, rect.bottom*128/(0xff-1));
	}
	m_MemDCBK_VD1.SelectObject(pPenOld);
	GetDlgItem(IDC_RING_LINEAR_CURVE)->ReleaseDC(pDC);
	//~Draw background

	//ring reduce
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE))->SetScrollRange(0, 8, TRUE);
	//static enhance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_ST_ENHANCE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WHITE_ST_ENHANCE))->SetScrollRange(0, 15, TRUE);
	//dynamic enhance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_DY_ENHANCE))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WHITE_DY_ENHANCE))->SetScrollRange(0, 15, TRUE);

	HideControl();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub1Dlg::DrawRingLinearCurve()
{
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
	int i;
	CPoint pt, ptDrop;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectPoint;
	CDC* pDC = GetDlgItem(IDC_RING_LINEAR_CURVE)->GetDC();
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	BYTE caseVal = pImageEnhance->ring_linear_case == 5 ? 1 : 0;

	GetDlgItem(IDC_RING_LINEAR_CURVE)->GetClientRect(&rect);

	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penGreen(PS_SOLID, 1, RGB(0, 128, 0));
	CBrush brushGreen(RGB(0, 160, 0));
	CBrush brushRed(RGB(192, 0, 0));
	CPen* pPenOld;

	// Draw entire region
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCBK_VD1, 0, 0, SRCCOPY);
	//MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	//MemDC.SetTextColor(RGB(0,0,0));
	//MemDC.DrawText("\nRing Linear Curve", rect ,DT_CENTER);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(RING_LINEAR_ITEM-1);
	dptMax.y = (double)0xff;

	pPenOld = MemDC.SelectObject(&penGreen);
	for (i=0; i<RING_LINEAR_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double)pImageEnhance->ring_linear_value[caseVal][i];
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		ptDrop = pt;

		if (m_nSetPtSel_VD1 == i && m_bMovePt_VD1)
		{
			//ptDrop.x = abs(m_ptDrop_VD1.x-m_rectRingLinear.left);
			ptDrop.y = abs(m_ptDrop_VD1.y-m_rectRingLinear.top);
			TransferValuePoint(&dptValue, dptMin, dptMax, &ptDrop, rect, POINT_TO_VALUE);
			pImageEnhance->ring_linear_value[caseVal][i] = dptValue.y;
		}
		ptDrop.Offset(-10, -20);
		if (ptDrop.x < 0) ptDrop.x = 0; 
		else if (ptDrop.x+20 > rect.right) ptDrop.x = rect.right-20;
		if (ptDrop.y < 0) ptDrop.y = 0;
		else if (ptDrop.y+15 > rect.bottom) ptDrop.x = rect.bottom-15;

		TCHAR szText[64] = _T("");
		CMemDCEx magMemDC(GetDlgItem(IDC_RING_LINEAR_CURVE), CONST_COLOR_Y, CRect(ptDrop, CSize(20, 15)));
		magMemDC.SetAutoBltBack(FALSE);
		magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		sprintf(szText, _T("%d"), (DWORD)dptValue.y);
		magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER|DT_VCENTER|DT_SINGLELINE, 0);

		BLENDFUNCTION blend;
		blend.BlendOp = AC_SRC_OVER;
		blend.BlendFlags = 0;
		blend.SourceConstantAlpha = 160;
		blend.AlphaFormat = 0;

		AlphaBlend(MemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),
			magMemDC.m_hDC,magMemDC.m_rect.left,magMemDC.m_rect.top,magMemDC.m_rect.Width(),magMemDC.m_rect.Height(),blend);

		if (i == 0)
			MemDC.MoveTo(pt);
		else
			MemDC.LineTo(pt);

		if (i == 0)
			rectPoint = CRect(pt.x, pt.y-3, pt.x+3, pt.y+3);
		else if (i == RING_LINEAR_ITEM-1)
			rectPoint = CRect(pt.x-3, pt.y+3, pt.x, pt.y-3);
		else
			rectPoint = CRect(pt.x-2, pt.y-3, pt.x+2, pt.y+3);

		MemDC.FillRect(&rectPoint, (m_nSetPtSel_VD1 == i) ? &brushRed : &brushGreen);
	}
	MemDC.SelectObject(pPenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemDC.DeleteDC();
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_RING_LINEAR_CURVE)->ReleaseDC(pDC);
}

void CVideoDecoderNewSub1Dlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	m_nSetPtSel_VD1 = 0xff;
	DrawRingLinearCurve();

	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CVideoDecoderNewSub1Dlg::CheckIsPoint(CPoint point)
{
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;

	GetDlgItem(IDC_RING_LINEAR_CURVE)->GetClientRect(&rect);

	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(RING_LINEAR_ITEM-1);
	dptMax.y = (double)0xff;

	for (i=0; i<RING_LINEAR_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double)pImageEnhance->ring_linear_value[pImageEnhance->ring_linear_case == 5 ? 1 : 0][i];

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		if (abs((pt.x+m_rectRingLinear.left)-point.x) <= 5 && abs((pt.y+m_rectRingLinear.top)-point.y) <= 5)
		{
			m_nSetPtSel_VD1 = i;
			return TRUE;
		}
	}

	return FALSE;
}

void CVideoDecoderNewSub1Dlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectRingLinear.PtInRect(point) && CheckIsPoint(point))
	{
		GetDlgItem(IDC_RING_LINEAR_CURVE)->SetFocus();
		m_bDropStart_VD1 = TRUE;
		DrawRingLinearCurve();
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CVideoDecoderNewSub1Dlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectRingLinear.PtInRect(point) && m_bDropStart_VD1)
	{
		if (!m_bMovePt_VD1)
		{
			IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].imageEnhance;
			if (pImageEnhance->ring_linear_case == 5)
				m_bMovePt_VD1 = TRUE;
		}
		if (m_bMovePt_VD1)
		{
			m_ptDrop_VD1 = point;
			DrawRingLinearCurve();
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CVideoDecoderNewSub1Dlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bDropStart_VD1)
	{
		if (m_bMovePt_VD1)
		{
			SetModifiedValue();
			m_bMovePt_VD1 = FALSE;
		}
		m_bDropStart_VD1 = FALSE;
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CVideoDecoderNewSub1Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	int curTiming = g_pVideoDecoder->m_nIDTiming;
	IMAGE_ENHANCE *pImageEnhance = &g_pVideoDecoder->m_svdBase.timing[curTiming].imageEnhance;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode;
	BYTE colSys = g_pVideoDecoder->m_svdBase.timing[curTiming].debugMode.debug_color_sys;
	BOOL bShow = FALSE;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	DrawRingLinearCurve();

	//ring reduce
	((CButton*)GetDlgItem(IDC_RADIO_LOW_ADD_DETAIL))->SetCheck((pImageEnhance->low_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_LOW_DELETE_RING))->SetCheck((pImageEnhance->low_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_BLACK_RING_REDUCE))->SetScrollPos(pImageEnhance->low_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_LOW_BLACK_RING_REDUCE, pImageEnhance->low_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_LOW_WHITE_RING_REDUCE))->SetScrollPos(pImageEnhance->low_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_LOW_WHITE_RING_REDUCE, pImageEnhance->low_white_ring_reduce, FALSE);

	((CButton*)GetDlgItem(IDC_RADIO_MID_ADD_DETAIL))->SetCheck((pImageEnhance->mid_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_MID_DELETE_RING))->SetCheck((pImageEnhance->mid_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_BLACK_RING_REDUCE))->SetScrollPos(pImageEnhance->mid_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_BLACK_RING_REDUCE, pImageEnhance->mid_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_MID_WHITE_RING_REDUCE))->SetScrollPos(pImageEnhance->mid_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_MID_WHITE_RING_REDUCE, pImageEnhance->mid_white_ring_reduce, FALSE);

	((CButton*)GetDlgItem(IDC_RADIO_HIGH_ADD_DETAIL))->SetCheck((pImageEnhance->high_ring_reduce_value == 0));
	((CButton*)GetDlgItem(IDC_RADIO_HIGH_DELETE_RING))->SetCheck((pImageEnhance->high_ring_reduce_value == 0x03));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_BLACK_RING_REDUCE))->SetScrollPos(pImageEnhance->high_black_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_HIGH_BLACK_RING_REDUCE, pImageEnhance->high_black_ring_reduce, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HIGH_WHITE_RING_REDUCE))->SetScrollPos(pImageEnhance->high_white_ring_reduce, TRUE);
	SetDlgItemInt(IDC_EDIT_HIGH_WHITE_RING_REDUCE, pImageEnhance->high_white_ring_reduce, FALSE);
	//static enhance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_ST_ENHANCE))->SetScrollPos(pImageEnhance->black_st_enhance, TRUE);
	SetDlgItemInt(IDC_EDIT_BLACK_ST_ENHANCE, pImageEnhance->black_st_enhance, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WHITE_ST_ENHANCE))->SetScrollPos(pImageEnhance->white_st_enhance, TRUE);
	SetDlgItemInt(IDC_EDIT_WHITE_ST_ENHANCE, pImageEnhance->white_st_enhance, FALSE);
	//dynamic enhance
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_BLACK_DY_ENHANCE))->SetScrollPos(pImageEnhance->black_dy_enhance, TRUE);
	SetDlgItemInt(IDC_EDIT_BLACK_DY_ENHANCE, pImageEnhance->black_dy_enhance, FALSE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_WHITE_DY_ENHANCE))->SetScrollPos(pImageEnhance->white_dy_enhance, TRUE);
	SetDlgItemInt(IDC_EDIT_WHITE_DY_ENHANCE, pImageEnhance->white_dy_enhance, FALSE);

	//ring linear
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE0))->SetCheck(pImageEnhance->ring_linear_case == 0);
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE1))->SetCheck(pImageEnhance->ring_linear_case == 1);
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE2))->SetCheck(pImageEnhance->ring_linear_case == 2);
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE3))->SetCheck(pImageEnhance->ring_linear_case == 3);
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE4))->SetCheck(pImageEnhance->ring_linear_case == 4);
	((CButton*)GetDlgItem(IDC_RADIO_RING_LINEAR_CASE5))->SetCheck(pImageEnhance->ring_linear_case == 5);
	//debug mode
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_RING_LINEAR_ADJ1))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_RING_LINEAR_ADJ);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_FORMAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_FORMAL);

	//AV NTSC443 & PAL 60 gray
	if (curTiming == END_TIME_IN+1)
		bShow = (colSys != COLOR_SYS_NTSC443 && colSys != COLOR_SYS_PAL60) ? TRUE : FALSE;
	else
		bShow = (curTiming != NTSC_443_AV_IN && curTiming != PAL_60_AV_IN) ? TRUE : FALSE;

	GetDlgItem(IDC_SCROLLBAR_BLACK_ST_ENHANCE)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_BLACK_ST_ENHANCE)->EnableWindow(bShow);
	GetDlgItem(IDC_SCROLLBAR_WHITE_ST_ENHANCE)->EnableWindow(bShow);
	GetDlgItem(IDC_EDIT_WHITE_ST_ENHANCE)->EnableWindow(bShow);
	//~AV NTSC443 & PAL 60 gray

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

