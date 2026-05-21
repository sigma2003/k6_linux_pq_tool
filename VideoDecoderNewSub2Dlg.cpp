// VideoDecoderNewSub2Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderNewSub2Dlg.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVideoDecoderDlg *g_pVideoDecoder;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub2Dlg dialog


CVideoDecoderNewSub2Dlg::CVideoDecoderNewSub2Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderNewSub2Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderNewSub2Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nSetPtSel_VD2 = 0xff;
	m_bDropStart_VD2 = FALSE;
	m_bMovePt_VD2 = FALSE;
	m_nDropID_VD2 = 0;
}


void CVideoDecoderNewSub2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderNewSub2Dlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderNewSub2Dlg, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderNewSub2Dlg)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderNewSub2Dlg message handlers

void CVideoDecoderNewSub2Dlg::SetModifiedValue()
{
	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
		BYTE saveCase;

		if (m_nDropID_VD2 == IDC_MARGIN_LINEAR_BLACK_EDGE)
		{
			saveCase = pMarginLinear->black_edge_case == 5 ? 1 : 0;
			g_CFrmConnect->WriteRegByAddr(MARGIN_LINEAR_BLACK_EDGE_ADDR+m_nSetPtSel_VD2, g_CFrmConnect->ReadMaskByAddrInverse(MARGIN_LINEAR_BLACK_EDGE_ADDR+m_nSetPtSel_VD2, 0, 7)+pMarginLinear->black_edge_value[saveCase][m_nSetPtSel_VD2]);
		}
		else if (m_nDropID_VD2 == IDC_MARGIN_LINEAR_WHITE_EDGE)
		{
			saveCase = pMarginLinear->white_edge_case == 5 ? 1 : 0;
			g_CFrmConnect->WriteRegByAddr(MARGIN_LINEAR_WHITE_EDGE_ADDR+m_nSetPtSel_VD2, g_CFrmConnect->ReadMaskByAddrInverse(MARGIN_LINEAR_WHITE_EDGE_ADDR+m_nSetPtSel_VD2, 0, 7)+pMarginLinear->white_edge_value[saveCase][m_nSetPtSel_VD2]);
		}
	}
}

void CVideoDecoderNewSub2Dlg::SetMarginLinearValue(BYTE blackCase, BYTE whiteCase)
{
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;

	if (blackCase == 6)
	{
		if (pMarginLinear->black_edge_case != 5)
		{
			memcpy(pMarginLinear->black_edge_value[1], pMarginLinear->black_edge_value[0], sizeof(BYTE)*MARGIN_LINEAR_ITEM);
		}
		return;
	}
	if (whiteCase == 6)
	{
		if (pMarginLinear->white_edge_case != 5)
		{
			memcpy(pMarginLinear->white_edge_value[1], pMarginLinear->white_edge_value[0], sizeof(BYTE)*MARGIN_LINEAR_ITEM);
		}
		return;
	}
	if (blackCase < MARGIN_LINEAR_CASE)
	{
		UpdateValue(IDC_MARGIN_LINEAR_BLACK_EDGE, blackCase);
		UpdateUI();
	}
	else if (whiteCase < MARGIN_LINEAR_CASE)
	{
		UpdateValue(IDC_MARGIN_LINEAR_WHITE_EDGE, whiteCase);
		UpdateUI();
	}
}

