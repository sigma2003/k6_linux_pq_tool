/*
*SPDX-FileContributor:  AdiAnalyze implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "AdiAnalyzeDlg.h"
#include "VirtualPanelDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CVirtualPanelDlg *g_pVirtualPanelDlg;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CAdiAnalyzeDlg dialog

CAdiAnalyzeDlg::CAdiAnalyzeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAdiAnalyzeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CAdiAnalyzeDlg)
	m_nFieldSel = 0;
	m_nMMCFrame = 0;
	m_nMeasLoops = 1;
	//}}AFX_DATA_INIT

	m_bMouseDown = FALSE;
	m_bDrawLine = TRUE;
	m_bDrawPoint = FALSE;
	m_bSyncPosition = TRUE;
	m_bIsITU601 = TRUE;
	m_bDrawHSV = FALSE;
	m_bDrawH = TRUE;
	m_bReget = FALSE;
	m_bReadMMC = FALSE;

	m_nLoops = 0;
	m_nCurLoop = 0;
	m_bProgress = 0;

	m_nYMaxY = 235;
	m_nYMinY = m_nUMinY = m_nVMinY = 16;
	m_nUMaxY = m_nVMaxY = 240;
	m_nMinX = m_nYMinX = m_nUMinX = m_nVMinX = 0;
	m_nMaxX = m_nYMaxX = m_nUMaxX = m_nVMaxX = 1;

	m_bYShowPosition = m_bUShowPosition = m_bVShowPosition = TRUE;
	m_bYLockPosition = m_bULockPosition = m_bVLockPosition = TRUE;
	m_bDrawYScalerWnd = m_bDrawUScalerWnd = m_bDrawVScalerWnd = FALSE;

	m_bDrawRGB = FALSE;

	for (int i = 0; i < MAX_LOOP; i++)
		m_bYCCLoopShow[i] = TRUE;

	memset(&m_dptYPosition, 0, sizeof(m_dptYPosition));
	memset(&m_dptUPosition, 0, sizeof(m_dptUPosition));
	memset(&m_dptVPosition, 0, sizeof(m_dptVPosition));

}

CAdiAnalyzeDlg::~CAdiAnalyzeDlg()
{
	ReleaseGetData();
}

void CAdiAnalyzeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAdiAnalyzeDlg)
	DDX_CBIndex(pDX, IDC_COMBO_FIELD, m_nFieldSel);
	DDX_CBIndex(pDX, IDC_COMBO_MMC_FRAME, m_nMMCFrame);
	DDX_Text(pDX, IDC_EDIT_LOOPS, m_nMeasLoops);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CAdiAnalyzeDlg, CDialog)
	//{{AFX_MSG_MAP(CAdiAnalyzeDlg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_GET_DATA, OnGetData)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_DESTROY()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_Y_MIN_X, OnSpinyYMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_Y_MAX_X, OnSpinyYMaxX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Y_MIN, OnSpinYMin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_U_MIN_X, OnSpinyUMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_U_MAX_X, OnSpinyUMaxX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_U_MIN, OnSpinUMin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_U_MAX, OnSpinUMax)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_V_MIN_X, OnSpinyVMinX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPINY_V_MAX_X, OnSpinyVMaxX)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_MIN, OnSpinVMin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_V_MAX, OnSpinVMax)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_REGET_DATA, OnRegetData)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_SETCURSOR()
	ON_BN_CLICKED(IDC_BTN_VIRTUAL_PANEL, OnVirtualPanel)
	ON_BN_CLICKED(IDC_BTN_GFX_FREEZE, OnGfxFreeze)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_Y_MAX, OnSpinYMax)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CAdiAnalyzeDlg message handlers

BOOL CAdiAnalyzeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	g_pVirtualPanelDlg->AttachCallbackWnd(VP_ADI_ANALYZE, GetDataCall, this);

	GetDlgItem(IDC_ADI_Y)->GetWindowRect(&m_rectY);
	this->ScreenToClient(&m_rectY);
	GetDlgItem(IDC_ADI_U)->GetWindowRect(&m_rectU);
	this->ScreenToClient(&m_rectU);
	GetDlgItem(IDC_ADI_V)->GetWindowRect(&m_rectV);
	this->ScreenToClient(&m_rectV);

	((CButton*)GetDlgItem(IDC_CHECK_DRAW_LINE))->SetCheck(m_bDrawLine);
	((CButton*)GetDlgItem(IDC_CHECK_DRAW_POINT))->SetCheck(m_bDrawPoint);

	((CButton*)GetDlgItem(IDC_RADIO_REC601))->SetCheck(m_bIsITU601);
	((CButton*)GetDlgItem(IDC_RADIO_REC709))->SetCheck(!m_bIsITU601);

	((CComboBox*)GetDlgItem(IDC_COMBO_SRC))->SetCurSel(m_bReadMMC);
	GetDlgItem(IDC_COMBO_MMC_FRAME)->EnableWindow(m_bReadMMC);

	SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
	SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
	SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
	SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);
	
	SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
	SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
	SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
	SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);
	
	SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
	SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
	SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
	SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CAdiAnalyzeDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	int nIndex = 0;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_SRC)
			{
				m_bReadMMC = ((CComboBox*)GetDlgItem(IDC_COMBO_SRC))->GetCurSel()?TRUE:FALSE;
				g_pVirtualPanelDlg->SetCallType(m_bReadMMC?VP_MMC_ANALYZE:VP_ADI_ANALYZE);
				GetDlgItem(IDC_COMBO_MMC_FRAME)->EnableWindow(m_bReadMMC);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_DRAW_LINE)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_DRAW_LINE))->GetCheck())
					m_bDrawLine = TRUE;
				else
					m_bDrawLine = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_CHECK_DRAW_POINT)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_DRAW_POINT))->GetCheck())
					m_bDrawPoint = TRUE;
				else
					m_bDrawPoint = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_RADIO_REC601)
			{
				m_bIsITU601 = TRUE;
				DrawY();
				DrawU();
				DrawV();
			}
			else if (nCtrlID == IDC_RADIO_REC709)
			{
				m_bIsITU601 = FALSE;
				DrawY();
				DrawU();
				DrawV();
			}
			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

BOOL CAdiAnalyzeDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
		else if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = TRUE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_SIZEALL));
		}
	}
	else if (pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = FALSE;
			if (g_bCursorMove) SetCursor(LoadCursor(NULL,IDC_ARROW));
		}
	}
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CAdiAnalyzeDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	DrawY();
	DrawU();
	DrawV();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CAdiAnalyzeDlg::DrawY()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_ADI_Y)->GetDC();
	GetDlgItem(IDC_ADI_Y)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penLoop;
	COLORREF crLoop;

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nYMaxY;
	dptMin.y = m_nYMinY;
	dptMin.x = m_nYMinX;
	dptMax.x = m_nYMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nYMaxY - m_nYMinY)/12);
	int ndX = ROUND((double)(m_nYMaxX - m_nYMinX)/9);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nYMinY/ndY)+1)*ndY;
	int nXStart = ((m_nYMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nYMaxY - m_nYMinY)/ndY; j++)
	{
		dptValue.x = m_nYMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nYMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nYMaxX - m_nYMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nYMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nYMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nYMaxY - m_nYMinY)/ndY; j++)
	{
		dptValue.x = m_nYMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);
	if (m_bDrawRGB)
		MemDC.DrawText("\nG",rect,DT_CENTER);
	else
		MemDC.DrawText("\nY",rect,DT_CENTER);
 
	if (m_bYShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptYPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		if (m_YCCLoopList[0].GetCount() > 0 && m_bYCCLoopShow[0])
		{
			ptYUV = (COLORYUVPT *)m_YCCLoopList[0].GetAt(m_YCCLoopList[0].FindIndex(0));
			sprintf_s(szText, "%s %s = %d (%s = %d)", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptYPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
		}
		else sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptYPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	for ( j = 0; j < m_nLoops; j++)
	{
		if (m_YCCLoopList[j].GetCount() > 0 && m_bYCCLoopShow[j])
		{
			int nCrOffset = (j/6)*16;
			switch(j%6)
			{
			case 0:
				crLoop = RGB(255, nCrOffset, nCrOffset);
				break;
			case 1:
				crLoop = RGB(nCrOffset, 255, nCrOffset);
				break;
			case 2:
				crLoop = RGB(nCrOffset, nCrOffset, 255);
				break;
			case 3:
				crLoop = RGB(255, 255, nCrOffset);
				break;
			case 4:
				crLoop = RGB(255, nCrOffset, 255);
				break;
			case 5:
				crLoop = RGB(nCrOffset, 255, 255);
				break;
			}
			penLoop.DeleteObject();
			penLoop.CreatePen(PS_SOLID, 1, crLoop);
			ppenOld = MemDC.SelectObject(&penLoop);

			nCount = m_YCCLoopList[j].GetCount();

			int nPosition = -1;
			double dAvg = 0;
			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
				if (m_bRGBSource[j])
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bYShowPosition && ROUND(m_dptYPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					nPosition = i;
					/*
					sprintf_s(szText, "%s Loop %d = %.2lf", str.c_str(), j, ptYUV->crYUV.dY);
					YMemDC.SetTextColor(crLoop);
					YMemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
					*/
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				dptValue.y = m_bDrawRGB?ptRGB->dG:ptYUV->crYUV.dY;
				if (dptValue.x >= m_nYMinX && dptValue.x <= m_nYMaxX) dAvg += dptValue.y;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			if (m_bYShowPosition && nCount > 0 && nPosition != -1)
			{
				char szVDIMode[3][16] = { "Progressive", "Bottom", "Top" };
				char szSRC[2][16] = { "ADI", "MMC" };
				char szColorSpace[2][16] = { "YCC", "RGB" };
				char szFrame[32];
				if (ptYUV->bMMC)
					sprintf_s(szFrame, ", Frame %d", ptYUV->nFrame);
				else
					sprintf_s(szFrame, "");
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(nPosition));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(nPosition));
				sprintf_s(szText, "%s Loop %d = %.2lf, Avg = %.2lf, %s, %s, %s Source%s", str.c_str(), j, m_bDrawRGB?ptRGB->dG:ptYUV->crYUV.dY, dAvg/(m_nYMaxX-m_nYMinX+1), szSRC[ptYUV->bMMC], szVDIMode[ptYUV->nVDIMode], szColorSpace[m_bRGBSource[j]], szFrame);
				MemDC.SetTextColor(crLoop);
				MemDC.DrawText(szText,rect,DT_LEFT);
				str = str + "\n";
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawYScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_ADI_Y)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_ADI_Y)->ReleaseDC(pDC);
}

