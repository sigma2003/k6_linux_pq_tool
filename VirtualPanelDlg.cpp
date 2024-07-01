/*
*SPDX-FileContributor:  CVirtualPanelDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "VirtualPanelDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CVirtualPanelDlg *g_pVirtualPanelDlg = NULL;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CVirtualPanelDlg dialog


CVirtualPanelDlg::CVirtualPanelDlg(CWnd* pParent /*=NULL*/)
: CDialog(CVirtualPanelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CVirtualPanelDlg)
	m_nPnlHSize = 7680;
	m_nPnlVSize = 4320;
	m_nDrawDirect = DRAW_DIRECT_H;
	m_nSlrType = SLR_TYPE_POST;
	m_nStartH = 0;
	m_nStartV = 0;
	m_nEndH = 0;
	m_nEndV = 0;
	//}}AFX_DATA_INIT

	m_bCanChangePer = TRUE;
	m_bIsGetting = FALSE;
	m_nAdiHS = m_nAdiVS = 0;
	m_bMouseDown = FALSE;
	m_bAutoUnFreeze = FALSE;
	m_dptStart.x = m_dptEnd.x = 0;
	m_dptStart.y = m_dptEnd.y = 0;
	m_colorMark = RGB(255,0,0);
	m_nCallType = VP_NONE;
	m_callbackGetData = NULL;
	m_nDrawStyle = DRAW_STYLE_RECT;
	m_pCallBackParentWnd = NULL;
}

void CVirtualPanelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CVirtualPanelDlg)
	DDX_Text(pDX, IDC_EDIT_P_H, m_nPnlHSize);
	DDV_MinMaxUInt(pDX, m_nPnlHSize, 0, 7680);
	DDX_Text(pDX, IDC_EDIT_P_V, m_nPnlVSize);
	DDV_MinMaxUInt(pDX, m_nPnlVSize, 0, 4320);
	DDX_Radio(pDX, IDC_RADIO_DRAW_H, m_nDrawDirect);
	DDX_Radio(pDX, IDC_RADIO_SLR_PRE, m_nSlrType);
	DDX_Text(pDX, IDC_EDIT_S_H, m_nStartH);
	DDX_Text(pDX, IDC_EDIT_S_V, m_nStartV);
	DDX_Text(pDX, IDC_EDIT_E_H, m_nEndH);
	DDX_Text(pDX, IDC_EDIT_E_V, m_nEndV);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CVirtualPanelDlg, CDialog)
	//{{AFX_MSG_MAP(CVirtualPanelDlg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BTN_SET_WINDOW, OnSetWindow)
	ON_BN_CLICKED(IDC_BTN_CHANGE_MARK_COLOR, OnChangeMarkColor)
	ON_WM_CLOSE()
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CVirtualPanelDlg message handlers


BOOL CVirtualPanelDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	GetDlgItem(IDC_VIRTUAL_PANEL)->GetWindowRect(&m_rectVirtualPanel);
	this->ScreenToClient(&m_rectVirtualPanel);
	((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_MARK_COLOR))->SetBackgroundColor(FALSE, m_colorMark);	

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CVirtualPanelDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	InitWindow();
	DrawVirtualPanel();

	// Do not call CDialog::OnPaint() for painting messages
}

int CVirtualPanelDlg::DecideDrawStyle()
{
	switch(m_nCallType)
	{
	case VP_DPY_ANALYZE:
	case VP_ADI_ANALYZE:
	case VP_MMC_ANALYZE:
		return DRAW_STYLE_LINE;
	case VP_USER_CURVE:
	case VP_NOISE_LEVEL_AVG:
	case VP_NOISE_LEVEL_DATA:
	case VP_DEBUG_SCH_COLOR:
	case VP_DEBUG_SLR_WND:
		return DRAW_STYLE_RECT;
	case VP_COLOR_LUT:
		return DRAW_STYLE_POINT;
	}
	return DRAW_STYLE_RECT;
}

void CVirtualPanelDlg::AttachCallbackWnd(UINT nCallType, GETDATACALLBACK callbackGetData, CWnd *pParentWnd)
{
	m_pCallBackParentWnd = pParentWnd;
	m_nCallType = nCallType;
	m_callbackGetData = callbackGetData;
	m_nDrawStyle = DecideDrawStyle();
	//Invalidate(FALSE);
}

void CVirtualPanelDlg::CalcStartEnd()
{
	SetDlgItemInt(IDC_EDIT_S_H, m_nPnlHSize*m_dptStart.x/100);
	SetDlgItemInt(IDC_EDIT_E_H, m_nPnlHSize*m_dptEnd.x/100);

	SetDlgItemInt(IDC_EDIT_S_V, m_nPnlVSize*m_dptStart.y/100);
	SetDlgItemInt(IDC_EDIT_E_V, m_nPnlVSize*m_dptEnd.y/100);

	m_nStartH = m_nPnlHSize*m_dptStart.x/100;
	m_nEndH = m_nPnlHSize*m_dptEnd.x/100;
	m_nStartV = m_nPnlVSize*m_dptStart.y/100;
	m_nEndV = m_nPnlVSize*m_dptEnd.y/100;
}

