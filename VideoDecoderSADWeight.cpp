// VideoDecoderSADWeight.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VideoDecoderSADWeight.h"
#include "VideoDecoderDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
extern CVideoDecoderDlg *g_pVideoDecoder;
extern CFrmConnect* g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderSADWeight dialog


CVideoDecoderSADWeight::CVideoDecoderSADWeight(CWnd* pParent /*=NULL*/)
	: CDialog(CVideoDecoderSADWeight::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVideoDecoderSADWeight)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_nSetPtSelSAD = 0xff;
	m_bDropStartSAD = FALSE;
	m_bMovePtSAD = FALSE;
	m_ptDropSAD = 0;
}


void CVideoDecoderSADWeight::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVideoDecoderSADWeight)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVideoDecoderSADWeight, CDialog)
	//{{AFX_MSG_MAP(CVideoDecoderSADWeight)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVideoDecoderSADWeight message handlers

void CVideoDecoderSADWeight::SetValue(int nIDC, int nItem)
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	int i;

	for(i=0; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
	{
		g_CFrmConnect->WriteByteByAddr(SAD_WEIGHT_ADDR+i, pSADWeight->bSADWeightValue[pSADWeight->bSADWeightPlanCase== 4 ? 1 : 0][i]);
	}

	if (nIDC == IDC_CHECK_SAD_WEIGHT_ENABLE || nItem == ITEM_ALL)
	{
		g_CFrmConnect->WriteByteByAddr(SAD_WEIGHT_EN_ADDR, (g_CFrmConnect->ReadByteByAddr(SAD_WEIGHT_EN_ADDR)&0x7f)+(pSADWeight->bSADWeightEn<<7));
	}
	
	

}
BOOL CVideoDecoderSADWeight::UpdateValue(BYTE value)
{
	g_pVideoDecoder->InvalidateOriginalData();
	int i;
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	BYTE SuggestPlanValue[SAD_WEIGHT_VARIANCE_CASE-1][SAD_WEIGHT_VARIANCE_ITEM] =
		{{0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40},
		{0x60,0x5c,0x58,0x54,0x50,0x4c,0x48,0x44,0x40,0x3c,0x38,0x34,0x30,0x2c,0x28,0x24,0x20},
		{0x80,0x78,0x70,0x68,0x60,0x58,0x50,0x48,0x40,0x38,0x30,0x28,0x20,0x18,0x10,0x08,0x08},
		{0xc0,0xb0,0xa0,0x90,0x80,0x70,0x60,0x50,0x40,0x3a,0x35,0x2d,0x28,0x23,0x1e,0x19,0x14}};


		pSADWeight->bSADWeightPlanCase = value;	
		for(i=0; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
		{
			pSADWeight->bSADWeightValue[value == 4 ? 1 : 0][i] = ((value == 4) ? pSADWeight->bSADWeightValue[1][i] : SuggestPlanValue[value][i]);
		}


	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SetValue(0, 0);
	}

	return TRUE;
}


void CVideoDecoderSADWeight::SetSADWeightValue(BYTE bSADWeightCase)
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;

	if (bSADWeightCase == 5)
	{
		if (pSADWeight->bSADWeightPlanCase!= 4)
		{
			memcpy(pSADWeight->bSADWeightValue[1], pSADWeight->bSADWeightValue[0], sizeof(BYTE)*SAD_WEIGHT_VARIANCE_ITEM);
		}
		return;
	}
	
	if (bSADWeightCase < SAD_WEIGHT_VARIANCE_CASE)
	{
		UpdateValue(bSADWeightCase);
		UpdateUI();
	}
}


