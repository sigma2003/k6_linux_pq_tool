/*
*SPDX-FileContributor:  FineTune implementation, modify the read/write register address and function
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "FineTuneDlg.h"
#include "GammaSelDlg.h"
#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CFineTuneDlg *m_pFineTune;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CFineTuneDlg dialog

CFineTuneDlg::CFineTuneDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CFineTuneDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CFineTuneDlg)
	m_nScaledType = DROP_SCALE_PIXEL;
	m_nDropColor = DROP_COLOR_WHITE;
	m_strMsg = _T("");
	m_strPercent = _T("0");
	//}}AFX_DATA_INIT

	m_pFineTune = (CFineTuneDlg *)this;

	memset(m_prgbOffset, 0, sizeof(m_prgbOffset));
	m_pStaticMsg = NULL;
	m_pProgress = NULL;
	m_pStaticPercent = NULL;

	m_dOffset = 0;
	m_nSmoothExt = 16;
	m_nIntervalStart = m_nIntervalEnd = 1;
	m_nRegionSize = 16; // 16, 32, 64
	m_nFocusItem = 0;
	m_nDoCount = 0;
	m_nToolTabIndexSel = 0;

	m_bMouseDown = FALSE;
	InitialQueue();
}

CFineTuneDlg::~CFineTuneDlg()
{
	RemoveAllQueue();
}


void CFineTuneDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFineTuneDlg)
	DDX_Control(pDX, IDC_TAB_FINETUNE_TOOL, m_ctrlTabFineTuneTool);
	DDX_Control(pDX, IDC_LIST_GAMMA_TABLE, m_ctrlListGamma);
	DDX_Control(pDX, IDC_STATIC_PERCENT, m_ctrlStaticPercent);
	DDX_Control(pDX, IDC_PROGRESS, m_ctrlProgress);
	DDX_Control(pDX, IDC_STATIC_MESSAGE, m_ctrlStaticMsg);
	DDX_Radio(pDX, IDC_RADIO_PIXEL, m_nScaledType);
	DDX_Radio(pDX, IDC_RADIO_WHITE, m_nDropColor);
	DDX_Text(pDX, IDC_STATIC_MESSAGE, m_strMsg);
	DDX_Text(pDX, IDC_STATIC_PERCENT, m_strPercent);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFineTuneDlg, CDialog)
	//{{AFX_MSG_MAP(CFineTuneDlg)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_MODIFY, OnModify)
	ON_NOTIFY(NM_CLICK, IDC_LIST_GAMMA_TABLE, OnClickGammaList)
	ON_BN_CLICKED(IDC_BTN_PATTERN, OnPattern)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_RADIO_GM_SRC_MEASURE, OnRadioGammaSrc)
	ON_BN_CLICKED(IDC_RADIO_PIXEL, OnRadioScaledGamma)
	ON_BN_CLICKED(IDC_BTN_PREV_INTERVAL, OnPrevInterval)
	ON_BN_CLICKED(IDC_BTN_NEXT_INTERVAL, OnNextInterval)
	ON_BN_CLICKED(IDC_BTN_DECREASE, OnScaleDecrease)
	ON_BN_CLICKED(IDC_BTN_INCREASE, OnScaleIncrease)
	ON_BN_CLICKED(IDC_BTN_LOAD_GAMMA, OnLoadGamma)
	ON_BN_CLICKED(IDC_BTN_SAVE_GAMMA, OnSaveGamma)
	ON_BN_CLICKED(IDC_RADIO_WHITE, OnRadioColor)
	ON_BN_CLICKED(IDC_BTN_MEASURE_LVXY, OnMeasureLvXY)
	ON_BN_CLICKED(IDC_BTN_UPDATE_SCALE_GAMMA, OnUpdateScaleGamma)
	ON_BN_CLICKED(IDC_BTN_UPDATE_WHOLE_GAMMA, OnUpdateWholeGamma)
	ON_NOTIFY(NM_RCLICK, IDC_LIST_GAMMA_TABLE, OnRclickListGammaTable)
	ON_BN_CLICKED(IDC_BTN_INDEX_PATTERN, OnIndexPattern)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_FINETUNE_TOOL, OnSelchangeTabFinetuneTool)
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_MANUAL_GAMMA, OnManualGamma)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_RADIO_GM_SRC_TABLE, OnRadioGammaSrc)
	ON_BN_CLICKED(IDC_RADIO_CURVE, OnRadioScaledGamma)
	ON_BN_CLICKED(IDC_RADIO_RED, OnRadioColor)
	ON_BN_CLICKED(IDC_RADIO_GREEN, OnRadioColor)
	ON_BN_CLICKED(IDC_RADIO_BLUE, OnRadioColor)
	ON_BN_CLICKED(IDC_BTN_ADD_OFFSET, OnAddOffset)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BTN_READ_XML, &CFineTuneDlg::OnReadXml)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CFineTuneDlg message handlers

BOOL CFineTuneDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	m_ctrlTabFineTuneTool.InsertItem(0, "Smoothing");
	m_ctrlTabFineTuneTool.InsertItem(1, "Virtual Panel");
	m_dlgGammaSmooth.Create(IDD_DIALOG_GAMMA_SMOOTH, this);
	m_dlgGammaVirtualPanel.Create(IDD_DIALOG_GAMMA_VIRTUAL_PANEL, this);
	m_dlgGammaManual.Create(IDD_DIALOG_GAMMA_MANUAL, this);

	CRect rect;
	m_ctrlTabFineTuneTool.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabFineTuneTool.AdjustRect(FALSE, &rect);

	m_dlgGammaVirtualPanel.MoveWindow(&rect, FALSE);
	m_dlgGammaSmooth.MoveWindow(&rect, FALSE);
	m_dlgGammaSmooth.EnableWindow(TRUE);
	m_dlgGammaSmooth.ShowWindow(SW_SHOW);

	SetTableIndexSel(m_nToolTabIndexSel);
	
	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	CreateGammaTable();

	GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetWindowRect(&m_rectGamma);
	this->ScreenToClient(&m_rectGamma);

	GetDlgItem(IDC_SCALE_GAMMA_CURVE)->GetWindowRect(&m_rectScale);
	this->ScreenToClient(&m_rectScale);

	// Message
	m_pStaticMsg = &m_ctrlStaticMsg;
	m_pProgress = &m_ctrlProgress;
	m_pProgress->SetRange(0, 100);
	m_pStaticPercent = &m_ctrlStaticPercent;
	m_ctrlProgress.SetPos(atoi(m_strPercent));

	DrawMemDC();

	SetQueBtn();
	SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CFineTuneDlg::GetRegion(int nFocus, int nSize, int* piMinX, int* piMaxX, int* piMinY, int* piMaxY)
{
	double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];
	double dMinR, dMinG, dMinB, dMaxR, dMaxG, dMaxB;

	*piMinX = nFocus - nSize / 2;
	*piMaxX = nFocus + nSize / 2 - 1;

	if (*piMinX < 0)
	{
		*piMinX = 0;
		*piMaxX = *piMinX + nSize - 1;
	}
	else if (*piMaxX > GAMMA_LEVEL_TOTAL - 1)
	{
		*piMaxX = GAMMA_LEVEL_TOTAL - 1;
		*piMinX = *piMaxX - nSize + 1;
	}

	dMinR = g_prgbGamma[*piMaxX].dR;
	dMinG = g_prgbGamma[*piMaxX].dG;
	dMinB = g_prgbGamma[*piMaxX].dB;
	dMaxR = g_prgbGamma[*piMinX].dR;
	dMaxG = g_prgbGamma[*piMinX].dG;
	dMaxB = g_prgbGamma[*piMinX].dB;

	TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
	GetExtremeValue(dR, *piMinX, *piMaxX + 1, &dMaxR, &dMinR);
	GetExtremeValue(dG, *piMinX, *piMaxX + 1, &dMaxG, &dMinG);
	GetExtremeValue(dB, *piMinX, *piMaxX + 1, &dMaxB, &dMinB);

	*piMinY = (int)floor(min(dMinR, min(dMinG, dMinB)));
	*piMaxY = (int)ceil(max(dMaxR, max(dMaxG, dMaxB)));
}


void CFineTuneDlg::CreateGammaTable()
{
	LVITEM lvi;
	int nIndex = 0, nSize;
	CRect rectGammaList;

	m_ctrlListGamma.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	GetDlgItem(IDC_LIST_GAMMA_TABLE)->GetClientRect(&rectGammaList);
	nSize = (rectGammaList.Width() - 18) / 4;

	m_ctrlListGamma.InsertColumn(0, "Index", LVCFMT_LEFT, nSize);
	m_ctrlListGamma.InsertColumn(1, "Red", LVCFMT_LEFT, nSize);
	m_ctrlListGamma.InsertColumn(2, "Green", LVCFMT_LEFT, nSize);
	m_ctrlListGamma.InsertColumn(3, "Blue", LVCFMT_LEFT, nSize);

	m_ctrlListGamma.DeleteAllItems();
	while (nIndex < GAMMA_LEVEL_TOTAL)
	{
		lvi.mask =  LVIF_IMAGE;
		lvi.iItem = nIndex;

		lvi.iSubItem = 0;
		m_ctrlListGamma.InsertItem(&lvi); // Set index column
		
		lvi.iSubItem = 1;
		m_ctrlListGamma.SetItem(&lvi); // Set red column

		lvi.iSubItem = 2;
		m_ctrlListGamma.SetItem(&lvi); // Set green column

		lvi.iSubItem = 3;
		m_ctrlListGamma.SetItem(&lvi); // Set blue column

		nIndex++;
	}
}

void CFineTuneDlg::SetEditItemData(int nItem) 
{
	TCHAR szBuf[16];

	m_ctrlListGamma.GetItemText(nItem, 0, szBuf, sizeof(szBuf));
	SetDlgItemText(IDC_STATIC_GAMMA_INDEX, szBuf);

	m_ctrlListGamma.GetItemText(nItem, 1, szBuf, sizeof(szBuf));
	SetDlgItemText(IDC_EDIT_GAMMA_R, szBuf);

	m_ctrlListGamma.GetItemText(nItem, 2, szBuf, sizeof(szBuf));
	SetDlgItemText(IDC_EDIT_GAMMA_G, szBuf);

	m_ctrlListGamma.GetItemText(nItem, 3, szBuf, sizeof(szBuf));
	SetDlgItemText(IDC_EDIT_GAMMA_B, szBuf);
}


void CFineTuneDlg::SetRadioGammaSrc(int nSrcType) 
{
	if (nSrcType == SELECT_TYPE_GM_MEASURE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_GM_SRC_MEASURE))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_GM_SRC_TABLE))->SetCheck(0);

		GetDlgItem(IDC_BTN_LOAD_GAMMA)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_LOAD_GAMMA)->ShowWindow(SW_HIDE);
	}
	else if (nSrcType == SELECT_TYPE_GM_USER)
	{
		((CButton*)GetDlgItem(IDC_RADIO_GM_SRC_MEASURE))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_GM_SRC_TABLE))->SetCheck(1);

		GetDlgItem(IDC_BTN_LOAD_GAMMA)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_LOAD_GAMMA)->ShowWindow(SW_SHOW);
	}
}


void CFineTuneDlg::SetRadioScale(int nScaleType) 
{
	if (nScaleType == DROP_SCALE_PIXEL)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PIXEL))->SetCheck(1);
		((CButton*)GetDlgItem(IDC_RADIO_CURVE))->SetCheck(0);
	}
	else if (nScaleType == DROP_SCALE_CURVE)
	{
		((CButton*)GetDlgItem(IDC_RADIO_PIXEL))->SetCheck(0);
		((CButton*)GetDlgItem(IDC_RADIO_CURVE))->SetCheck(1);
	}
}


void CFineTuneDlg::OnPaint() 
{
	char szText[32];
	CSize size;
	CRect rect;
	CPoint point;
	int nTopItem, nCountPerPage;

	CPaintDC dc(this); // device context for painting

	SetRadioGammaSrc(g_nGammaSrcType);

	SetGammaTableText();

	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	nCountPerPage = m_ctrlListGamma.GetCountPerPage();
	nTopItem = m_ctrlListGamma.GetTopIndex();
	m_ctrlListGamma.GetItemPosition(nTopItem, &point);

	GetDlgItem(IDC_LIST_GAMMA_TABLE)->GetClientRect(&rect);
	size.cx = rect.Width();
//	size.cy = ROUND((((m_nMinX+m_nMaxX)/2-7) - nTopItem) * (rect.Height() - point.y) / (double)nCountPerPage);
	size.cy = ROUND(((m_nFocusItem-7) - nTopItem) * (rect.Height() - point.y) / (double)nCountPerPage);
	m_ctrlListGamma.Scroll(size);

	SetEditItemData(m_nFocusItem);

	m_ctrlListGamma.SetSelectionMark(m_nFocusItem);
	m_ctrlListGamma.SetItemState(m_nFocusItem, LVIS_SELECTED, LVIS_SELECTED);

	_itoa(m_nSmoothExt, szText, 10);
	SetDlgItemText(IDC_EDIT_EXTENSION, szText);

	_itoa(m_nIntervalStart, szText, 10);
	SetDlgItemText(IDC_STATIC_INTERVAL_START, szText);

	_itoa(m_nIntervalEnd, szText, 10);
	SetDlgItemText(IDC_STATIC_INTERVAL_END, szText);

	_itoa(m_nMinX, szText, 10);
	SetDlgItemText(IDC_STATIC_SCALE_MIN_X, szText);

	_itoa(m_nMaxX, szText, 10);
	SetDlgItemText(IDC_STATIC_SCALE_MAX_X, szText);

	if (g_nGammaBit == 12)
		SetDlgItemText(IDC_STATIC_MAX_Y, "4092");
	else
		SetDlgItemText(IDC_STATIC_MAX_Y, "1023");

	if (g_nGammaBit == 12)
		_itoa(m_nMinY*4, szText, 10);
	else
		_itoa(m_nMinY, szText, 10);
	SetDlgItemText(IDC_STATIC_SCALE_MIN_Y, szText);

	if (g_nGammaBit == 12)
		_itoa(m_nMaxY*4, szText, 10);
	else
		_itoa(m_nMaxY, szText, 10);
	SetDlgItemText(IDC_STATIC_SCALE_MAX_Y, szText);

	_itoa(m_nRegionSize, szText, 10);
	SetDlgItemText(IDC_STATIC_REGION_SIZE, szText);

	DrawGammaTableCurve();
	DrawScaleGammaCurve();

	// Do not call CDialog::OnPaint() for painting messages
}


void CFineTuneDlg::DrawGammaTableCurve()
{
	int i;
	CPoint pt, ptStart, ptEnd;
	DPOINT dptValue, dptStart, dptEnd, dptMax, dptMin;
	CRect rect, rectScale;
	CDC* pDC=GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetDC();
	GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(192, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 192, 0));
	CPen penBlue(PS_SOLID, 2, RGB(0, 0, 192));
	CBrush brushYellow(RGB(96, 96, 0));

	// Draw entire region
	CPen* ppenOld;

	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCBK, 0, 0, SRCCOPY);

	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetTextColor(RGB(0,0,0));
	MemDC.DrawText("\nGamma Table Curve", rect ,DT_CENTER);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = GAMMA_LEVEL_TOTAL - 1;

	rect.DeflateRect(1, 1);

	// Draw R Curve
	ppenOld = MemDC.SelectObject(&penRed);

	dptValue.x = 0;
	dptValue.y = g_prgbGamma[0].dR;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
	{
		if (g_prgbGamma[i].dR != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dR;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw G Curve
	ppenOld = MemDC.SelectObject(&penGreen);

	dptValue.x = 0;
	dptValue.y = g_prgbGamma[0].dG;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_prgbGamma[i].dG != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dG;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw B Curve
	ppenOld = MemDC.SelectObject(&penBlue);

	dptValue.x = 0;
	dptValue.y = g_prgbGamma[0].dB;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_prgbGamma[i].dB != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dB;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw scale region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.y = GAMMA_LEVEL_TOTAL - 1;
	dptStart.x = m_nMinX;
	dptStart.y = m_nMinY;
	dptEnd.x = m_nMaxX;
	dptEnd.y = m_nMaxY;

	TransferValuePoint(&dptStart, dptMin, dptMax, &ptStart, rect, VALUE_TO_POINT);
	TransferValuePoint(&dptEnd, dptMin, dptMax, &ptEnd, rect, VALUE_TO_POINT);

	rectScale.left = ptStart.x;
	rectScale.right = ptEnd.x;
	rectScale.top = ptEnd.y;
	rectScale.bottom = ptStart.y;
	MemDC.FrameRect(&rectScale, &brushYellow);

	GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_GAMMA_TABLE_CURVE)->ReleaseDC(pDC);	
}


void CFineTuneDlg::DrawScaleGammaCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_SCALE_GAMMA_CURVE)->GetDC();
	GetDlgItem(IDC_SCALE_GAMMA_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(192, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 192, 0));
	CPen penBlue(PS_SOLID, 2, RGB(0, 0, 192));
	CBrush brushRed(RGB(192, 0, 0));
	CBrush brushGreen(RGB(0, 192, 0));
	CBrush brushBlue(RGB(0, 0, 192));

	// Draw entire region
	CPen* ppenOld;

	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCBK, 0, 0, SRCCOPY);

	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	MemDC.SetTextColor(RGB(0,0,0));
	MemDC.DrawText("\nGamma Table Curve", rect ,DT_CENTER);

	// Set max and min value of region
	dptMin.x = m_nMinX;
	dptMin.y = m_nMinY;
	dptMax.x = m_nMaxX;
	dptMax.y = m_nMaxY;

	rect.DeflateRect(1, 1);

	// Draw R Curve
	ppenOld = MemDC.SelectObject(&penRed);

	dptValue.x = m_nMinX;
	dptValue.y = g_prgbGamma[m_nMinX].dR;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = m_nMinX ; i <= m_nMaxX ; i++)
	{
		if (g_prgbGamma[i].dR != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dR;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);

			if ((i == m_nFocusItem) && (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_RED == m_nDropColor))
			{
				if (i == 0)
					rectPoint = CRect(pt.x, pt.y - 4, pt.x + 4, pt.y);
				else if (i == GAMMA_LEVEL_TOTAL - 1)
					rectPoint = CRect(pt.x - 4, pt.y, pt.x, pt.y + 4);
				else
					rectPoint = CRect(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);

				MemDC.FillRect(&rectPoint, &brushRed);
			}
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw G Curve
	ppenOld = MemDC.SelectObject(&penGreen);

	dptValue.x = m_nMinX;
	dptValue.y = g_prgbGamma[m_nMinX].dG;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = m_nMinX ; i <= m_nMaxX ; i++)
	{
		if (g_prgbGamma[i].dG != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dG;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);

			if ((i == m_nFocusItem) && (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_GREEN == m_nDropColor))
			{
				if (i == 0)
					rectPoint = CRect(pt.x, pt.y - 4, pt.x + 4, pt.y);
				else if (i == GAMMA_LEVEL_TOTAL - 1)
					rectPoint = CRect(pt.x - 4, pt.y, pt.x, pt.y + 4);
				else
					rectPoint = CRect(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);

				MemDC.FillRect(&rectPoint, &brushGreen);
			}
		}
	}

	MemDC.SelectObject(ppenOld);

	// Draw B Curve
	ppenOld = MemDC.SelectObject(&penBlue);

	dptValue.x = m_nMinX;
	dptValue.y = g_prgbGamma[m_nMinX].dB;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt);

	for (i = m_nMinX ; i <= m_nMaxX ; i++)
	{
		if (g_prgbGamma[i].dB != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_prgbGamma[i].dB;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			MemDC.LineTo(pt);

			if ((i == m_nFocusItem) && (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_BLUE == m_nDropColor))
			{
				if (i == 0)
					rectPoint = CRect(pt.x, pt.y - 4, pt.x + 4, pt.y);
				else if (i == GAMMA_LEVEL_TOTAL - 1)
					rectPoint = CRect(pt.x - 4, pt.y, pt.x, pt.y + 4);
				else
					rectPoint = CRect(pt.x - 2, pt.y - 2, pt.x + 2, pt.y + 2);

				MemDC.FillRect(&rectPoint, &brushBlue);
			}
		}
	}

	MemDC.SelectObject(ppenOld);

	GetDlgItem(IDC_SCALE_GAMMA_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_SCALE_GAMMA_CURVE)->ReleaseDC(pDC);	
}


void CFineTuneDlg::SetGammaTableText()
{
	if (g_prgbGamma == NULL) return;

	int nIndex = 0;
	char szText[16];

	while (nIndex < GAMMA_LEVEL_TOTAL)
	{
		sprintf_s(szText, "%d", nIndex);
		m_ctrlListGamma.SetItemText(nIndex, 0, szText);

		if (g_nGammaBit == 12)
		{
			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dR*4));
			m_ctrlListGamma.SetItemText(nIndex, 1, szText);

			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dG*4));
			m_ctrlListGamma.SetItemText(nIndex, 2, szText);

			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dB*4));
			m_ctrlListGamma.SetItemText(nIndex, 3, szText);
		}
		else
		{
			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dR));
			m_ctrlListGamma.SetItemText(nIndex, 1, szText);

			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dG));
			m_ctrlListGamma.SetItemText(nIndex, 2, szText);

			sprintf_s(szText, "%d", ROUND(g_prgbGamma[nIndex].dB));
			m_ctrlListGamma.SetItemText(nIndex, 3, szText);
		}

		nIndex++;
	}

	m_dlgGammaSmooth.SetGammaTableText();
}


void CFineTuneDlg::OnModify() 
{
	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect)
	{
		SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		return;
	}

	unsigned long ulData = 0;
	int nR, nG, nB;

	nR = GetDlgItemInt(IDC_EDIT_GAMMA_R);
	nG = GetDlgItemInt(IDC_EDIT_GAMMA_G);
	nB = GetDlgItemInt(IDC_EDIT_GAMMA_B);

	if (g_nGammaBit == 12)
	{		
		m_prgbOffset[m_nFocusItem].dR = (double)nR/4 - g_prgbGamma[m_nFocusItem].dR;
		g_prgbGamma[m_nFocusItem].dR = (double)nR/4;

		m_prgbOffset[m_nFocusItem].dG = (double)nG/4 - g_prgbGamma[m_nFocusItem].dG;
		g_prgbGamma[m_nFocusItem].dG = (double)nG/4;

		m_prgbOffset[m_nFocusItem].dB = (double)nB/4 - g_prgbGamma[m_nFocusItem].dB;
		g_prgbGamma[m_nFocusItem].dB = (double)nB/4;

		if (m_nFocusItem%2 == 0)
		{
			ulData= (nR/4) * 1024 * 1024 + (nG/4) * 1024 + (nB/4);
			g_CFrmConnect->WriteRegByAddr(0x5840c080, m_nFocusItem);
			g_CFrmConnect->WriteRegByAddr(0x5840c084, ulData);
			int nROffSet = (ROUND(g_prgbGamma[m_nFocusItem+1].dR*4)-nR) & 0x000000ff;
			int nGOffSet = (ROUND(g_prgbGamma[m_nFocusItem+1].dG*4)-nG) & 0x000000ff;
			int nBOffSet = (ROUND(g_prgbGamma[m_nFocusItem+1].dB*4)-nB) & 0x000000ff;
			g_CFrmConnect->WriteRegByAddr(0x5840c084, (nR%4*256+nROffSet)*1024*1024 + (nG%4*256+nROffSet)*1024 + (nB%4*256+nROffSet));
		}
		else
		{
			g_CFrmConnect->WriteRegByAddr(0x5840c080, m_nFocusItem);
			int nROffSet = (nR-ROUND(g_prgbGamma[m_nFocusItem-1].dR*4)) & 0x000000ff;
			int nGOffSet = (nG-ROUND(g_prgbGamma[m_nFocusItem-1].dG*4)) & 0x000000ff;
			int nBOffSet = (nB-ROUND(g_prgbGamma[m_nFocusItem-1].dB*4)) & 0x000000ff;
			ulData=(ROUND(g_prgbGamma[m_nFocusItem-1].dR*4)%4*256+nROffSet)*1024*1024 + (ROUND(g_prgbGamma[m_nFocusItem-1].dG*4)%4*256+nROffSet)*1024 + (ROUND(g_prgbGamma[m_nFocusItem-1].dB*4)%4*256+nROffSet);
			g_CFrmConnect->WriteRegByAddr(0x5840c084, ulData);
		}
	}
	else
	{
		m_prgbOffset[m_nFocusItem].dR = nR - g_prgbGamma[m_nFocusItem].dR;
		g_prgbGamma[m_nFocusItem].dR = nR;

		m_prgbOffset[m_nFocusItem].dG = nG - g_prgbGamma[m_nFocusItem].dG;
		g_prgbGamma[m_nFocusItem].dG = nG;

		m_prgbOffset[m_nFocusItem].dB = nB - g_prgbGamma[m_nFocusItem].dB;
		g_prgbGamma[m_nFocusItem].dB = nB;

		ulData= nG * 1024 * 1024 + nB * 1024 + nR;
		g_CFrmConnect->WriteRegByAddr(0x5840c080, m_nFocusItem);
		g_CFrmConnect->WriteRegByAddr(0x5840c084, ulData);
	}

	AddQueue();
	Invalidate(FALSE);
}


void CFineTuneDlg::OnClickGammaList(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	m_nFocusItem = pNMListView->iItem;
	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);
	m_nIntervalStart = m_nMinX / m_nRegionSize + 1;
	m_nIntervalEnd = m_nMaxX / m_nRegionSize + 1;
	Invalidate(FALSE);

	*pResult = 0;
}


void CFineTuneDlg::OnPattern() 
{
	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect)
	{
		SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		return;
	}

	int nR, nG, nB;

	nR = GetDlgItemInt(IDC_EDIT_GAMMA_R);
	nG = GetDlgItemInt(IDC_EDIT_GAMMA_G);
	nB = GetDlgItemInt(IDC_EDIT_GAMMA_B);

	g_CFrmConnect->WriteRegByAddr(0x5840c054, (g_CFrmConnect->ReadRegByAddr(0x5840c054) & 0xff000000) + (nR>>2)*256*256 + (nB>>2)*256 + (nG>>2));
	g_CFrmConnect->WriteRegByAddr(0x5840c05c, (g_CFrmConnect->ReadRegByAddr(0x5840c05c) & 0xff00) + (nR%4)*256*256 + (nB%4)*256 + (nG%4));

}

void CFineTuneDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint, dptMax, dptMin;

	if (m_rectGamma.PtInRect(point)) // Gamma table
	{
		dptMin.x = 0;
		dptMin.y = 0;
		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.y = GAMMA_LEVEL_TOTAL - 1;

		TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectGamma, POINT_TO_VALUE);

		m_nFocusItem = ROUND(dpoint.x);
		GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);
		m_nIntervalStart = m_nMinX / m_nRegionSize + 1;
		m_nIntervalEnd = m_nMaxX / m_nRegionSize + 1;

		Invalidate(FALSE);
	}
	else if (m_rectScale.PtInRect(point)) // Scale gamma table
	{
		m_bMouseDown = TRUE;

		dptMin.x = m_nMinX;
		dptMin.y = m_nMinY;
		dptMax.x = m_nMaxX;
		dptMax.y = m_nMaxY;

		TransferValuePoint(&m_dptSGHit, dptMin, dptMax, &point, m_rectScale, POINT_TO_VALUE);
		memcpy(&m_dptStart, &m_dptSGHit, sizeof(DPOINT));
		m_ctrlListGamma.SetFocus();
		Invalidate(FALSE);
	}

	CDialog::OnLButtonDown(nFlags, point);
}


void CFineTuneDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (g_bThreadRunning) return; // Add by Ren

	DPOINT dpoint, dptMax, dptMin;
	double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];

	if (m_rectScale.PtInRect(point)) // Scale gamma table
	{
		if (m_bMouseDown)
		{
			dptMin.x = m_nMinX;
			dptMin.y = m_nMinY;
			dptMax.x = m_nMaxX;
			dptMax.y = m_nMaxY;

			TransferValuePoint(&dpoint, dptMin, dptMax, &point, m_rectScale, POINT_TO_VALUE);
			m_dOffset = dpoint.y - m_dptSGHit.y;
			if (((m_dOffset >= 1 || m_dOffset <= -1) && g_nGammaBit != 12) || ((m_dOffset >= 0.25 || m_dOffset <= -0.25) && g_nGammaBit == 12))
			{
				TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);

				if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_RED == m_nDropColor)
					UpdateGammaTable(m_nFocusItem, dR[m_nFocusItem] + m_dOffset, dR);

				if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_GREEN == m_nDropColor)
					UpdateGammaTable(m_nFocusItem, dG[m_nFocusItem] + m_dOffset, dG);

				if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_BLUE == m_nDropColor)
					UpdateGammaTable(m_nFocusItem, dB[m_nFocusItem] + m_dOffset, dB);

				TransferOut(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);

				m_dptSGHit = dpoint;

				Invalidate(FALSE);
			}
		}
	}
	else
	{
		if (m_bMouseDown)
		{
			double dOffset = m_dptSGHit.y - m_dptStart.y;
			if (((dOffset >= 1 || dOffset <= -1) && g_nGammaBit != 12) || ((dOffset >= 0.25 || dOffset <= -0.25) && g_nGammaBit == 12))
				AddQueue();
			m_bMouseDown = FALSE;
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}


void CFineTuneDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_bMouseDown)
	{
		Invalidate(FALSE);
		double dOffset = m_dptSGHit.y - m_dptStart.y;
		if (((dOffset >= 1 || dOffset <= -1) && g_nGammaBit != 12) || ((dOffset >= 0.25 || dOffset <= -0.25) && g_nGammaBit == 12))
			AddQueue();
		m_dOffset = 0;
		m_bMouseDown = FALSE;
	}

// 	if (m_rectScale.PtInRect(point)) // Scale gamma table
// 	{
// 
// 	}
	
	CDialog::OnLButtonUp(nFlags, point);
}


void CFineTuneDlg::UpdateGammaTable(int nIndex, double dValue, double* pdGamma) 
{
	int i;
	int x1, y1, x2, y2, x3, y3;
	double A, B, C, D, E, F;
	double a, b;
	double dNewValue;

	if (dValue < 0) dValue = 0;
	if (dValue > GAMMA_LEVEL_TOTAL-1) dValue = GAMMA_LEVEL_TOTAL-1;
	if (m_nScaledType == DROP_SCALE_PIXEL)
	{
		if (g_nGammaBit == 12)
			pdGamma[nIndex] = (double)ROUND(dValue*4)/4;
		else
			pdGamma[nIndex] = ROUND(dValue);

		if (nIndex > g_nPatternLevel)
			pdGamma[nIndex] = pdGamma[g_nPatternLevel];
	}
	else if (m_nScaledType == DROP_SCALE_CURVE)
	{
		x1 = m_nMinX;
		y1 = (int)pdGamma[m_nMinX];

		x2 = nIndex;
		y2 = ROUND(dValue);

		x3 = m_nMaxX;
		y3 = (int)pdGamma[m_nMaxX];

		A = pow((double)(x3 - x1), (double)2);
		B = x3 - x1;
		C = pow((double)(x2 - x1), (double)2);
		D = x2 - x1;
		E = y3 - y1;
		F = y2 - y1;

		a = ((B * F) - (D * E)) / ((B * C) - (D * A));
		b = (E - A * a) / B;

		for (i = x1; i <= x3; i++)
		{
			dNewValue = a * pow((double)(i - x1), (double)2) + b * (i - x1) + y1;

			if (dNewValue > GAMMA_LEVEL_TOTAL - 1)
			{
				pdGamma[i] = GAMMA_LEVEL_TOTAL - 1;
			} 
			else if (dNewValue < 0)
			{
				pdGamma[i] = 0;
			}
			else
			{
				if (i == x2)
				{
					if  (g_nGammaBit == 12)
						pdGamma[i] = (double)ROUND(dValue*4)/4;
					else
						pdGamma[i] = ROUND(dValue);
				}
				else
				{
					if  (g_nGammaBit == 12)
						pdGamma[i] = (double)ROUND(dNewValue*4)/4;
					else
						pdGamma[i] = ROUND(dNewValue);
				}
			}
		}
	}
}

BOOL CFineTuneDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	char szText[32];
	int nIndex = 0;

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			break;
		case EN_CHANGE:
			if (nCtrlID == IDC_EDIT_EXTENSION)
			{
				GetDlgItemText(IDC_EDIT_EXTENSION, szText, 32);
				m_nSmoothExt = atoi(szText);
			}
			break;
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;

			break;
	}
	
	return CDialog::OnCommand(wParam, lParam);
}

// Modify by Ren begin
// Multi Thread
void CFineTuneDlg::OnRadioGammaSrc() 
{
	if (g_bThreadRunning) return; // Add by Ren

	HANDLE hRadioGammaSrc;
	g_bThreadRunning = TRUE;
	hRadioGammaSrc = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::RadioGammaSrcFunc , (LPVOID)this , 0 , 0);	
	if (hRadioGammaSrc != NULL)
	{
			CloseHandle(hRadioGammaSrc);
	}
}
// Modify by Ren end

// Add by Ren begin
unsigned __stdcall CFineTuneDlg::RadioGammaSrcFunc(LPVOID arg) 
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	if (((CButton*)apThis->GetDlgItem(IDC_RADIO_GM_SRC_MEASURE))->GetCheck())
	{
		if (g_CFrmConnect->m_bTvConnect)
		{
			POSITION pos = g_rgbGammaList.GetTailPosition();
			if (pos != NULL)
			{
				ReadGamma(g_prgbGamma, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);

				apThis->AddQueue();
				apThis->Invalidate(FALSE);
				apThis->UpdateWindow();
			}
		}
		else
		{
			apThis->SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		}
		g_nGammaSrcType = SELECT_TYPE_GM_MEASURE;
	}
	else if (((CButton*)apThis->GetDlgItem(IDC_RADIO_GM_SRC_TABLE))->GetCheck())
	{
		g_nGammaSrcType = SELECT_TYPE_GM_USER;
	}

	apThis->SetRadioGammaSrc(g_nGammaSrcType);

	g_bThreadRunning = FALSE;

	return 0;
}
// Add by Ren end


void CFineTuneDlg::OnRadioScaledGamma() 
{
	if (((CButton*)GetDlgItem(IDC_RADIO_PIXEL))->GetCheck())
	{
		m_nScaledType = DROP_SCALE_PIXEL;
	}
	else if (((CButton*)GetDlgItem(IDC_RADIO_CURVE))->GetCheck())
	{
		m_nScaledType = DROP_SCALE_CURVE;
	}
}


void CFineTuneDlg::OnPrevInterval() 
{
	if (m_nIntervalStart == m_nIntervalEnd)
	{
		// Start
		if ((m_nIntervalStart > 1) && (m_nIntervalStart <= GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalStart--;
		}
		else if (m_nIntervalStart <= 1)
		{
			m_nIntervalStart = 1;
		}
	}
	else
	{
		// Start
		if ((m_nIntervalStart > 1) && (m_nIntervalStart <= GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalStart--;
		}
		else if (m_nIntervalStart <= 1)
		{
			m_nIntervalStart = 1;
		}

		// End
		if ((m_nIntervalEnd > 1) && (m_nIntervalEnd <= GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalEnd--;
		}
		else if (m_nIntervalEnd <= 1)
		{
			m_nIntervalEnd = 1;
		}
	}

	if (m_nIntervalStart == m_nIntervalEnd)
	{
		if (m_nIntervalStart == 1)
			m_nFocusItem = 0;
	}
	else
	{
		m_nFocusItem = m_nIntervalStart * m_nRegionSize;
	}

//	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	Invalidate(FALSE);
}


void CFineTuneDlg::OnNextInterval() 
{
	if (m_nIntervalStart == m_nIntervalEnd)
	{
		// End
		if ((m_nIntervalEnd >= 1) && (m_nIntervalEnd < GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalEnd++;
		}
		else if (m_nIntervalEnd >= GAMMA_LEVEL_TOTAL / m_nRegionSize)
		{	
			m_nIntervalEnd = GAMMA_LEVEL_TOTAL / m_nRegionSize;
		}
	}
	else
	{
		// Start
		if ((m_nIntervalStart >= 1) && (m_nIntervalStart < GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalStart++;
		}
		else if (m_nIntervalStart >= GAMMA_LEVEL_TOTAL / m_nRegionSize)
		{	
			m_nIntervalStart = GAMMA_LEVEL_TOTAL / m_nRegionSize;
		}

		// End
		if ((m_nIntervalEnd >= 1) && (m_nIntervalEnd < GAMMA_LEVEL_TOTAL / m_nRegionSize))
		{
			m_nIntervalEnd++;
		}
		else if (m_nIntervalEnd >= GAMMA_LEVEL_TOTAL / m_nRegionSize)
		{	
			m_nIntervalEnd = GAMMA_LEVEL_TOTAL / m_nRegionSize;
		}
	}

	if (m_nIntervalStart == m_nIntervalEnd)
	{	
		if (m_nIntervalEnd == GAMMA_LEVEL_TOTAL / m_nRegionSize)
			m_nFocusItem = GAMMA_LEVEL_TOTAL - 1;
	}
	else
	{
		m_nFocusItem = m_nIntervalStart * m_nRegionSize;
	}

//	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	Invalidate(FALSE);
}


void CFineTuneDlg::OnScaleDecrease() 
{
	if ((m_nRegionSize > 8) && (m_nRegionSize <= 1024))
	{
		if (m_nRegionSize <= 64)
			m_nRegionSize = m_nRegionSize / 2;
		else
			m_nRegionSize -= 32;
	}
	else if (m_nRegionSize <= 8)
		m_nRegionSize = 8;
	else if (m_nRegionSize > 1024)
		m_nRegionSize = 1024;

//	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	Invalidate(FALSE);
}


void CFineTuneDlg::OnScaleIncrease() 
{
	if ((m_nRegionSize >= 8) && (m_nRegionSize < 1024))
	{
		if (m_nRegionSize <= 32)
			m_nRegionSize = m_nRegionSize * 2;
		else
			m_nRegionSize += 32;
	}
	else if (m_nRegionSize < 8)
		m_nRegionSize = 8;
	else if (m_nRegionSize >= 1024)
		m_nRegionSize = 1024;

//	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);

	Invalidate(FALSE);
}

// Multi Thread


void CFineTuneDlg::OnLoadGamma() 
{
	if (g_bThreadRunning) return;

	// Thread begin
	HANDLE hLoadGamma;
	g_bThreadRunning = TRUE;
	hLoadGamma = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::LoadGammaFunc , (LPVOID)this , 0 , 0);	
	if (hLoadGamma != NULL)
	{
		CloseHandle(hLoadGamma);
	}
}

unsigned __stdcall CFineTuneDlg::LoadGammaFunc(LPVOID arg)
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	BOOL bLoadSuccess = TRUE;
	char szFile[256];
	CFileDialog dlg(TRUE, "xml", "Gamma.xml", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", apThis);
	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		if(strstr(szFile,".xml") != NULL)
		{
			xml_document doc;
			if (!doc.load_file(szFile)) 
			{
				AfxMessageBox(_T("Load Gamma xml Fail for get size!"));
				return 0;
			}
			xml_node root = doc.child("root");
			xml_node gammatable = root.last_child();
			if(strcmp(gammatable.attribute("Name").value(),"GammaTable")==0)
			{
				LoadGammaTableXml(szFile, g_prgbGamma);
			}
			else if(strcmp(gammatable.attribute("Name").value(), "tab_idx_7") == 0 ||strcmp(gammatable.attribute("Name").value(),"tab_idx_2")==0)
			{
				CGammaSelDlg dlg;
				LoadGammaTableXml(szFile, g_prgbGamma, dlg.DoModal());
			}
			else
			{
				AfxMessageBox("File size error! Maybe not gamma table file!!");
				bLoadSuccess = FALSE;
			}
		}
		if (bLoadSuccess) apThis->AddQueue();
		apThis->Invalidate(FALSE);
		apThis->UpdateWindow();

		if (g_CFrmConnect->m_bTvConnect)
		{
			WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);
		}
		else
		{
			apThis->SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		}
	}
	g_bThreadRunning = FALSE;
	return 0;
}

void CFineTuneDlg::OnSaveGamma() 
{
	if (g_bThreadRunning) return; 

	CString szName;
	char szFile[256], szFileDrv[256], szFileXml[256];

	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		szName = dlg.GetPathName();

		sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));

		SaveGammaTable(szFile, szFileDrv, szFileXml, g_prgbGamma);
	}
}

void CFineTuneDlg::SetRadioScaleColor(int nDropColorSel) 
{
	m_nDropColor = nDropColorSel;
	UpdateData(FALSE);
}


void CFineTuneDlg::OnRadioColor() 
{
	UpdateData(TRUE);
	Invalidate(FALSE);	
}


// Modify by Ren begin
// Multi Thread
void CFineTuneDlg::OnMeasureLvXY() 
{
		if (g_bThreadRunning) return;

		HANDLE hMeasureLvXY;
		g_bThreadRunning = TRUE;
		hMeasureLvXY = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::MeasureLvXYFunc , (LPVOID)this , 0 , 0);	
		if (hMeasureLvXY != NULL)
		{
			CloseHandle(hMeasureLvXY);
		}
}
// Modify by Ren end

// Add by Ren begin
unsigned __stdcall CFineTuneDlg::MeasureLvXYFunc(LPVOID arg)
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	// Start Measure
	if (g_bCAConnect && g_CFrmConnect->m_bTvConnect)
	{
		//		CHROMATICITY* pcmMeasure;
		char szMsg[256], szPos[16];
		int nPos, nInterval = 0, nIndex = 0;
		int nStep = GAMMA_LEVEL_TOTAL / g_nInterval;
		double dx[GAMMA_LEVEL_TOTAL], dy[GAMMA_LEVEL_TOTAL], dY[GAMMA_LEVEL_TOTAL];
		bool bMatrixFixInput = FALSE, bBypassMatrix = FALSE;

		// Remote CA-210 On
		//g_CA.Enable_Measurement(TRUE);

		unsigned long ulTemp; 
		ulTemp = g_CFrmConnect->ReadRegByAddr(0x5840c0e4)&0xff000000;
		bMatrixFixInput = ulTemp & 0x1;
		if (!bMatrixFixInput)
		{
			g_CFrmConnect->WriteRegByAddr(0x5840c0e4, (ulTemp&0xfeffffff)+0x1000000); // Matrix fix input
		}
		ulTemp = g_CFrmConnect->ReadRegByAddr(0x5840c6ac) & 0xff00;
		bBypassMatrix = ulTemp & 0x1;
		if (!bBypassMatrix) g_CFrmConnect->WriteRegByAddr(0x5840c6ac, (ulTemp&0xfffffeff)+0x100); // Bypass YCC2RGB Matrix
		apThis->m_pStaticMsg->SetWindowText("Start measure panel ..");

		//SetLvxyCalMode for CA410
		//g_CA.SetxyLvMode();
		//Sleep(100);
		g_CFrmConnect->WriteRegByAddr(0x5840c090, g_CFrmConnect->ReadRegByAddr(0x5840c090)&0xfffffeff+0); // Enable Gamma Table effect
		g_CFrmConnect->WriteRegByAddr(0x5840c000, (g_CFrmConnect->ReadRegByAddr(0x5840c000)&0xfffffcff)+g_nDitheringBit<<8); // Enable dithering effect
		// Capture panel chromaticity
		ResetData((LPVOID*)&g_pcmMeasureFineTune, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL, -1);

		while (nInterval < g_nInterval)
		{
			nIndex = nStep * nInterval;
			GetChromaticity(nIndex, nIndex, nIndex, &g_pcmMeasureFineTune[nIndex]);

			// Show percentage message
			nPos = nIndex * 100 / GAMMA_LEVEL_TOTAL;
			sprintf_s(szPos, "%d", nPos);
			sprintf_s(szMsg, "Measure panel : Index = %d, x = %lf, y = %lf, Y = %lf", nIndex, g_pcmMeasureFineTune[nIndex].dx, g_pcmMeasureFineTune[nIndex].dy, g_pcmMeasureFineTune[nIndex].dY);

			apThis->m_pProgress->SetPos(nPos);
			apThis->m_pStaticPercent->SetWindowText(szPos);
			apThis->m_pStaticMsg->SetWindowText(szMsg);

			nInterval++;
		}

		TransferIn(g_pcmMeasureFineTune, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);
		Interpolation(dx, nStep);
		Interpolation(dy, nStep);
		Interpolation(dY, nStep);
		TransferOut(g_pcmMeasureFineTune, dx, dy, dY, DATA_TYPE_LVXY, GAMMA_LEVEL_TOTAL);

		if (!bMatrixFixInput)
		{
			g_CFrmConnect->WriteRegByAddr(0x5840c0e4, (g_CFrmConnect->ReadRegByAddr(0x5840c0e4)&0xfeffffff)+0); // Matrix fix input
		}
		if (!bBypassMatrix) g_CFrmConnect->WriteRegByAddr(0x5840c6ac, (g_CFrmConnect->ReadRegByAddr(0x5840c6ac)&0xfffffeff)+0); // Bypass YCC2RGB Matrix
		// Remote CA-210 Off
		//if (g_bCAConnect) g_CA.Enable_Measurement(FALSE);

		g_bExcelRunning = TRUE;
		Excel_Init();
		Excel_CreateWorkBook(&g_pexBook, &g_pexSheets, 0);
		apThis->SetExcelResult(g_pexSheets, g_pcmMeasureFineTune);
		apThis->SaveExcelFile(g_pexBook);
		Excel_Destroy();
		g_bExcelRunning = FALSE;

		sprintf_s(szPos, "100");
		apThis->m_pProgress->SetPos(100);
		apThis->m_pStaticPercent->SetWindowText(szPos);
		apThis->m_pStaticMsg->SetWindowText("End measure panel!");
		g_nCurrentPosition = g_nMaxPosition;
	}
	else
	{
		char szBuf[256];
		sprintf_s(szBuf, "Connection State : CA=%d, TV=%d", g_bCAConnect, g_CFrmConnect->m_bTvConnect);
		apThis->m_pStaticMsg->SetWindowText(szBuf);
	}

	g_bThreadRunning = FALSE;
	return 0;
}
// Add by Ren end

// Modify by Ren begin
void CFineTuneDlg::SetExcelResult(Worksheets* pexSheets, CHROMATICITY* pcmMeasure)
{
	int i;
	double dx, dy, dY;
	int nStep = GAMMA_LEVEL_TOTAL / g_nInterval;

	g_pexSheet->AttachDispatch(pexSheets->GetItem(COleVariant((short)1))); // Get each sheet

	COleSafeArray saRet;
	DWORD numElements[2];
	long index[2];

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A1"), COleVariant("A1")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1), COleVariant((short)5)));
	numElements[0]= 1;   //Number of rows in the range.
	numElements[1]= 5;

	saRet.Create(VT_BSTR, 2, numElements);

	VARIANT v;
	CString s;
	VariantInit(&v);
	v.vt = VT_BSTR;

	index[0] = 0;
	index[1] = 0;

	s = "Index";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "xm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "ym";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Lvm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);
	(index[1])++;

	s = "Tm";
	v.bstrVal = s.AllocSysString();
	saRet.PutElement(index, v.bstrVal);
	SysFreeString(v.bstrVal);

	VariantClear(&v);
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();

	g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("A2"), COleVariant("A2")));
	g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)5)));
	numElements[0]= 1024;   //Number of rows in the range.
	numElements[1]= 5;   //Number of columns in the range.
	saRet.Create(VT_R8, 2, numElements);

	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
	{
		double dIndex;
		double dT;

//		if (i % nStep == 0)
//		{
			dx = pcmMeasure[i].dx;
			dy = pcmMeasure[i].dy;
			dY = pcmMeasure[i].dY;
			dT = pcmMeasure[i].lT;
//		}

		index[0] = i;

		index[1] = 0;
		dIndex = i;
		saRet.PutElement(index, &dIndex);
		(index[1])++;

		saRet.PutElement(index, &dx);
		(index[1])++;
		saRet.PutElement(index, &dy);
		(index[1])++;
		saRet.PutElement(index, &dY);
		(index[1])++;
		saRet.PutElement(index, &dT);
	}
	g_pexRange->SetValue2(COleVariant(saRet));
	saRet.Detach();
}

void CFineTuneDlg::SaveExcelFile(_Workbook* pexBook)
{
	char szFile[256];
	CFileDialog dlg(FALSE, "xls", "Measure.xls", OFN_OVERWRITEPROMPT, "Result Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		Excel_SaveFile(pexBook, szFile, FALSE);
	}
}

// Multi Thread
void CFineTuneDlg::OnUpdateScaleGamma() 
{
	if (g_bThreadRunning) return;
// 	else if (!Connect)
// 	{
// 		SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
// 		return;
// 	}


	// Thread begin
	HANDLE hUpdateScaleGamma;
	g_bThreadRunning = TRUE;
	hUpdateScaleGamma = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::UpdateScaleGammaFunc , (LPVOID)this , 0 , 0);	
	if (hUpdateScaleGamma != NULL)
	{
		CloseHandle(hUpdateScaleGamma);
	}
}

unsigned __stdcall CFineTuneDlg::UpdateScaleGammaFunc(LPVOID arg)
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	WriteGamma_1024(g_prgbGamma, apThis->m_nMinX, apThis->m_nMaxX, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);

	g_bThreadRunning = FALSE;
	return 0;
}
// Add by Ren end


BOOL CFineTuneDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) 
{
	NMHDR* pNMHDR = (LPNMHDR)lParam;

	if (m_pProgress)
	{
		if (pNMHDR->hwndFrom == m_pProgress->m_hWnd)
		{
			CRect rectProgress;
			GetDlgItem(IDC_PROGRESS)->GetWindowRect(&rectProgress);

			InvalidateRect(rectProgress);
			UpdateWindow();
		}
	}

	return CDialog::OnNotify(wParam, lParam, pResult);
}

BOOL CFineTuneDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_CHAR)
	{
		if (pMsg->wParam=='+' || pMsg->wParam=='=')
		{
			double dOffset = g_nGammaBit == 12?0.25:1;
			double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];
			TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_RED == m_nDropColor)
				UpdateGammaTable(m_nFocusItem, dR[m_nFocusItem] + dOffset, dR);
			
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_GREEN == m_nDropColor)
				UpdateGammaTable(m_nFocusItem, dG[m_nFocusItem] + dOffset, dG);
			
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_BLUE == m_nDropColor)
					UpdateGammaTable(m_nFocusItem, dB[m_nFocusItem] + dOffset, dB);
			TransferOut(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			Invalidate(FALSE);
		}
		else if (pMsg->wParam=='-')
		{
			double dOffset = g_nGammaBit == 12?-0.25:-1;
			double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];
			TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_RED == m_nDropColor)
				UpdateGammaTable(m_nFocusItem, dR[m_nFocusItem] + dOffset, dR);
			
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_GREEN == m_nDropColor)
				UpdateGammaTable(m_nFocusItem, dG[m_nFocusItem] + dOffset, dG);
			
			if (DROP_COLOR_WHITE == m_nDropColor || DROP_COLOR_BLUE == m_nDropColor)
				UpdateGammaTable(m_nFocusItem, dB[m_nFocusItem] + dOffset, dB);
			TransferOut(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			Invalidate(FALSE);
		}
		else if (pMsg->wParam=='r' || pMsg->wParam=='g' || pMsg->wParam=='b' || pMsg->wParam=='w')
		{
			double dOffset = g_nGammaBit == 12?-0.25:-1;
			double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];
			TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);

			if (pMsg->wParam == 'r' || pMsg->wParam == 'w')
				UpdateGammaTable(m_nFocusItem, dR[m_nFocusItem] + dOffset, dR);
			if (pMsg->wParam == 'g' || pMsg->wParam == 'w')
				UpdateGammaTable(m_nFocusItem, dG[m_nFocusItem] + dOffset, dG);
			if (pMsg->wParam == 'b' || pMsg->wParam == 'w')
				UpdateGammaTable(m_nFocusItem, dB[m_nFocusItem] + dOffset, dB);

			TransferOut(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			Invalidate(FALSE);
		}
		else if (pMsg->wParam=='R' || pMsg->wParam=='G' || pMsg->wParam=='B' || pMsg->wParam=='W')
		{
			double dOffset = g_nGammaBit == 12?0.25:1;
			double dR[GAMMA_LEVEL_TOTAL], dG[GAMMA_LEVEL_TOTAL], dB[GAMMA_LEVEL_TOTAL];
			TransferIn(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);

			if (pMsg->wParam == 'R' || pMsg->wParam == 'W')
				UpdateGammaTable(m_nFocusItem, dR[m_nFocusItem] + dOffset, dR);
			if (pMsg->wParam == 'G' || pMsg->wParam == 'W')
				UpdateGammaTable(m_nFocusItem, dG[m_nFocusItem] + dOffset, dG);
			if (pMsg->wParam == 'B' || pMsg->wParam == 'W')
				UpdateGammaTable(m_nFocusItem, dB[m_nFocusItem] + dOffset, dB);

			TransferOut(g_prgbGamma, dR, dG, dB, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL);
			Invalidate(FALSE);
		}
	}
	else if ((pMsg->hwnd == GetDlgItem(IDC_EDIT_GAMMA_R)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_GAMMA_G)->Detach()) ||
		(pMsg->hwnd == GetDlgItem(IDC_EDIT_GAMMA_B)->Detach()))
	{
		if (pMsg->wParam == VK_RETURN)
			OnModify();
	}
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
// 		else if (pMsg->wParam==VK_SUBTRACT || pMsg->wParam==VK_OEM_MINUS)
// 		{
// 			TRACE("Decrease Key Down triggered!!\n");
// 		}
// 		else if (pMsg->wParam==VK_ADD || pMsg->wParam==VK_OEM_PLUS)
// 		{
// 			TRACE("Increase Key Down triggered!!\n");
// 		}
	}
	else if (pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_SUBTRACT || pMsg->wParam==VK_OEM_MINUS || pMsg->wParam==VK_ADD || pMsg->wParam==VK_OEM_PLUS)
		{
			AddQueue();
		}
		else if (pMsg->wParam==0x52 || pMsg->wParam==0x47 || pMsg->wParam==0x42 || pMsg->wParam==0x57)
		{
			AddQueue();
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CFineTuneDlg::DrawMemDC()
{
	int i;
	CPoint pt;
	CRect rect;
	GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_GAMMA_TABLE_CURVE)->GetDC();
	m_MemDCBK.DeleteDC();
	m_MemDCBK.CreateCompatibleDC(pDC);
	m_MemBitmapBK.DeleteObject();
	m_MemBitmapBK.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitBK = m_MemDCBK.SelectObject(&m_MemBitmapBK);

	// Create pen and brush
	CPen penGrayVirtual(PS_SOLID, 1, RGB(208, 208, 216));
	CPen penGrayDarkVirtual(PS_SOLID, 1, RGB(192, 192, 200));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushWhite(RGB(255, 255, 255));

	// Draw entire region of S-curve 
	CPen* ppenOld = m_MemDCBK.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCBK.SelectObject(&brushWhite);

	m_MemDCBK.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCBK.SelectObject(pbrushOld);
	m_MemDCBK.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCBK.SetBkMode(TRANSPARENT);
	ppenOld = m_MemDCBK.SelectObject(&penGrayVirtual);

	for (i=1; i<16; i++)
	{
		m_MemDCBK.MoveTo(rect.left+1, rect.bottom*i/16);
		m_MemDCBK.LineTo(rect.right-1, rect.bottom*i/16);
		m_MemDCBK.MoveTo(rect.right*i/16, rect.top+1);
		m_MemDCBK.LineTo(rect.right*i/16, rect.bottom-1);
	}

	m_MemDCBK.SelectObject(&penGrayDarkVirtual);
	for (i=1; i<4; i++)
	{
		m_MemDCBK.MoveTo(rect.left+1, rect.bottom*i/4);
		m_MemDCBK.LineTo(rect.right-1, rect.bottom*i/4);
		m_MemDCBK.MoveTo(rect.right*i/4, rect.top+1);
		m_MemDCBK.LineTo(rect.right*i/4, rect.bottom-1);
	}

	m_MemDCBK.SelectObject(ppenOld);
	ReleaseDC(pDC);
}

void CFineTuneDlg::OnUpdateWholeGamma() 
{

	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect)
	{
		SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		return;
	}

	// Thread begin
	HANDLE hUpdateWholeGamma;
	g_bThreadRunning = TRUE;
	hUpdateWholeGamma = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::UpdateWholeGammaFunc , (LPVOID)this , 0 , 0);	
	if (hUpdateWholeGamma != NULL)
	{
		CloseHandle(hUpdateWholeGamma);
	}
}

unsigned __stdcall CFineTuneDlg::UpdateWholeGammaFunc(LPVOID arg)
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);

	g_bThreadRunning = FALSE;
	return 0;
}
// Add by Ren end

void CFineTuneDlg::OnRclickListGammaTable(NMHDR* pNMHDR, LRESULT* pResult) 
{
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	SubMenu.AppendMenu(MF_STRING, 100, "Reset to Liner Gamma");
	SubMenu.AppendMenu(MF_SEPARATOR);

	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	if (pNMListView->iItem > -1)
	{
		SubMenu.AppendMenu(MF_STRING, 200, "Add this point to Manual Smooth List");
		SubMenu.AppendMenu(MF_STRING, 201, "Add this point to Manual Smooth List as First");
		SubMenu.AppendMenu(MF_STRING, 202, "Add this point to Manual Smooth List as Last");
	}
	

	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection == 100)
	{
		for (int i = 0; i<GAMMA_LEVEL_TOTAL; i++)
		{
			g_prgbGamma[i].dR = g_prgbGamma[i].dG = g_prgbGamma[i].dB = i;
		}

		Invalidate(FALSE);
	}
	else if (nSelection == 200)
	{
		m_dlgGammaSmooth.AddSmoothPointToList(pNMListView->iItem, FLAG_NONE);
	}
	else if (nSelection == 201)
	{
		m_dlgGammaSmooth.AddSmoothPointToList(pNMListView->iItem, FLAG_FIRST);
	}
	else if (nSelection == 202)
	{
		m_dlgGammaSmooth.AddSmoothPointToList(pNMListView->iItem, FLAG_LAST);
	}
	*pResult = 0;
}

void CFineTuneDlg::OnIndexPattern() 
{
	if (g_bThreadRunning) return;
	else if (!g_CFrmConnect->m_bTvConnect)
	{
		SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
		return;
	}

	char szBuf[16];
	int nIndex;

	(CEdit*)GetDlgItem(IDC_STATIC_GAMMA_INDEX)->GetWindowText(szBuf, 16);
	nIndex = atoi(szBuf);

	g_CFrmConnect->WriteRegByAddr(0x5840c054, (g_CFrmConnect->ReadRegByAddr(0x5840c054) & 0xff000000) + (nIndex>>2)*256*256 + (nIndex>>2)*256 + (nIndex>>2));
	g_CFrmConnect->WriteRegByAddr(0x5840c05c, (g_CFrmConnect->ReadRegByAddr(0x5840c05c) & 0xff00) + (nIndex%4)*256*256 + (nIndex%4)*256 + (nIndex%4));
}

void CFineTuneDlg::SetTableIndexSel(const int nIndex)
{
	m_nToolTabIndexSel = nIndex;
	m_ctrlTabFineTuneTool.SetCurSel(nIndex);

	bool bSmooth = false, bVirtualPanel = false;
	switch(nIndex)
	{
	case 0:
		bSmooth = true;
		break;
	case 1:
		bVirtualPanel = true;
		break;
	}
	
	m_dlgGammaSmooth.EnableWindow(bSmooth?TRUE:FALSE);
	m_dlgGammaSmooth.ShowWindow(bSmooth?SW_SHOW:SW_HIDE);
	m_dlgGammaVirtualPanel.EnableWindow(bVirtualPanel?TRUE:FALSE);
	m_dlgGammaVirtualPanel.ShowWindow(bVirtualPanel?SW_SHOW:SW_HIDE);
}

void CFineTuneDlg::OnSelchangeTabFinetuneTool(NMHDR* pNMHDR, LRESULT* pResult) 
{
	SetTableIndexSel(m_ctrlTabFineTuneTool.GetCurSel());
	*pResult = 0;
}

void CFineTuneDlg::InitialQueue()
{
	RemoveAllQueue();
	AddTailQueue(FALSE);
	m_nCurQueSel = 0;
	m_nCurQueID = 0;
}

void CFineTuneDlg::AddQueue(BOOL bRedraw/*=TRUE*/)
{

	int nCount = m_GammaDataList.GetCount();
	for (int i = m_nCurQueSel+1; i < nCount; i++)
	{
		RemoveTailQueue();
	}
	AddTailQueue(bRedraw);

	m_nCurQueSel = m_GammaDataList.GetCount()-1;
	if (bRedraw) SetQueBtn();
}