BOOL CVirtualPanelDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	//	int nPanelH, nPanelV;

	switch (wNotify)
	{
	case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
		if (nCtrlID == 1)
			return TRUE;
		else if (nCtrlID == IDC_RADIO_DRAW_H)
		{
			m_nDrawDirect = DRAW_DIRECT_H;
		}
		else if (nCtrlID == IDC_RADIO_DRAW_V)
		{
			m_nDrawDirect = DRAW_DIRECT_V;
		}
		else if (nCtrlID == IDC_RADIO_SLR_PRE)
		{
			m_nSlrType = SLR_TYPE_PRE;
		}
		else if (nCtrlID == IDC_RADIO_SLR_POST)
		{
			m_nSlrType = SLR_TYPE_POST;
		}
		else if (nCtrlID == IDC_CHECK_AUTO_UNFREEZE)
		{
			m_bAutoUnFreeze = TRUE;
		}
		else if (nCtrlID == IDC_BTN_REGET)
		{
			if (g_CFrmConnect->m_bTvConnect)
			{
				GetVaildWindowSize();
				SetWindow(m_nCallType);
			}
		}
		break;

	case EN_CHANGE:
		if (nCtrlID == IDC_EDIT_S_H)
		{
			GetDlgItemText(IDC_EDIT_S_H, szText, 32);
			int nStartH = atoi(szText);
			if (m_bCanChangePer) m_dptStart.x = (double)atoi(szText)*100/m_nPnlHSize;
			GetDlgItemText(IDC_EDIT_E_H, szText, 32);
			int nEndH = atoi(szText);
			if (DRAW_STYLE_LINE == m_nDrawStyle && DRAW_DIRECT_H != m_nDrawDirect)
			{
				if (nStartH != nEndH) SetDlgItemInt(IDC_EDIT_E_H, nStartH);
				nEndH = nStartH;
			}
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H_TUNE))->SetScrollRange(0, m_nPnlHSize-abs(nEndH-nStartH), TRUE);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H_TUNE))->SetScrollPos(min(nEndH,nStartH));

			if (!m_bMouseDown) DrawVirtualPanel();
		}
		else if (nCtrlID == IDC_EDIT_S_V)
		{
			GetDlgItemText(IDC_EDIT_S_V, szText, 32);
			int nStartV = atoi(szText);
			if (m_bCanChangePer) m_dptStart.y = (double)nStartV*100/m_nPnlVSize;
			GetDlgItemText(IDC_EDIT_E_V, szText, 32);
			int nEndV = atoi(szText);
			if (DRAW_STYLE_LINE == m_nDrawStyle && DRAW_DIRECT_V != m_nDrawDirect)
			{
				if (nStartV != nEndV) SetDlgItemInt(IDC_EDIT_E_V, nStartV);
				nEndV = nStartV;
			}
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_V_TUNE))->SetScrollRange(0, m_nPnlVSize-abs(nEndV-nStartV), TRUE);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_V_TUNE))->SetScrollPos(min(nEndV,nStartV));

			if (!m_bMouseDown)DrawVirtualPanel();
		}
		else if (nCtrlID == IDC_EDIT_E_H)
		{
			GetDlgItemText(IDC_EDIT_E_H, szText, 32);
			int nEndH = atoi(szText);
			if (m_bCanChangePer) m_dptEnd.x = (double)atoi(szText)*100/m_nPnlHSize;
			GetDlgItemText(IDC_EDIT_S_H, szText, 32);
			int nStartH = atoi(szText);
			if (DRAW_STYLE_LINE == m_nDrawStyle && DRAW_DIRECT_H != m_nDrawDirect)
			{
				if (nEndH != nStartH) SetDlgItemInt(IDC_EDIT_S_H, nEndH);
				nStartH = nEndH;
			}
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H_TUNE))->SetScrollRange(0, m_nPnlHSize-abs(nEndH-nStartH), TRUE);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_H_TUNE))->SetScrollPos(min(nEndH,nStartH));

			if (!m_bMouseDown) DrawVirtualPanel();
		}
		else if (nCtrlID == IDC_EDIT_E_V)
		{
			GetDlgItemText(IDC_EDIT_E_V, szText, 32);
			int nEndV = atoi(szText);
			if (m_bCanChangePer) m_dptEnd.y = (double)nEndV*100/m_nPnlVSize;
			GetDlgItemText(IDC_EDIT_S_V, szText, 32);
			int nStartV = atoi(szText);
			if (DRAW_STYLE_LINE == m_nDrawStyle && DRAW_DIRECT_V != m_nDrawDirect)
			{
				if (nEndV != atoi(szText)) SetDlgItemInt(IDC_EDIT_S_V, nEndV);
				nStartV = nEndV;
			}
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_V_TUNE))->SetScrollRange(0, m_nPnlVSize-abs(nEndV-nStartV), TRUE);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_V_TUNE))->SetScrollPos(min(nEndV,nStartV));

			if (!m_bMouseDown) DrawVirtualPanel();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CVirtualPanelDlg::SetDlgItemIntegerValue(int ItemID,int SetValue)
{
	char szText[32];
	GetDlgItemText(ItemID, szText, 32);
	if(atoi(szText) != SetValue)
		SetDlgItemInt(ItemID, SetValue);
}