void CAdiAnalyzeDlg::DrawU()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_ADI_U)->GetDC();
	GetDlgItem(IDC_ADI_U)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGrayDash(PS_DASH, 1, RGB(96,96,96));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penLoop;
	COLORREF crLoop;

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nUMaxY;
	dptMin.y = m_nUMinY;
	dptMin.x = m_nUMinX;
	dptMax.x = m_nUMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nUMaxY - m_nUMinY)/6);
	int ndX = ROUND((double)(m_nUMaxX - m_nUMinX)/6);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nUMinY/ndY)+1)*ndY;
	int nXStart = ((m_nUMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nUMaxY - m_nUMinY)/ndY; j++)
	{
		dptValue.x = m_nUMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nUMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nUMaxX - m_nUMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nUMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nUMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nUMaxY - m_nUMinY)/ndY; j++)
	{
		dptValue.x = m_nUMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	if (!m_bDrawHSV)
	{
		ppenOld = MemDC.SelectObject(&penGrayDash);

		dptValue.x = m_nUMinX;
		dptValue.y = 128;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nUMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);

	if (!m_bDrawHSV)
	{
		if (!m_bDrawRGB)
			MemDC.DrawText("\nCb",rect,DT_CENTER);
		else
			MemDC.DrawText("\nB",rect,DT_CENTER);
	}
	else MemDC.DrawText("\nSaturation",rect,DT_CENTER);

	if (m_bUShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptUPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		if (m_YCCLoopList[0].GetCount() > 0 && m_bYCCLoopShow[0])
		{
			ptYUV = (COLORYUVPT *)m_YCCLoopList[0].GetAt(m_YCCLoopList[0].FindIndex(0));
			sprintf_s(szText, "%s %s = %d (%s = %d)", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptUPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
		}
		else sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptUPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	double dRange; //, dAngle;

	for ( j = 0; j < m_nLoops; j++)
	{
		if (m_YCCLoopList[j].GetCount() > 0 && m_bYCCLoopShow[j])
		{
			int nCrOffset = (j/6)*16;
			switch(j%6)
			{
			case 0:
				crLoop = RGB(255, nCrOffset, nCrOffset);
				break;
			case 1:
				crLoop = RGB(nCrOffset, 255, nCrOffset);
				break;
			case 2:
				crLoop = RGB(nCrOffset, nCrOffset, 255);
				break;
			case 3:
				crLoop = RGB(255, 255, nCrOffset);
				break;
			case 4:
				crLoop = RGB(255, nCrOffset, 255);
				break;
			case 5:
				crLoop = RGB(nCrOffset, 255, 255);
				break;
			}
			penLoop.DeleteObject();
			penLoop.CreatePen(PS_SOLID, 1, crLoop);
			ppenOld = MemDC.SelectObject(&penLoop);

			nCount = m_YCCLoopList[j].GetCount();

			int nPosition = -1;
			double dAvg = 0;
			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
				if (m_bRGBSource[j])
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bDrawHSV)
				{
					dRange = sqrt((ptYUV->crYUV.dU-128)*(ptYUV->crYUV.dU-128)+(ptYUV->crYUV.dV-128)*(ptYUV->crYUV.dV-128));
					//dAngle = atan2((ptYUV->crYUV.dV-128), (ptYUV->crYUV.dU-128));
					//dAngle = dAngle < 0? (dAngle+360):dAngle;
				}

				if (m_bUShowPosition && ROUND(m_dptUPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					nPosition = i;
					/*
					sprintf_s(szText, "%s Loop %d = %.2lf", str.c_str(), j, m_bDrawHSV? dRange : ptYUV->crYUV.dU);
					UMemDC.SetTextColor(crLoop);
					UMemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
					*/
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				if (!m_bDrawRGB) dptValue.y = m_bDrawHSV? dRange : ptYUV->crYUV.dU;
				else dptValue.y = m_bDrawHSV? dRange : ptRGB->dB;
				if (dptValue.x >= m_nUMinX && dptValue.x <= m_nUMaxX) dAvg += dptValue.y;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			if (m_bUShowPosition && nCount > 0 && nPosition != -1)
			{
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(nPosition));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(nPosition));
				dRange = sqrt((ptYUV->crYUV.dU-128)*(ptYUV->crYUV.dU-128)+(ptYUV->crYUV.dV-128)*(ptYUV->crYUV.dV-128));
				if (!m_bDrawRGB) sprintf_s(szText, "%s Loop %d = %.2lf, Avg = %.2lf", str.c_str(), j, m_bDrawHSV? dRange : ptYUV->crYUV.dU, dAvg/(m_nUMaxX-m_nUMinX+1));
				else sprintf_s(szText, "%s Loop %d = %.2lf, Avg = %.2lf", str.c_str(), j, m_bDrawHSV? dRange : ptRGB->dB, dAvg/(m_nUMaxX-m_nUMinX+1));
				MemDC.SetTextColor(crLoop);
				MemDC.DrawText(szText,rect,DT_LEFT);
				str = str + "\n";
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawUScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_ADI_U)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_ADI_U)->ReleaseDC(pDC);
}

void CAdiAnalyzeDlg::DrawV()
{
	int i, j;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText;
	CDC* pDC=GetDlgItem(IDC_ADI_V)->GetDC();
	GetDlgItem(IDC_ADI_V)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	int nCount;
	char szText[256];
	std::string str = "\n\n";

	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CPen penGray(PS_SOLID, 1, RGB(96,96,96));
	CPen penGrayDash(PS_DASH, 1, RGB(96,96,96));
	CPen penOrangeDot(PS_DOT, 1, RGB(255,128,0));
	CPen penGreen(PS_SOLID, 1, RGB(0,255,0));
	CPen penCyan(PS_SOLID, 1, RGB(0,255,255));
	CPen penYellow(PS_SOLID, 1, RGB(255,255,0));
	CPen penMagenta(PS_SOLID, 1, RGB(255, 0, 255));
	CBrush brushBlack(RGB(0,0,0));

	CPen penLoop;
	COLORREF crLoop;

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw BackGround
	ppenOld = MemDC.SelectObject(&penSys);
	pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Set Font
	MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));		
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetBkColor(RGB(0,0,0));

	dptMax.y = m_nVMaxY;
	dptMin.y = m_nVMinY;
	dptMin.x = m_nVMinX;
	dptMax.x = m_nVMaxX;

	// Draw Reference Line
	ppenOld = MemDC.SelectObject(&penGray);

	int ndY = ROUND((double)(m_nVMaxY - m_nVMinY)/6);
	int ndX = ROUND((double)(m_nVMaxX - m_nVMinX)/6);
	ndY = ndY>0?ndY:1;
	ndX = ndX>0?ndX:1;
	int nYStart = ((m_nVMinY/ndY)+1)*ndY;
	int nXStart = ((m_nVMinX/ndX)+1)*ndX;

	for (j = 0; j <= (m_nVMaxY - m_nVMinY)/ndY; j++)
	{
		dptValue.x = m_nVMinX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nVMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);
	}

	for (j = 0; j <= (m_nVMaxX - m_nVMinX)/ndX; j++)
	{
		dptValue.x = nXStart+(ndX*j);
		dptValue.y = m_nVMinY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = m_nVMaxY;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(pt.x-20, rect.bottom-10, pt.x+20, rect.bottom);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.x);
		MemDC.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	for (j = 0; j <= (m_nVMaxY - m_nVMinY)/ndY; j++)
	{
		dptValue.x = m_nVMaxX;
		dptValue.y = nYStart+(ndY*j);
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	if (!m_bDrawHSV)
	{
		ppenOld = MemDC.SelectObject(&penGrayDash);

		dptValue.x = m_nVMinX;
		dptValue.y = 128;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.x = m_nVMaxX;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		rectText.SetRect(rect.left, pt.y-10, rect.right-1, pt.y+10);
		MemDC.SetTextColor(RGB(160, 160, 160));
		sprintf_s(szText, "%d", (int)dptValue.y);
		MemDC.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}

	MemDC.SelectObject(ppenOld);

	MemDC.SetBkMode(TRANSPARENT);

	if (!m_bDrawHSV)
	{
		if (!m_bDrawRGB)
			MemDC.DrawText("\nCr",rect,DT_CENTER);
		else
			MemDC.DrawText("\nR",rect,DT_CENTER);
	}
	else MemDC.DrawText("\nHue",rect,DT_CENTER);

	if (m_bVShowPosition)
	{
		ppenOld = MemDC.SelectObject(&penOrangeDot);

		dptValue.x = ROUND(m_dptVPosition.x);
		dptValue.y = dptMin.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);
		dptValue.y = dptMax.y;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.LineTo(pt);

		if (m_YCCLoopList[0].GetCount() > 0 && m_bYCCLoopShow[0])
		{
			ptYUV = (COLORYUVPT *)m_YCCLoopList[0].GetAt(m_YCCLoopList[0].FindIndex(0));
			sprintf_s(szText, "%s %s = %d (%s = %d)", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptVPosition.x), m_bDrawH?"V":"H", m_bDrawH?ptYUV->ny:ptYUV->nx);
		}
		else sprintf_s(szText, "%s %s = %d", str.c_str(), m_bDrawH?"H":"V", ROUND(m_dptVPosition.x));

		MemDC.SetTextColor(RGB(255,128,0));
		MemDC.DrawText(szText,rect,DT_LEFT);
		str = str + "\n";

		MemDC.SelectObject(ppenOld);
	}

	double dAngle; //, dRange;

	for ( j = 0; j < m_nLoops; j++)
	{
		if (m_YCCLoopList[j].GetCount() > 0 && m_bYCCLoopShow[j])
		{
			int nCrOffset = (j/6)*16;
			switch(j%6)
			{
			case 0:
				crLoop = RGB(255, nCrOffset, nCrOffset);
				break;
			case 1:
				crLoop = RGB(nCrOffset, 255, nCrOffset);
				break;
			case 2:
				crLoop = RGB(nCrOffset, nCrOffset, 255);
				break;
			case 3:
				crLoop = RGB(255, 255, nCrOffset);
				break;
			case 4:
				crLoop = RGB(255, nCrOffset, 255);
				break;
			case 5:
				crLoop = RGB(nCrOffset, 255, 255);
				break;
			}
			penLoop.DeleteObject();
			penLoop.CreatePen(PS_SOLID, 1, crLoop);
			ppenOld = MemDC.SelectObject(&penLoop);

			nCount = m_YCCLoopList[j].GetCount();

			int nPosition = -1;
			double dAvg = 0;
			for (i = 0; i < nCount; i++)
			{
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
				if (m_bRGBSource[j])
					ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				else
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);

				if (m_bDrawHSV)
				{
					//dRange = sqrt((ptYUV->crYUV.dU-128)*(ptYUV->crYUV.dU-128)+(ptYUV->crYUV.dV-128)*(ptYUV->crYUV.dV-128));
					dAngle = atan2((ptYUV->crYUV.dV-128), (ptYUV->crYUV.dU-128));
					dAngle = dAngle < 0 ? (dAngle/PI*180)+360 : dAngle/PI*180;
				}

				if (m_bVShowPosition && ROUND(m_dptVPosition.x) == (m_bDrawH?ptYUV->nx:ptYUV->ny))
				{
					nPosition = i;
					/*
					sprintf_s(szText, "%s Loop %d = %.2lf", str.c_str(), j, m_bDrawHSV? dAngle : ptYUV->crYUV.dV);
					VMemDC.SetTextColor(crLoop);
					VMemDC.DrawText(szText,rect,DT_LEFT);
					str = str + "\n";
					*/
				}

				dptValue.x = m_bDrawH?ptYUV->nx:ptYUV->ny;
				if (!m_bDrawRGB)
					dptValue.y = m_bDrawHSV? dAngle : ptYUV->crYUV.dV;
				else
					dptValue.y = m_bDrawHSV? dAngle : ptRGB->dR;
				if (dptValue.x >= m_nVMinX && dptValue.x <= m_nVMaxX) dAvg += dptValue.y;
				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			
				if (m_bDrawLine)
				{
					if (i == 0) MemDC.MoveTo(pt);
					else MemDC.LineTo(pt);
				}
				if (m_bDrawPoint)
				{
					MemDC.Ellipse(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);
				}
			}

			if (m_bVShowPosition && nCount > 0 && nPosition != -1)
			{
				ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(nPosition));
				ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(nPosition));
				dAngle = atan2((ptYUV->crYUV.dV-128), (ptYUV->crYUV.dU-128));
				dAngle = dAngle < 0 ? (dAngle/PI*180)+360 : dAngle/PI*180;
				if (!m_bDrawRGB)
					sprintf_s(szText, "%s Loop %d = %.2lf, Avg = %.2lf", str.c_str(), j, m_bDrawHSV? dAngle : ptYUV->crYUV.dV, dAvg/(m_nVMaxX-m_nVMinX+1));
				else
					sprintf_s(szText, "%s Loop %d = %.2lf, Avg = %.2lf", str.c_str(), j, m_bDrawHSV? dAngle : ptRGB->dR, dAvg/(m_nVMaxX-m_nVMinX+1));
				MemDC.SetTextColor(crLoop);
				MemDC.DrawText(szText,rect,DT_LEFT);
				str = str + "\n";
			}

			MemDC.SelectObject(ppenOld);
		}
	}

	if (m_bDrawVScalerWnd)
	{
		CPoint ptStart, ptEnd;
		CPen penWhite(PS_SOLID, 1, RGB(255,255,255));

		ppenOld = MemDC.SelectObject(&penWhite);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

		TransferValuePoint(&m_dptScalerStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
		TransferValuePoint(&m_dptScalerEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

		MemDC.Rectangle(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);
	}

	MemDC.SelectStockObject(SYSTEM_FONT);

	GetDlgItem(IDC_ADI_V)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_ADI_V)->ReleaseDC(pDC);
}