void CFineTuneDlg::AddTailQueue(BOOL bRedraw/*=TRUE*/)
{
	GAMMA_DATA *gammaData = new GAMMA_DATA;
	BackupData(gammaData);
	gammaData->nID = m_nDoCount;
	m_GammaDataList.AddTail(gammaData);
	m_nDoCount++;
	if (m_GammaDataList.GetCount() > MAX_GAMMA_HISTORY) RemoveHeadQueue();
	m_nCurQueID = gammaData->nID;
	if (bRedraw) SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
}

void CFineTuneDlg::RemoveTailQueue()
{
	GAMMA_DATA *gammaData;

	gammaData = (GAMMA_DATA*) m_GammaDataList.GetTail();
	m_GammaDataList.RemoveTail();
	free(gammaData);
}

void CFineTuneDlg::RemoveHeadQueue()
{
	GAMMA_DATA *gammaData;
	gammaData = (GAMMA_DATA*) m_GammaDataList.GetHead();
	m_GammaDataList.RemoveHead();
	free(gammaData);
}

void CFineTuneDlg::RemoveAllQueue()
{
	int j, nCount;
	GAMMA_DATA *gammaData;

	nCount = m_GammaDataList.GetCount();
	for (j = nCount-1; j >= 0; j--)
	{
		gammaData = (GAMMA_DATA*)m_GammaDataList.GetTail();
		m_GammaDataList.RemoveTail();
		free(gammaData);
	}
}