BOOL CVirtualPanelDlg::PreTranslateMessage(MSG* pMsg) 
{
	char szText[32];
	if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_S_H)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_S_V)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_E_H)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_E_V)->Detach()))
	{
		if (pMsg->wParam == VK_RETURN)
			SetWindow(m_nCallType);


		if(m_nCallType==VP_COLOR_LUT)
		{
			if(pMsg->hwnd==GetDlgItem(IDC_EDIT_S_H)->Detach())
			{
				GetDlgItemText(IDC_EDIT_S_H, szText, 32);				
				SetDlgItemIntegerValue(IDC_EDIT_E_H,atoi(szText));
			}
			else if(pMsg->hwnd==GetDlgItem(IDC_EDIT_E_H)->Detach())
			{
				GetDlgItemText(IDC_EDIT_E_H, szText, 32);				
				SetDlgItemIntegerValue(IDC_EDIT_S_H,atoi(szText));
			}
			else if(pMsg->hwnd == GetDlgItem(IDC_EDIT_S_V)->Detach())
			{
				GetDlgItemText(IDC_EDIT_S_V, szText, 32);
				SetDlgItemIntegerValue(IDC_EDIT_E_V,atoi(szText));
			}
			else if(pMsg->hwnd == GetDlgItem(IDC_EDIT_E_V)->Detach())
			{
				GetDlgItemText(IDC_EDIT_E_V, szText, 32);
				SetDlgItemIntegerValue(IDC_EDIT_S_V,atoi(szText));
			}
		}
	}

	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
		return CDialog::PreTranslateMessage(pMsg);
}

void CVirtualPanelDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	dptMin.x = 0;
	dptMin.y = 100;
	dptMax.x = 100;
	dptMax.y = 0;

	TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectVirtualPanel, POINT_TO_VALUE);

	if (m_rectVirtualPanel.PtInRect(point))
	{
		m_dptStart.x = dpoint.x;
		m_dptStart.y = dpoint.y;

		m_bMouseDown = TRUE;

		CalcStartEnd();

		if (g_CFrmConnect->m_bTvConnect) g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff));
	}

	CDialog::OnLButtonDown(nFlags, point);
}

void CVirtualPanelDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	dptMin.x = 0;
	dptMin.y = 100;
	dptMax.x = 100;
	dptMax.y = 0;

	TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectVirtualPanel, POINT_TO_VALUE);

	if (m_bMouseDown && m_rectVirtualPanel.PtInRect(point))
	{
		switch(m_nDrawStyle)
		{
		case DRAW_STYLE_RECT:
			m_dptEnd.x = dpoint.x;
			m_dptEnd.y = dpoint.y;
			break;
		case DRAW_STYLE_LINE:
			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				m_dptEnd.x = dpoint.x;
				m_dptEnd.y = m_dptStart.y;
			}
			else
			{
				m_dptEnd.x = m_dptStart.x;
				m_dptEnd.y = dpoint.y;
			}
			break;
		case DRAW_STYLE_POINT:
			m_dptEnd.x = m_dptStart.x;
			m_dptEnd.y = m_dptStart.y;
			break;
		}

		m_bMouseDown = FALSE;

		CalcStartEnd();

		DrawVirtualPanel();
		SetWindow(m_nCallType);
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CVirtualPanelDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	dptMin.x = 0;
	dptMin.y = 100;
	dptMax.x = 100;
	dptMax.y = 0;

	TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectVirtualPanel, POINT_TO_VALUE);

	if (m_bMouseDown && m_rectVirtualPanel.PtInRect(point))
	{
		switch(m_nDrawStyle)
		{
		case DRAW_STYLE_RECT:
			m_dptEnd.x = dpoint.x;
			m_dptEnd.y = dpoint.y;
			break;
		case DRAW_STYLE_LINE:
			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				m_dptEnd.x = dpoint.x;
				m_dptEnd.y = m_dptStart.y;
			}
			else
			{
				m_dptEnd.x = m_dptStart.x;
				m_dptEnd.y = dpoint.y;
			}
			break;
		case DRAW_STYLE_POINT:
			m_dptEnd.x = m_dptStart.x;
			m_dptEnd.y = m_dptStart.y;
			break;
		}

		CalcStartEnd();
		DrawVirtualPanel();
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CVirtualPanelDlg::SetDpyPercent(UINT nBarIndex, UINT nBarMask, UINT nPercent)
{
	m_nProgressPercent = nPercent;
	m_nDpyBarIndex = nBarIndex;
	m_nDpyBarMask = nBarMask;
	DrawVirtualPanel();
}

void CVirtualPanelDlg::SetAdiMMCPercent(UINT nCurLoop, UINT nLoopNum, UINT nPercent)
{
	m_nProgressPercent = nPercent;
	m_nAdiMMCCurLoop = nCurLoop;
	m_nAdiMMCLoopNum = nLoopNum;
	DrawVirtualPanel();
}

void CVirtualPanelDlg::SetPercent(UINT nPercent)
{
	m_nProgressPercent = nPercent;
	DrawVirtualPanel();
}