void CAdiAnalyzeDlg::ADI_ReadPixel(double dPercentX1, double dPercentY1, double dPercentX2, double dPercentY2, UINT nMark, int nLoop)
{	

	char* szColorSpaceName[4]= 
		{ "RGB", "YUV444", "YUV422", "Unknown"};
	char* szEncodeName[6]= 
		{"10-6-6-10-8-8bit", "8-8-8bit", "10-7-7bit", "Unknown", "10-10-10bit", "10-8-8"};
	char* szSourceName[8]= 
		{"EXTS", "CVD2", "MPEG", "", "", "HDMI", "", "PATTERN"};

	UINT nWidth,nHeight,nEncodeMode,nColorSpace,nInputSource;
	UINT nAddr, nValue;
	UINT nHStart, nVStart;
//	UINT Y,U,V;
	float fY,fU,fV;
	UINT x1, y1, x2, y2;
	UINT x,y,nCount;
	BOOL bInterlace;
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;

//	nMark= nMark<=MAX_MARK_COLOR ? nMark : 1;
	nMark = 1;
	nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	nInputSource= 0;
	bInterlace= false;
	
	if( !RegReadWord(reg_adix_src_sel, &nValue) )
	{
		fprintf(stderr, "Reading Register value has error!\n");
		return;
	}
	
	nValue&= 0x7;
	nInputSource= nValue;
	if( nValue==VIP_SOURCE_EXTS )
	{
		RegReadWord(reg_adi_exts_vid_in, &nValue);
		if( (nValue&0x100) ==0 )
		{
			nColorSpace= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_exts_vid601, &nValue);
			nValue = (nValue>>8);
			nColorSpace= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}
	}
	else if( nValue==VIP_SOURCE_MPEG )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV422;
	}
	else if( nValue==VIP_SOURCE_CVD2 )
	{
		RegReadWord(reg_adi_cvd2_vid601, &nValue);
		nColorSpace= (nValue&0x4) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
	}
	else if( nValue==VIP_SOURCE_HDMI )
	{
		RegReadWord(reg_adi_hdmi_vid_in, &nValue);		
		nValue = (nValue>>24);
		if( (nValue&0x1)==0 )
		{
			nColorSpace= VIP_COLOR_SPACE_RGB;
		}
		else
		{
			RegReadWord(reg_adi_hdmi_vid601, &nValue);
			nValue = (nValue>>24);
			nColorSpace= (nValue&0x2) ? VIP_COLOR_SPACE_YUV422 : VIP_COLOR_SPACE_YUV444;
		}		
	}
	else if( nValue==VIP_SOURCE_PATN )
	{
		nColorSpace= VIP_COLOR_SPACE_RGB;
	}	
	else
	{
		fprintf(stderr, "Wrong vip source!\n");
		return;
	}
	
	if( RegReadWord(reg_adix_che, &nWidth) && RegReadWord(reg_adix_chs, &nValue) )
	{
		nWidth&= 0x3fff;
		nWidth-= nValue&0x3fff;
		nHStart = nValue;
	}
	if( RegReadWord(reg_adix_cve, &nHeight) && RegReadWord(reg_adix_cvs, &nValue) )
	{
		nHeight&= 0x1fff;
		nHeight-= nValue&0x1fff;
		nVStart = nValue;
	}
	
	if( RegReadWord(reg_vdi_6000, &nValue) )
	{
		bInterlace= (nValue & 0x8)?TRUE:FALSE;
		nAddr= Reg_adi_sch_top;
		if( RegReadWord(nAddr, &nValue) )
		{
			if( bInterlace==false )
			{
				nValue|= 0x100;
			}
			else
			{
				nValue&= ~0x100;
				nValue+= (!((CComboBox*)GetDlgItem(IDC_COMBO_FIELD))->GetCurSel())<<8;
			}
			RegWriteWord(nAddr, &nValue);
		}
	}
	

	x1 = (int)(dPercentX1*nWidth)+nHStart;
	x2 = (int)(dPercentX2*nWidth)+nHStart;
	y1 = (int)(dPercentY1*nHeight)+nVStart;
	y2 = (int)(dPercentY2*nHeight)+nVStart;

	nCount= 0;
	for(y=y1; y<=y2 && y<nHeight+nVStart; y++)
	{
		RegWriteWord(reg_adix_y, &y);
		for(x=x1; x<=x2 && x<nWidth+nHStart; x++)
		{	
			RegWriteWord(reg_adix_x, &x);
		
			//reg_adix_pix_color_show_en: fc8f[3]
			RegReadWord(reg_adix_pix, &nValue);
			//nValue = nValue & 0xFF000000;//add for address align
			nValue|= 0x8000000;; //fc8f[3]
			RegWriteWord(reg_adix_pix, &nValue);
			//nValue = nValue & 0xFF000000;//add for address align
			//data becomes validate as the bit is clear

			int nCountTimeOut = 100;//(g_CFrmConnect->ReadRegByAddr(0x5840d888));
			do
			{
				RegReadWord(reg_adix_pix, &nValue);
				nValue = ((nValue & 0xFF000000)>>24);//add for address align
				nCountTimeOut--;
			} while ((nValue&0x8)==0x8 && g_CFrmConnect->m_bTvConnect && nCountTimeOut>0);

			if (nCountTimeOut <= 0)
			{
				AfxMessageBox("ADI Analysis : Retry time out!!");
				return;
			}

			Sleep(1000);
			if( nColorSpace==VIP_COLOR_SPACE_YUV444 || nColorSpace==VIP_COLOR_SPACE_YUV422 )
			{
				RegReadWord(sta_xp_adi_pix_gcolor, &nValue);
				fY= nValue & 0x3ff;
				RegReadWord(sta_xp_adi_pix_bcolor, &nValue);
				fU= nValue & 0x3ff;
				RegReadWord(sta_xp_adi_pix_rcolor, &nValue);
				fV= nValue & 0x3ff;
			}
			else //if( nColorSpace==VIP_COLOR_SPACE_RGB )
			{
				RegReadWord(sta_xp_adi_pix_rcolor, &nValue);
				fY= nValue & 0x3ff;
				RegReadWord(sta_xp_adi_pix_gcolor, &nValue);
				fU= nValue & 0x3ff;
				RegReadWord(sta_xp_adi_pix_bcolor, &nValue);
				fV= nValue & 0x3ff;
			}			

			fY= fY/4.0; // reduce to 8 bit
			fU= fU/4.0;
			fV= fV/4.0;

			// Store Value
			ptYUV = new COLORYUVPT;
			ptRGB = new COLORRGB;
			ptYUV->nx = x;
			ptYUV->ny = y;
			if (nColorSpace != VIP_COLOR_SPACE_RGB)
			{
				ptYUV->crYUV.dY = (double)fY;
				ptYUV->crYUV.dU = (double)fU;
				ptYUV->crYUV.dV = (double)fV;

				ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);
				m_bRGBSource[nLoop] = FALSE;
			}
			else
			{
				ptRGB->dR = (double)fY;
				ptRGB->dG = (double)fU;
				ptRGB->dB = (double)fV;

				ConvertYCbCr(ptRGB, &ptYUV->crYUV, m_bIsITU601);
				m_bRGBSource[nLoop] = TRUE;
			}
			ptYUV->bMMC = FALSE;
			ptYUV->nFrame = 0;
			if (!bInterlace)
			{
				ptYUV->nVDIMode = VDI_PROGRESSIVE;
			}
			else
			{
				ptYUV->nVDIMode = ((CComboBox*)GetDlgItem(IDC_COMBO_FIELD))->GetCurSel()+1;
			}

			m_YCCLoopList[nLoop].AddTail(ptYUV);
			m_RGBLoopList[nLoop].AddTail(ptRGB);

			if ( y1 == y2 && x1 == x2 )
			{
				m_bProgress = 100;
			}
			else
			{
				if (y1 == y2) m_bProgress = (x-x1)*100/(x2-x1);
				else if (x1 == x2) m_bProgress = (y-y1)*100/(y2-y1);
			}

			g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);