void CFineTuneDlg::BackupData(GAMMA_DATA *gammaData)
{
	memcpy(gammaData->gamma, g_prgbGamma, sizeof(COLORRGB)*GAMMA_LEVEL_TOTAL);
}

void CFineTuneDlg::RestoreData(GAMMA_DATA *gammaData)
{
	memcpy(g_prgbGamma, gammaData->gamma, sizeof(COLORRGB)*GAMMA_LEVEL_TOTAL);
	Invalidate(FALSE);
	UpdateWindow();
}

void CFineTuneDlg::OnUndo() 
{
	if (m_nCurQueSel > 0)
	{
		m_nCurQueSel -= 1;

		GAMMA_DATA *gammaData = (GAMMA_DATA*)m_GammaDataList.GetAt(m_GammaDataList.FindIndex(m_nCurQueSel));
		RestoreData(gammaData);
		m_nCurQueID = gammaData->nID;
		SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
	}
	SetQueBtn();
}

void CFineTuneDlg::OnRedo() 
{
	if (m_nCurQueSel < m_GammaDataList.GetCount()-1)
	{
		m_nCurQueSel += 1;

		GAMMA_DATA *gammaData = (GAMMA_DATA*)m_GammaDataList.GetAt(m_GammaDataList.FindIndex(m_nCurQueSel));
		RestoreData(gammaData);
		m_nCurQueID = gammaData->nID;
		SetDlgItemInt(IDC_STATIC_DO_ID, m_nCurQueID);
	}
	SetQueBtn();
}