void CVirtualPanelDlg::DrawVirtualPanel()
{
	CPoint pt, ptStart, ptEnd;
	CRect rect, rectLogo;
	CMemDCEx MemDC(GetDlgItem(IDC_VIRTUAL_PANEL));

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0,0,0));
	CPen penMarkDash(PS_DASH, 1, m_colorMark);
	CPen penMark(PS_SOLID, 2, m_colorMark);

	CPen* ppenOld;
	CBrush* pbrushOld;

	rect = MemDC.m_rect;

	MemDC.SetCoord(0, 100, 100, 0);
	ptStart = MemDC.ValueToPoint(m_dptStart);
	ptEnd = MemDC.ValueToPoint(m_dptEnd);

	if (m_nCallType == VP_MMC_ANALYZE)
	{
		CString str;
		POINT nptS, nptE;
		CRect rectText;

		nptS.x = GetDlgItemInt(IDC_EDIT_S_H)+m_nAdiHS;
		nptS.y = GetDlgItemInt(IDC_EDIT_S_V)+m_nAdiVS;
		nptE.x = GetDlgItemInt(IDC_EDIT_E_H)+m_nAdiHS;
		nptE.y = GetDlgItemInt(IDC_EDIT_E_V)+m_nAdiVS;
		str.Format("(%d, %d)-(%d, %d) ", nptS.x, nptS.y, nptE.x, nptE.y);
		MemDC.DrawColorText(str,rect,DT_RIGHT|DT_BOTTOM|DT_SINGLELINE, RGB(160, 160, 160));
	}

	// Draw Percent
	if (m_bIsGetting)
	{
		if (m_nCallType == VP_DPY_ANALYZE)
		{
			COLORREF crStage[5] = {CONST_COLOR_C, CONST_COLOR_Y, CONST_COLOR_G, CONST_COLOR_M, CONST_COLOR_R};

			int i;
			CRect rcProgress, rectText;
			for (i = 0; i < 5; i++)
			{
				rcProgress.SetRect(rect.right/4, rect.bottom*(1+i*2)/11, rect.right*3/4, rect.bottom*(2+i*2)/11);
				MemDC.Draw3dRect(rcProgress, crStage[i]&CONST_COLOR_3D_MASK_TOP_LEFT, crStage[i]&CONST_COLOR_3D_MASK_BOTTOM_RIGHT);
				if (m_nDpyBarMask & (1 << i))
				{
					if (i == m_nDpyBarIndex)
						rcProgress.right = rcProgress.left+m_nProgressPercent*rcProgress.Width()/100;
					else if (i > m_nDpyBarIndex)
						rcProgress.right = rcProgress.left;
				}

				rectText.SetRect(rcProgress.right + 5, rcProgress.top, rect.right, rcProgress.bottom);
				rcProgress.DeflateRect(1, 1);
				MemDC.FillSolidRect(rcProgress, crStage[i]);
				if (m_nDpyBarMask & (1 << i))
				{
					if (i < m_nDpyBarIndex)
						MemDC.DrawColorText("P",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, crStage[i], &g_ftWingdings);
					else
						MemDC.DrawColorText("b",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, crStage[i], &g_ftWebdings);
				}
			}
		}
		else if (m_nCallType == VP_ADI_ANALYZE || m_nCallType == VP_MMC_ANALYZE)
		{
			int i = 2;
			char szText[32];
			CRect rcProgress, rectText;

			rcProgress.SetRect(rect.right/4, rect.bottom*(1+i*2)/11, rect.right*3/4, rect.bottom*(2+i*2)/11);
			MemDC.Draw3dRect(rcProgress, CONST_COLOR_W&CONST_COLOR_3D_MASK_TOP_LEFT, CONST_COLOR_W&CONST_COLOR_3D_MASK_BOTTOM_RIGHT);
			rectText.SetRect(rcProgress.left, rect.top, rcProgress.right, rcProgress.top);
			sprintf_s(szText, "%d/%d", m_nAdiMMCCurLoop, m_nAdiMMCLoopNum);
			MemDC.DrawText(szText,rectText,DT_CENTER | DT_BOTTOM | DT_SINGLELINE);
			rcProgress.right = rcProgress.left+m_nProgressPercent*rect.right/200;
			rectText.SetRect(rcProgress.right + 5, rcProgress.top, rect.right, rcProgress.bottom);
			rcProgress.DeflateRect(1, 1);
			MemDC.FillSolidRect(rcProgress, CONST_COLOR_W);
			if (m_nProgressPercent == 100)
				MemDC.DrawColorText("P",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W, &g_ftWingdings);
			else
				MemDC.DrawColorText("b",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W, &g_ftWebdings);
		}
		else if (m_nCallType == VP_NOISE_LEVEL_AVG || m_nCallType == VP_NOISE_LEVEL_DATA)
		{
			int i = 2;
			CRect rcProgress, rectText;

			rcProgress.SetRect(rect.right/4, rect.bottom*(1+i*2)/11, rect.right*3/4, rect.bottom*(2+i*2)/11);
			MemDC.Draw3dRect(rcProgress, CONST_COLOR_W&CONST_COLOR_3D_MASK_TOP_LEFT, CONST_COLOR_W&CONST_COLOR_3D_MASK_BOTTOM_RIGHT);
			rcProgress.right = rcProgress.left+m_nProgressPercent*rect.right/200;
			rectText.SetRect(rcProgress.right + 5, rcProgress.top, rect.right, rcProgress.bottom);
			rcProgress.DeflateRect(1, 1);
			MemDC.FillSolidRect(rcProgress, CONST_COLOR_W);
			if (m_nProgressPercent == 100)
				MemDC.DrawColorText("P",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W, &g_ftWingdings);
			else
				MemDC.DrawColorText("b",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W, &g_ftWebdings);
		}
	}

	pbrushOld = MemDC.SelectObject(&brushBlack);
	if (m_bMouseDown)
		ppenOld = MemDC.SelectObject(&penMarkDash);
	else
		ppenOld = MemDC.SelectObject(&penMark);

	switch(m_nDrawStyle)
	{
	case DRAW_STYLE_RECT:
		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
		break;
	case DRAW_STYLE_LINE:
		MemDC.MoveTo(ptStart);
		MemDC.LineTo(ptEnd);
		break;
	case DRAW_STYLE_POINT:
		MemDC.EllipseEx(ptStart.x, ptStart.y, 1, m_colorMark, m_colorMark, 3);
		break;
	}

	MemDC.SelectObject(ppenOld);
	MemDC.SelectObject(pbrushOld);
}