BOOL CVideoDecoderNewSub2Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE blackCase = 0xff, whiteCase = 0xff, debugOpt = 0xff;

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE0)
		{
			blackCase = 0;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE1)
		{
			blackCase = 1;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE2)
		{
			blackCase = 2;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE3)
		{
			blackCase = 3;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE4)
		{
			blackCase = 4;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_BLACK_CASE5)
		{
			blackCase = 5;
		}
		else if (nCtrlID == IDC_BUTTON_MARGIN_LINEAR_BLACK_COPY)
		{
			blackCase = 6;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE0)
		{
			whiteCase = 0;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE1)
		{
			whiteCase = 1;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE2)
		{
			whiteCase = 2;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE3)
		{
			whiteCase = 3;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE4)
		{
			whiteCase = 4;
		}
		else if (nCtrlID == IDC_RADIO_MARGIN_LINEAR_WHITE_CASE5)
		{
			whiteCase = 5;
		}
		else if (nCtrlID == IDC_BUTTON_MARGIN_LINEAR_WHITE_COPY)
		{
			whiteCase = 6;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_MISC_ENV_VARIATION)
		{
			debugOpt = DEBUG_MISC_ENV_VARIATION;
		}
		else if (nCtrlID == IDC_RADIO_DEBUG_FORMAL)
		{
			debugOpt = DEBUG_FORMAL;
		}
		if (blackCase != 0xff || whiteCase != 0xff)
		{
			SetMarginLinearValue(blackCase, whiteCase);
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

BOOL CVideoDecoderNewSub2Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		m_nSetPtSel_VD2 = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_DOWN || pMsg->wParam == VK_UP)
		{
			if (m_nSetPtSel_VD2 != 0xff)
			{
				MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
				int value = (pMsg->wParam == VK_DOWN) ? -1 : 1;

				if (pMarginLinear->black_edge_case == 5 && m_nDropID_VD2 == IDC_MARGIN_LINEAR_BLACK_EDGE)
				{
					pMarginLinear->black_edge_value[pMarginLinear->black_edge_case == 5 ? 1 : 0][m_nSetPtSel_VD2] += value;
					DrawMarginLinearCurve(m_nDropID_VD2);
					SetModifiedValue();
					return TRUE;
				}
				else if (pMarginLinear->white_edge_case == 5 && m_nDropID_VD2 == IDC_MARGIN_LINEAR_WHITE_EDGE)
				{
					pMarginLinear->white_edge_value[pMarginLinear->white_edge_case == 5 ? 1 : 0][m_nSetPtSel_VD2] += value;
					DrawMarginLinearCurve(m_nDropID_VD2);
					SetModifiedValue();
					return TRUE;
				}
			}
		}
		else if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderNewSub2Dlg::UpdateValue(int nIDC, BYTE value)
{
	int i;
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
	BYTE ringValue[MARGIN_LINEAR_CASE-1][MARGIN_LINEAR_ITEM] =
		{{0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80},
		{0x90,0x8e,0x8c,0x8a,0x88,0x86,0x84,0x82,0x80,0x7e,0x7c,0x7a,0x78,0x76,0x74,0x72,0x70},
		{0xa0,0x9c,0x98,0x94,0x90,0x8c,0x88,0x84,0x80,0x7c,0x78,0x74,0x70,0x6c,0x68,0x64,0x60},
		{0xb0,0xaa,0xa4,0x9e,0x98,0x92,0x8c,0x86,0x80,0x7a,0x74,0x6e,0x68,0x62,0x5c,0x56,0x50},
		{0xc0,0xb8,0xb0,0xa8,0xa0,0x98,0x90,0x88,0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40}};

	switch(nIDC)
	{
	case IDC_MARGIN_LINEAR_BLACK_EDGE:
		pMarginLinear->black_edge_case = value;	
		for(i=0; i<MARGIN_LINEAR_ITEM; i++)
		{
			pMarginLinear->black_edge_value[value == 5 ? 1 : 0][i] = ((value == 5) ? pMarginLinear->black_edge_value[1][i] : ringValue[value][i]);
		}
		break;
	case IDC_MARGIN_LINEAR_WHITE_EDGE:
		pMarginLinear->white_edge_case = value;
		for(i=0; i<MARGIN_LINEAR_ITEM; i++)
		{
			pMarginLinear->white_edge_value[value == 5 ? 1 : 0][i] = ((value == 5) ? pMarginLinear->white_edge_value[1][i] : ringValue[value][i]);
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

void CVideoDecoderNewSub2Dlg::SetValue(int nIDC, int nItem)
{
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
	int i;

	if (nIDC == IDC_MARGIN_LINEAR_BLACK_EDGE || nItem == ITEM_ALL)
	{
		for(i=0; i<MARGIN_LINEAR_ITEM; i++)
		{
			g_CFrmConnect->WriteRegByAddr(MARGIN_LINEAR_BLACK_EDGE_ADDR+i, g_CFrmConnect->ReadMaskByAddrInverse(MARGIN_LINEAR_BLACK_EDGE_ADDR+i, 0, 7)+pMarginLinear->black_edge_value[pMarginLinear->black_edge_case == 5 ? 1 : 0][i]);
		}
	}
	if (nIDC == IDC_MARGIN_LINEAR_WHITE_EDGE || nItem == ITEM_ALL)
	{
		for(i=0; i<MARGIN_LINEAR_ITEM; i++)
		{
			g_CFrmConnect->WriteRegByAddr(MARGIN_LINEAR_WHITE_EDGE_ADDR+i, g_CFrmConnect->ReadMaskByAddrInverse(MARGIN_LINEAR_WHITE_EDGE_ADDR+i, 0, 7)+pMarginLinear->white_edge_value[pMarginLinear->white_edge_case == 5 ? 1 : 0][i]);
		}
	}
}

void CVideoDecoderNewSub2Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
	case IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION:
		g_pVideoDecoder->m_dlgSub5.UpdateValue(nIDC, iPos);
		g_pVideoDecoder->UpdateAllUI();
		return;
	default:
		break;
	}

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CVideoDecoderNewSub2Dlg::HideControl() 
{
	if(g_tooltype==TYPE_BASIC)
	{
		GetDlgItem(IDC_STATIC_GROUP1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_DEBUG_MISC_ENV_VARIATION)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_EDIT_DEBUG_MISC_ENV_VARIATION)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_RADIO_DEBUG_FORMAL)->ShowWindow(SW_HIDE);
	}
}