void CFineTuneDlg::SetQueBtn()
{
	// History Control
	if (m_nCurQueSel == 0) GetDlgItem(IDC_BTN_UNDO)->EnableWindow(FALSE);
	else GetDlgItem(IDC_BTN_UNDO)->EnableWindow(TRUE);
	if (m_nCurQueSel == m_GammaDataList.GetCount()-1 || m_GammaDataList.IsEmpty()) GetDlgItem(IDC_BTN_REDO)->EnableWindow(FALSE);
	else GetDlgItem(IDC_BTN_REDO)->EnableWindow(TRUE);
}

void CFineTuneDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{	
	if (m_rectScale.PtInRect(point)) // Scale gamma table
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		
		SubMenu.AppendMenu(MF_STRING, 100, "Add this point to Manual Smooth List");
		
		POINT curPos;
		::GetCursorPos(&curPos);
		
		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
		
		if (nSelection == 100)
		{
			m_dlgGammaSmooth.AddSmoothPointToList(m_nFocusItem, FLAG_NONE);
		}
	}
	CDialog::OnRButtonDown(nFlags, point);
}

void CFineTuneDlg::OnManualGamma() 
{
	m_dlgGammaManual.ShowWindow(!m_dlgGammaManual.IsWindowVisible());
}

void CFineTuneDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	m_dlgGammaManual.DestroyWindow();
}