void CVirtualPanelDlg::OnSetWindow() 
{
	if (g_bThreadRunning) return;

	if (NULL != m_callbackGetData && NULL != m_pCallBackParentWnd) m_callbackGetData(m_pCallBackParentWnd);
}

void CVirtualPanelDlg::SetDpyBorder()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		DPOINT dptTopLeft;
		double dWidth, dHeight;
		dWidth = fabs(m_dptStart.x-m_dptEnd.x);
		dHeight = fabs(m_dptStart.y-m_dptEnd.y);

		UINT nPHStart, nPHEnd, nPVStart, nPVEnd;
		UINT nHHStart, nHHEnd, nHVStart, nHVEnd;

		nPHStart = g_CFrmConnect->ReadRegByAddr(0x5840c400);
		nPVStart = g_CFrmConnect->ReadRegByAddr(0x5840c404);
		nPHEnd = g_CFrmConnect->ReadRegByAddr(0x5840c408);
		nPVEnd = g_CFrmConnect->ReadRegByAddr(0x5840c40c);

		if (m_dptStart.x > m_dptEnd.x)
		{
			dptTopLeft.x = m_dptEnd.x;
			nHHStart = (unsigned int)(nPHStart+m_dptEnd.x/100*(nPHEnd-nPHStart));
			nHHEnd = (unsigned int)(nPHStart+m_dptStart.x/100*(nPHEnd-nPHStart));
		}
		else
		{
			dptTopLeft.x = m_dptStart.x;
			nHHStart = (unsigned int)(nPHStart+m_dptStart.x/100*(nPHEnd-nPHStart));
			nHHEnd = (unsigned int)(nPHStart+m_dptEnd.x/100*(nPHEnd-nPHStart));
		}

		if (m_dptStart.y > m_dptEnd.y)
		{
			dptTopLeft.y = m_dptEnd.y;
			nHVStart = (unsigned int)(nPVStart+m_dptEnd.y/100*(nPVEnd-nPVStart));
			nHVEnd = (unsigned int)(nPVStart+m_dptStart.y/100*(nPVEnd-nPVStart));
		}
		else
		{
			dptTopLeft.y = m_dptStart.y;
			nHVStart = (unsigned int)(nPVStart+m_dptStart.y/100*(nPVEnd-nPVStart));
			nHVEnd = (unsigned int)(nPVStart+m_dptEnd.y/100*(nPVEnd-nPVStart));
		}

		EnableBorder(FALSE);


		switch(m_nDrawStyle)
		{
		case DRAW_STYLE_RECT:
			g_CFrmConnect->WriteRegByAddr(0x5840c0b0, nHHStart);
			g_CFrmConnect->WriteRegByAddr(0x5840c0b4, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(0x5840c0b8, nHVStart);
			g_CFrmConnect->WriteRegByAddr(0x5840c0bc, nHVEnd);
			break;
		case DRAW_STYLE_LINE:
			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				g_CFrmConnect->WriteRegByAddr(0x5840c0b0, nHHStart);
				g_CFrmConnect->WriteRegByAddr(0x5840c0b4, nHHEnd);
				g_CFrmConnect->WriteRegByAddr(0x5840c0b8, nHVStart);
				g_CFrmConnect->WriteRegByAddr(0x5840c0bc, nHVEnd+4);
			}
			else
			{
				g_CFrmConnect->WriteRegByAddr(0x5840c0b0, nHHStart);
				g_CFrmConnect->WriteRegByAddr(0x5840c0b4, nHHEnd+4);
				g_CFrmConnect->WriteRegByAddr(0x5840c0b8, nHVStart);
				g_CFrmConnect->WriteRegByAddr(0x5840c0bc, nHVEnd);
			}
			break;
		case DRAW_STYLE_POINT:
			g_CFrmConnect->WriteRegByAddr(0x5840c0b0, nHHStart-12);
			g_CFrmConnect->WriteRegByAddr(0x5840c0b4, nHHEnd+ 12);
			g_CFrmConnect->WriteRegByAddr(0x5840c0b8, nHVStart-12);
			g_CFrmConnect->WriteRegByAddr(0x5840c0bc, nHVEnd+12);

			g_CFrmConnect->WriteRegByAddr(0x5840c004, (g_CFrmConnect->ReadRegByAddr(0x5840c004)&(~0xff)));
			break;
		}
		EnableBorder(TRUE);
	}
}