BOOL CVideoDecoderNewSub2Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_MARGIN_LINEAR_BLACK_EDGE)->GetWindowRect(&m_rectMarginBlack);
	this->ScreenToClient(&m_rectMarginBlack);
	GetDlgItem(IDC_MARGIN_LINEAR_WHITE_EDGE)->GetWindowRect(&m_rectMarginWhite);
	this->ScreenToClient(&m_rectMarginWhite);

	//Draw background
	int i;
	CRect rect;
	CDC* pDC = GetDlgItem(IDC_MARGIN_LINEAR_BLACK_EDGE)->GetDC();

	GetDlgItem(IDC_MARGIN_LINEAR_BLACK_EDGE)->GetClientRect(&rect);

	m_MemDCBK_VD2.DeleteDC();
	m_MemDCBK_VD2.CreateCompatibleDC(pDC);
	m_MemBitmapBK_VD2.DeleteObject();
	m_MemBitmapBK_VD2.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_MemDCBK_VD2.SelectObject(&m_MemBitmapBK_VD2);

	//Create pen and brush
	CPen penGrayVirtual(PS_SOLID, 1, RGB(208, 208, 216));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushWhite(RGB(255, 255, 255));

	//Draw entire region
	CPen* pPenOld = m_MemDCBK_VD2.SelectObject(&penSys);
	CBrush* pBrushOld = m_MemDCBK_VD2.SelectObject(&brushWhite);

	m_MemDCBK_VD2.Rectangle(rect.left, rect.top, rect.right, rect.bottom);
	m_MemDCBK_VD2.SelectObject(pBrushOld);
	m_MemDCBK_VD2.SelectObject(pPenOld);

	// Draw Virtual Line
	m_MemDCBK_VD2.SetBkMode(TRANSPARENT);
	pPenOld = m_MemDCBK_VD2.SelectObject(&penGrayVirtual);
	for (i=1; i<MARGIN_LINEAR_ITEM; i++)
	{
		m_MemDCBK_VD2.MoveTo(rect.right*i/(MARGIN_LINEAR_ITEM-1), rect.top);
		m_MemDCBK_VD2.LineTo(rect.right*i/(MARGIN_LINEAR_ITEM-1), rect.bottom);
	}

	//for (i=1; i<0xff; i++)
	{
		m_MemDCBK_VD2.MoveTo(rect.left, rect.bottom*128/(0xff-1));
		m_MemDCBK_VD2.LineTo(rect.right, rect.bottom*128/(0xff-1));
	}
	m_MemDCBK_VD2.SelectObject(pPenOld);
	GetDlgItem(IDC_MARGIN_LINEAR_BLACK_EDGE)->ReleaseDC(pDC);
	//~Draw background

	//debug mode
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollRange(0, 16, TRUE);

	HideControl();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CVideoDecoderNewSub2Dlg::DrawMarginLinearCurve(int nID)
{
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
	int i;
	CPoint pt, ptDrop;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectPoint;
	CDC* pDC = GetDlgItem(nID)->GetDC();
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	BYTE valueCase = (nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? pMarginLinear->black_edge_case : pMarginLinear->white_edge_case;
	BYTE saveCase = (valueCase == 5) ? 1 : 0;

	GetDlgItem(nID)->GetClientRect(&rect);

	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penGreen(PS_SOLID, 1, RGB(0, 128, 0));
	CBrush brushGreen(RGB(0, 160, 0));
	CBrush brushRed(RGB(192, 0, 0));
	CPen* pPenOld;

	// Draw entire region
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCBK_VD2, 0, 0, SRCCOPY);
	//MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	//MemDC.SetTextColor(RGB(0,0,0));
	//MemDC.DrawText("\nMargin Linear Curve", rect ,DT_CENTER);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(MARGIN_LINEAR_ITEM-1);
	dptMax.y = (double)0xff;

	pPenOld = MemDC.SelectObject(&penGreen);
	for (i=0; i<MARGIN_LINEAR_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double)(nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? pMarginLinear->black_edge_value[saveCase][i] : pMarginLinear->white_edge_value[saveCase][i];
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		ptDrop = pt;

		if (m_nSetPtSel_VD2 == i && m_bMovePt_VD2)
		{
			//ptDrop.x = abs(m_ptDrop_VD2.x-((nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? m_rectMarginBlack.left : m_rectMarginWhite.left));
			ptDrop.y = abs(m_ptDrop_VD2.y-((nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? m_rectMarginBlack.top : m_rectMarginWhite.top));
			TransferValuePoint(&dptValue, dptMin, dptMax, &ptDrop, rect, POINT_TO_VALUE);
			if (nID == IDC_MARGIN_LINEAR_BLACK_EDGE)
				pMarginLinear->black_edge_value[saveCase][i] = dptValue.y;
			else
				pMarginLinear->white_edge_value[saveCase][i] = dptValue.y;
		}
		ptDrop.Offset(-10, -20);
		if (ptDrop.x < 0) ptDrop.x = 0; 
		else if (ptDrop.x+20 > rect.right) ptDrop.x = rect.right-20;
		if (ptDrop.y < 0) ptDrop.y = 0;
		else if (ptDrop.y+15 > rect.bottom) ptDrop.x = rect.bottom-15;

		TCHAR szText[64] = _T("");
		CMemDCEx magMemDC(GetDlgItem(nID), CONST_COLOR_Y, CRect(ptDrop, CSize(20, 15)));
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
		else if (i == MARGIN_LINEAR_ITEM-1)
			rectPoint = CRect(pt.x-3, pt.y+3, pt.x, pt.y-3);
		else
			rectPoint = CRect(pt.x-2, pt.y-3, pt.x+2, pt.y+3);

		MemDC.FillRect(&rectPoint, (m_nSetPtSel_VD2 == i) ? &brushRed : &brushGreen);
	}
	MemDC.SelectObject(pPenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemDC.DeleteDC();
	MemBitmap.DeleteObject();
	GetDlgItem(nID)->ReleaseDC(pDC);
}

void CVideoDecoderNewSub2Dlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	m_nSetPtSel_VD2 = 0xff;
	DrawMarginLinearCurve(IDC_MARGIN_LINEAR_BLACK_EDGE);
	DrawMarginLinearCurve(IDC_MARGIN_LINEAR_WHITE_EDGE);
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CVideoDecoderNewSub2Dlg::CheckIsPoint(int nID, CPoint point)
{
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect *pRectCheck = (nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? &m_rectMarginBlack : &m_rectMarginWhite;
	CRect rect;
	BYTE valueCase = (nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? pMarginLinear->black_edge_case : pMarginLinear->white_edge_case;
	BYTE saveCase = (valueCase == 5) ? 1 : 0;

	GetDlgItem(nID)->GetClientRect(&rect);

	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(MARGIN_LINEAR_ITEM-1);
	dptMax.y = (double)0xff;

	for (i=0; i<MARGIN_LINEAR_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double)(double)(nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? pMarginLinear->black_edge_value[saveCase][i] : pMarginLinear->white_edge_value[saveCase][i];

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		if (abs((pt.x+pRectCheck->left)-point.x) <= 5 && abs((pt.y+pRectCheck->top)-point.y) <= 5)
		{
			m_nSetPtSel_VD2 = i;
			m_nDropID_VD2 = nID;
			return TRUE;
		}
	}

	return FALSE;
}

void CVideoDecoderNewSub2Dlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if ((m_rectMarginBlack.PtInRect(point) && CheckIsPoint(IDC_MARGIN_LINEAR_BLACK_EDGE, point)) ||
		(m_rectMarginWhite.PtInRect(point) && CheckIsPoint(IDC_MARGIN_LINEAR_WHITE_EDGE, point)))
	{
		GetDlgItem(m_nDropID_VD2)->SetFocus();
		m_bDropStart_VD2 = TRUE;
		DrawMarginLinearCurve(m_nDropID_VD2);
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CVideoDecoderNewSub2Dlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if ((m_rectMarginBlack.PtInRect(point) || m_rectMarginWhite.PtInRect(point)) && m_bDropStart_VD2)
	{
		if (!m_bMovePt_VD2)
		{
			MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
			if ((pMarginLinear->black_edge_case == 5 && m_nDropID_VD2 == IDC_MARGIN_LINEAR_BLACK_EDGE) || (pMarginLinear->white_edge_case == 5 && m_nDropID_VD2 == IDC_MARGIN_LINEAR_WHITE_EDGE))
				m_bMovePt_VD2 = TRUE;
		}
		if (m_bMovePt_VD2)
		{
			m_ptDrop_VD2 = point;
			DrawMarginLinearCurve(m_nDropID_VD2);
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CVideoDecoderNewSub2Dlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bDropStart_VD2)
	{
		if (m_bMovePt_VD2)
		{
			SetModifiedValue();
			m_bMovePt_VD2 = FALSE;
		}
		m_bDropStart_VD2 = FALSE;
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CVideoDecoderNewSub2Dlg::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	MARGIN_LINEAR *pMarginLinear = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].marginLinear;
	DEBUG_MODE *pDebugMode = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].debugMode;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	DrawMarginLinearCurve(IDC_MARGIN_LINEAR_BLACK_EDGE);
	DrawMarginLinearCurve(IDC_MARGIN_LINEAR_WHITE_EDGE);

	//black edge
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE0))->SetCheck(pMarginLinear->black_edge_case == 0);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE1))->SetCheck(pMarginLinear->black_edge_case == 1);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE2))->SetCheck(pMarginLinear->black_edge_case == 2);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE3))->SetCheck(pMarginLinear->black_edge_case == 3);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE4))->SetCheck(pMarginLinear->black_edge_case == 4);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_BLACK_CASE5))->SetCheck(pMarginLinear->black_edge_case == 5);
	//white edge
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE0))->SetCheck(pMarginLinear->white_edge_case == 0);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE1))->SetCheck(pMarginLinear->white_edge_case == 1);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE2))->SetCheck(pMarginLinear->white_edge_case == 2);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE3))->SetCheck(pMarginLinear->white_edge_case == 3);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE4))->SetCheck(pMarginLinear->white_edge_case == 4);
	((CButton*)GetDlgItem(IDC_RADIO_MARGIN_LINEAR_WHITE_CASE5))->SetCheck(pMarginLinear->white_edge_case == 5);

	//debug mode
	GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);
	GetDlgItem(IDC_EDIT_DEBUG_MISC_ENV_VARIATION)->ShowWindow(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION ? SW_SHOW : SW_HIDE);
	if (pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION)
	{
		((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollPos(pDebugMode->debug_misc_env_variation, TRUE);
		SetDlgItemInt(IDC_EDIT_DEBUG_MISC_ENV_VARIATION, pDebugMode->debug_misc_env_variation, FALSE);
	}
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_MISC_ENV_VARIATION))->SetCheck(pDebugMode->debug_mode_option == DEBUG_MISC_ENV_VARIATION);
	((CButton*)GetDlgItem(IDC_RADIO_DEBUG_FORMAL))->SetCheck(pDebugMode->debug_mode_option == DEBUG_FORMAL);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}