/*			
			if( nDetail==1 )
			{
				PrintPos(x, y);
				PrintRGB(fY, fU, fV, nColorSpace);
			}

			if( nMark!=0 )
			{

				Y= (MarkColor[nMark-1].Y)<<2;
				U= (MarkColor[nMark-1].U)<<2;
				V= (MarkColor[nMark-1].V)<<2;
				RegWriteWord(sta_xp_adi_pix_gcolor, &Y);
				RegWriteWord(sta_xp_adi_pix_bcolor, &U);
				RegWriteWord(sta_xp_adi_pix_rcolor, &V);
				//reg_adix_pix_mark: fc8f[1]
				RegReadWord(reg_adix_pix, &nValue);
				nValue|= 0x2; //bit1
				RegWriteWord(reg_adix_pix, &nValue);
				do
				{
					RegWriteWord(reg_adix_pix, &nValue);
				} while ((nValue&0x2)==0);
			}
*/
//			fY_Array[nCount]= fY;
//			fU_Array[nCount]= fU;
//			fV_Array[nCount]= fV;
			nCount+= 1;
		}
	}
	/*char szDebug[256];
	sprintf_s(szDebug, "Input Source= %s; Color Format=%s; Captured Window= %d x %d Percent= %lf - %lf x1=%d  x2=%d Count=%d\n", szSourceName[nInputSource],
		szColorSpaceName[nColorSpace], nWidth, nHeight,dPercentX1,dPercentX2,x1,x2,nCount);
	AfxMessageBox(szDebug);*/
/*
	fprintf(stderr, "\n");
	PrintAvg(fY_Array, fU_Array, fV_Array, nCount, nColorSpace, x2-x1+1);
	if( nDetail==2 )
	{
		fprintf(stderr, "\n");
		PrintHistgram(fY_Array, fU_Array, fV_Array, nCount, nColorSpace);
	}
*/
}

void CAdiAnalyzeDlg::MMC_ReadPixel(double dPercentX1, double dPercentY1, double dPercentX2, double dPercentY2, UINT nMark, int nLoop)
{
	char* szColorSpaceName[4]= 
		{ "RGB", "YUV444", "YUV422", "Unknown"};
	char* szEncodeName[6]= 
		{"10-6-6-10-8-8bit", "8-8-8bit", "10-7-7bit", "Unknown", "10-10-10bit", "10-8-8"};
	char* szSourceName[8]= 
		{"EXTS", "CVD2", "MPEG", "", "", "HDMI", "", "PATTERN"};

	UINT nGfxVdiAddr,nWidth,nHeight,nEncodeMode,nColorSpace,nCaptureWidth,nCaptureHeight,nPanelWidth,nFrame;
	UINT i,nAddr,nValue,nBitWidth;
	UINT nBaseAddr_Y,nBaseAddr_UV,nTopBaseAddr_Y,nTopBaseAddr_UV,nBotBaseAddr_Y,nBotBaseAddr_UV,nLineOffset_Y,nLineOffset_UV;
	float fY,fU,fV;
	byte *pLineData_Y,*pLineData_UV;
	UINT x1, y1, x2, y2;
	UINT nHStart, nVStart;
	UINT x,y,k,y_tmp,nCount;
//	UINT Y,U,V,nBitIndex,nByteIndex;
	UINT iByteBeg_Y,iByteEnd_Y,iByteBeg_UV,iByteEnd_UV;
	
	nFrame= 0;
	nWidth= 0;
	nHeight= 0;
	nColorSpace= VIP_COLOR_SPACE_UNKNOWN; //0:RGB 1:YUV444 2:YUV422
	nEncodeMode= VIP_ENCODE_TYPE_UNKNOWN; //0:10-6-6-10-8-8 1:8-8-8 2:10-7-7
	nTopBaseAddr_Y= 0;
	nTopBaseAddr_UV= 0;
	nBotBaseAddr_Y= 0;
	nBotBaseAddr_UV= 0;	
	nLineOffset_Y= 0;
	nLineOffset_UV= 0;
	nGfxVdiAddr= 0;
	nValue= 0;
	nAddr= 0;
	nCaptureWidth= 0;
	nPanelWidth= 0;
	BOOL bInterlace = FALSE;
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	BOOL bReadTop;

	bReadTop = ((CComboBox*)GetDlgItem(IDC_COMBO_FIELD))->GetCurSel();
	nFrame = ((CComboBox*)GetDlgItem(IDC_COMBO_MMC_FRAME))->GetCurSel();
	
/*
	nMark= nMark<=MAX_MARK_COLOR ? nMark : 1;
	if( nMark!=0 )
	{
		//Force ignore frmae 1 and 2 to prevent from flashing of line
		nValue= 0;
		RegWriteByte(reg_vdi_bot_freeze, (byte*)&nValue);
		RegWriteByte(reg_vdi_top_freeze, (byte*)&nValue);
		//Force freeze input source
		nValue= 0x10;
		RegWriteByte(reg_gfx_enable, (byte*)&nValue);
	}
*/
	if( RegReadWord(reg_vdi_6000, &nValue) )
	{
		bInterlace= (nValue & 0x8)?TRUE:FALSE;
	}

	if( !RegReadWord(reg_gfx_vdi_addr, &nGfxVdiAddr) )
	{
		fprintf(stderr, "Reading Register value has error!\n");
		return;
	}
	nGfxVdiAddr&= 0xff;

	if( nGfxVdiAddr==0 )
	{
		RegReadWord(reg_gfx_start_y_f0+4*nFrame, &nTopBaseAddr_Y);
		RegReadWord(reg_gfx_start_uv_f0+4*nFrame, &nTopBaseAddr_UV);
		RegReadWord(reg_gfx_y_offset, &nLineOffset_Y);
		nLineOffset_Y&=0x3f;
		RegReadWord(reg_gfx_uv_offset, &nLineOffset_UV);
		nLineOffset_UV&=0x3f;
		RegReadWord(reg_gfx_line, &nHeight);
	}
	else
	{
		RegReadWord(reg_vdi_top_y_f0+4*nFrame, &nTopBaseAddr_Y);
		RegReadWord(reg_vdi_top_uv_f0+4*nFrame, &nTopBaseAddr_UV);
		RegReadWord(reg_vdi_bot_y_f0+4*nFrame, &nBotBaseAddr_Y);
		RegReadWord(reg_vdi_bot_uv_f0+4*nFrame, &nBotBaseAddr_UV);
		RegReadWord(reg_vdi_y_offset, &nLineOffset_Y);
		nLineOffset_Y&=0xff;
		RegReadWord(reg_vdi_uv_offset, &nLineOffset_UV);
		nLineOffset_UV = (nLineOffset_UV>>16)&0xff;
		//RegReadWord(reg_vdi_line, &nHeight);
		RegReadWord(reg_picx_line, &nHeight);
		RegReadWord(reg_vdi_hsize_2pix, &nWidth);
	}

	if( nTopBaseAddr_Y==0 ||nTopBaseAddr_UV==0 || nLineOffset_Y==0 || nLineOffset_UV==0 )
	{
		fprintf(stderr, "Function gets wrong register value(s)!\n");
		return;
	}
	
	if( RegReadWord(reg_gfx_444_10bit, &nValue) && (nValue&0x01) )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV444;
		nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	}
	else if( RegReadWord(reg_gfx_444_c8bit, &nValue) && ((nValue>>8)&0x01) )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV444;
		nEncodeMode= VIP_ENCODE_TYPE_10_8_8;
	}
	else if( RegReadWord(reg_gfx_422_10bit, &nValue) && ((nValue>>16)&0x01) )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV422;
		nEncodeMode= VIP_ENCODE_TYPE_10_10_10;
	}
	else if( RegReadWord(reg_gfx_422_c8bit, &nValue) && ((nValue>>24)&0x01) )
	{
		nColorSpace= VIP_COLOR_SPACE_YUV422;
		nEncodeMode= VIP_ENCODE_TYPE_10_8_8;
	}
	
	if( RegReadWord(reg_pnl_hde, &nPanelWidth) && RegReadWord(reg_pnl_hds, &nValue) )
	{
		nPanelWidth&= 0xffff;
		nPanelWidth-= nValue&0xffff;
		//nPanelWidth<<= 1;
	}
	
	if( RegReadWord(reg_adix_che, &nCaptureWidth) && RegReadWord(reg_adix_chs, &nValue) )
	{
		nCaptureWidth&= 0x3fff;
		nCaptureWidth-= nValue&0x3fff;
		nHStart = nValue;
	}
	if( RegReadWord(reg_adix_cve, &nCaptureHeight) && RegReadWord(reg_adix_cvs, &nValue) )
	{
		nCaptureHeight&= 0x1fff;
		nCaptureHeight-= nValue&0x1fff;
		nVStart = nValue;
	}
	

	if (nWidth == 0)
	{
		RegReadWord(reg_slr_config, &nValue);
		switch(nValue)
		{
		case 0x4762:
			nWidth=nCaptureWidth*2048/(g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor)&0xffff);
			break;
		case 0x0f2d:
			nWidth=nCaptureWidth*2048/(g_CFrmConnect->ReadRegByAddr(reg_slr_hfactor_4w)&0xffff);
			break;
		case 0xdffc:
		case 0x5f0f:
		case 0x1f67:
		case 0x1fef:
		case 0x5f7f:
			nWidth= nCaptureWidth;
			break;
		case 0xcf00:
		case 0xc724:
		case 0xc7e0:
		case 0xcf3c:
			nWidth= nCaptureWidth>nPanelWidth ? nPanelWidth : nCaptureWidth;
			break;
		}
	}
	else
	{
		nWidth= ((nWidth&0xfff)+1)<<1;
	}

	nHeight&= 0xfff;
//	nHeight= nGfxVdiAddr ? nHeight : nHeight<<1;
//	nHeight= bInterlace ? nHeight<<1 : nHeight;	
	
	nTopBaseAddr_Y&= 0xffffff;
	nTopBaseAddr_UV&= 0xffffff;
	nBotBaseAddr_Y&= 0xffffff;
	nBotBaseAddr_UV&= 0xffffff;
	nLineOffset_Y&= 0xff;
	nLineOffset_UV&= 0xff;

	nTopBaseAddr_Y= (nTopBaseAddr_Y<<4) | 0x80000000;
	nTopBaseAddr_UV= (nTopBaseAddr_UV<<4) | 0x80000000;
	nBotBaseAddr_Y= (nBotBaseAddr_Y<<4) | 0x80000000;
	nBotBaseAddr_UV= (nBotBaseAddr_UV<<4) | 0x80000000;
	nLineOffset_Y<<= 8;
	nLineOffset_UV<<= 8;
	
	pLineData_Y= (unsigned char*)malloc(nLineOffset_Y);
	pLineData_UV= (unsigned char*)malloc(nLineOffset_UV);

	x1 = (int)(dPercentX1*nWidth);
	x2 = (int)(dPercentX2*nWidth);
	y1 = (int)(dPercentY1*nHeight);
	y2 = (int)(dPercentY2*nHeight);