void CVirtualPanelDlg::SetAdiSchWnd()
{
	if (g_CFrmConnect->m_bTvConnect)
	{
		DPOINT dptTopLeft;
		double dWidth, dHeight;
		dWidth = fabs(m_dptStart.x-m_dptEnd.x);
		dHeight = fabs(m_dptStart.y-m_dptEnd.y);

		UINT nWidthADI = 0, nHeightADI = 0, nValue = 0;
		UINT nHStart = 0, nVStart = 0;

		if( RegReadWord(reg_adix_che, &nWidthADI) && RegReadWord(reg_adix_chs, &nValue) )
		{
			nWidthADI&= 0x3fff;
			nWidthADI-= nValue&0x3fff;
			nHStart = nValue;
		}
		if( RegReadWord(reg_adix_cve, &nHeightADI) && RegReadWord(reg_adix_cvs, &nValue) )
		{
			nHeightADI&= 0x1fff;
			nHeightADI-= nValue&0x1fff;
			nVStart = nValue;
		}

		UINT nHHStart, nHHEnd, nHVStart, nHVEnd;

		if (m_dptStart.x > m_dptEnd.x)
		{
			dptTopLeft.x = m_dptEnd.x;
			nHHStart = (unsigned int)(nHStart+nWidthADI*m_dptEnd.x/100);
			nHHEnd = (unsigned int)(nHStart+nWidthADI*m_dptStart.x/100);
		}
		else
		{
			dptTopLeft.x = m_dptStart.x;
			nHHStart = (unsigned int)(nHStart+nWidthADI*m_dptStart.x/100);
			nHHEnd = (unsigned int)(nHStart+nWidthADI*m_dptEnd.x/100);
		}

		if (m_dptStart.y > m_dptEnd.y)
		{
			dptTopLeft.y = m_dptEnd.y;
			nHVStart = (unsigned int)(nVStart+nHeightADI*m_dptEnd.y/100);
			nHVEnd = (unsigned int)(nVStart+nHeightADI*m_dptStart.y/100);
		}
		else
		{
			dptTopLeft.y = m_dptStart.y;
			nHVStart = (unsigned int)(nVStart+nHeightADI*m_dptStart.y/100);
			nHVEnd = (unsigned int)(nVStart+nHeightADI*m_dptEnd.y/100);
		}

		EnableADIMark(FALSE, TRUE);

		switch(m_nDrawStyle)
		{
		case DRAW_STYLE_RECT:
			g_CFrmConnect->WriteRegByAddr(0x5840fe54, nHHStart);
			g_CFrmConnect->WriteRegByAddr(0x5840fe5c, nHHEnd);
			g_CFrmConnect->WriteRegByAddr(0x5840fe58, nHVStart);
			g_CFrmConnect->WriteRegByAddr(0x5840fe60, nHVEnd);
			break;
		case DRAW_STYLE_LINE:
			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				g_CFrmConnect->WriteRegByAddr(0x5840fe54, nHHStart);
				g_CFrmConnect->WriteRegByAddr(0x5840fe5c, nHHEnd);
				g_CFrmConnect->WriteRegByAddr(0x5840fe58, nHVStart);
				g_CFrmConnect->WriteRegByAddr(0x5840fe60, nHVEnd+2);
			}
			else
			{
				if (nHHStart%2)
				{
					g_CFrmConnect->WriteRegByAddr(0x5840fe54, nHHStart);
					g_CFrmConnect->WriteRegByAddr(0x5840fe5c, nHHEnd+2);
				}
				else
				{
					g_CFrmConnect->WriteRegByAddr(0x5840fe54, nHHStart-1);
					g_CFrmConnect->WriteRegByAddr(0x5840fe5c, nHHEnd+1);
				}
				g_CFrmConnect->WriteRegByAddr(0x5840fe58, nHVStart);
				g_CFrmConnect->WriteRegByAddr(0x5840fe60, nHVEnd);
			}
			break;
		case DRAW_STYLE_POINT:
			break;
		}

		EnableADIMark(TRUE, TRUE);
	}
}

void CVirtualPanelDlg::SetWindow(UINT nCallID)
{
	switch(nCallID)
	{
	case VP_USER_CURVE:
	case VP_DPY_ANALYZE:
	case VP_COLOR_LUT:
		SetDpyBorder();
		break;
	case VP_MMC_ANALYZE:
		if (((g_CFrmConnect->ReadRegByAddr(0x58404000)>>8)&0x1) == 0)
		{
			SetDpyBorder();
			break;
		}
	case VP_ADI_ANALYZE:
	case VP_NOISE_LEVEL_AVG:
	case VP_NOISE_LEVEL_DATA:
		SetAdiSchWnd();
		break;
	case VP_DEBUG_SCH_COLOR:
		SetAdiSchWnd();
		break;
	default:
		;
	}
}

void CVirtualPanelDlg::OnChangeMarkColor() 
{
	CColorDialog cdlg(CC_FULLOPEN);
	if(cdlg.DoModal() == IDOK)
	{
		m_colorMark = cdlg.GetColor();
		((CRichEditCtrl*)GetDlgItem(IDC_RICHEDIT_MARK_COLOR))->SetBackgroundColor(FALSE, m_colorMark);
		SetWindow(m_nCallType);
		DrawVirtualPanel();
	}
}

void CVirtualPanelDlg::OnClose() 
{
	CDialog::OnClose();

	EnableBorder(FALSE);
	EnableADIMark(FALSE, FALSE);
}

void CVirtualPanelDlg::EnableBorder(int nEnable)
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	if (nEnable)
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c008, (g_CFrmConnect->ReadRegByAddr(0x5840c008)&0xff000000)+GetRValue(m_colorMark)*256*256+GetGValue(m_colorMark)*256+GetBValue(m_colorMark));
		g_CFrmConnect->WriteRegByAddr(0x5840c094, (g_CFrmConnect->ReadRegByAddr(0x5840c094)&0xfffeffff)+0x10000);
		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff)+0x1000000);
	}
	else
	{
		g_CFrmConnect->WriteRegByAddr(0x5840c008, (g_CFrmConnect->ReadRegByAddr(0x5840c008)&0xff000000));
		g_CFrmConnect->WriteRegByAddr(0x5840c094, (g_CFrmConnect->ReadRegByAddr(0x5840c094)&0xfffeffff));
		g_CFrmConnect->WriteRegByAddr(0x5840c098, (g_CFrmConnect->ReadRegByAddr(0x5840c098)&0xfeffffff));
	}
}