HBRUSH CFineTuneDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) 
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
	
	switch(nCtlColor)
	{
	case CTLCOLOR_EDIT:
		if( pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_R)->m_hWnd || pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_R_ADD_OFFSET)->m_hWnd )
		{
			pDC->SetTextColor(RGB(224, 0, 0));
		}
		else if( pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_G)->m_hWnd || pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_G_ADD_OFFSET)->m_hWnd )
		{
			pDC->SetTextColor(RGB(0, 160, 0));
		}
		else if( pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_B)->m_hWnd || pWnd->m_hWnd == GetDlgItem(IDC_EDIT_GAMMA_B_ADD_OFFSET)->m_hWnd )
		{
			pDC->SetTextColor(RGB(0, 0, 255));
		}
		break;
	}
	return hbr;
}

void CFineTuneDlg::OnAddOffset() 
{
	unsigned long ulData = 0;
	int nR, nG, nB, i;
	
	nR = GetDlgItemInt(IDC_EDIT_GAMMA_R_ADD_OFFSET);
	nG = GetDlgItemInt(IDC_EDIT_GAMMA_G_ADD_OFFSET);
	nB = GetDlgItemInt(IDC_EDIT_GAMMA_B_ADD_OFFSET);
	
	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
	{
		if (g_nGammaBit == 12)
		{
			m_prgbOffset[i].dR = (double)nR/4;
			g_prgbGamma[i].dR = (double)nR/4+g_prgbGamma[i].dR;
				
			m_prgbOffset[i].dG = (double)nG/4;
			g_prgbGamma[i].dG = (double)nG/4+g_prgbGamma[i].dG;
				
			m_prgbOffset[i].dB = (double)nB/4;
			g_prgbGamma[i].dB = (double)nB/4+g_prgbGamma[i].dB;
			
		}
		else
		{
			m_prgbOffset[i].dR = nR;
			g_prgbGamma[i].dR = nR + g_prgbGamma[i].dR;
			
			m_prgbOffset[i].dG = nG;
			g_prgbGamma[i].dG = nG + g_prgbGamma[i].dG;
			
			m_prgbOffset[i].dB = nB;
			g_prgbGamma[i].dB = nB + g_prgbGamma[i].dB;			
		}
		if (g_prgbGamma[i].dR > 1023) g_prgbGamma[i].dR = 1023;
		if (g_prgbGamma[i].dG > 1023) g_prgbGamma[i].dG = 1023;
		if (g_prgbGamma[i].dB > 1023) g_prgbGamma[i].dB = 1023;
	}
	
	//	GetRegion(m_nFocusItem, m_nRegionSize, &m_nMinX, &m_nMaxX, &m_nMinY, &m_nMaxY);
	AddQueue();
	Invalidate(FALSE);
}