//	TRACE("nGfxVdiAddr=%d BaseAddr_Y=0x%x BaseAddr_UV=0x%x ColorFormat=%s w=%d h=%d x=%d y=%d\n",
//		nGfxVdiAddr, nTopBaseAddr_Y, nTopBaseAddr_UV, szColorSpaceName[nColorSpace], nWidth, nHeight, x1, y1);
//	TRACE("Encode=%s\n", szEncodeName[nEncodeMode]);

	if( nColorSpace==VIP_COLOR_SPACE_UNKNOWN || nEncodeMode==VIP_ENCODE_TYPE_UNKNOWN || pLineData_Y==NULL || pLineData_UV==NULL )
	{
		if( pLineData_Y ) free(pLineData_Y);
		if( pLineData_UV ) free(pLineData_UV);
		return;
	}
	
	memset(pLineData_Y, 0, nLineOffset_Y);
	memset(pLineData_UV, 0, nLineOffset_UV);
	nCount= 0;
	
	//calc byte from and byte end
	nBitWidth= 10;
	iByteBeg_Y= (x1*nBitWidth) >> 3;
	iByteEnd_Y= (x2*nBitWidth) >> 3;
	iByteBeg_Y&= 0xfffffffc;
	iByteEnd_Y= (iByteEnd_Y+3) & 0xfffffffc;
	nBitWidth= nEncodeMode==VIP_ENCODE_TYPE_10_10_10 ? 10 : 8;
	if( nColorSpace==VIP_COLOR_SPACE_YUV444 )
	{
		iByteBeg_UV= (x1*2*nBitWidth) >> 3;
		iByteEnd_UV= ((x2*2+1)*nBitWidth) >> 3;
	}
	else
	{
		iByteBeg_UV= (x1&0xfffffffe*nBitWidth) >> 3;
		iByteEnd_UV= (x2|0x00000001*nBitWidth) >> 3;
	}
	iByteBeg_UV&= 0xfffffffc;
	iByteEnd_UV= (iByteEnd_UV+3) & 0xfffffffc;
	
//	for(nFrame=0; nFrame<2; nFrame++)
	{
//		if( nFrame>=1)
//			break;
		nCount= 0;
		
		if( nGfxVdiAddr==0 )
		{
			RegReadWord(reg_gfx_start_y_f0+4*nFrame, &nTopBaseAddr_Y);
			RegReadWord(reg_gfx_start_uv_f0+4*nFrame, &nTopBaseAddr_UV);
		}
		else
		{
			RegReadWord(reg_vdi_top_y_f0+4*nFrame, &nTopBaseAddr_Y);
			RegReadWord(reg_vdi_top_uv_f0+4*nFrame, &nTopBaseAddr_UV);
			RegReadWord(reg_vdi_bot_y_f0+4*nFrame, &nBotBaseAddr_Y);
			RegReadWord(reg_vdi_bot_uv_f0+4*nFrame, &nBotBaseAddr_UV);
		}

		nTopBaseAddr_Y= ((nTopBaseAddr_Y&0xffffff)<<4) | 0x80000000;
		nTopBaseAddr_UV= ((nTopBaseAddr_UV&0xffffff)<<4) | 0x80000000;
		nBotBaseAddr_Y= ((nBotBaseAddr_Y&0xffffff)<<4) | 0x80000000;
		nBotBaseAddr_UV= ((nBotBaseAddr_UV&0xffffff)<<4) | 0x80000000;
	
		for(y=y1; y<=y2 && y<nHeight; y++)
		{
			nBaseAddr_Y= nBotBaseAddr_Y;
			nBaseAddr_UV= nBotBaseAddr_UV;
			y_tmp= y;
			for(k=0; k<(bInterlace+1); k++)
			{
				if( nGfxVdiAddr==1 && k==1)
				{
					nBaseAddr_Y= nTopBaseAddr_Y;
					nBaseAddr_UV= nTopBaseAddr_UV;
				}
				if (bInterlace)
				{
					if (bReadTop && k == 0) continue;
					if (!bReadTop && k == 1) break;
				}
			
				nAddr= nBaseAddr_Y + nLineOffset_Y * y_tmp;
				//for(i=0; i<nLineOffset_Y; i+=4)
				for(i=iByteBeg_Y; i<=iByteEnd_Y && i<nLineOffset_Y; i+=4)
				{
					RegReadWord(nAddr+i, (UINT*)&pLineData_Y[i]);

					if ( y1 == y2 && iByteBeg_Y == iByteEnd_Y)
					{
						m_bProgress = 50;
					}
					else
					{
						if (y1 == y2) m_bProgress = k*50/(bInterlace+1)+(i-iByteBeg_Y)*50/(bInterlace+1)/(iByteEnd_Y-iByteBeg_Y);
					}

					g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);
				}

				nAddr= nBaseAddr_UV + nLineOffset_UV * y_tmp;
				if( nColorSpace==VIP_COLOR_SPACE_YUV444 )
				{
					for(i=iByteBeg_UV; i<=iByteEnd_UV && i<nLineOffset_UV; i+=4)
					{
						RegReadWord(nAddr+i, (UINT*)&pLineData_UV[i]);

						if ( y1 == y2 && iByteBeg_UV == iByteEnd_UV)
						{
							m_bProgress = 100;
						}
						else
						{
							if (y1 == y2) m_bProgress = (k+1)*50/(bInterlace+1)+25*k+(i-iByteBeg_UV)*50/(bInterlace+1)/(iByteEnd_UV-iByteBeg_UV);
						}

						g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);
					}
				}
				else
				{
					for(i=0; i<nLineOffset_UV; i+=4)
					{
						RegReadWord(nAddr+i, (UINT*)&pLineData_UV[i]);

						if ( y1 == y2 && nLineOffset_UV == 0)
						{
							m_bProgress = 100;
						}
						else
						{
							if (y1 == y2) m_bProgress = (k+1)*50/(bInterlace+1)+25*k+(i)*50/(bInterlace+1)/(nLineOffset_UV);
						}

						g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);
					}
				}
				
				if (x1 == x2) m_bProgress = (y-y1)*100/(y2-y1);

				//DbgDump(stderr, pLineData_Y, 64);
				//fprintf(stderr, "\n");
				//DbgDump(stderr, pLineData_UV, 64);
				//fprintf(stderr, "\n");

				for(x=x1; x<=x2 && x<nWidth; x++)
				{
					nBitWidth= 10;
					fY= GetBitData(pLineData_Y, x*nBitWidth, nBitWidth);
					fY= fY/4.0; // reduce to 8 bit
				
					nBitWidth= nEncodeMode==VIP_ENCODE_TYPE_10_10_10 ? 10 : 8;
					if( nColorSpace==VIP_COLOR_SPACE_YUV444 )
					{
						fV= GetBitData(pLineData_UV, x*2*nBitWidth, nBitWidth);
						fU= GetBitData(pLineData_UV, (x*2+1)*nBitWidth, nBitWidth);
					}
					else
					{
						fV= GetBitData(pLineData_UV, (x&0xfffffffe)*nBitWidth, nBitWidth);
						fU= GetBitData(pLineData_UV, (x|0x00000001)*nBitWidth, nBitWidth);
					}
					if( nBitWidth==10 )
					{
						fU= fU/4.0;
						fV= fV/4.0;
					}

					// Store Value
					ptYUV = new COLORYUVPT;
					ptRGB = new COLORRGB;
					ptYUV->crYUV.dY = (double)fY;
					ptYUV->crYUV.dU = (double)fU;
					ptYUV->crYUV.dV = (double)fV;
					ConvertYRGB(&ptYUV->crYUV, ptRGB, m_bIsITU601);
					m_bRGBSource[nLoop] = FALSE;
					ptYUV->nx = x+nHStart;
					ptYUV->ny = y+nVStart;
					ptYUV->bMMC = TRUE;
					if (!bInterlace)
					{
						ptYUV->nVDIMode = VDI_PROGRESSIVE;
					}
					else
					{
						ptYUV->nVDIMode = bReadTop+1;
					}
					ptYUV->nFrame = nFrame;

					m_YCCLoopList[nLoop].AddTail(ptYUV);
					m_RGBLoopList[nLoop].AddTail(ptRGB);

	/*
					if( nMark!=0 )
					{
						//Y= 65; U= 100; V= 212;	//red color in YCbCr format
						Y= MarkColor[nMark-1].Y;
						U= MarkColor[nMark-1].U;
						V= MarkColor[nMark-1].V;
						nAddr= nBaseAddr_Y + nLineOffset_Y * y_tmp;
						nBitWidth= 10;
						Y= Y<<2;
						nBitIndex= x*nBitWidth;
						SetBitData(pLineData_Y, nBitIndex, nBitWidth, Y);
						nByteIndex= nBitIndex>>3;				
						for(i=0; i<3; i++)
							RegWriteByte(nAddr+nByteIndex+i, (byte*)&pLineData_Y[nByteIndex+i]);
						
						nAddr= nBaseAddr_UV + nLineOffset_UV * y_tmp;
						nBitWidth= nEncodeMode==VIP_ENCODE_TYPE_10_10_10 ? 10 : 8;				
						if( nBitWidth==10 )
						{
							U= U<<2;
							V= V<<2;
						}
						if( nColorSpace==VIP_COLOR_SPACE_YUV444 )
						{
							nBitIndex= x*2*nBitWidth;
							SetBitData(pLineData_UV, nBitIndex, nBitWidth, V);
							SetBitData(pLineData_UV, nBitIndex+nBitWidth, nBitWidth, U);
							nByteIndex= (x*2*nBitWidth)>>3;
							for(i=0; i<4; i++)
								RegWriteByte(nAddr+nByteIndex+i, (byte*)&pLineData_UV[nByteIndex+i]);
						}
						else
						{
							nBitIndex= (x&0xfffe)*nBitWidth;
							SetBitData(pLineData_UV, nBitIndex, nBitWidth, V);
							nBitIndex= (x|0x0001)*nBitWidth;
							SetBitData(pLineData_UV, nBitIndex, nBitWidth, U);
							nByteIndex= (x&0xfffe*nBitWidth)>>3;
							for(i=0; i<4; i++)
								RegWriteByte(nAddr+nByteIndex+i, (byte*)&pLineData_UV[nByteIndex+i]);
						}
					}
	*/
	//				fY_Array[nCount]= fY;
	//				fU_Array[nCount]= fU;
	//				fV_Array[nCount]= fV;						
					nCount+= 1;
				} //end of x loop
			} //end of k loop
		} //end of y loop
		
//		fprintf(stderr, "\n");
//		PrintAvg(fY_Array, fU_Array, fV_Array, nCount, nColorSpace, x2-x1+1);
//		if( nDetail==2 )
//		{
//			fprintf(stderr, "\n");
//			PrintHistgram(fY_Array, fU_Array, fV_Array, nCount, nColorSpace);
//		}
	} //end of nFrame loop
	
	free(pLineData_Y);
	free(pLineData_UV);
}