void CVirtualPanelDlg::EnableADIMark(BOOL bEnable, BOOL bUseWindow)
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	if (bEnable)
	{
		COLORRGB rgb;
		COLORYUV yuv;

		rgb.dR = GetRValue(m_colorMark);
		rgb.dG = GetGValue(m_colorMark);
		rgb.dB = GetBValue(m_colorMark);

		if ((g_CFrmConnect->ReadRegByAddr(0x584040b8)&0x30000) == 0)
		{
			ConvertYCbCr(&rgb, &yuv, TRUE);
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkr, (int)(yuv.dV*4)&0x3ff);
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkg, (int)(yuv.dY*4)&0x3ff);
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkb, (int)(yuv.dU*4)&0x3ff);
		}
		else
		{
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkr, (int)(rgb.dR*4)&0x3ff);
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkg, (int)(rgb.dG*4)&0x3ff);
			g_CFrmConnect->WriteRegByAddr(reg_adix_blkb, (int)(rgb.dB*4)&0x3ff);
		}
	}
	g_CFrmConnect->WriteRegByAddr(0x5840fc90, (UINT)(g_CFrmConnect->ReadRegByAddr(0x5840fc90)&0xfff8ffff)+(((UINT)bEnable*4)<<16)+(((UINT)bUseWindow)<<16));
}

void CVirtualPanelDlg::ShowExtItem()
{
	if (VP_NONE == m_nCallType) return;

	int i;
	UINT nID[5] = { IDC_RADIO_DRAW_H, IDC_RADIO_DRAW_V, IDC_RADIO_SLR_PRE, IDC_RADIO_SLR_POST, IDC_CHECK_AUTO_UNFREEZE};
	unsigned char bFlag[VP_MAX_NUM][5] = 
	{
		{0, 0, 0, 0, 0}, //USER_CURVE
		{1, 1, 0, 0, 1}, //DPY
		{1, 1, 0, 0, 0}, //ADI
		{1, 1, 0, 0, 0}, //MMC
		{0, 0, 0, 0, 0}, //NOISE AVG
		{0, 0, 0, 0, 0}, //NOISE DATA
		{0, 0, 0, 0, 0}, //DEBUG COLOR SCH
		{0, 0, 1, 1, 0}, //DEBUG SLR
		{0, 0, 0, 0, 1}, //COLOR LUT
	};
	TCHAR szText[VP_MAX_NUM][64] = { {"Set Window"}, {"Get Dpy Data"}, {"Get Adi Data"}, {"Get MMC Data"}, 
	{"Get Avg"}, {"Get Data"}, {"Search Color"}, {"Set Window"}, {"Get Color"} };

	SetDlgItemText(IDC_BTN_SET_WINDOW, szText[m_nCallType]);
	for (i = 0; i  < 5; i++)
	{
		GetDlgItem(nID[i])->EnableWindow(bFlag[m_nCallType][i]);
		GetDlgItem(nID[i])->ShowWindow(bFlag[m_nCallType][i]?SW_SHOW:SW_HIDE);
	}
}

void CVirtualPanelDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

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
		;
	}
	pScrollBar->SetScrollPos(iPos);

	switch(pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_H_TUNE:
		{
			char szText[32];
			GetDlgItemText(IDC_EDIT_S_H, szText, 32);
			int nStartH = atoi(szText);
			GetDlgItemText(IDC_EDIT_E_H, szText, 32);
			int nEndH = atoi(szText);
			int nOffset = pScrollBar->GetScrollPos()-min(nStartH, nEndH);
			nStartH += nOffset;
			nEndH += nOffset;
			SetDlgItemInt(IDC_EDIT_S_H, nStartH);
			SetDlgItemInt(IDC_EDIT_E_H, nEndH);
			break;
		}
	case IDC_SCROLLBAR_V_TUNE:
		{
			char szText[32];
			GetDlgItemText(IDC_EDIT_S_V, szText, 32);
			int nStartV = atoi(szText);
			GetDlgItemText(IDC_EDIT_E_V, szText, 32);
			int nEndV = atoi(szText);
			int nOffset = pScrollBar->GetScrollPos()-min(nStartV, nEndV);
			nStartV += nOffset;
			nEndV += nOffset;
			SetDlgItemInt(IDC_EDIT_S_V, nStartV);
			SetDlgItemInt(IDC_EDIT_E_V, nEndV);
			break;
		}
		break;
	}

	if (g_CFrmConnect->m_bTvConnect && nSBCode == SB_ENDSCROLL)
		SetWindow(m_nCallType);

	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CVirtualPanelDlg::GetVaildWindowSize()
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	if (m_nCallType == VP_ADI_ANALYZE || m_nCallType == VP_MMC_ANALYZE || m_nCallType == VP_NOISE_LEVEL_AVG || 
		m_nCallType == VP_NOISE_LEVEL_DATA || m_nCallType == VP_DEBUG_SCH_COLOR)
	{
		UINT nWidthADI = 0, nHeightADI = 0, nValue = 0;
		if( RegReadWord(reg_adix_che, &nWidthADI) && RegReadWord(reg_adix_chs, &nValue) )
		{
			nWidthADI&= 0x3fff;
			nWidthADI-= nValue&0x3fff;
			m_nAdiHS = nValue;
		}
		if( RegReadWord(reg_adix_cve, &nHeightADI) && RegReadWord(reg_adix_cvs, &nValue) )
		{
			nHeightADI&= 0x1fff;
			nHeightADI-= nValue&0x1fff;
			m_nAdiVS = nValue;
		}

		if (m_nCallType == VP_MMC_ANALYZE)
		{
			UINT nWidthMMC = 0, nHeightMMC = 0;
			//RegReadWord(reg_vdi_line, &nHeightMMC);
			RegReadWord(reg_picx_line, &nHeightMMC);
			nHeightMMC&= 0x1fff;
			RegReadWord(reg_vdi_hsize_2pix, &nWidthMMC);
			nWidthMMC= ((nWidthMMC&0xfff)+1)<<1;

			m_nPnlHSize = nWidthMMC;
			m_nPnlVSize = nHeightMMC;
			UpdateData(FALSE);
			CalcStartEnd();
		}
		else
		{
			m_nPnlHSize = nWidthADI;
			m_nPnlVSize = nHeightADI;
			UpdateData(FALSE);
			CalcStartEnd();
		}
	}
	else
	{
		UINT nWidthPNL = 0, nHeightPNL = 0, nValue = 0;
		if( RegReadWord(reg_pnl_hde, &nWidthPNL) && RegReadWord(reg_pnl_hds, &nValue) )
		{
			nWidthPNL&= 0xffff;
			nWidthPNL-= nValue&0xffff;
		}	

		if( RegReadWord(reg_pnl_vde, &nHeightPNL) && RegReadWord(reg_pnl_vds, &nValue) )
		{
			nHeightPNL&= 0xffff;
			nHeightPNL-= nValue&0xffff;
		}
		m_nPnlHSize = nWidthPNL;
		m_nPnlVSize = nHeightPNL;
		UpdateData(FALSE);
		CalcStartEnd();
	}
	DrawVirtualPanel();
}