void CFineTuneDlg::AutoSmoothGamma() 
{
	m_dlgGammaSmooth.m_nSmoothInterval=16;
	m_dlgGammaSmooth.m_nSmoothStartIndex=0;
	m_dlgGammaSmooth.m_nSmoothEndIndex=128;

	g_prgbGamma[0].dR=0;
	g_prgbGamma[0].dG=0;
	g_prgbGamma[0].dB=0;
	m_dlgGammaSmooth.SmoothGammaCount(TRUE,TRUE,TRUE);
}
void CFineTuneDlg::ReadGammaXml(COLORRGB* prgbGamma, CStatic* pStaticMsg, CProgressCtrl* pProgress, CStatic* pStaticPercent)
{
	int index;
	GammaLut gammaLut;
	int nR, nG, nB;
	memset(&gammaLut, 0, sizeof(GammaLut));
	if (pStaticMsg != NULL)
		pStaticMsg->SetWindowText("Start read gamma xml ...");

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_GAMMA, BSL_CMD_READ_TUNING_MODULE_XML, &gammaLut.ulGammaData, GAMMA_LEVEL_TOTAL*sizeof(unsigned long));
	if (nRet != sizeof(GammaLut))
	{
		AfxMessageBox("Read Gamma XML Failed!");
		return;
	}
	else
	{
		AfxMessageBox("Read Gamma XML Successed!");
	}

	while(index < GAMMA_LEVEL_TOTAL)
	{
		nR = gammaLut.ulGammaData[index] >> 20;
		nG = (gammaLut.ulGammaData[index] - (nR << 20)) >> 10;
		nB = gammaLut.ulGammaData[index] - (nR << 20) - (nG << 10);
		prgbGamma[index].dR = nR;
		prgbGamma[index].dG = nG;
		prgbGamma[index].dB = nB;
		index++;
	}

	if ((pStaticMsg != NULL) && (pProgress != NULL) && (pStaticPercent != NULL))
	{
		if (pProgress != NULL) pProgress->SetPos(100);
		if (pStaticPercent != NULL) pStaticPercent->SetWindowText("100");
		if (pStaticMsg != NULL) pStaticMsg->SetWindowText("End read gamma table!");
	}
}

unsigned __stdcall CFineTuneDlg::ReadGammaXmlFunc(LPVOID arg) 
{
	CFineTuneDlg* apThis = (CFineTuneDlg*)arg;

	if (g_CFrmConnect->m_bTvConnect)
	{
		apThis->ReadGammaXml(g_prgbGamma, apThis->m_pStaticMsg, apThis->m_pProgress, apThis->m_pStaticPercent);
		apThis->Invalidate(FALSE);

	}
	else
	{
		apThis->SetDlgItemText(IDC_STATIC_MESSAGE, "Please connect TV first.");
	}

	g_bThreadRunning = FALSE;

	return 0;
}

void CFineTuneDlg::OnReadXml()
{
	if (g_bThreadRunning) return;

	HANDLE hReadXml;
	g_bThreadRunning = TRUE;
	hReadXml = (HANDLE)_beginthreadex(0 , 0 , CFineTuneDlg::ReadGammaXmlFunc , (LPVOID)this , 0 , 0);	
	if (hReadXml != NULL)
	{
		CloseHandle(hReadXml);
	}
}