BOOL CVideoDecoderSADWeight::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	BYTE bSADWeightCase = 0xff;

	switch (wNotify)
	{
		case BN_CLICKED:
			if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE0 || nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE1 || nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE2 || nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE3
				 || nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE4 || nCtrlID == IDC_BUTTON_SAD_WEIGHT_COPY)
			{
				if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE0)
				{
					bSADWeightCase = 0;
				}
				if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE1)
				{
					bSADWeightCase = 1;
				}
				if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE2)
				{
					bSADWeightCase = 2;
				}
				if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE3)
				{
					bSADWeightCase = 3;
				}
				if (nCtrlID == IDC_RADIO_SAD_WEIGHT_CASE4)
				{
					bSADWeightCase = 4;
				}
				if (nCtrlID == IDC_BUTTON_SAD_WEIGHT_COPY)
				{
					bSADWeightCase = 5;
				}
				if (bSADWeightCase != 0xff)
				{
					SetSADWeightValue(bSADWeightCase);
				}
			}
			if(nCtrlID == IDC_CHECK_SAD_WEIGHT_ENABLE)
			{
				pSADWeight->bSADWeightEn = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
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

void CVideoDecoderSADWeight::SetModifiedValue()
{
	if (g_CFrmConnect->m_bTvConnect && g_pVideoDecoder->m_bSVDSync)
	{
		SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
		BYTE saveCase;

		saveCase = pSADWeight->bSADWeightPlanCase == 4 ? 1 : 0;
		g_CFrmConnect->WriteByteByAddr(SAD_WEIGHT_ADDR+m_nSetPtSelSAD, pSADWeight->bSADWeightValue[saveCase][m_nSetPtSelSAD]);
		
	}
}

BOOL CVideoDecoderSADWeight::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_LBUTTONDOWN && pMsg->wParam == MK_LBUTTON)
	{
		m_nSetPtSelSAD = 0xff;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_DOWN || pMsg->wParam == VK_UP)
		{
			if (m_nSetPtSelSAD != 0xff)
			{
				SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
				int value = (pMsg->wParam == VK_DOWN) ? -1 : 1;

				if (pSADWeight->bSADWeightPlanCase == 4)
				{
					pSADWeight->bSADWeightValue[pSADWeight->bSADWeightPlanCase == 4 ? 1 : 0][m_nSetPtSelSAD] += value;
					DrawSADWeightCurve(IDC_FRAME_SAD_WEIGHT);
					SetModifiedValue();
					return TRUE;
				}
			}
		}
		else if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CVideoDecoderSADWeight::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_FRAME_SAD_WEIGHT)->GetWindowRect(&m_rectSADWeight);
	this->ScreenToClient(&m_rectSADWeight);

	//Draw background
	int i;
	CRect rect;
	CDC* pDC = GetDlgItem(IDC_FRAME_SAD_WEIGHT)->GetDC();

	GetDlgItem(IDC_FRAME_SAD_WEIGHT)->GetClientRect(&rect);

	m_MemSADWeight.DeleteDC();
	m_MemSADWeight.CreateCompatibleDC(pDC);
	m_MemBitmapSADWeight.DeleteObject();
	m_MemBitmapSADWeight.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_MemSADWeight.SelectObject(&m_MemBitmapSADWeight);

	//Create pen and brush
	CPen penGrayVirtual(PS_SOLID, 1, RGB(208, 208, 216));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushWhite(RGB(255, 255, 255));

	//Draw entire region
	CPen* pPenOld = m_MemSADWeight.SelectObject(&penSys);
	CBrush* pBrushOld = m_MemSADWeight.SelectObject(&brushWhite);

	m_MemSADWeight.Rectangle(rect.left, rect.top, rect.right, rect.bottom);
	m_MemSADWeight.SelectObject(pBrushOld);
	m_MemSADWeight.SelectObject(pPenOld);

	// Draw Virtual Line
	m_MemSADWeight.SetBkMode(TRANSPARENT);
	pPenOld = m_MemSADWeight.SelectObject(&penGrayVirtual);
	for (i=1; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
	{
		m_MemSADWeight.MoveTo(rect.right*i/(SAD_WEIGHT_VARIANCE_ITEM-1), rect.top);
		m_MemSADWeight.LineTo(rect.right*i/(SAD_WEIGHT_VARIANCE_ITEM-1), rect.bottom);
	}

	//for (i=1; i<0xff; i++)
	{
		m_MemSADWeight.MoveTo(rect.left, rect.bottom*192/(0xff-1));
		m_MemSADWeight.LineTo(rect.right, rect.bottom*192/(0xff-1));
	}
	m_MemSADWeight.SelectObject(pPenOld);
	GetDlgItem(IDC_FRAME_SAD_WEIGHT)->ReleaseDC(pDC);
	//~Draw background

	//debug mode
	//((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_DEBUG_MISC_ENV_VARIATION))->SetScrollRange(0, 16, TRUE);

	//HideControl();
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


void CVideoDecoderSADWeight::DrawSADWeightCurve(int nID)
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	int i;
	CPoint pt, ptDrop;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectPoint;
	CDC* pDC = GetDlgItem(nID)->GetDC();
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	BYTE valueCase = pSADWeight->bSADWeightPlanCase;
	BYTE saveCase = (valueCase == 4) ? 1 : 0;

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
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemSADWeight, 0, 0, SRCCOPY);
	//MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	//MemDC.SetTextColor(RGB(0,0,0));
	//MemDC.DrawText("\nMargin Linear Curve", rect ,DT_CENTER);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(SAD_WEIGHT_VARIANCE_ITEM-1);
	dptMax.y = (double)0xff;

	pPenOld = MemDC.SelectObject(&penGreen);
	for (i=0; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double) pSADWeight->bSADWeightValue[saveCase][i];
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		ptDrop = pt;

		if (m_nSetPtSelSAD == i && m_bMovePtSAD)
		{
			//ptDrop.x = abs(m_ptDrop_VD2.x-((nID == IDC_MARGIN_LINEAR_BLACK_EDGE) ? m_rectMarginBlack.left : m_rectMarginWhite.left));
			ptDrop.y = abs(m_ptDropSAD.y - m_rectSADWeight.top);
			TransferValuePoint(&dptValue, dptMin, dptMax, &ptDrop, rect, POINT_TO_VALUE);
			pSADWeight->bSADWeightValue[saveCase][i] = dptValue.y;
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
		else if (i == SAD_WEIGHT_VARIANCE_ITEM-1)
			rectPoint = CRect(pt.x-3, pt.y+3, pt.x, pt.y-3);
		else
			rectPoint = CRect(pt.x-2, pt.y-3, pt.x+2, pt.y+3);

		MemDC.FillRect(&rectPoint, (m_nSetPtSelSAD == i) ? &brushRed : &brushGreen);
	}
	MemDC.SelectObject(pPenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemDC.DeleteDC();
	MemBitmap.DeleteObject();
	GetDlgItem(nID)->ReleaseDC(pDC);
}