void CVirtualPanelDlg::InitWindow()
{
	char szText[32];

	m_bCanChangePer = FALSE;

	switch(m_nCallType)
	{
	case VP_USER_CURVE:
		{
			SetWindowText("Virtual Panel - User Curve");
			ShowExtItem();
			GetVaildWindowSize();
			EnableADIMark(FALSE, FALSE);
		}
		break;
	case VP_DPY_ANALYZE:
		{
			SetWindowText("Virtual Panel - DPY");
			ShowExtItem();
			GetVaildWindowSize();
			EnableADIMark(FALSE, FALSE);

			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				GetDlgItemText(IDC_EDIT_S_V, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_V))
					SetDlgItemText(IDC_EDIT_E_V, szText);
			}
			else
			{
				GetDlgItemText(IDC_EDIT_S_H, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_H))
					SetDlgItemText(IDC_EDIT_E_H, szText);
			}
		}
		break;
	case VP_ADI_ANALYZE:
		{
			SetWindowText((VP_ADI_ANALYZE == m_nCallType)?"Virtual Panel - ADI":"Virtual Panel - MMC");
			ShowExtItem();
			GetVaildWindowSize();
			EnableBorder(FALSE);

			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				GetDlgItemText(IDC_EDIT_S_V, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_V))
					SetDlgItemText(IDC_EDIT_E_V, szText);
			}
			else
			{
				GetDlgItemText(IDC_EDIT_S_H, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_H))                        
					SetDlgItemText(IDC_EDIT_E_H, szText);
			}
		}
		break;
	case VP_DEBUG_SCH_COLOR:
		{
			SetWindowText("Virtual Panel - Color Search");
			ShowExtItem();
			GetVaildWindowSize();
			EnableBorder(FALSE);
		}
		break;
	case VP_DEBUG_SLR_WND:
		{
			SetWindowText("Virtual Panel - Display Scaling");
			ShowExtItem();
			GetVaildWindowSize();
			EnableADIMark(FALSE, FALSE);
		}
		break;
	case VP_NOISE_LEVEL_AVG:
		{
			SetWindowText("Virtual Panel - Average Search");
			ShowExtItem();
			GetVaildWindowSize();
			EnableBorder(FALSE);
		}
		break;
	case VP_NOISE_LEVEL_DATA:
		{
			SetWindowText("Virtual Panel - Noise Level Analyze");
			ShowExtItem();
			GetVaildWindowSize();
			EnableBorder(FALSE);
		}
		break;
	case VP_COLOR_LUT:
		{
			SetWindowText("Virtual Panel - Get Color");
			ShowExtItem();
			GetVaildWindowSize();
			EnableADIMark(FALSE, FALSE);
			if (DRAW_DIRECT_H == m_nDrawDirect)
			{
				GetDlgItemText(IDC_EDIT_S_V, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_V))
					SetDlgItemText(IDC_EDIT_E_V, szText);
			}
			else
			{
				GetDlgItemText(IDC_EDIT_S_H, szText, 32);
				if ( atoi(szText) != GetDlgItemInt(IDC_EDIT_E_H))
					SetDlgItemText(IDC_EDIT_E_H, szText);
			}
		}
		break;
	case VP_NONE:
		break;
	}

	m_bCanChangePer = TRUE;
}

void CVirtualPanelDlg::SetCallType(UINT nCallType)
{
	m_nCallType = nCallType;
	InitWindow();
}

void CVirtualPanelDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	EnableBorder(FALSE);
	EnableADIMark(FALSE, FALSE);
	UpdateData(TRUE);

}

void CVirtualPanelDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialog::OnShowWindow(bShow, nStatus);

	if (!bShow)
	{
		EnableBorder(FALSE);
		EnableADIMark(FALSE, FALSE);
	}
}