void CAdiAnalyzeDlg::GetData()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	m_bReget = FALSE;
	if (GetDlgItemInt(IDC_EDIT_LOOPS) > 32)
	{
		AfxMessageBox("Loops must less than 32.");
		return;
	}

	HANDLE hGetData;
	g_bThreadRunning = TRUE;
	hGetData = (HANDLE)_beginthreadex(0 , 0 , CAdiAnalyzeDlg::GetDataThread , (LPVOID)this , 0 , 0);	
	if (hGetData != NULL)
	{
		CloseHandle(hGetData);
	}
}

void CAdiAnalyzeDlg::RegetData()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	m_bReget = TRUE;
	if (m_nLoops+1 > 32)
	{
		AfxMessageBox("Loops over 32.");
		return;
	}

	HANDLE hRegetData;
	g_bThreadRunning = TRUE;
	hRegetData = (HANDLE)_beginthreadex(0 , 0 , CAdiAnalyzeDlg::GetDataThread , (LPVOID)this , 0 , 0);	
	if (hRegetData != NULL)
	{
		CloseHandle(hRegetData);
	}
}

void CAdiAnalyzeDlg::GetDataFunc()
{
	DPOINT dptTopLeft;
	g_pVirtualPanelDlg->ShowWindow(SW_SHOWNORMAL);
//	if (g_pVirtualPanelDlg->IsWindowVisible())
	{
		double dHHStart, dHHEnd, dHVStart, dHVEnd;

		//g_CFrmConnect->WriteRegByAddr(0x5840c09b, (g_SiSUart.ReadFromSiS(0x5840c09b)&0xfffffffe));
		g_pVirtualPanelDlg->EnableADIMark(FALSE, FALSE);

		if (g_pVirtualPanelDlg->m_dptStart.x > g_pVirtualPanelDlg->m_dptEnd.x)
		{
			dptTopLeft.x = g_pVirtualPanelDlg->m_dptEnd.x;
			dHHStart = (g_pVirtualPanelDlg->m_dptEnd.x/100);
			dHHEnd = (g_pVirtualPanelDlg->m_dptStart.x/100);
		}
		else
		{
			dptTopLeft.x = g_pVirtualPanelDlg->m_dptStart.x;
			dHHStart = (g_pVirtualPanelDlg->m_dptStart.x/100);
			dHHEnd = (g_pVirtualPanelDlg->m_dptEnd.x/100);
		}

		if (g_pVirtualPanelDlg->m_dptStart.y > g_pVirtualPanelDlg->m_dptEnd.y)
		{
			dptTopLeft.y = g_pVirtualPanelDlg->m_dptEnd.y;
			dHVStart = (g_pVirtualPanelDlg->m_dptEnd.y/100);
			dHVEnd = (g_pVirtualPanelDlg->m_dptStart.y/100);
		}
		else
		{
			dptTopLeft.y = g_pVirtualPanelDlg->m_dptStart.y;
			dHVStart = (g_pVirtualPanelDlg->m_dptStart.y/100);
			dHVEnd = (g_pVirtualPanelDlg->m_dptEnd.y/100);
		}

		{
			int i;

			m_bDrawH = (DRAW_DIRECT_H == g_pVirtualPanelDlg->GetDrawDirect());

			if (!m_bReget)
			{
				// free List
				{
					COLORYUVPT *ptYUV;
					COLORRGB *ptRGB;
					int i, j, nCount;

					for (j = 0; j < m_nLoops; j++)
					{
						nCount = m_YCCLoopList[j].GetCount();
						for (i = nCount-1; i >= 0; i--)
						{
							ptYUV = (COLORYUVPT*)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
							m_YCCLoopList[j].RemoveTail();
							free(ptYUV);
						}

						nCount = m_RGBLoopList[j].GetCount();
						for (i = nCount-1; i >= 0; i--)
						{
							ptRGB = (COLORRGB*)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
							m_RGBLoopList[j].RemoveTail();
							free(ptRGB);
						}
					}
				}

				m_nLoops = GetDlgItemInt(IDC_EDIT_LOOPS);
				g_pVirtualPanelDlg->m_bIsGetting = TRUE;
				for (i = 0; i < m_nLoops; i++)
				{
					m_bProgress = 0;
					m_nCurLoop = i+1;
					if (m_bReadMMC)
						MMC_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
						//ADI_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
					else
						ADI_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
				}
				g_pVirtualPanelDlg->m_bIsGetting = FALSE;
				g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);
			}
			else
			{
				m_nLoops += 1;
				g_pVirtualPanelDlg->m_bIsGetting = TRUE;
				for (i = m_nLoops-1; i < m_nLoops; i++)
				{
					m_bProgress = 0;
					m_nCurLoop = i+1;
					if (m_bReadMMC)
						MMC_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
						//ADI_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
					else
						ADI_ReadPixel(dHHStart, dHVStart, dHHEnd, dHVEnd, 0, i);
				}
				g_pVirtualPanelDlg->m_bIsGetting = FALSE;
				g_pVirtualPanelDlg->SetAdiMMCPercent(m_nLoops, m_nCurLoop, m_bProgress);
			}

			if (!m_YCCLoopList[0].IsEmpty())
			{
				COLORYUVPT *ptYUV = (COLORYUVPT *)(m_YCCLoopList[0].GetAt(m_YCCLoopList[0].FindIndex(0)));
				m_nMinX = m_nYMinX = m_nUMinX = m_nVMinX = m_bDrawH?ptYUV->nx:ptYUV->ny;
				m_nYMinXOrg = m_nUMinXOrg = m_nVMinXOrg = m_bDrawH?ptYUV->nx:ptYUV->ny;
				ptYUV = (COLORYUVPT *)(m_YCCLoopList[0].GetAt(m_YCCLoopList[0].FindIndex(m_YCCLoopList[0].GetCount()-1)));
				m_nMaxX = m_nYMaxX = m_nUMaxX = m_nVMaxX = m_bDrawH?ptYUV->nx:ptYUV->ny;
				m_nYMaxXOrg = m_nUMaxXOrg = m_nVMaxXOrg = m_bDrawH?ptYUV->nx:ptYUV->ny;
			}

			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);

			DrawY();
			DrawU();
			DrawV();
		}

		//g_CFrmConnect->WriteRegByAddr(0x5840c09b, (g_SiSUart.ReadFromSiS(0x5840c09b)&0xfffffffe)+1);
		g_pVirtualPanelDlg->EnableADIMark(TRUE, TRUE);
	}
}

unsigned __stdcall CAdiAnalyzeDlg::GetDataThread(LPVOID arg)
{
	CAdiAnalyzeDlg* apThis = (CAdiAnalyzeDlg*)arg;

	apThis->GetDataFunc();
	g_bThreadRunning = FALSE;
	return 0;
}

void CAdiAnalyzeDlg::OnGetData() 
{
	if (g_bThreadRunning) return;

	GetData();	
}

void CAdiAnalyzeDlg::OnRegetData() 
{
	if (g_bThreadRunning) return;

	RegetData();
}

void CAdiAnalyzeDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	if (m_rectY.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nYMinXOrg = m_nYMinX;
			m_nYMaxXOrg = m_nYMaxX;
			m_nYMinYOrg = m_nYMinY;
			m_nYMaxYOrg = m_nYMaxY;
		
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawYScalerWnd = TRUE;
		}

		m_bMouseDown = TRUE;
	}
	else if (m_rectU.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nUMinXOrg = m_nUMinX;
			m_nUMaxXOrg = m_nUMaxX;
			m_nUMinYOrg = m_nUMinY;
			m_nUMaxYOrg = m_nUMaxY;
		
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawUScalerWnd = TRUE;
		}

		m_bMouseDown = TRUE;
	}
	else if (m_rectV.PtInRect(point))
	{
		if (g_bCtrlDown)
		{
			m_nVMinXOrg = m_nVMinX;
			m_nVMaxXOrg = m_nVMaxX;
			m_nVMinYOrg = m_nVMinY;
			m_nVMaxYOrg = m_nVMaxY;
		
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptMove.x = dpoint.x;
			m_dptMove.y = dpoint.y;

			g_bCursorMove = TRUE;
		}
		else if (GetKeyState(VK_MENU)<0)
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptScalerStart.x = dpoint.x;
			m_dptScalerStart.y = dpoint.y;

			m_bDrawVScalerWnd = TRUE;
		}
		m_bMouseDown = TRUE;
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CAdiAnalyzeDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bYLockPosition = !m_bYLockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nYMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nYMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nYMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nYMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
			SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

			m_bDrawYScalerWnd = FALSE;
			DrawY();
		}
	}
	if (m_rectU.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bULockPosition = !m_bULockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nUMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nUMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nUMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nUMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
			SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

			m_bDrawUScalerWnd = FALSE;
			DrawU();
		}
	}
	if (m_rectV.PtInRect(point) && m_bMouseDown)
	{
		if (!g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
			m_bVLockPosition = !m_bVLockPosition;
		else if (!g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			m_nVMinX = ROUND(min(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nVMaxX = ROUND(max(m_dptScalerStart.x, m_dptScalerEnd.x));
			m_nVMinY = ROUND(min(m_dptScalerStart.y, m_dptScalerEnd.y));
			m_nVMaxY = ROUND(max(m_dptScalerStart.y, m_dptScalerEnd.y));

			SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
			SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

			m_bDrawVScalerWnd = FALSE;
			DrawV();
		}
	}
	m_bMouseDown = FALSE;
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CAdiAnalyzeDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMin, dptMax;

	if (m_rectY.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nYMinXOrg;
			dptMax.x = m_nYMaxXOrg;
			dptMin.y = m_nYMinYOrg;
			dptMax.y = m_nYMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_nYMinX = m_nYMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nYMaxX = m_nYMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nYMinY = m_nYMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nYMaxY = m_nYMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nYMinX < m_nMinX)
			{
				m_nYMaxX = m_nYMaxX+(m_nMinX-m_nYMinX);
				m_nYMinX = m_nMinX;
			}
			else if (m_nYMaxX > m_nMaxX)
			{
				m_nYMinX = m_nYMinX-(m_nYMaxX-m_nMaxX);
				m_nYMaxX = m_nMaxX;
			}
			if (m_nYMinY < 0)
			{
				m_nYMaxY = m_nYMaxY+(0-m_nYMinY);
				m_nYMinY = 0;
			}
			else if (m_nYMaxY > 255)
			{
				m_nYMinY = m_nYMinY-(m_nYMaxY-255);
				m_nYMaxY = 255;
			}

			SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
			SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
			SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
			SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

			DrawY();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawY();
		}
		else
		{
			dptMin.x = m_nYMinX;
			dptMax.x = m_nYMaxX;
			dptMin.y = m_nYMinY;
			dptMax.y = m_nYMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectY, POINT_TO_VALUE);

			if (!m_bYLockPosition)
			{
				m_dptYPosition.x = dpoint.x;
				m_dptYPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptUPosition.x = m_dptVPosition.x = dpoint.x;
					DrawU();
					DrawV();
				}
			}
			DrawY();
		}
		g_bCursorMove = TRUE;
	}
	else if (m_rectU.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nUMinXOrg;
			dptMax.x = m_nUMaxXOrg;
			dptMin.y = m_nUMinYOrg;
			dptMax.y = m_nUMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_nUMinX = m_nUMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nUMaxX = m_nUMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nUMinY = m_nUMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nUMaxY = m_nUMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nUMinX < m_nMinX)
			{
				m_nUMaxX = m_nUMaxX+(m_nMinX-m_nUMinX);
				m_nUMinX = m_nMinX;
			}
			else if (m_nUMaxX > m_nMaxX)
			{
				m_nUMinX = m_nUMinX-(m_nUMaxX-m_nMaxX);
				m_nUMaxX = m_nMaxX;
			}
			if (m_nUMinY < 0)
			{
				m_nUMaxY = m_nUMaxY+(0-m_nUMinY);
				m_nUMinY = 0;
			}
			else if (m_nUMaxY > 255 && !m_bDrawHSV)
			{
				m_nUMinY = m_nUMinY-(m_nUMaxY-255);
				m_nUMaxY = 255;
			}
			else if (m_nUMaxY > 112 && m_bDrawHSV)
			{
				m_nUMinY = m_nUMinY-(m_nUMaxY-112);
				m_nUMaxY = 112;
			}

			SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
			SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
			SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
			SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

			DrawU();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawU();
		}
		else
		{
			dptMin.x = m_nUMinX;
			dptMax.x = m_nUMaxX;
			dptMin.y = m_nUMinY;
			dptMax.y = m_nUMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectU, POINT_TO_VALUE);

			if (!m_bULockPosition)
			{
				m_dptUPosition.x = dpoint.x;
				m_dptUPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptYPosition.x = m_dptVPosition.x = dpoint.x;
					DrawY();
					DrawV();
				}
			}
			DrawU();
		}
			
		g_bCursorMove = TRUE;
	}
	else if (m_rectV.PtInRect(point))
	{
		if (m_bMouseDown && g_bCtrlDown && !(GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nVMinXOrg;
			dptMax.x = m_nVMaxXOrg;
			dptMin.y = m_nVMinYOrg;
			dptMax.y = m_nVMaxYOrg;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_nVMinX = m_nVMinXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nVMaxX = m_nVMaxXOrg - ROUND(dpoint.x-m_dptMove.x);
			m_nVMinY = m_nVMinYOrg - ROUND(dpoint.y-m_dptMove.y);
			m_nVMaxY = m_nVMaxYOrg - ROUND(dpoint.y-m_dptMove.y);

			if (m_nVMinX < m_nMinX)
			{
				m_nVMaxX = m_nVMaxX+(m_nMinX-m_nVMinX);
				m_nVMinX = m_nMinX;
			}
			else if (m_nVMaxX > m_nMaxX)
			{
				m_nVMinX = m_nVMinX-(m_nVMaxX-m_nMaxX);
				m_nVMaxX = m_nMaxX;
			}
			if (m_nVMinY < 0)
			{
				m_nVMaxY = m_nVMaxY+(0-m_nVMinY);
				m_nVMinY = 0;
			}
			else if (m_nVMaxY > 255)
			{
				m_nVMinY = m_nVMinY-(m_nVMaxY-255);
				m_nVMaxY = 255;
			}
			else if (m_nVMaxY > 112 && m_bDrawHSV)
			{
				m_nVMinY = m_nVMinY-(m_nVMaxY-112);
				m_nVMaxY = 112;
			}

			SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
			SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
			SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
			SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

			DrawV();
		}
		else if (m_bMouseDown && !g_bCtrlDown && (GetKeyState(VK_MENU)<0))
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			m_dptScalerEnd.x = dpoint.x > dptMax.x? dptMax.x:dpoint.x;
			m_dptScalerEnd.x = dpoint.x < dptMin.x? dptMin.x:dpoint.x;
			m_dptScalerEnd.y = dpoint.y > dptMax.y? dptMax.y:dpoint.y;
			m_dptScalerEnd.y = dpoint.y < dptMin.y? dptMin.y:dpoint.y;

			DrawV();
		}
		else
		{
			dptMin.x = m_nVMinX;
			dptMax.x = m_nVMaxX;
			dptMin.y = m_nVMinY;
			dptMax.y = m_nVMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectV, POINT_TO_VALUE);

			if (!m_bVLockPosition)
			{
				m_dptVPosition.x = dpoint.x;
				m_dptVPosition.y = dpoint.y;

				if (m_bSyncPosition)
				{
					m_dptYPosition.x = m_dptUPosition.x = dpoint.x;
					DrawY();
					DrawU();
				}
			}
			DrawV();
		}
		g_bCursorMove = TRUE;
	}
	else if (!(GetKeyState(VK_MENU)<0))
	{
		m_bMouseDown = FALSE;
		g_bCursorMove = FALSE;
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CAdiAnalyzeDlg::ReleaseGetData()
{
	// free List
	int i, j, nCount = 0;
	COLORYUVPT *ptYUV;
	COLORRGB *ptRGB;
	
	for (j = 0; j < m_nLoops; j++)
	{
		nCount = m_YCCLoopList[j].GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			ptYUV = (COLORYUVPT*)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
			m_YCCLoopList[j].RemoveTail();
			free(ptYUV);
		}
		
		nCount = m_RGBLoopList[j].GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			ptRGB = (COLORRGB*)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
			m_RGBLoopList[j].RemoveTail();
			free(ptRGB);
		}
	}
}

void CAdiAnalyzeDlg::OnDestroy() 
{
	CDialog::OnDestroy();

	UpdateData(TRUE);
	if (::IsWindow(g_pVirtualPanelDlg->m_hWnd)) g_pVirtualPanelDlg->ShowWindow(SW_HIDE);
}

void CAdiAnalyzeDlg::OnSpinYMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMaxY = m_nYMaxY-pNMUpDown->iDelta;
	if (m_nYMaxY > 255) m_nYMaxY = 255;
	if (m_nYMaxY <= m_nYMinY) m_nYMaxY = m_nYMinY+1;
	sprintf_s(szText, "%d", m_nYMaxY);
	SetDlgItemText(IDC_STATIC_Y_MAX, szText);

	DrawY();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinYMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMinY = m_nYMinY-pNMUpDown->iDelta;
	if (m_nYMinY < 0) m_nYMinY = 0;
	if (m_nYMinY >= m_nYMaxY) m_nYMinY = m_nYMaxY-1;
	sprintf_s(szText, "%d", m_nYMinY);
	SetDlgItemText(IDC_STATIC_Y_MIN, szText);

	DrawY();
	
	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinUMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMaxY = m_nUMaxY-pNMUpDown->iDelta;
	if (m_nUMaxY > 255) m_nUMaxY = 255;
	if (m_nUMaxY <= m_nUMinY) m_nUMaxY = m_nUMinY+1;
	sprintf_s(szText, "%d", m_nUMaxY);
	SetDlgItemText(IDC_STATIC_U_MAX, szText);

	DrawU();
	
	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinUMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMinY = m_nUMinY-pNMUpDown->iDelta;
	if (m_nUMinY < 0) m_nUMinY = 0;
	if (m_nUMinY >= m_nUMaxY) m_nUMinY = m_nUMaxY-1;
	sprintf_s(szText, "%d", m_nUMinY);
	SetDlgItemText(IDC_STATIC_U_MIN, szText);

	DrawU();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinVMax(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMaxY = m_nVMaxY-pNMUpDown->iDelta;
	if (m_nVMaxY > 255) m_nVMaxY = 255;
	if (m_nVMaxY <= m_nVMinY) m_nVMaxY = m_nVMinY+1;
	sprintf_s(szText, "%d", m_nVMaxY);
	SetDlgItemText(IDC_STATIC_V_MAX, szText);

	DrawV();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinVMin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMinY = m_nVMinY-pNMUpDown->iDelta;
	if (m_nVMinY < 0) m_nVMinY = 0;
	if (m_nVMinY >= m_nVMaxY) m_nVMinY = m_nVMaxY-1;
	sprintf_s(szText, "%d", m_nVMinY);
	SetDlgItemText(IDC_STATIC_V_MIN, szText);

	DrawV();
	
	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyYMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMinX = m_nYMinX-pNMUpDown->iDelta;
	if (m_nYMinX < m_nMinX) m_nYMinX = m_nMinX;
	if (m_nYMinX >= m_nYMaxX) m_nYMinX = m_nYMaxX-1;
	sprintf_s(szText, "%d", m_nYMinX);
	SetDlgItemText(IDC_STATIC_Y_MIN_X, szText);

	DrawY();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyYMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nYMaxX = m_nYMaxX-pNMUpDown->iDelta;
	if (m_nYMaxX > m_nMaxX) m_nYMaxX = m_nMaxX;
	if (m_nYMaxX <= m_nYMinX) m_nYMaxX = m_nYMinX+1;
	sprintf_s(szText, "%d", m_nYMaxX);
	SetDlgItemText(IDC_STATIC_Y_MAX_X, szText);

	DrawY();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyUMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMinX = m_nUMinX-pNMUpDown->iDelta;
	if (m_nUMinX < m_nMinX) m_nUMinX = m_nMinX;
	if (m_nUMinX >= m_nUMaxX) m_nUMinX = m_nUMaxX-1;
	sprintf_s(szText, "%d", m_nUMinX);
	SetDlgItemText(IDC_STATIC_U_MIN_X, szText);

	DrawU();
	
	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyUMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nUMaxX = m_nUMaxX-pNMUpDown->iDelta;
	if (m_nUMaxX > m_nMaxX) m_nUMaxX = m_nMaxX;
	if (m_nUMaxX <= m_nUMinX) m_nUMaxX = m_nUMinX+1;
	sprintf_s(szText, "%d", m_nUMaxX);
	SetDlgItemText(IDC_STATIC_U_MAX_X, szText);

	DrawU();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyVMinX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMinX = m_nVMinX-pNMUpDown->iDelta;
	if (m_nVMinX < m_nMinX) m_nVMinX = m_nMinX;
	if (m_nVMinX >= m_nVMaxX) m_nVMinX = m_nVMaxX-1;
	sprintf_s(szText, "%d", m_nVMinX);
	SetDlgItemText(IDC_STATIC_V_MIN_X, szText);

	DrawV();

	*pResult = 0;
}

void CAdiAnalyzeDlg::OnSpinyVMaxX(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	m_nVMaxX = m_nVMaxX-pNMUpDown->iDelta;
	if (m_nVMaxX > m_nMaxX) m_nVMaxX = m_nMaxX;
	if (m_nVMaxX <= m_nVMinX) m_nVMaxX = m_nVMinX+1;
	sprintf_s(szText, "%d", m_nVMaxX);
	SetDlgItemText(IDC_STATIC_V_MAX_X, szText);

	DrawV();
	
	*pResult = 0;
}

void CAdiAnalyzeDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING | m_bDrawRGB?0:MFS_CHECKED,120, "YCC Color Space");
		SubMenu.AppendMenu(MF_STRING | m_bDrawRGB?MFS_CHECKED:0,121, "RGB Color Space");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING ,111, "Save Data");

		RECT rect;
		GetWindowRect(&rect);

		switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case 120:
				if (m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = m_nVMaxY = 240;
					m_nUMinY = m_nVMinY = 16;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
			break;
		case 121:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = 255;
					m_nYMinY = 0;
					m_nUMaxY = m_nVMaxY = 255;
					m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
			break;
		case 110:
			m_bSyncPosition = !m_bSyncPosition;
			break;
		case 111:
			SaveAdiData();
			break;
		}
	}
	else if (m_rectU.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		if (m_bDrawRGB)
		{
			SubMenu.AppendMenu(MF_STRING,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED,103, "RGB Space");
		}
		else
		{
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?0:MFS_CHECKED,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?MFS_CHECKED:0,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING,103, "RGB Space");
		}
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");

		RECT rect;
		GetWindowRect(&rect);

		switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
			case 101:
				if (m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nUMaxY = m_nVMaxY = 240;
					m_nYMinY = m_nUMinY = m_nVMinY = 16;
					m_bDrawHSV = FALSE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 102:
				if (!m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = 112;
					m_nUMinY = 0;
					m_nVMaxY = 360;
					m_nVMinY = 0;
					m_bDrawHSV = TRUE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 103:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = m_nUMaxY = m_nVMaxY = 255;
					m_nYMinY = m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
		case 110:
			m_bSyncPosition = !m_bSyncPosition;
			break;
		}
	}
	else if (m_rectV.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		if (m_bDrawRGB)
		{
			SubMenu.AppendMenu(MF_STRING,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED,103, "RGB Space");
		}
		else
		{
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?0:MFS_CHECKED,101, "YCbCr Space");
			SubMenu.AppendMenu(MF_STRING | m_bDrawHSV?MFS_CHECKED:0,102, "HSV Space");
			SubMenu.AppendMenu(MF_STRING,103, "RGB Space");
		}
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING | m_bSyncPosition?MFS_CHECKED:0,110, "Sync Position");

		RECT rect;
		GetWindowRect(&rect);

		switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
			case 101:
				if (m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nUMaxY = m_nVMaxY = 240;
					m_nYMinY = m_nUMinY = m_nVMinY = 16;
					m_bDrawHSV = FALSE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 102:
				if (!m_bDrawHSV || m_bDrawRGB)
				{
					m_nYMaxY = 235;
					m_nYMinY = 16;
					m_nUMaxY = 112;
					m_nUMinY = 0;
					m_nVMaxY = 360;
					m_nVMinY = 0;
					m_bDrawHSV = TRUE;
					m_bDrawRGB = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
			case 103:
				if (!m_bDrawRGB)
				{
					m_nYMaxY = m_nUMaxY = m_nVMaxY = 255;
					m_nYMinY = m_nUMinY = m_nVMinY = 0;
					m_bDrawRGB = TRUE;
					m_bDrawHSV = FALSE;

					SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
					SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
					SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
					SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
					SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
					SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);

					DrawY();
					DrawU();
					DrawV();
				}
				break;
		case 110:
			m_bSyncPosition = !m_bSyncPosition;
			break;
		}
	}
	
	CDialog::OnRButtonDown(nFlags, point);
}


void CAdiAnalyzeDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectY.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nYMinX = m_nMinX;
		m_nYMaxX = m_nMaxX;
		m_nYMinY = 16;
		m_nYMaxY = 235;

		SetDlgItemInt(IDC_STATIC_Y_MAX, m_nYMaxY);
		SetDlgItemInt(IDC_STATIC_Y_MIN, m_nYMinY);
		SetDlgItemInt(IDC_STATIC_Y_MAX_X, m_nYMaxX);
		SetDlgItemInt(IDC_STATIC_Y_MIN_X, m_nYMinX);

		DrawY();
	}
	else if (m_rectU.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nUMinX = m_nMinX;
		m_nUMaxX = m_nMaxX;
		if (!m_bDrawHSV)
		{
			m_nUMinY = 16;
			m_nUMaxY = 240;
		}
		else
		{
			m_nUMinY = 0;
			m_nUMaxY = 112;
		}

		SetDlgItemInt(IDC_STATIC_U_MAX, m_nUMaxY);
		SetDlgItemInt(IDC_STATIC_U_MIN, m_nUMinY);
		SetDlgItemInt(IDC_STATIC_U_MAX_X, m_nUMaxX);
		SetDlgItemInt(IDC_STATIC_U_MIN_X, m_nUMinX);

		DrawU();
	}
	else if (m_rectV.PtInRect(point) && (GetKeyState(VK_MENU)<0))
	{
		m_nVMinX = m_nMinX;
		m_nVMaxX = m_nMaxX;
		if (!m_bDrawHSV)
		{
			m_nVMinY = 16;
			m_nVMaxY = 240;
		}
		else
		{
			m_nVMinY = 0;
			m_nVMaxY = 360;
		}

		SetDlgItemInt(IDC_STATIC_V_MAX, m_nVMaxY);
		SetDlgItemInt(IDC_STATIC_V_MIN, m_nVMinY);
		SetDlgItemInt(IDC_STATIC_V_MAX_X, m_nVMaxX);
		SetDlgItemInt(IDC_STATIC_V_MIN_X, m_nVMinX);

		DrawV();
	}
	
	CDialog::OnLButtonDblClk(nFlags, point);
}

BOOL CAdiAnalyzeDlg::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message) 
{
	if (g_bCtrlDown && g_bCursorMove)
	{
		SetCursor(LoadCursor(NULL,IDC_SIZEALL));
		return TRUE;
	}
	
	return CDialog::OnSetCursor(pWnd, nHitTest, message);
}

void CAdiAnalyzeDlg::OnVirtualPanel() 
{
	g_pVirtualPanelDlg->ShowWindow(!g_pVirtualPanelDlg->IsWindowVisible());
	//g_pVirtualPanelDlg->EnableBorder(g_pVirtualPanelDlg->IsWindowVisible());
	g_pVirtualPanelDlg->EnableADIMark(g_pVirtualPanelDlg->IsWindowVisible(), g_pVirtualPanelDlg->IsWindowVisible());
}

void CAdiAnalyzeDlg::OnGfxFreeze() 
{
	char szText[32];
	GetDlgItemText(IDC_BTN_GFX_FREEZE, szText, 32);

	if (strcmp(szText, "Freeze Gfx") == 0)
	{
		GfxFreeze(TRUE);
	}
	else if (strcmp(szText, "Unfreeze Gfx") == 0)
	{
		GfxFreeze(FALSE);
	}
}

void CAdiAnalyzeDlg::GfxFreeze(BOOL bFreeze)
{
	if (bFreeze)
	{
		//Force ignore frmae 1 and 2 to prevent from flashing of line
		g_CFrmConnect->WriteRegByAddr(reg_vdi_bot_freeze, (g_CFrmConnect->ReadRegByAddr(reg_vdi_bot_freeze)&0xfffffcfc));
		//Force freeze input source
		g_CFrmConnect->WriteRegByAddr(0x58404000, (g_CFrmConnect->ReadRegByAddr(0x58404000)&0xfffffeff));
		SetDlgItemText(IDC_BTN_GFX_FREEZE, "Unfreeze Gfx");
	}
	else
	{
		//Force ignore frmae 1 and 2 to prevent from flashing of line
		g_CFrmConnect->WriteRegByAddr(0x584061a4, (g_CFrmConnect->ReadRegByAddr(0x584061a4)&0xfffcfcff)+0x030300);
		//Force freeze input source
		g_CFrmConnect->WriteRegByAddr(0x58404000, (g_CFrmConnect->ReadRegByAddr(0x58404000)&0xfffffeff)+0x100);
		SetDlgItemText(IDC_BTN_GFX_FREEZE, "Freeze Gfx");
	}
}

void CAdiAnalyzeDlg::SaveAdiData()
{
	CFileDialog dlg(FALSE, "txt", "AdiData.txt", OFN_OVERWRITEPROMPT, "ADi Data Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		FILE *fp;

		char szFile[MAX_PATH];
		int i, j;
		COLORYUVPT *ptYUV;
		COLORRGB *ptRGB;
		{
			CString szName = dlg.GetPathName();
			sprintf_s(szFile, "%s", (LPCTSTR)szName);
			fp = fopen(szFile, "w");
			if (fp == NULL) { AfxMessageBox("Open File Fail!"); return; }

			int nVaildCount = 0, *nPTCounts, nMaxCount = 0;
			nPTCounts = new int[m_nLoops];

			for ( j = 0; j < m_nLoops; j++)
			{
				nPTCounts[j] = m_YCCLoopList[j].GetCount();
				if (nPTCounts[j] > 0)
				{
					nVaildCount++;
					nMaxCount = max(nMaxCount, nPTCounts[j]);
					fprintf(fp, "Data%d\t\t\t\t\t", j);
				}
			}
			fprintf(fp, "\n");

			for ( j = 0; j < nVaildCount; j++)
			{
				if (m_bRGBSource[j])
					fprintf(fp, "H\tV\tR\tG\tB\t");
				else
					fprintf(fp, "H\tV\tY\tCb\tCr\t");
			}
			fprintf(fp, "\n");

			for (i = 0; i < nMaxCount; i++)
			{
				for ( j = 0; j < nVaildCount; j++)
				{
					if (i < nPTCounts[j])
					{
						ptYUV = (COLORYUVPT *)m_YCCLoopList[j].GetAt(m_YCCLoopList[j].FindIndex(i));
						ptRGB = (COLORRGB *)m_RGBLoopList[j].GetAt(m_RGBLoopList[j].FindIndex(i));
						if (m_bRGBSource[j])
							fprintf(fp, "%d\t%d\t%lf\t%lf\t%lf\t", ptYUV->nx, ptYUV->ny, ptRGB->dR, ptRGB->dG, ptRGB->dB);
						else
							fprintf(fp, "%d\t%d\t%lf\t%lf\t%lf\t", ptYUV->nx, ptYUV->ny, ptYUV->crYUV.dY, ptYUV->crYUV.dU, ptYUV->crYUV.dV);
					}
					else
						fprintf(fp, "\t\t\t\t\t\t");
				}
				fprintf(fp, "\n");
			}
			delete [] nPTCounts;

			fclose(fp);
		}
	}
}

void CALLBACK CAdiAnalyzeDlg::GetDataCall(CWnd* pParentWnd)
{
	CAdiAnalyzeDlg* pThis = (CAdiAnalyzeDlg*)pParentWnd;
	pThis->GetData();
}