void CVideoDecoderSADWeight::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectSADWeight.PtInRect(point) && CheckIsPoint(IDC_FRAME_SAD_WEIGHT, point))
	{
		GetDlgItem(IDC_FRAME_SAD_WEIGHT)->SetFocus();
		m_bDropStartSAD = TRUE;
		DrawSADWeightCurve(IDC_FRAME_SAD_WEIGHT);
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CVideoDecoderSADWeight::OnLButtonUp(UINT nFlags, CPoint point) 
{	
	if (m_bDropStartSAD)
	{
		if (m_bMovePtSAD)
		{
			SetModifiedValue();
			m_bMovePtSAD = FALSE;
		}
		m_bDropStartSAD = FALSE;
	}
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CVideoDecoderSADWeight::OnMouseMove(UINT nFlags, CPoint point) 
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	
	if (m_rectSADWeight.PtInRect(point)  && m_bDropStartSAD)
	{
		if (!m_bMovePtSAD)
		{
			if (pSADWeight->bSADWeightPlanCase == 4)
				m_bMovePtSAD = TRUE;
		}
		if (m_bDropStartSAD)
		{
			m_ptDropSAD = point;
			DrawSADWeightCurve(IDC_FRAME_SAD_WEIGHT);
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CVideoDecoderSADWeight::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	DrawSADWeightCurve(IDC_FRAME_SAD_WEIGHT);
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CVideoDecoderSADWeight::CheckIsPoint(int nID, CPoint point)
{
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect *pRectCheck = &m_rectSADWeight;
	CRect rect;
	BYTE valueCase = pSADWeight->bSADWeightPlanCase;
	BYTE saveCase = (valueCase == 4) ? 1 : 0;
	GetDlgItem(nID)->GetClientRect(&rect);

	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = (double)(SAD_WEIGHT_VARIANCE_ITEM-1);
	dptMax.y = (double)0xff;

	for (i=0; i<SAD_WEIGHT_VARIANCE_ITEM; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = (double)(double)pSADWeight->bSADWeightValue[saveCase][i];

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		if (abs((pt.x+pRectCheck->left)-point.x) <= 5 && abs((pt.y+pRectCheck->top)-point.y) <= 5)
		{
			m_nSetPtSelSAD = i;
			m_bDropStartSAD = nID;
			return TRUE;
		}
	}

	return FALSE;
}


void CVideoDecoderSADWeight::UpdateUI()
{
	BOOL bSyncTemp = g_pVideoDecoder->m_bSVDSync;
	SAD_WEIGHT_PLAN *pSADWeight = &g_pVideoDecoder->m_svdBase.timing[g_pVideoDecoder->m_nIDTiming].SADWeightPlan;

	g_pVideoDecoder->m_bSVDSync = FALSE;

	((CButton*)GetDlgItem(IDC_CHECK_SAD_WEIGHT_ENABLE))->SetCheck((pSADWeight->bSADWeightEn));
	DrawSADWeightCurve(IDC_FRAME_SAD_WEIGHT);
	//black edge
	((CButton*)GetDlgItem(IDC_RADIO_SAD_WEIGHT_CASE0))->SetCheck(pSADWeight->bSADWeightPlanCase== 0);
	((CButton*)GetDlgItem(IDC_RADIO_SAD_WEIGHT_CASE1))->SetCheck(pSADWeight->bSADWeightPlanCase == 1);
	((CButton*)GetDlgItem(IDC_RADIO_SAD_WEIGHT_CASE2))->SetCheck(pSADWeight->bSADWeightPlanCase == 2);
	((CButton*)GetDlgItem(IDC_RADIO_SAD_WEIGHT_CASE3))->SetCheck(pSADWeight->bSADWeightPlanCase == 3);
	((CButton*)GetDlgItem(IDC_RADIO_SAD_WEIGHT_CASE4))->SetCheck(pSADWeight->bSADWeightPlanCase == 4);

	g_pVideoDecoder->m_bSVDSync = bSyncTemp;
}


