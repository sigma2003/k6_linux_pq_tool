/*
*SPDX-FileContributor:  CResultDlg implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "ResultDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CResultDlg dialog

CResultDlg::CResultDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CResultDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CResultDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_bDrawReadResultAdv = FALSE;
	
	m_dptEstimateLv.x = m_dptEstimateLv.y = m_dptFinalLv.x = m_dptFinalLv.y = m_dptEstimatexy.x = m_dptEstimatexy.y = m_dptFinalxy.x = m_dptFinalxy.y = -1;
	m_dptPatternLv.x = m_dptPatternLv.y = m_dptPatternxy.x = m_dptPatternxy.y = -1;
	bMouseDownEstimateLv = bMouseDownEstimatexy = bMouseDownFinalLv = bMouseDownFinalxy = bMouseDownPatternLv = bMouseDownPatternxy = FALSE;
	bShowPositionEstimateLv = bShowPositionEstimatexy = bShowPositionFinalLv = bShowPositionFinalxy = bShowPositionPatternLv = bShowPositionPatternxy = TRUE;
	bDrawMeasurePattern = bShowPatternxyLv = TRUE;
	bDrawPatternLvNormalize = FALSE;
	bDrawCIERange = TRUE;
	m_nDrawColorSpace = 0;
	int i, j;
	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		m_pdGammaIdxLinear[i] = i;
	for (j = 0; j < 256; j++)
		pdPatternGammaIdxLinear[j] = j;
	
	m_bViewR = TRUE; m_bViewG = TRUE; m_bViewB = TRUE; m_bViewW = TRUE; m_bView20 = TRUE; m_bView22 = TRUE; m_bView25 = TRUE;
	
	m_nMaxReadPosition = 0;
}


void CResultDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CResultDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CResultDlg, CDialog)
	//{{AFX_MSG_MAP(CResultDlg)
	ON_BN_CLICKED(IDC_BTN_SAVE_E_TARGET_LV, OnSaveETargetLv)
	ON_BN_CLICKED(IDC_BTN_SAVE_E_TARGET_XY, OnSaveETargetxy)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_SAVE_M_TARGET_LV, OnSaveMTargetLv)
	ON_BN_CLICKED(IDC_BTN_SAVE_M_TARGET_XY, OnSaveMTargetXy)
	ON_WM_RBUTTONDOWN()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BTN_LOAD_MEASURE_PATTERN, OnLoadMeasurePattern)
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CResultDlg message handlers

BOOL CResultDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	int i;

	GetDlgItem(IDC_MEASURE_CURVE)->GetWindowRect(&m_rectMeasure);
	ScreenToClient(&m_rectMeasure);

	CRect* rectBlock[7] = {&m_rectR, &m_rectG, &m_rectB, &m_rectW, &m_rect20, &m_rect22, &m_rect25};

	rectBlock[0]->SetRect(m_rectMeasure.left+6, m_rectMeasure.top+6, m_rectMeasure.left+26, m_rectMeasure.top+26);
	m_rect25 = m_rect22 = m_rect20 = m_rectW = m_rectB = m_rectG = m_rectR;
	for (i = 1; i < 7; i++)
	{
		rectBlock[i]->OffsetRect((i%4)*25, (i/4)*25);
	}

	GetDlgItem(IDC_CORRECT_CURVE)->GetWindowRect(&m_rectPatternxyLv);
	ScreenToClient(&m_rectPatternxyLv);
	m_rectPatternLvNormalize = m_rectPatternxyLv;
	m_rectPatternLvNormalize.SetRect(m_rectPatternLvNormalize.left+3, m_rectPatternLvNormalize.top+3, m_rectPatternLvNormalize.left+60, m_rectPatternLvNormalize.top+18);
	
	GetDlgItem(IDC_FINAL_LV_CURVE)->GetWindowRect(&m_rectFinalLv);
	this->ScreenToClient(&m_rectFinalLv);
	GetDlgItem(IDC_FINAL_XY_CURVE)->GetWindowRect(&m_rectFinalxy);
	this->ScreenToClient(&m_rectFinalxy);
	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetWindowRect(&m_rectEstimateLv);
	this->ScreenToClient(&m_rectEstimateLv);
	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetWindowRect(&m_rectEstimatexy);
	this->ScreenToClient(&m_rectEstimatexy);
	((CComboBox *)GetDlgItem(IDC_COMBO_COLORSPACE))->SetCurSel(m_nDrawColorSpace);
	DrawMemCIE();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CResultDlg::OnSaveETargetLv() 
{
	char szFile[256];
	CFileDialog dlg(FALSE, "txt", "TargetLv", OFN_OVERWRITEPROMPT, "Target Lv Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveTargetLv(szFile, g_pcmEstimate);
	}
}


void CResultDlg::OnSaveETargetxy() 
{
	char szFile[256];
	CFileDialog dlg(FALSE, "txt", "Targetxy", OFN_OVERWRITEPROMPT, "Target xy Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveTargetXY(szFile, g_pcmEstimate);
	}
}


void CResultDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	char szText[32];

	sprintf_s(szText, "%.2lf", g_dXYMax);
	SetDlgItemText(IDC_STATIC_XY_MAX_E, szText);
	SetDlgItemText(IDC_STATIC_XY_MAX_F, szText);
	sprintf_s(szText, "%.2lf", g_dXYMin);
	SetDlgItemText(IDC_STATIC_XY_MIN_E, szText);
	SetDlgItemText(IDC_STATIC_XY_MIN_F, szText);

	if (g_nCurrentPosition != g_nMaxPosition)
	{
		GetDlgItem(IDC_BTN_SAVE_E_TARGET_LV)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_SAVE_E_TARGET_XY)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_SAVE_M_TARGET_LV)->EnableWindow(TRUE);
		GetDlgItem(IDC_BTN_SAVE_M_TARGET_XY)->EnableWindow(TRUE);
	}
	else
	{
		GetDlgItem(IDC_BTN_SAVE_E_TARGET_LV)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_SAVE_E_TARGET_XY)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_SAVE_M_TARGET_LV)->EnableWindow(FALSE);
		GetDlgItem(IDC_BTN_SAVE_M_TARGET_XY)->EnableWindow(FALSE);
	}

	DrawMeasureCurve();
	DrawCorrectCurve();
	DrawMemFinalLvCurve();
	DrawFinalLvCurve();
	DrawMemFinalxyCurve();
	DrawFinalxyCurve();
	DrawMemEstimateLvCurve();
	DrawEstimateLvCurve();
	DrawMemEstimatexyCurve();
	DrawEstimatexyCurve();

	// Do not call CDialog::OnPaint() for painting messages
}


void CResultDlg::DrawMeasureCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	POSITION pos = NULL, posRead = NULL;
	int nIndex = 0;
	//int nMeasureIndexMax = (GAMMA_LEVEL_TOTAL-1)- ((GAMMA_LEVEL_TOTAL-1)%(GAMMA_LEVEL_TOTAL/g_nInterval));
	COLORRGB *prgbMeasure, *prgbMax;
	CHROMATICITY *pcmMeasure;
	CRect rect;
	CRect rectRIn, rectGIn, rectBIn, rectWIn, rect20In, rect22In, rect25In;
	CDC* pDC=GetDlgItem(IDC_MEASURE_CURVE)->GetDC();
	GetDlgItem(IDC_MEASURE_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	rectRIn = rectGIn = rectBIn = rectWIn = rect20In = rect22In = rect25In = rect;
	rectRIn.SetRect(rect.left+6, rect.top+6, rect.left+26, rect.top+26);
	rectGIn.SetRect(rect.left+31, rect.top+6, rect.left+51, rect.top+26);
	rectBIn.SetRect(rect.left+56, rect.top+6, rect.left+76, rect.top+26);
	rectWIn.SetRect(rect.left+81, rect.top+6, rect.left+101, rect.top+26);
	rect20In.SetRect(rect.left+6, rect.top+31, rect.left+26, rect.top+51);
	rect22In.SetRect(rect.left+31, rect.top+31, rect.left+51, rect.top+51);
	rect25In.SetRect(rect.left+56, rect.top+31, rect.left+76, rect.top+51);

	// Create pen and brush
	CPen penRed(PS_SOLID, 1, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 1, RGB(0, 255, 0));
	CPen penBlue(PS_SOLID, 1, RGB(0, 0, 255));
	CPen penWhite(PS_SOLID, 1, RGB(255, 255, 255));
	CPen penRedDot(PS_DOT, 1, RGB(255, 0, 0));
	CPen penGreenDot(PS_DOT, 1, RGB(0, 255, 0));
	CPen penBlueDot(PS_DOT, 1, RGB(0, 0, 255));
	CPen penWhiteDot(PS_DOT, 1, RGB(255, 255, 255));

	CPen penMagenta(PS_SOLID, 1, RGB(192, 0, 192));
	CPen penCyan(PS_SOLID, 1, RGB(0, 192, 192));
	CPen penYellow(PS_SOLID, 1, RGB(192, 192, 0));
	CPen penNull(PS_NULL, 1, RGB(0, 0, 0));
	CPen penMagentaDot(PS_DOT, 1, RGB(192, 0, 192));
	CPen penCyanDot(PS_DOT, 1, RGB(0, 192, 192));
	CPen penYellowDot(PS_DOT, 1, RGB(192, 192, 0));
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));

	CBrush brushBlack(RGB(0, 0, 0));
	CBrush brushRed(RGB(255, 0, 0));
	CBrush brushGreen(RGB(0, 255, 0));
	CBrush brushBlue(RGB(0, 0, 255));
	CBrush brushMagenta(RGB(192, 0, 192));
	CBrush brushCyan(RGB(0, 192, 192));
	CBrush brushYellow(RGB(192, 192, 0));
	CBrush brushWhite(RGB(255, 255, 255));

	// Draw entire region
	CPen* ppenOld = MemDC.SelectObject(&penBlack);
	CBrush* pbrushOld = MemDC.SelectObject(&brushBlack);

	MemDC.Rectangle(rect.left + 1, rect.top + 1, rect.right - 1, rect.bottom - 1);

	MemDC.SelectObject(pbrushOld);
	MemDC.SelectObject(ppenOld);

	// Draw Virtual Line
	MemDC.SetBkMode(TRANSPARENT);
	ppenOld = MemDC.SelectObject(&penGrayVirtual);

	for (i=1; i<16; i++)
	{
		MemDC.MoveTo(rect.left+1, rect.bottom*i/16);
		MemDC.LineTo(rect.right-1, rect.bottom*i/16);
		MemDC.MoveTo(rect.right*i/16, rect.top+1);
		MemDC.LineTo(rect.right*i/16, rect.bottom-1);
	}

	MemDC.SelectObject(&penGrayLightVirtual);
	for (i=1; i<4; i++)
	{
		MemDC.MoveTo(rect.left+1, rect.bottom*i/4);
		MemDC.LineTo(rect.right-1, rect.bottom*i/4);
		MemDC.MoveTo(rect.right*i/4, rect.top+1);
		MemDC.LineTo(rect.right*i/4, rect.bottom-1);
	}

	MemDC.SelectObject(ppenOld);
	// Modify by Ren end

	if (m_bDrawReadResultAdv && g_bDrawReadResult)
	{
		posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
		if (posRead == NULL) goto end_session;
	}
	else
	{
		pos = g_rgbMeasureList.FindIndex(nIndex);
		if (pos == NULL) goto end_session;
		prgbMeasure = (COLORRGB*)g_rgbMeasureList.GetAt(pos);

		pos = g_rgbMaxList.FindIndex(0);
		if (pos == NULL) goto end_session;
		prgbMax = (COLORRGB*)g_rgbMaxList.GetAt(pos);
	}

	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

	if (m_bViewR)
	{
		ppenOld = MemDC.SelectObject(&penRed);
		pbrushOld = MemDC.SelectObject(&brushRed);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		ppenOld = MemDC.SelectObject(&penRedDot);
		pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(255, 0, 0));
	}
	MemDC.Rectangle(rect.left + 6, rect.top + 6, rect.left + 26, rect.top + 26);	
	MemDC.DrawText("R",rectRIn,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bViewG)
	{
		MemDC.SelectObject(&penGreen);
		MemDC.SelectObject(&brushGreen);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penGreenDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(0, 255, 0));
	}
	MemDC.Rectangle(rect.left + 31, rect.top + 6, rect.left + 51, rect.top + 26);
	MemDC.DrawText("G",rectGIn,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bViewB)
	{
		MemDC.SelectObject(&penBlue);
		MemDC.SelectObject(&brushBlue);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penBlueDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(0, 0, 255));
	}
	MemDC.Rectangle(rect.left + 56, rect.top + 6, rect.left + 76, rect.top + 26);
	MemDC.DrawText("B",rectBIn,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bViewW)
	{
		MemDC.SelectObject(&penWhite);
		MemDC.SelectObject(&brushWhite);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penWhiteDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(255, 255, 255));
	}
	MemDC.Rectangle(rect.left + 81, rect.top + 6, rect.left + 101, rect.top + 26);
	MemDC.DrawText("W",rectWIn,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bView20)
	{
		MemDC.SelectObject(&penMagenta);
		MemDC.SelectObject(&brushMagenta);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penMagentaDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(192, 0, 192));
	}
	MemDC.Rectangle(rect.left + 6, rect.top + 31, rect.left + 26, rect.top + 51);
	MemDC.DrawText("2.0",rect20In,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bView22)
	{
		MemDC.SelectObject(&penCyan);
		MemDC.SelectObject(&brushCyan);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penCyanDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(0, 192, 192));
	}
	MemDC.Rectangle(rect.left + 31, rect.top + 31, rect.left + 51, rect.top + 51);
	MemDC.DrawText("2.2",rect22In,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	if (m_bView25)
	{
		MemDC.SelectObject(&penYellow);
		MemDC.SelectObject(&brushYellow);
		MemDC.SetTextColor(RGB(0, 0, 0));
	}
	else
	{
		MemDC.SelectObject(&penYellowDot);
		MemDC.SelectStockObject(NULL_BRUSH);
		MemDC.SetTextColor(RGB(192, 192, 0));
	}
	MemDC.Rectangle(rect.left + 56, rect.top + 31, rect.left + 76, rect.top + 51);
	MemDC.DrawText("2.5",rect25In,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	MemDC.SelectStockObject(SYSTEM_FONT);
	MemDC.SelectObject(ppenOld);
	MemDC.SelectObject(pbrushOld);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
	dptMax.y = 1;

	rect.DeflateRect(1, 1);

	//Draw Reference
	//2.0
	if (m_bView20)
	{
		MemDC.SelectObject(&penMagenta);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			dptValue.x = m_pdGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(m_pdGammaIdxLinear[i] / (double)(GAMMA_LEVEL_TOTAL - 1), (double)2.0);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%64 > 16) MemDC.SelectObject(&penMagenta);
			else MemDC.SelectObject(&penNull);

			MemDC.LineTo(pt);
		}
		MemDC.SelectObject(ppenOld);
	}

	if (m_bView22)
	{
		MemDC.SelectObject(&penCyan);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			dptValue.x = m_pdGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(m_pdGammaIdxLinear[i] / (double)(GAMMA_LEVEL_TOTAL - 1), (double)2.2);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%64 > 16) MemDC.SelectObject(&penCyan);
			else MemDC.SelectObject(&penNull);

			MemDC.LineTo(pt);
		}
		MemDC.SelectObject(ppenOld);
	}

	if (m_bView25)
	{
		MemDC.SelectObject(&penYellow);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			dptValue.x = m_pdGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(m_pdGammaIdxLinear[i] / (double)(GAMMA_LEVEL_TOTAL - 1), (double)2.5);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%64 > 16) MemDC.SelectObject(&penYellow);
			else MemDC.SelectObject(&penNull);

			MemDC.LineTo(pt);
		}
		MemDC.SelectObject(ppenOld);
	}

	// Draw RGBW
	if (m_bDrawReadResultAdv && g_bDrawReadResult)
	{
		char szText[64];
		sprintf_s(szText, "\n\n\n\n\n  (ReadFile)");

		// Draw Text
		MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		MemDC.DrawText((CString)szText,rect, DT_LEFT);
		MemDC.SelectStockObject(SYSTEM_FONT);

		if (m_bViewR)
		{
			ppenOld = MemDC.SelectObject(&penRed);

			dptValue.x = 0;
			dptValue.y = m_pcmReadMeasureR[0].dY / m_pcmReadMeasureR[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			if (m_pcmReadMeasureR[0].dY > 0)
			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (m_pcmReadMeasureR[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = m_pcmReadMeasureR[i].dY / m_pcmReadMeasureR[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Gm Curve
		if (m_bViewG)
		{
			ppenOld = MemDC.SelectObject(&penGreen);

			dptValue.x = 0;
			dptValue.y = m_pcmReadMeasureG[0].dY / m_pcmReadMeasureG[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			if (m_pcmReadMeasureG[0].dY > 0)
			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (m_pcmReadMeasureG[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = m_pcmReadMeasureG[i].dY / m_pcmReadMeasureG[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Bm Curve
		if (m_bViewB)
		{
			ppenOld = MemDC.SelectObject(&penBlue);

			dptValue.x = 0;
			dptValue.y = m_pcmReadMeasureB[0].dY / m_pcmReadMeasureB[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			if (m_pcmReadMeasureB[0].dY > 0)
			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (m_pcmReadMeasureB[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = m_pcmReadMeasureB[i].dY / m_pcmReadMeasureB[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}
	else if (!(g_pcmMeasureG[0].dY > 0))
	{
		// Draw Rm Curve
		if (m_bViewR)
		{
			ppenOld = MemDC.SelectObject(&penRed);

			dptValue.x = 0;
			dptValue.y = prgbMeasure[0].dR / prgbMax->dR;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (prgbMeasure[i].dR != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = prgbMeasure[i].dR / prgbMax->dR;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Gm Curve
		if (m_bViewG)
		{
			ppenOld = MemDC.SelectObject(&penGreen);

			dptValue.x = 0;
			dptValue.y = prgbMeasure[0].dG / prgbMax->dG;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (prgbMeasure[i].dG != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = prgbMeasure[i].dG / prgbMax->dG;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Bm Curve
		if (m_bViewB)
		{
			ppenOld = MemDC.SelectObject(&penBlue);

			dptValue.x = 0;
			dptValue.y = prgbMeasure[0].dB / prgbMax->dB;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (prgbMeasure[i].dB != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = prgbMeasure[i].dB / prgbMax->dB;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}
	else
	{
		// Draw Rm Curve
		if (m_bViewR)
		{
			ppenOld = MemDC.SelectObject(&penRed);

			dptValue.x = 0;
			dptValue.y = g_pcmMeasureR[0].dY / g_pcmMeasureR[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (g_pcmMeasureR[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = g_pcmMeasureR[i].dY / g_pcmMeasureR[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Gm Curve
		if (m_bViewG)
		{
			ppenOld = MemDC.SelectObject(&penGreen);

			dptValue.x = 0;
			dptValue.y = g_pcmMeasureG[0].dY / g_pcmMeasureG[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (g_pcmMeasureG[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = g_pcmMeasureG[i].dY / g_pcmMeasureG[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}

		// Draw Bm Curve
		if (m_bViewB)
		{
			ppenOld = MemDC.SelectObject(&penBlue);

			dptValue.x = 0;
			dptValue.y = g_pcmMeasureB[0].dY / g_pcmMeasureB[GAMMA_LEVEL_TOTAL-1].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				if (g_pcmMeasureB[i].dY != -1)
				{
					dptValue.x = (double)i;
					dptValue.y = g_pcmMeasureB[i].dY / g_pcmMeasureB[GAMMA_LEVEL_TOTAL-1].dY;

					TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

					MemDC.LineTo(pt);
				}
			}

			MemDC.SelectObject(ppenOld);
		}
	}
		// Draw Lvm Curve
	if (m_bViewW)
	{
		if (m_bDrawReadResultAdv && g_bDrawReadResult)
		{
			pos = pcmMeasureReadList.FindIndex(0);
			if (pos == NULL) goto end_session;
			pcmMeasure = (CHROMATICITY*)pcmMeasureReadList.GetAt(pos);
		}
		else
		{
			pos = g_cmMeasureList.FindIndex(0);
			if (pos == NULL) goto end_session;
			pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
		}

		ppenOld = MemDC.SelectObject(&penWhite);

		dptValue.x = 0;
		dptValue.y = pcmMeasure[0].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (pcmMeasure[i].dY != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = pcmMeasure[i].dY / pcmMeasure[GAMMA_LEVEL_TOTAL - 1].dY;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}

		MemDC.SelectObject(ppenOld);
	}

end_session:
	GetDlgItem(IDC_MEASURE_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_MEASURE_CURVE)->ReleaseDC(pDC);	
}


void CResultDlg::DrawCorrectCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectText, rect_check;
	CDC* pDC=GetDlgItem(IDC_CORRECT_CURVE)->GetDC();
	GetDlgItem(IDC_CORRECT_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 255, 0));
	CPen penGreenDark(PS_SOLID, 2, RGB(0, 96, 0));
	CPen penBlue(PS_SOLID, 2, RGB(0, 0, 255));
	CPen penBlueDark(PS_SOLID, 2, RGB(0, 0, 128));
	CPen penRedDot(PS_DOT, 1, RGB(255, 0, 0));
	CPen penGreenDot(PS_DOT, 1, RGB(0, 255, 0));
	CPen penYellowDot(PS_DOT, 1, RGB(255, 255, 0));
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penBlackBold(PS_SOLID, 2, RGB(0, 0, 0));
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));
	CBrush brushBlack(RGB(0, 0, 0));

	CPen* ppenOld;
	CBrush* pbrushOld;
	MemDC.SetBkMode(TRANSPARENT);
	
	if (g_bCanDrawMeasurePattern && bDrawMeasurePattern && !bDrawCIERange)
	{
		if (g_bReDrawMeasurePattern) 
		{
			DrawMemPatternLvCurve();
			DrawMemPatternxyCurve();
			g_bReDrawMeasurePattern = FALSE;
		}

		if (bShowPatternxyLv)
		{
			// Set Dialog Text	
			if (bDrawPatternLvNormalize)
			{
				SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "Normalized Pattern Measured Lv");
				SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, "1");
			}
			else
			{
				SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, "500");
				SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "Pattern Measured Lv");
			}
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MIN, "0");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MAX, "255");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MIN, "0");


				// Draw Pattern Lv Curve
				MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCPatternLv, 0, 0, SRCCOPY);

			if (!bDrawPatternLvNormalize)
			{
				// Set max and min value of region
				dptMin.x = 0;
				dptMin.y = 0;
				dptMax.x = 256;
				dptMax.y = 500;

				if (!bShowPositionPatternLv || m_dptPatternLv.x < 0) goto end_session;

				// Draw Max/Min Lv
				if (g_pcmMeasurePattern[0].dY < 0) goto end_session;
				{
					char szText[32];
					MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

					MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
					MemDC.TextOut(rect.right - 75, rect.bottom - 30, "Index ");
					sprintf_s(szText, "= %d", ROUND(m_dptPatternLv.x));
					MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);
					MemDC.TextOut(rect.right - 75, rect.bottom - 15, "Lv ");
					sprintf_s(szText, "= %.3lf", g_pcmMeasurePattern[ROUND(m_dptPatternLv.x)].dY);
					MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);
					MemDC.SelectStockObject(SYSTEM_FONT);
				}

				rect.DeflateRect(1, 1);

				// Draw Position
				ppenOld = MemDC.SelectObject(&penYellowDot);

				dptValue.x = ROUND(m_dptPatternLv.x);
				dptValue.y = g_pcmMeasurePattern[ROUND(m_dptPatternLv.x)].dY;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
				MemDC.MoveTo(pt.x, rect.top+1);
				MemDC.LineTo(pt.x, rect.bottom-1);
				MemDC.MoveTo(rect.left+1, pt.y);
				MemDC.LineTo(rect.right-1, pt.y);

				MemDC.SelectObject(ppenOld);
			}
		}
		else
		{
			char szText[32];
			// Set Dialog Text
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "Pattern Measured x, y");
			sprintf_s(szText, "%.2lf", g_dXYMax);
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, szText);
			sprintf_s(szText, "%.2lf", g_dXYMin);
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MIN, szText);
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MAX, "255");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MIN, "0");

			// Draw Pattern Lv Curve
			MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCPatternxy, 0, 0, SRCCOPY);

			// Set max and min value of region
			dptMin.x = 0;
			dptMin.y = g_dXYMin;
			dptMax.x = 256;
			dptMax.y = g_dXYMax;

			if (!bShowPositionPatternxy || m_dptPatternxy.x < 0) goto end_session;

			// Draw Min/Max Index x, y
			if (g_pcmMeasurePattern[0].dx < 0) goto end_session;
			{
				char szText[32];
				double T;
				MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

				MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
				MemDC.TextOut(rect.right - 75, rect.bottom - 60, "Index ");
				sprintf_s(szText, "= %d", ROUND(m_dptPatternxy.x));
				MemDC.TextOut(rect.right - 45, rect.bottom - 60, szText);
				MemDC.TextOut(rect.right - 75, rect.bottom - 45, "x ");
				sprintf_s(szText, "= %.4lf", g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dx);
				MemDC.TextOut(rect.right - 45, rect.bottom - 45, szText);
				MemDC.TextOut(rect.right - 75, rect.bottom - 30, "y ");
				sprintf_s(szText, "= %.4lf", g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dy);
				MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);

				T = CalcColorTemp(g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dx, g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dy);
				MemDC.TextOut(rect.right - 75, rect.bottom - 15, "T ");
				if (T < 0) sprintf_s(szText, "");
				else if (T > 25000 || T < 2000) sprintf_s(szText, "> 25000");
				else sprintf_s(szText, "= %.1lf", T);
				MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);

				MemDC.SelectStockObject(SYSTEM_FONT);
			}

			rect.DeflateRect(1, 1);

			// Draw Pattern xy Curve
			dptValue.x = ROUND(m_dptPatternxy.x);
			dptValue.y = g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dx;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			ppenOld = MemDC.SelectObject(&penYellowDot);
			MemDC.MoveTo(pt.x, rect.top+1);
			MemDC.LineTo(pt.x, rect.bottom-1);
			if (dptValue.y > dptMin.y)
			{
				MemDC.SelectObject(&penRedDot);
				MemDC.MoveTo(rect.left+1, pt.y);
				MemDC.LineTo(rect.right-1, pt.y);
			}

			dptValue.x = ROUND(m_dptPatternxy.x);
			dptValue.y = g_pcmMeasurePattern[ROUND(m_dptPatternxy.x)].dy;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (dptValue.y > dptMin.y)
			{
				MemDC.SelectObject(&penGreenDot);
				MemDC.MoveTo(rect.left+1, pt.y);
				MemDC.LineTo(rect.right-1, pt.y);
			}

			MemDC.SelectObject(ppenOld);
		}

	}
	else if (!bDrawCIERange)
	{
		// Draw entire region
		ppenOld = MemDC.SelectObject(&penBlack);
		pbrushOld = MemDC.SelectObject(&brushBlack);

		MemDC.Rectangle(rect.left + 1, rect.top + 1, rect.right - 1, rect.bottom - 1);

		MemDC.SelectObject(pbrushOld);
		MemDC.SelectObject(ppenOld);

		if (g_pdLvCorrect[0] == -1) {
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, "");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MIN, "");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MAX, "");
			SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MIN, "");
			goto end_session;
		}

		// Set Dialog Text
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "Gamma correction curve");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, "1");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MIN, "0");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MAX, "1023");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MIN, "0");

		// Draw Virtual Line
		ppenOld = MemDC.SelectObject(&penGrayVirtual);

		for (i=1; i<16; i++)
		{
			MemDC.MoveTo(rect.left+1, rect.bottom*i/16);
			MemDC.LineTo(rect.right-1, rect.bottom*i/16);
			MemDC.MoveTo(rect.right*i/16, rect.top+1);
			MemDC.LineTo(rect.right*i/16, rect.bottom-1);
		}

		MemDC.SelectObject(&penGrayLightVirtual);
		for (i=1; i<4; i++)
		{
			MemDC.MoveTo(rect.left+1, rect.bottom*i/4);
			MemDC.LineTo(rect.right-1, rect.bottom*i/4);
			MemDC.MoveTo(rect.right*i/4, rect.top+1);
			MemDC.LineTo(rect.right*i/4, rect.bottom-1);
		}

		MemDC.SelectObject(ppenOld);
		// Modify by Ren end

		// Set max and min value of region
		dptMin.x = 0;
		dptMin.y = 0;
//		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.x = GAMMA_LEVEL_TOTAL;
		dptMax.y = 1;

		rect.DeflateRect(1, 1);

		// Draw Rs3t Curve
		ppenOld = MemDC.SelectObject(&penRed);

		dptValue.x = 0;
		dptValue.y = g_prgbCorrect[0].dR / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dR;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (g_prgbCorrect[i].dR != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = g_prgbCorrect[i].dR / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dR;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}

		MemDC.SelectObject(ppenOld);

		// Draw Gs3t Curve
		ppenOld = MemDC.SelectObject(&penGreen);

		dptValue.x = 0;
		dptValue.y = g_prgbCorrect[0].dG / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dG;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (g_prgbCorrect[i].dG != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = g_prgbCorrect[i].dG / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dG;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}

		MemDC.SelectObject(ppenOld);

		// Draw Bs3t Curve
		ppenOld = MemDC.SelectObject(&penBlue);

		dptValue.x = 0;
		dptValue.y = g_prgbCorrect[0].dB / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dB;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (g_prgbCorrect[i].dB != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = g_prgbCorrect[i].dB / g_prgbCorrect[GAMMA_LEVEL_TOTAL - 1].dB;

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}

		MemDC.SelectObject(ppenOld);

		// Draw Lvs3t Curve
		ppenOld = MemDC.SelectObject(&penWhite);

		dptValue.x = 0;
		dptValue.y = g_pdLvCorrect[0] / g_pdLvCorrect[GAMMA_LEVEL_TOTAL - 1];

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		MemDC.MoveTo(pt);

		for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
		{
			if (g_pdLvCorrect[i] != -1)
			{
				dptValue.x = (double)i;
				dptValue.y = g_pdLvCorrect[i] / g_pdLvCorrect[GAMMA_LEVEL_TOTAL - 1];

				TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

				MemDC.LineTo(pt);
			}
		}

		MemDC.SelectObject(ppenOld);
	}
	else
	{
// 		CPoint ptTopLeft, ptBottomRight;
// 		dptMin.x = 0;
// 		dptMin.y = 0;
// 		dptMax.x = 0.8;
// 		dptMax.y = 0.9;
// 		TCHAR szIconSel[2][4] = {"", "a"};
// 		if (m_bDrawNTSC) MemDC.DrawValueColorLine(0, 0, 255, 255, PS_SOLID, 2, RGB(0, 0, 192));
// 		dptValue.x = 0.05;
// 		dptValue.y = 0.85;
// 		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
// 		ptTopLeft = pt;
// 		dptValue.x = 0.1;
// 		dptValue.y = 0.80;
// 		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
// 		ptBottomRight = pt;
// 		rect_check.SetRect(ptTopLeft, ptBottomRight);
// 		MemDC.RectangleColor(rect_check, PS_SOLID, 2, RGB(0, 0, 192), 0xffffffff);
// 		if (rect_check.PtInRect(ptMouseClick)) {m_bDrawNTSC = !m_bDrawNTSC; ptMouseClick = 0;}
// 		rectText.SetRect(ptTopLeft.x-0.01, ptTopLeft.y-0.01, ptBottomRight.x, ptBottomRight.y);
// 		MemDC.DrawColorText(szIconSel[m_bDrawNTSC],rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0, 0, 100), &g_ftWebdings);
// 		rectText.SetRect(ptBottomRight.x+0.02, ptTopLeft.y, ptBottomRight.x+0.1, ptBottomRight.y);
// 		MemDC.DrawColorText("NTSC",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);

		// Set Dialog Text	
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_TITLE, "Panel CIE1931 Color Gamut");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MAX, "0.9");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_Y_MIN, "0");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MAX, "0.8");
		SetDlgItemText(IDC_STATIC_CORRECT_CURVE_X_MIN, "0");

		// Draw Pattern Lv Curve
		MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCCIE, 0, 0, SRCCOPY);

		if (g_pcmMaxR->dY > 0)
		{
			dptMin.x = 0;
			dptMin.y = 0;
			dptMax.x = 0.8;
			dptMax.y = 0.9;

			CPen* ppenOld = MemDC.SelectObject(&penBlackBold);

			dptValue.x = g_pcmMaxR->dx;
			dptValue.y = g_pcmMaxR->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);
			dptValue.x = g_pcmMaxG->dx;
			dptValue.y = g_pcmMaxG->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = g_pcmMaxB->dx;
			dptValue.y = g_pcmMaxB->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = g_pcmMaxR->dx;
			dptValue.y = g_pcmMaxR->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);

			MemDC.SelectObject(ppenOld);
		}
		
		if (g_bCanDrawMeasurePattern)
		{
			dptMin.x = 0;
			dptMin.y = 0;
			dptMax.x = 0.8;
			dptMax.y = 0.9;

			ppenOld = MemDC.SelectObject(&penGreenDark);

			dptValue.x = g_pcmMeasurePatternR->dx;
			dptValue.y = g_pcmMeasurePatternR->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);
			dptValue.x = g_pcmMeasurePatternG->dx;
			dptValue.y = g_pcmMeasurePatternG->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = g_pcmMeasurePatternB->dx;
			dptValue.y = g_pcmMeasurePatternB->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = g_pcmMeasurePatternR->dx;
			dptValue.y = g_pcmMeasurePatternR->dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);

			MemDC.SelectObject(ppenOld);
		}

		if (m_bDrawReadResultAdv)
		{
			dptMin.x = 0;
			dptMin.y = 0;
			dptMax.x = 0.8;
			dptMax.y = 0.9;

			ppenOld = MemDC.SelectObject(&penBlueDark);

			dptValue.x = m_pcmReadMaxR.dx;
			dptValue.y = m_pcmReadMaxR.dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.MoveTo(pt);
			dptValue.x = m_pcmReadMaxG.dx;
			dptValue.y = m_pcmReadMaxG.dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = m_pcmReadMaxB.dx;
			dptValue.y = m_pcmReadMaxB.dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);
			dptValue.x = m_pcmReadMaxR.dx;
			dptValue.y = m_pcmReadMaxR.dy;		
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			MemDC.LineTo(pt);

			MemDC.SelectObject(ppenOld);
		}
		// Draw title
		{
			char szText[64];
			double Alcd = 0;
			double Abase = 0;
			double dpColorSpace = 0;
			MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
			MemDC.SetBkMode(TRANSPARENT);

			Alcd = ((g_pcmMaxR->dx*g_pcmMaxG->dy+g_pcmMaxG->dx*g_pcmMaxB->dy+g_pcmMaxB->dx*g_pcmMaxR->dy)-(g_pcmMaxG->dx*g_pcmMaxR->dy+g_pcmMaxB->dx*g_pcmMaxG->dy+g_pcmMaxR->dx*g_pcmMaxB->dy));
			if (m_nDrawColorSpace == 0)
			{
				Abase = ((0.67*0.71+0.21*0.08+0.14*0.33)-(0.21*0.33+0.14*0.71+0.67*0.08));
				dpColorSpace = Alcd/Abase*100;
				sprintf_s(szText, "\n%.2lf%% NTSC    ", dpColorSpace);
			}
			else if (m_nDrawColorSpace == 1)
			{
				Abase = ((0.64*0.6+0.3*0.06+0.15*0.33)-(0.3*0.33+0.15*0.6+0.64*0.06));
				dpColorSpace = Alcd/Abase*100;
				sprintf_s(szText, "\n%.2lf%% sRGB    ", dpColorSpace);
			}
			else if (m_nDrawColorSpace == 2)
			{
				Abase = ((0.68*0.69+0.265*0.06+0.15*0.32)-(0.265*0.32+0.15*0.69+0.68*0.06));
				dpColorSpace = Alcd/Abase*100;
				sprintf_s(szText, "\n%.2lf%% DCI-P3    ", dpColorSpace);
			}

			MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			MemDC.DrawText((CString) szText,rect,DT_RIGHT);
			MemDC.SelectStockObject(SYSTEM_FONT);
			
			if (g_bCanDrawMeasurePattern)
			{
				Alcd = ((g_pcmMeasurePatternR->dx*g_pcmMeasurePatternG->dy+g_pcmMeasurePatternG->dx*g_pcmMeasurePatternB->dy+g_pcmMeasurePatternB->dx*g_pcmMeasurePatternR->dy)-(g_pcmMeasurePatternG->dx*g_pcmMeasurePatternR->dy+g_pcmMeasurePatternB->dx*g_pcmMeasurePatternG->dy+g_pcmMeasurePatternR->dx*g_pcmMeasurePatternB->dy));
				if (m_nDrawColorSpace == 0)
				{
					Abase = ((0.67*0.71+0.21*0.08+0.14*0.33)-(0.21*0.33+0.14*0.71+0.67*0.08));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n\nPattern Measured %.2lf%% NTSC    ", dpColorSpace);
				}
				else if (m_nDrawColorSpace == 1)
				{
					Abase = ((0.64*0.6+0.3*0.06+0.15*0.33)-(0.3*0.33+0.15*0.6+0.64*0.06));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n\nPattern Measured %.2lf%% sRGB    ", dpColorSpace);
				}
				else if (m_nDrawColorSpace == 2)
				{
					Abase = ((0.68*0.69+0.265*0.06+0.15*0.32)-(0.265*0.32+0.15*0.69+0.68*0.06));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n\nPattern Measured %.2lf%% DCI-P3    ", dpColorSpace);
				}
				
				MemDC.SetTextColor(RGB(0,192,0));
				MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
				MemDC.DrawText((CString) szText,rect,DT_RIGHT);
				MemDC.SelectStockObject(SYSTEM_FONT);
			}
			if (m_bDrawReadResultAdv)
			{
				Alcd = ((m_pcmReadMaxR.dx*m_pcmReadMaxG.dy+m_pcmReadMaxG.dx*m_pcmReadMaxB.dy+m_pcmReadMaxB.dx*m_pcmReadMaxR.dy)-(m_pcmReadMaxG.dx*m_pcmReadMaxR.dy+m_pcmReadMaxB.dx*m_pcmReadMaxG.dy+m_pcmReadMaxR.dx*m_pcmReadMaxB.dy));
				if (m_nDrawColorSpace == 0)
				{
				    Abase = ((0.67*0.71+0.21*0.08+0.14*0.33)-(0.21*0.33+0.14*0.71+0.67*0.08));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n(ReadFile) %.2lf%% NTSC    ", dpColorSpace);
				}
				else if (m_nDrawColorSpace == 1)
				{
					Abase = ((0.64*0.6+0.3*0.06+0.15*0.33)-(0.3*0.33+0.15*0.6+0.64*0.06));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n(ReadFile) %.2lf%% sRGB    ", dpColorSpace);
				}
				else if (m_nDrawColorSpace == 2)
				{
					Abase = ((0.68*0.69+0.265*0.06+0.15*0.32)-(0.265*0.32+0.15*0.69+0.68*0.06));
					dpColorSpace = Alcd/Abase*100;
					sprintf_s(szText, "\n\n(ReadFile) %.2lf%% DCI-P3    ", dpColorSpace);
				}
				MemDC.SetTextColor(RGB(0,0,224));
				MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
				MemDC.DrawText((CString) szText,rect,DT_RIGHT);
				MemDC.SelectStockObject(SYSTEM_FONT);
			}
		}
	}

end_session:
	GetDlgItem(IDC_CORRECT_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_CORRECT_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawMemPatternLvCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_CORRECT_CURVE)->GetDC();
	GetDlgItem(IDC_CORRECT_CURVE)->GetClientRect(&rect);
	m_MemDCPatternLv.DeleteDC();
	m_MemDCPatternLv.CreateCompatibleDC(pDC);
	m_MemBitmapPatternLv.DeleteObject();
	m_MemBitmapPatternLv.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitPatternLv = m_MemDCPatternLv.SelectObject(&m_MemBitmapPatternLv);
	m_MemDCPatternLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));
	CBrush brushWhite(RGB(255, 255, 255));

	CPen penMagenta(PS_SOLID, 1, RGB(192, 0, 192));
	CPen penCyan(PS_SOLID, 1, RGB(0, 192, 192));
	CPen penYellow(PS_SOLID, 1, RGB(192, 192, 0));
	CPen penNull(PS_NULL, 1, RGB(0, 0, 0));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));

	// Draw entire region
	CPen* ppenOld = m_MemDCPatternLv.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCPatternLv.SelectObject(&brushBlack);

	m_MemDCPatternLv.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCPatternLv.SetBkMode(TRANSPARENT);
	if (bDrawPatternLvNormalize)
	{
		// Draw VirtualLine
		m_MemDCPatternLv.SelectObject(&penGrayVirtual);

		for (i=1; i<16; i++)
		{
			m_MemDCPatternLv.MoveTo(rect.left+1, rect.bottom*i/16);
			m_MemDCPatternLv.LineTo(rect.right-1, rect.bottom*i/16);
			m_MemDCPatternLv.MoveTo(rect.right*i/16, rect.top+1);
			m_MemDCPatternLv.LineTo(rect.right*i/16, rect.bottom-1);
		}

		m_MemDCPatternLv.SelectObject(&penGrayLightVirtual);
		for (i=1; i<4; i++)
		{
			m_MemDCPatternLv.MoveTo(rect.left+1, rect.bottom*i/4);
			m_MemDCPatternLv.LineTo(rect.right-1, rect.bottom*i/4);
			m_MemDCPatternLv.MoveTo(rect.right*i/4, rect.top+1);
			m_MemDCPatternLv.LineTo(rect.right*i/4, rect.bottom-1);
		}

		// Draw Normalize Text BackGround
		m_MemDCPatternLv.SelectObject(&brushWhite);
		m_MemDCPatternLv.Rectangle(rect.left + 3, rect.top + 3, rect.left + 60, rect.top + 18);
	}

	m_MemDCPatternLv.SelectObject(pbrushOld);
	m_MemDCPatternLv.SelectObject(ppenOld);

	// Draw Max/Min Lv
	if (g_pcmMeasurePattern[0].dY != -1)
	{
		char szText[32];
		m_MemDCPatternLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));

		if (bDrawPatternLvNormalize)
		{
			m_MemDCPatternLv.SetTextColor(RGB(0,0,0));
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 5, "Normalized");
			m_MemDCPatternLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		}
		else
		{
			m_MemDCPatternLv.SetTextColor(RGB(255,255,0));
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 5, "Normalize");

			m_MemDCPatternLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));		
			sprintf_s(szText, "Max = %.3lf nits", g_pcmMeasurePattern[255].dY);
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 25, szText);
			sprintf_s(szText, "Min = %.3lf nits", g_pcmMeasurePattern[0].dY);
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 45, szText);
			sprintf_s(szText, "CR = %.3lf", g_pcmMeasurePattern[255].dY/g_pcmMeasurePattern[0].dY);
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 65, szText);
		}

		m_MemDCPatternLv.SelectStockObject(SYSTEM_FONT);
	}

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = 256;
	dptMax.y = 500;
	if (bDrawPatternLvNormalize) dptMax.y = 1;

	rect.DeflateRect(1, 1);

	//Draw Reference
	if (bDrawPatternLvNormalize)
	{
		// Draw 2.0
		m_MemDCPatternLv.SelectObject(&penMagenta);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCPatternLv.MoveTo(pt);

		for (i = 0 ; i < 256 ; i++)
		{
			dptValue.x = pdPatternGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(pdPatternGammaIdxLinear[i] / (double)(255), (double)2.0);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%16 > 4) m_MemDCPatternLv.SelectObject(&penMagenta);
			else m_MemDCPatternLv.SelectObject(&penNull);

			m_MemDCPatternLv.LineTo(pt);
		}

		// Draw text
		{
			m_MemDCPatternLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 25, "G=2.0");
			m_MemDCPatternLv.MoveTo(40, rect.top + 30);
			m_MemDCPatternLv.LineTo(55, rect.top + 30);
			m_MemDCPatternLv.SelectStockObject(SYSTEM_FONT);
		}

		m_MemDCPatternLv.SelectObject(ppenOld);

		// Draw 2.2
		m_MemDCPatternLv.SelectObject(&penCyan);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCPatternLv.MoveTo(pt);

		for (i = 0 ; i < 256 ; i++)
		{
			dptValue.x = pdPatternGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(pdPatternGammaIdxLinear[i] / (double)(255), (double)2.2);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%16 > 4) m_MemDCPatternLv.SelectObject(&penCyan);
			else m_MemDCPatternLv.SelectObject(&penNull);

			m_MemDCPatternLv.LineTo(pt);
		}

		// Draw text
		{
			m_MemDCPatternLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 45, "G=2.2");
			m_MemDCPatternLv.MoveTo(40, rect.top + 50);
			m_MemDCPatternLv.LineTo(55, rect.top + 50);
			m_MemDCPatternLv.SelectStockObject(SYSTEM_FONT);
		}

		m_MemDCPatternLv.SelectObject(ppenOld);

		// Draw 2.5
		m_MemDCPatternLv.SelectObject(&penYellow);

		dptValue.x = 0;
		dptValue.y = 1 / g_dContrastRatio;

		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCPatternLv.MoveTo(pt);

		for (i = 0 ; i < 256 ; i++)
		{
			dptValue.x = pdPatternGammaIdxLinear[i];
			dptValue.y = 1 / g_dContrastRatio + pow(pdPatternGammaIdxLinear[i] / (double)(255), (double)2.5);

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
			if (i%16 > 4) m_MemDCPatternLv.SelectObject(&penYellow);
			else m_MemDCPatternLv.SelectObject(&penNull);

			m_MemDCPatternLv.LineTo(pt);
		}

		// Draw text
		{
			m_MemDCPatternLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			m_MemDCPatternLv.TextOut(rect.left + 5, rect.top + 65, "G=2.5");
			m_MemDCPatternLv.MoveTo(40, rect.top + 70);
			m_MemDCPatternLv.LineTo(55, rect.top + 70);
			m_MemDCPatternLv.SelectStockObject(SYSTEM_FONT);
		}

		m_MemDCPatternLv.SelectObject(ppenOld);
	}

	// Draw Pattern Lv Curve
	ppenOld = m_MemDCPatternLv.SelectObject(&penWhite);

	dptValue.x = 0;
	dptValue.y = g_pcmMeasurePattern[0].dY;
	if (bDrawPatternLvNormalize) dptValue.y = g_pcmMeasurePattern[0].dY/g_pcmMeasurePattern[255].dY;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCPatternLv.MoveTo(pt);

	for (i = 0 ; i < 256 ; i++)
	{
		if (g_pcmMeasurePattern[i].dY != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmMeasurePattern[i].dY;
			if (bDrawPatternLvNormalize) dptValue.y = g_pcmMeasurePattern[i].dY/g_pcmMeasurePattern[255].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCPatternLv.LineTo(pt);
		}
	}

	m_MemDCPatternLv.SelectObject(ppenOld);

	GetDlgItem(IDC_CORRECT_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::DrawMemPatternxyCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_CORRECT_CURVE)->GetDC();
	GetDlgItem(IDC_CORRECT_CURVE)->GetClientRect(&rect);
	m_MemDCPatternxy.DeleteDC();
	m_MemDCPatternxy.CreateCompatibleDC(pDC);
	m_MemBitmapPatternxy.DeleteObject();
	m_MemBitmapPatternxy.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitPatternxy = m_MemDCPatternxy.SelectObject(&m_MemBitmapPatternxy);
	m_MemDCPatternxy.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 255, 0));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	CPen* ppenOld = m_MemDCPatternxy.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCPatternxy.SelectObject(&brushBlack);

	m_MemDCPatternxy.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCPatternxy.SelectObject(pbrushOld);
	m_MemDCPatternxy.SelectObject(ppenOld);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = 256;
	dptMax.y = g_dXYMax;

	rect.DeflateRect(1, 1);

	// Draw Pattern x Curve
	ppenOld = m_MemDCPatternxy.SelectObject(&penRed);

	dptValue.x = 0;
	dptValue.y = g_pcmMeasurePattern[0].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCPatternxy.MoveTo(pt);

	for (i = 0 ; i < 256 ; i++)
	{
		if (g_pcmMeasurePattern[i].dx != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmMeasurePattern[i].dx;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCPatternxy.LineTo(pt);
		}
	}

	m_MemDCPatternxy.SelectObject(ppenOld);

	// Draw Pattern y Curve
	ppenOld = m_MemDCPatternxy.SelectObject(&penGreen);

	dptValue.x = 0;
	dptValue.y = g_pcmMeasurePattern[0].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCPatternxy.MoveTo(pt);

	for (i = 0 ; i < 256 ; i++)
	{
		if (g_pcmMeasurePattern[i].dy != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmMeasurePattern[i].dy;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCPatternxy.LineTo(pt);
		}
	}

	m_MemDCPatternxy.SelectObject(ppenOld);

	GetDlgItem(IDC_CORRECT_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::DrawEstimateLvCurve()
{
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetDC();
	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penYellowDot(PS_DOT, 1, RGB(255, 255, 0));

	CPen* ppenOld;

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
//	dptMax.y = 500;
	{
		char szText[32];
		GetDlgItemText(IDC_STATIC_E_MAX_LV, szText, 32);
		dptMax.y = atof(szText);
	}

	// Draw final Lv Curve
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCEstimateLv, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

	if (!bShowPositionEstimateLv || m_dptEstimateLv.x < 0) goto end_session;
	// Draw Max/Min Lv
	if (g_pcmEstimate[0].dY < 0) goto end_session;
	{
		char szText[32];
		MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		MemDC.SetBkMode(TRANSPARENT);

		MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		MemDC.TextOut(rect.right - 75, rect.bottom - 30, "Index ");
		sprintf(szText, "= %d", ROUND(m_dptEstimateLv.x));
		MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 15, "Lv ");
		sprintf(szText, "= %.3lf", g_pcmEstimate[ROUND(m_dptEstimateLv.x)].dY);
		MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);
		MemDC.SelectStockObject(SYSTEM_FONT);
	}

	rect.DeflateRect(1, 1);

	// Draw final Lv Curve
	ppenOld = MemDC.SelectObject(&penYellowDot);

	dptValue.x = ROUND(m_dptEstimateLv.x);
	dptValue.y = g_pcmEstimate[ROUND(m_dptEstimateLv.x)].dY;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt.x, rect.top+1);
	MemDC.LineTo(pt.x, rect.bottom-1);
	MemDC.MoveTo(rect.left+1, pt.y);
	MemDC.LineTo(rect.right-1, pt.y);

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawMemEstimateLvCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetDC();
	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->GetClientRect(&rect);
	m_MemDCEstimateLv.DeleteDC();
	m_MemDCEstimateLv.CreateCompatibleDC(pDC);
	m_MemBitmapEstimateLv.DeleteObject();
	m_MemBitmapEstimateLv.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitEstimateLv = m_MemDCEstimateLv.SelectObject(&m_MemBitmapEstimateLv);
	m_MemDCEstimateLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region
	CPen* ppenOld = m_MemDCEstimateLv.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCEstimateLv.SelectObject(&brushBlack);

	m_MemDCEstimateLv.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCEstimateLv.SelectObject(pbrushOld);
	m_MemDCEstimateLv.SelectObject(ppenOld);

	// Draw Max/Min Lv
	if (g_pcmEstimate[0].dY != -1)
	{
		char szText[32];
		m_MemDCEstimateLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		m_MemDCEstimateLv.SetBkMode(TRANSPARENT);

		m_MemDCEstimateLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		sprintf(szText, "Max = %.3lf nits", g_pcmEstimate[GAMMA_LEVEL_TOTAL-1].dY);
		m_MemDCEstimateLv.TextOut(rect.left + 5, rect.top + 25, szText);
		sprintf(szText, "Min = %.3lf nits", g_pcmEstimate[0].dY);
		m_MemDCEstimateLv.TextOut(rect.left + 5, rect.top + 45, szText);
		//TRACE("%lf, %lf", g_pcmEstimate[GAMMA_LEVEL_TOTAL-1].dY, g_pcmEstimate[0].dY);
		sprintf(szText, "CR = %.3lf", (g_pcmEstimate[GAMMA_LEVEL_TOTAL-1].dY)/(g_pcmEstimate[0].dY));
		m_MemDCEstimateLv.TextOut(rect.left + 5, rect.top + 65, szText);
		m_MemDCEstimateLv.SelectStockObject(SYSTEM_FONT);
	}

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
//	dptMax.y = 500;
	{
		char szText[32];
		GetDlgItemText(IDC_STATIC_M_MAX_LV, szText, 32);
		dptMax.y = atof(szText);
		sprintf(szText, "%d", (int)dptMax.y);
		SetDlgItemText(IDC_STATIC_E_MAX_LV, szText);
	}

	rect.DeflateRect(1, 1);

	// Draw estimate Lv Curve
	ppenOld = m_MemDCEstimateLv.SelectObject(&penWhite);

	dptValue.x = 0;
	dptValue.y = g_pcmEstimate[0].dY;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCEstimateLv.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_pcmEstimate[i].dY != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmEstimate[i].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCEstimateLv.LineTo(pt);
		}
	}

	m_MemDCEstimateLv.SelectObject(ppenOld);

	GetDlgItem(IDC_ESTIMATE_LV_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawEstimatexyCurve()
{
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetDC();
	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRedDot(PS_DOT, 1, RGB(255, 0, 0));
	CPen penGreenDot(PS_DOT, 1, RGB(0, 255, 0));
	CPen penYellowDot(PS_DOT, 1, RGB(255, 255, 0));

	CPen* ppenOld;

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
	dptMax.y = g_dXYMax;

	// Draw estimated xy Curve
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCEstimatexy, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

	if (!bShowPositionEstimatexy || m_dptEstimatexy.x < 0) goto end_session;
	// Draw Min/Max Index x, y
	if (g_pcmEstimate[0].dx < 0) goto end_session;
	{
		char szText[32];
		double T;
		MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		MemDC.SetBkMode(TRANSPARENT);

		MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		MemDC.TextOut(rect.right - 75, rect.bottom - 60, "Index ");
		sprintf(szText, "= %d", ROUND(m_dptEstimatexy.x));
		MemDC.TextOut(rect.right - 45, rect.bottom - 60, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 45, "x ");
		sprintf(szText, "= %.4lf", g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dx);
		MemDC.TextOut(rect.right - 45, rect.bottom - 45, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 30, "y ");
		sprintf(szText, "= %.4lf", g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dy);
		MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);

		T = CalcColorTemp(g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dx, g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dy);
		MemDC.TextOut(rect.right - 75, rect.bottom - 15, "T ");
		if (T < 0) sprintf(szText, "");
		else if (T > 25000 || T < 2000) sprintf(szText, "> 25000");
		else sprintf(szText, "= %.1lf", T);
		MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);

		MemDC.SelectStockObject(SYSTEM_FONT);
	}

	rect.DeflateRect(1, 1);

	// Draw estimated xy Curve
	dptValue.x = ROUND(m_dptEstimatexy.x);
	dptValue.y = g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	ppenOld = MemDC.SelectObject(&penYellowDot);
	MemDC.MoveTo(pt.x, rect.top+1);
	MemDC.LineTo(pt.x, rect.bottom-1);
	if (dptValue.y > dptMin.y)
	{
		MemDC.SelectObject(&penRedDot);
		MemDC.MoveTo(rect.left+1, pt.y);
		MemDC.LineTo(rect.right-1, pt.y);
	}

	dptValue.x = ROUND(m_dptEstimatexy.x);
	dptValue.y = g_pcmEstimate[ROUND(m_dptEstimatexy.x)].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	if (dptValue.y > dptMin.y)
	{
		MemDC.SelectObject(&penGreenDot);
		MemDC.MoveTo(rect.left+1, pt.y);
		MemDC.LineTo(rect.right-1, pt.y);
	}

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawMemEstimatexyCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetDC();
	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->GetClientRect(&rect);
	m_MemDCEstimatexy.DeleteDC();
	m_MemDCEstimatexy.CreateCompatibleDC(pDC);
	m_MemBitmapEstimatexy.DeleteObject();
	m_MemBitmapEstimatexy.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitEstimatexy = m_MemDCEstimatexy.SelectObject(&m_MemBitmapEstimatexy);
	m_MemDCEstimatexy.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 255, 0));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	CPen* ppenOld = m_MemDCEstimatexy.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCEstimatexy.SelectObject(&brushBlack);

	m_MemDCEstimatexy.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCEstimatexy.SelectObject(pbrushOld);
	m_MemDCEstimatexy.SelectObject(ppenOld);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
	dptMax.y = g_dXYMax;

	rect.DeflateRect(1, 1);

	// Draw estimate x Curve
	ppenOld = m_MemDCEstimatexy.SelectObject(&penRed);

	dptValue.x = 0;
	dptValue.y = g_pcmEstimate[0].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCEstimatexy.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_pcmEstimate[i].dx != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmEstimate[i].dx;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCEstimatexy.LineTo(pt);
		}
	}

	m_MemDCEstimatexy.SelectObject(ppenOld);

	// Draw estimate y Curve
	ppenOld = m_MemDCEstimatexy.SelectObject(&penGreen);

	dptValue.x = 0;
	dptValue.y = g_pcmEstimate[0].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCEstimatexy.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (g_pcmEstimate[i].dy != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = g_pcmEstimate[i].dy;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCEstimatexy.LineTo(pt);
		}
	}

	m_MemDCEstimatexy.SelectObject(ppenOld);

	GetDlgItem(IDC_ESTIMATE_XY_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::DrawFinalLvCurve()
{
	POSITION pos, posRead;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CHROMATICITY *pcmFinal;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_FINAL_LV_CURVE)->GetDC();
	GetDlgItem(IDC_FINAL_LV_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penYellowDot(PS_DOT, 1, RGB(255, 255, 0));

	CPen* ppenOld;

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
//	dptMax.y = 500;
	{
		char szText[32];
		GetDlgItemText(IDC_STATIC_M_MAX_LV, szText, 32);
		dptMax.y = atof(szText);
	}

	// Draw final xy Curve
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCFinalLv, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

	// Draw final Lv Curve
	pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
	posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
	if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) goto end_session;
	else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
		pcmFinal = g_pcmMeasureFineTune;
	else if (!g_bDrawReadResult)
		pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
	else if (g_bDrawReadResult)
		pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);

	if (!bShowPositionFinalLv || m_dptFinalLv.x < 0) goto end_session;
	// Draw Max/Min Lv
	{
		char szText[32];
		MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		MemDC.SetBkMode(TRANSPARENT);

		MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		MemDC.TextOut(rect.right - 75, rect.bottom - 30, "Index ");
		sprintf_s(szText, "= %d", ROUND(m_dptFinalLv.x));
		MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 15, "Lv ");
		sprintf_s(szText, "= %.3lf", pcmFinal[ROUND(m_dptFinalLv.x)].dY);
		MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);
		MemDC.SelectStockObject(SYSTEM_FONT);
	}

	rect.DeflateRect(1, 1);

	// Draw final Lv Curve
	ppenOld = MemDC.SelectObject(&penYellowDot);

	dptValue.x = ROUND(m_dptFinalLv.x);
	dptValue.y = pcmFinal[ROUND(m_dptFinalLv.x)].dY;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	MemDC.MoveTo(pt.x, rect.top+1);
	MemDC.LineTo(pt.x, rect.bottom-1);
	MemDC.MoveTo(rect.left+1, pt.y);
	MemDC.LineTo(rect.right-1, pt.y);

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_FINAL_LV_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_FINAL_LV_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawMemFinalLvCurve()
{
	int i;
	POSITION pos, posRead;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CHROMATICITY *pcmFinal;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_FINAL_LV_CURVE)->GetDC();
	GetDlgItem(IDC_FINAL_LV_CURVE)->GetClientRect(&rect);
	m_MemDCFinalLv.DeleteDC();
	m_MemDCFinalLv.CreateCompatibleDC(pDC);
	m_MemBitmapFinalLv.DeleteObject();
	m_MemBitmapFinalLv.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitFinalLv = m_MemDCFinalLv.SelectObject(&m_MemBitmapFinalLv);
	m_MemDCFinalLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region
	CPen* ppenOld = m_MemDCFinalLv.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCFinalLv.SelectObject(&brushBlack);

	m_MemDCFinalLv.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCFinalLv.SelectObject(pbrushOld);
	m_MemDCFinalLv.SelectObject(ppenOld);

	rect.DeflateRect(1, 1);

	// Draw final Lv Curve
	pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
	posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
	if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) return;
	else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
		pcmFinal = g_pcmMeasureFineTune;
	else if (!g_bDrawReadResult)
		pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
	else if (g_bDrawReadResult)
		pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);

	// Draw title
	{
		char szText[32];
		m_MemDCFinalLv.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		m_MemDCFinalLv.SetBkMode(TRANSPARENT);
		
		if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult) sprintf(szText, "FineTune Measure");
		else if (g_nCurrentPosition == 0 && !g_bDrawReadResult) sprintf(szText, "Panel Original");
		else if (!g_bDrawReadResult) sprintf(szText, "Gamma%d", g_nCurrentPosition);
		else if (m_nCurrentReadPosition == 0 && g_bDrawReadResult) sprintf(szText, "Panel Original(ReadFile)");
		else if (g_bDrawReadResult) sprintf(szText, "Gamma%d(ReadFile)", m_nCurrentReadPosition);
		m_MemDCFinalLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		m_MemDCFinalLv.DrawText((CString) szText,rect,DT_CENTER);
		m_MemDCFinalLv.SelectStockObject(SYSTEM_FONT);
	}

	// Draw Max/Min Lv
	{
		char szText[32];
		m_MemDCFinalLv.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		sprintf_s(szText, "Max = %.3lf nits", pcmFinal[GAMMA_LEVEL_TOTAL-1].dY);
		m_MemDCFinalLv.TextOut(rect.left + 5, rect.top + 25, szText);
		sprintf_s(szText, "Min = %.3lf nits", pcmFinal[0].dY);
		m_MemDCFinalLv.TextOut(rect.left + 5, rect.top + 45, szText);
		sprintf_s(szText, "CR = %.3lf", pcmFinal[GAMMA_LEVEL_TOTAL-1].dY/pcmFinal[0].dY);
		m_MemDCFinalLv.TextOut(rect.left + 5, rect.top + 65, szText);
		m_MemDCFinalLv.SelectStockObject(SYSTEM_FONT);
	}

	// Draw final Lv Curve
	ppenOld = m_MemDCFinalLv.SelectObject(&penWhite);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = 0;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
//	dptMax.y = 500;
	{
		char szText[32];
		bool bReDrawEstimate = FALSE;
		GetDlgItemText(IDC_STATIC_M_MAX_LV, szText, 32);
		dptMax.y = atof(szText);

		while (dptMax.y < pcmFinal[GAMMA_LEVEL_TOTAL-1].dY )
		{
			dptMax.y += 50;
			sprintf_s(szText, "%d", (int)dptMax.y);
			bReDrawEstimate = TRUE;
		}

		SetDlgItemText(IDC_STATIC_M_MAX_LV, szText);

		if (bReDrawEstimate)
		{
			DrawMemEstimateLvCurve();
			DrawEstimateLvCurve();
		}
	}

	dptValue.x = 0;
	dptValue.y = pcmFinal[0].dY;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCFinalLv.MoveTo(pt);

	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (pcmFinal[i].dY != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = pcmFinal[i].dY;

			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCFinalLv.LineTo(pt);
		}
	}

	m_MemDCFinalLv.SelectObject(ppenOld);

	GetDlgItem(IDC_FINAL_LV_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::DrawFinalxyCurve()
{
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	POSITION pos = NULL, posRead = NULL;
	CHROMATICITY *pcmFinal;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_FINAL_XY_CURVE)->GetDC();
	GetDlgItem(IDC_FINAL_XY_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Create pen and brush
	CPen penRedDot(PS_DOT, 1, RGB(255, 0, 0));
	CPen penGreenDot(PS_DOT, 1, RGB(0, 255, 0));
	CPen penYellowDot(PS_DOT, 1, RGB(255, 255, 0));

	CPen* ppenOld;

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
	dptMax.y = g_dXYMax;

	// Draw final xy Curve
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCFinalxy, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

	pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
	posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
	if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) goto end_session;
	else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
		pcmFinal = g_pcmMeasureFineTune;
	else if (!g_bDrawReadResult) pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
	else if (g_bDrawReadResult) pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);

	if (!bShowPositionFinalxy || m_dptFinalxy.x < 0) goto end_session;
	// Draw Min/Max Index x, y
	{
		char szText[32];
		double T;
		MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		MemDC.SetBkMode(TRANSPARENT);

		MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		MemDC.TextOut(rect.right - 75, rect.bottom - 60, "Index ");
		sprintf_s(szText, "= %d", ROUND(m_dptFinalxy.x));
		MemDC.TextOut(rect.right - 45, rect.bottom - 60, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 45, "x ");
		sprintf_s(szText, "= %.4lf", pcmFinal[ROUND(m_dptFinalxy.x)].dx);
		MemDC.TextOut(rect.right - 45, rect.bottom - 45, szText);
		MemDC.TextOut(rect.right - 75, rect.bottom - 30, "y ");
		sprintf_s(szText, "= %.4lf", pcmFinal[ROUND(m_dptFinalxy.x)].dy);
		MemDC.TextOut(rect.right - 45, rect.bottom - 30, szText);

		T = CalcColorTemp(pcmFinal[ROUND(m_dptFinalxy.x)].dx, pcmFinal[ROUND(m_dptFinalxy.x)].dy);
		MemDC.TextOut(rect.right - 75, rect.bottom - 15, "T ");
		if (T < 0) sprintf_s(szText, "");
		else if (T > 25000 || T < 2000) sprintf_s(szText, "> 25000");
		else sprintf_s(szText, "= %.1lf", T);
		MemDC.TextOut(rect.right - 45, rect.bottom - 15, szText);


		MemDC.SelectStockObject(SYSTEM_FONT);
	}

	rect.DeflateRect(1, 1);

	// Draw final xy Curve
	dptValue.x = ROUND(m_dptFinalxy.x);
	dptValue.y = pcmFinal[ROUND(m_dptFinalxy.x)].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	ppenOld = MemDC.SelectObject(&penYellowDot);
	MemDC.MoveTo(pt.x, rect.top+1);
	MemDC.LineTo(pt.x, rect.bottom-1);
	if (dptValue.y > dptMin.y)
	{
		MemDC.SelectObject(&penRedDot);
		MemDC.MoveTo(rect.left+1, pt.y);
		MemDC.LineTo(rect.right-1, pt.y);
	}

	dptValue.x = ROUND(m_dptFinalxy.x);
	dptValue.y = pcmFinal[ROUND(m_dptFinalxy.x)].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	if (dptValue.y > dptMin.y)
	{
		MemDC.SelectObject(&penGreenDot);
		MemDC.MoveTo(rect.left+1, pt.y);
		MemDC.LineTo(rect.right-1, pt.y);
	}

	MemDC.SelectObject(ppenOld);

end_session:
	GetDlgItem(IDC_FINAL_XY_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_FINAL_XY_CURVE)->ReleaseDC(pDC);	
}

void CResultDlg::DrawMemFinalxyCurve()
{
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	POSITION pos = NULL, posRead = NULL;
	CHROMATICITY *pcmFinal;
	CRect rect;
	CDC* pDC=GetDlgItem(IDC_FINAL_XY_CURVE)->GetDC();
	GetDlgItem(IDC_FINAL_XY_CURVE)->GetClientRect(&rect);
	m_MemDCFinalxy.DeleteDC();
	m_MemDCFinalxy.CreateCompatibleDC(pDC);
	m_MemBitmapFinalxy.DeleteObject();
	m_MemBitmapFinalxy.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitFinalxy = m_MemDCFinalxy.SelectObject(&m_MemBitmapFinalxy);
	m_MemDCFinalxy.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penRed(PS_SOLID, 2, RGB(255, 0, 0));
	CPen penGreen(PS_SOLID, 2, RGB(0, 255, 0));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region
	CPen* ppenOld = m_MemDCFinalxy.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCFinalxy.SelectObject(&brushBlack);

	m_MemDCFinalxy.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDCFinalxy.SelectObject(pbrushOld);
	m_MemDCFinalxy.SelectObject(ppenOld);

	// Set max and min value of region
	dptMin.x = 0;
	dptMin.y = g_dXYMin;
//	dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	dptMax.x = GAMMA_LEVEL_TOTAL;
	dptMax.y = g_dXYMax;

	rect.DeflateRect(1, 1);

	// Draw final xy Curve
	pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
	posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
	if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) return;
	else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
	{
		pcmFinal = g_pcmMeasureFineTune;
	}
	else if (!g_bDrawReadResult)
	{
		pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
	}
	else if (g_bDrawReadResult)
	{
		pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);
	}

	// Draw text
	{
		char szText[32];
		m_MemDCFinalxy.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
		m_MemDCFinalxy.SetBkMode(TRANSPARENT);
		
		if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult) sprintf_s(szText, "FineTune Measure");
		else if (g_nCurrentPosition == 0 && !g_bDrawReadResult) sprintf_s(szText, "Panel Original");
		else if (!g_bDrawReadResult) sprintf_s(szText, "Gamma%d", g_nCurrentPosition);
		else if (m_nCurrentReadPosition == 0 && g_bDrawReadResult) sprintf_s(szText, "Panel Original(ReadFile)");
		else if (g_bDrawReadResult) sprintf_s(szText, "Gamma%d(ReadFile)", m_nCurrentReadPosition);
		m_MemDCFinalxy.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
		m_MemDCFinalxy.DrawText((CString) szText,rect,DT_CENTER);
		m_MemDCFinalxy.SelectStockObject(SYSTEM_FONT);
	}

	// Draw final xy Curve
	ppenOld = m_MemDCFinalxy.SelectObject(&penRed);

	dptValue.x = 0;
	dptValue.y = pcmFinal[0].dx;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCFinalxy.MoveTo(pt);

	//R curve in Measured final x,y
	
	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (pcmFinal[i].dx != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = pcmFinal[i].dx;
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCFinalxy.LineTo(pt);
		}
	}

	m_MemDCFinalxy.SelectObject(ppenOld);

	// Draw final y Curve
	ppenOld = m_MemDCFinalxy.SelectObject(&penGreen);

	dptValue.x = 0;
	dptValue.y = pcmFinal[0].dy;

	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCFinalxy.MoveTo(pt);

	//G curve in Measured final x,y
	
	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		if (pcmFinal[i].dy != -1)
		{
			dptValue.x = (double)i;
			dptValue.y = pcmFinal[i].dy;
			TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

			m_MemDCFinalxy.LineTo(pt);
		}
	}

	m_MemDCFinalxy.SelectObject(ppenOld);

	GetDlgItem(IDC_FINAL_XY_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::OnSaveMTargetLv() 
{
	POSITION pos = NULL, posRead = NULL;
	CHROMATICITY *pcmFinal;
	char szFile[256];
	CFileDialog dlg(FALSE, "txt", "TargetLv", OFN_OVERWRITEPROMPT, "Target Lv Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
		posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
		if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) return;
		else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
			pcmFinal = g_pcmMeasureFineTune;
		else if (!g_bDrawReadResult)
			pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
		else if (g_bDrawReadResult)
			pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveTargetLv(szFile, pcmFinal);
	}
}


void CResultDlg::OnSaveMTargetXy() 
{
	POSITION pos = NULL, posRead = NULL;
	CHROMATICITY *pcmFinal;
	char szFile[256];
	CFileDialog dlg(FALSE, "txt", "Targetxy", OFN_OVERWRITEPROMPT, "Target xy Files (*.txt)|*.txt|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		pos = g_cmMeasureList.FindIndex(g_nCurrentPosition);
		posRead = pcmMeasureReadList.FindIndex(m_nCurrentReadPosition);
		if (pos == NULL && posRead == NULL && g_pcmMeasureFineTune[0].dY == -1) return;
		else if (g_nCurrentPosition == g_nMaxPosition && !g_bDrawReadResult)
			pcmFinal = g_pcmMeasureFineTune;
		else if (!g_bDrawReadResult)
			pcmFinal = (CHROMATICITY*)g_cmMeasureList.GetAt(pos);
		else if (g_bDrawReadResult)
			pcmFinal = (CHROMATICITY*)pcmMeasureReadList.GetAt(posRead);

		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
		SaveTargetXY(szFile, pcmFinal);
	}
}

BOOL CResultDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) return TRUE;
	else
	return CDialog::PreTranslateMessage(pMsg);
}

void CResultDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	int i;

	if (m_rectFinalLv.PtInRect(point) || m_rectFinalxy.PtInRect(point))
	{
		char szText[32];
		RECT rect;
		GetWindowRect(&rect);
		int nTempPosition;

		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		//if (g_cmMeasureList.GetTailPosition() != NULL || pcmMeasureReadList.GetTailPosition() != NULL || g_pcmMeasureFineTune[0].dY != -1)
		if (!g_cmMeasureList.IsEmpty() || !pcmMeasureReadList.IsEmpty() || g_pcmMeasureFineTune[0].dY != -1)
		{
			for (i = 0; i < g_nMaxPosition+1; i++)
			{
				if (i == g_nMaxPosition)
				{
					sprintf_s(szText, "FineTune Measure");
				}
				else if (i == 0)
				{
					sprintf_s(szText, "Panel Original");
				} 
				else sprintf_s(szText, "Gamma%d", i);

				if (i == g_nMaxPosition && g_pcmMeasureFineTune[0].dY == -1) continue;
				if (i == g_nCurrentPosition)
					SubMenu.AppendMenu(MF_STRING | g_bDrawReadResult?0:MFS_CHECKED, i+100, szText);
				else SubMenu.AppendMenu(MF_STRING, i+100, szText);
			}
			//if (pcmMeasureReadList.GetTailPosition() != NULL && (g_cmMeasureList.GetTailPosition() != NULL || g_pcmMeasureFineTune[0].dY != -1)) SubMenu.AppendMenu(MF_SEPARATOR);
			if (!pcmMeasureReadList.IsEmpty() && (!g_cmMeasureList.IsEmpty() || g_pcmMeasureFineTune[0].dY != -1)) SubMenu.AppendMenu(MF_SEPARATOR);
			for (i = 0; i < m_nMaxReadPosition; i++)
			{
				if (i == 0)
				{
					sprintf_s(szText, "Panel Original(ReadFile)");
				} 
				else sprintf_s(szText, "Gamma%d(ReadFile)", i);

				if (i == m_nMaxReadPosition) continue;
				if (i == m_nCurrentReadPosition)
					SubMenu.AppendMenu(MF_STRING | g_bDrawReadResult?MFS_CHECKED:0, i+200, szText);
				else SubMenu.AppendMenu(MF_STRING, i+200, szText);
			}
			SubMenu.AppendMenu(MF_SEPARATOR);
			SubMenu.AppendMenu(MF_STRING, 2100, "Load Result Curve");
			SubMenu.AppendMenu(MF_STRING, 3100, "Load Result Curve Advance");
			SubMenu.AppendMenu(MF_SEPARATOR);
			if ((bShowPositionFinalLv && m_rectFinalLv.PtInRect(point)) || (bShowPositionFinalxy && m_rectFinalxy.PtInRect(point)))
				SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 1100, "Show Position");
			else SubMenu.AppendMenu(MF_STRING, 1100, "Show Position");

			nTempPosition = (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))-100;
			if (nTempPosition == 1000)
			{
				if (m_rectFinalLv.PtInRect(point))
				{
					bShowPositionFinalLv = !bShowPositionFinalLv;
					bMouseDownFinalLv = FALSE;
					DrawFinalLvCurve();
				}
				else if (m_rectFinalxy.PtInRect(point))
				{
					bShowPositionFinalxy = !bShowPositionFinalxy;
					bMouseDownFinalxy = FALSE;
					DrawFinalxyCurve();
				}
			}
			else if (nTempPosition == 2000)
			{
				if (LoadMeasureCurve())
				{
					g_bDrawReadResult = TRUE;
					DrawMemFinalLvCurve();
					DrawFinalLvCurve();
					DrawMemFinalxyCurve();
					DrawFinalxyCurve();
					DrawMeasureCurve();
					DrawCorrectCurve();
				}
			}
			else if (nTempPosition == 3000)
			{
				if (LoadMeasureCurveAdv())
				{
					g_bDrawReadResult = TRUE;
					DrawMemFinalLvCurve();
					DrawFinalLvCurve();
					DrawMemFinalxyCurve();
					DrawFinalxyCurve();
					DrawMeasureCurve();
					DrawCorrectCurve();
				}
			}
			else if (nTempPosition >= 100 && (m_nCurrentReadPosition != (nTempPosition-100) || !g_bDrawReadResult))
			{
				g_bDrawReadResult = TRUE;
				m_nCurrentReadPosition = nTempPosition-100;
				DrawMemFinalLvCurve();
				DrawFinalLvCurve();
				DrawMemFinalxyCurve();
				DrawFinalxyCurve();
				DrawMeasureCurve();
			}
			else if (nTempPosition >= 0 && nTempPosition < 100 && (g_nCurrentPosition != nTempPosition || g_bDrawReadResult))
			{
				g_bDrawReadResult = FALSE;
				g_nCurrentPosition = nTempPosition;
				DrawMemFinalLvCurve();
				DrawFinalLvCurve();
				DrawMemFinalxyCurve();
				DrawFinalxyCurve();
				DrawMeasureCurve();
			}
		}
		else
		{
			SubMenu.AppendMenu(MF_STRING, 2100, "Load Result Curve");
			SubMenu.AppendMenu(MF_STRING, 3100, "Load Result Curve Advance");
			nTempPosition = (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))-100;
			if (nTempPosition == 2000)
			{
				if (LoadMeasureCurve())
				{
					g_bDrawReadResult = TRUE;
					DrawMemFinalLvCurve();
					DrawFinalLvCurve();
					DrawMemFinalxyCurve();
					DrawFinalxyCurve();
					DrawMeasureCurve();
					DrawCorrectCurve();
				}
			}
			else if (nTempPosition == 3000)
			{
				if (LoadMeasureCurveAdv())
				{
					g_bDrawReadResult = TRUE;
					DrawMemFinalLvCurve();
					DrawFinalLvCurve();
					DrawMemFinalxyCurve();
					DrawFinalxyCurve();
					DrawMeasureCurve();
					DrawCorrectCurve();
				}
			}
		}
	}
	else if ((m_rectEstimateLv.PtInRect(point) || m_rectEstimatexy.PtInRect(point)) && g_pcmEstimate[0].dY>0)
	{
		int nPosition = 0;
		RECT rect;
		GetWindowRect(&rect);

		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		SubMenu.AppendMenu(MF_STRING, 100, "Save gm File");
		SubMenu.AppendMenu(MF_SEPARATOR);
		if ((bShowPositionEstimateLv && m_rectEstimateLv.PtInRect(point)) || (bShowPositionEstimatexy && m_rectEstimatexy.PtInRect(point)))
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 1000, "Show Position");
		else SubMenu.AppendMenu(MF_STRING, 1000, "Show Position");

		nPosition = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		if (nPosition == 100)
		{
			char szFile[256];
			CFileDialog dlg(FALSE, "gm", "TargetTable", OFN_OVERWRITEPROMPT, "Target Table Files (*.gm)|*.gm|All Files (*.*)|*.*||", this);
			if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

			if(dlg.DoModal() == IDOK)
			{
				sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());
				SaveTargetTable(szFile, g_pcmEstimate, g_prgbGamma);
			}
		}
		else if (nPosition == 1000)
		{
			if (m_rectEstimateLv.PtInRect(point))
			{
				bShowPositionEstimateLv = !bShowPositionEstimateLv;
				bMouseDownEstimateLv = FALSE;
				DrawEstimateLvCurve();
			}
			else if (m_rectEstimatexy.PtInRect(point))
			{
				bShowPositionEstimatexy = !bShowPositionEstimatexy;
				bMouseDownEstimatexy = FALSE;
				DrawEstimatexyCurve();
			}
		}
	}
	else if (m_rectPatternxyLv.PtInRect(point))
	{
		int nPosition = 0;
		RECT rect;
		GetWindowRect(&rect);
//		double dMatrixRGB2XYZ[3][3] = {{0.41238088382690, 0.35757283557325, 0.18045229774479}, {0.21261986310490, 0.71513878784132, 0.072149943396313}, {0.019343495678925, 0.11921216940564, 0.95050656641271}};
//		double dMatrixXYZ2RGB[3][3] = {{3.2410, -1.5374, -0.4986}, {-0.9692, 1.8760, 0.0416}, {0.0556, -0.2040, 1.0570}};
//		double dMatrixRGB2XYZ[3][3] = {{0.422871, 0.3336576, 0.19246}, {0.224173, 0.688257, 0.090295}, {0.014623, 0.069723, 1.050992}};
//		double dMatrixXYZ2RGB[3][3] = {{3.180703, -1.50958, -0.45276}, {-1.03923, 1.958928, 0.022007}, {0.024689, -0.10895, 0.956322}};

		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		if (bDrawMeasurePattern && !bDrawCIERange && g_bCanDrawMeasurePattern)
		{
			SubMenu.AppendMenu(MF_STRING, 100, "Gamma Correct Curve");
			SubMenu.AppendMenu(MF_STRING, 103, "Panel Color Gamut");
			if (bShowPatternxyLv)
			{
				SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 101, "Pattern Measured Lv");
				SubMenu.AppendMenu(MF_STRING, 102, "Pattern Measured xy");
			}
			else
			{
				SubMenu.AppendMenu(MF_STRING, 101, "Pattern Measured Lv");
				SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 102, "Pattern Measured xy");
			}
			SubMenu.AppendMenu(MF_SEPARATOR);
			if ((bShowPositionPatternLv && bShowPatternxyLv) || (bShowPositionPatternxy && !bShowPatternxyLv))
				SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 1000, "Show Position");
			else SubMenu.AppendMenu(MF_STRING, 1000, "Show Position");

		}
		else if (!bDrawCIERange && g_bCanDrawMeasurePattern)
		{
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 100, "Gamma Correct Curve");
			SubMenu.AppendMenu(MF_STRING, 103, "Panel Color Gamut");
			SubMenu.AppendMenu(MF_STRING, 101, "Pattern Measured Lv");
			SubMenu.AppendMenu(MF_STRING, 102, "Pattern Measured xy");
		}
		else if (bDrawCIERange && g_bCanDrawMeasurePattern)
		{
			SubMenu.AppendMenu(MF_STRING, 100, "Gamma Correct Curve");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 103, "Panel Color Gamut");
			SubMenu.AppendMenu(MF_STRING, 101, "Pattern Measured Lv");
			SubMenu.AppendMenu(MF_STRING, 102, "Pattern Measured xy");
		}
		else if (bDrawCIERange && !g_bCanDrawMeasurePattern)
		{
			SubMenu.AppendMenu(MF_STRING, 100, "Gamma Correct Curve");
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 103, "Panel Color Gamut");
		}
		else if (!bDrawCIERange && !g_bCanDrawMeasurePattern)
		{
			SubMenu.AppendMenu(MF_STRING | MFS_CHECKED, 100, "Gamma Correct Curve");
			SubMenu.AppendMenu(MF_STRING, 103, "Panel Color Gamut");
		}
		nPosition = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
		((CComboBox*)GetDlgItem(IDC_COMBO_COLORSPACE))->ShowWindow((nPosition == 103) ? SW_SHOW : SW_HIDE);
		if (nPosition == 100)
		{
			bDrawCIERange = FALSE;
			bDrawMeasurePattern = FALSE;
			DrawCorrectCurve();
		}
		else if (nPosition == 101)
		{
			bDrawCIERange = FALSE;
			bDrawMeasurePattern = TRUE;
			bShowPatternxyLv = TRUE;
			DrawCorrectCurve();
		}
		else if (nPosition == 102)
		{
			bDrawCIERange = FALSE;
			bDrawMeasurePattern = TRUE;
			bShowPatternxyLv = FALSE;
			DrawCorrectCurve();
		}
		else if (nPosition == 103)
		{
			bDrawCIERange = TRUE;
			bDrawMeasurePattern = FALSE;
			DrawMemCIE();
			DrawCorrectCurve();
		}

		else if (nPosition == 1000)
		{
			if (bShowPatternxyLv)
			{
				bShowPositionPatternLv = !bShowPositionPatternLv;
				bMouseDownPatternLv = FALSE;
			}
			else
			{
				bShowPositionPatternxy = !bShowPositionPatternxy;
				bMouseDownPatternxy = FALSE;
			}
			DrawCorrectCurve();
		}

	}

	CDialog::OnRButtonDown(nFlags, point);
}

void CResultDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectR.PtInRect(point)) m_bViewR = !m_bViewR;
	else if (m_rectG.PtInRect(point)) m_bViewG = !m_bViewG;
	else if (m_rectB.PtInRect(point)) m_bViewB = !m_bViewB;
	else if (m_rectW.PtInRect(point)) m_bViewW = !m_bViewW;
	else if (m_rect20.PtInRect(point)) m_bView20 = !m_bView20;
	else if (m_rect22.PtInRect(point)) m_bView22 = !m_bView22;
	else if (m_rect25.PtInRect(point)) m_bView25 = !m_bView25;
	else if (m_rectPatternLvNormalize.PtInRect(point))
	{
		bDrawPatternLvNormalize = !bDrawPatternLvNormalize;
		DrawMemPatternLvCurve();
		DrawCorrectCurve();
	}
	else if (m_rectEstimateLv.PtInRect(point) && bShowPositionEstimateLv) bMouseDownEstimateLv = !bMouseDownEstimateLv;
	else if (m_rectEstimatexy.PtInRect(point) && bShowPositionEstimatexy) bMouseDownEstimatexy = !bMouseDownEstimatexy;
	else if (m_rectFinalLv.PtInRect(point) && bShowPositionFinalLv) bMouseDownFinalLv = !bMouseDownFinalLv;
	else if (m_rectFinalxy.PtInRect(point) && bShowPositionFinalxy) bMouseDownFinalxy = !bMouseDownFinalxy;
	else if (m_rectPatternxyLv.PtInRect(point) && g_bCanDrawMeasurePattern && bDrawMeasurePattern)
	{
		if (bShowPatternxyLv)
		{
			if (bShowPositionPatternLv) bMouseDownPatternLv = !bMouseDownPatternLv;
		}
		else
		{
			if (bShowPositionPatternxy) bMouseDownPatternxy = !bMouseDownPatternxy;
		}
	}

	if (m_rectR.PtInRect(point) || m_rectG.PtInRect(point) || m_rectB.PtInRect(point) || m_rectW.PtInRect(point) || m_rect20.PtInRect(point) || m_rect22.PtInRect(point) || m_rect25.PtInRect(point)) 
		DrawMeasureCurve();

	CDialog::OnLButtonDown(nFlags, point);
}

void CResultDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dptMax, dptMin;

	if (m_rectFinalxy.PtInRect(point) && bMouseDownFinalxy)
	{
		dptMin.x = 0;
		dptMin.y = g_dXYMin;
//		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.x = GAMMA_LEVEL_TOTAL;
		dptMax.y = g_dXYMax;

		TransferValuePoint(&m_dptFinalxy, dptMin, dptMax,  &point, m_rectFinalxy, POINT_TO_VALUE);
		DrawFinalxyCurve();
	}
	else if (m_rectFinalLv.PtInRect(point) && bMouseDownFinalLv)
	{
		dptMin.x = 0;
		dptMin.y = 0;
//		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.x = GAMMA_LEVEL_TOTAL;
		dptMax.y = 500;

		TransferValuePoint(&m_dptFinalLv, dptMin, dptMax,  &point, m_rectFinalLv, POINT_TO_VALUE);
		DrawFinalLvCurve();
	}
	else if (m_rectEstimatexy.PtInRect(point) && bMouseDownEstimatexy)
	{
		dptMin.x = 0;
		dptMin.y = g_dXYMin;
//		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.x = GAMMA_LEVEL_TOTAL;
		dptMax.y = g_dXYMax;

		TransferValuePoint(&m_dptEstimatexy, dptMin, dptMax,  &point, m_rectEstimatexy, POINT_TO_VALUE);
		DrawEstimatexyCurve();
	}
	else if (m_rectEstimateLv.PtInRect(point) && bMouseDownEstimateLv)
	{
		dptMin.x = 0;
		dptMin.y = 0;
//		dptMax.x = GAMMA_LEVEL_TOTAL - 1;
		dptMax.x = GAMMA_LEVEL_TOTAL;
		dptMax.y = 500;

		TransferValuePoint(&m_dptEstimateLv, dptMin, dptMax,  &point, m_rectEstimateLv, POINT_TO_VALUE);
		DrawEstimateLvCurve();
	}
	else if (m_rectPatternxyLv.PtInRect(point) && g_bCanDrawMeasurePattern && bDrawMeasurePattern)
	{
		if (bShowPatternxyLv && bMouseDownPatternLv)
		{
			dptMin.x = 0;
			dptMin.y = 0;
			dptMax.x = 256;
			dptMax.y = 500;

			TransferValuePoint(&m_dptPatternLv, dptMin, dptMax,  &point, m_rectPatternxyLv, POINT_TO_VALUE);
			DrawCorrectCurve();
		}
		else if (!bShowPatternxyLv && bMouseDownPatternxy)
		{
			dptMin.x = 0;
			dptMin.y = g_dXYMin;
			dptMax.x = 256;
			dptMax.y = g_dXYMax;

			TransferValuePoint(&m_dptPatternxy, dptMin, dptMax,  &point, m_rectPatternxyLv, POINT_TO_VALUE);
			DrawCorrectCurve();
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CResultDlg::OnLoadMeasurePattern() 
{
	int i,j;
	char szFile[256];
	CFileDialog dlg(TRUE, "xls", "MeasurePattern", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Setting Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());

		g_bExcelRunning = TRUE;
		Excel_Init();
		Excel_OpenWorkBook(&g_pexBook, &g_pexSheets, szFile, NULL); // Internal used

		g_pexSheet->AttachDispatch(g_pexSheets->GetItem(COleVariant((short)1))); // Get each sheet

		g_pexSheet->Activate(); // Set default sheet while opening file

		if (!g_bCanDrawMeasurePattern)
		{
//			g_pcmMeasurePattern = new CHROMATICITY[256];
			NewData((LPVOID*)&g_pcmMeasurePattern, DATA_TYPE_LVXY, 256, -1);
			NewData((LPVOID*)&g_pcmMeasurePatternR, DATA_TYPE_LVXY, 1 , -1);
			NewData((LPVOID*)&g_pcmMeasurePatternG, DATA_TYPE_LVXY, 1 , -1);
			NewData((LPVOID*)&g_pcmMeasurePatternB, DATA_TYPE_LVXY, 1 , -1);
		}

		{
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B2"), COleVariant("B2")));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)256), COleVariant((short)3)));

	    //Create the SAFEARRAY.
		COleSafeArray saRet;
		saRet = g_pexRange->GetValue2();

		UINT Dim = saRet.GetDim();
		UINT ElementSize = saRet.GetElemSize();

		LONG LBound1, UBound1;
		saRet.GetLBound(1, &LBound1);
		saRet.GetUBound(1, &UBound1);
		LONG LBound2, UBound2;
		saRet.GetLBound(2, &LBound2);
		saRet.GetUBound(2, &UBound2);

		UINT m = UBound1 - LBound1 + 1;
		UINT n = UBound2 - LBound2 + 1;

		double* Array = new double[2*m*n];

		double* pvData = NULL;
		saRet.AccessData((void**)&pvData);
		memcpy(Array, pvData, sizeof(double)*(2*m*n));
		saRet.UnaccessData();

		double Data[3][256];
		long nItem = 1;
		for (i = 0; i < 3; i++)
		{
			for (j = 0; j < 256; j++)
			{
				Data[i][j] = Array[nItem];
				nItem = nItem+2;
			}
		}

		for (j = 0; j <256; j++)
		{
			g_pcmMeasurePattern[j].dx = Data[0][j];
			g_pcmMeasurePattern[j].dy = Data[1][j];
			g_pcmMeasurePattern[j].dY = Data[2][j];
		}

		delete [] Array;
		saRet.Detach();
		}

		{
		g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B259"), COleVariant("B259")));
		g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));

	    //Create the SAFEARRAY.
		COleSafeArray saRet;
		saRet = g_pexRange->GetValue2();

		UINT Dim = saRet.GetDim();
		UINT ElementSize = saRet.GetElemSize();

		LONG LBound1, UBound1;
		saRet.GetLBound(1, &LBound1);
		saRet.GetUBound(1, &UBound1);
		LONG LBound2, UBound2;
		saRet.GetLBound(2, &LBound2);
		saRet.GetUBound(2, &UBound2);

		UINT m = UBound1 - LBound1 + 1;
		UINT n = UBound2 - LBound2 + 1;

		double* ArrayRGB = new double[2*m*n];

		double* pvData = NULL;
		saRet.AccessData((void**)&pvData);
		memcpy(ArrayRGB, pvData, sizeof(double)*(2*m*n));
		saRet.UnaccessData();

		double DataRGB[3][3];
		long nItem = 1;
		for (i = 0; i < 3; i++)
		{
			for (j = 0; j < 3; j++)
			{
				DataRGB[i][j] = ArrayRGB[nItem];
				nItem = nItem+2;
			}
		}

		g_pcmMeasurePatternR->dx = DataRGB[0][0];
		g_pcmMeasurePatternR->dy = DataRGB[1][0];
		g_pcmMeasurePatternR->dY = DataRGB[2][0];
		g_pcmMeasurePatternG->dx = DataRGB[0][1];
		g_pcmMeasurePatternG->dy = DataRGB[1][1];
		g_pcmMeasurePatternG->dY = DataRGB[2][1];
		g_pcmMeasurePatternB->dx = DataRGB[0][2];
		g_pcmMeasurePatternB->dy = DataRGB[1][2];
		g_pcmMeasurePatternB->dY = DataRGB[2][2];

		delete [] ArrayRGB;
		saRet.Detach();
		}

		Excel_Destroy();
		g_bExcelRunning = FALSE;

		g_bCanDrawMeasurePattern = TRUE;
		g_bReDrawMeasurePattern = TRUE;
		bDrawMeasurePattern =TRUE;
		bDrawCIERange = FALSE;
		((CComboBox*)GetDlgItem(IDC_COMBO_COLORSPACE))->ShowWindow(SW_HIDE);
		DrawCorrectCurve();
	}
}

bool CResultDlg::LoadMeasureCurve()
{
	int i,j;
	char szFile[256];
	char szCell[32];

	CFileDialog dlg(TRUE, "xls", "Result", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Result Files (*.xls)|*.xls|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; 
	
	if(dlg.DoModal() == IDOK)
	{
		bool bSheetEnd = FALSE;
		int nSheetIndex = 1;
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());

		CHROMATICITY *pcmMeasure;
		COLORRGB *prgbGamma;

		g_bExcelRunning = TRUE;
		Excel_Init();
		Excel_OpenWorkBook(&g_pexBook, &g_pexSheets, szFile, NULL); // External used

		int nCount;
		nCount = prgbGammaReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			prgbGamma = (COLORRGB*)prgbGammaReadList.GetAt(prgbGammaReadList.FindIndex(i));
			prgbGammaReadList.RemoveTail();
			//delete [] prgbGamma;
			free(prgbGamma);
		}
		//while (prgbGammaReadList.GetCount() != 0) prgbGammaReadList.RemoveTail();
		nCount = pcmMeasureReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			pcmMeasure = (CHROMATICITY*)pcmMeasureReadList.GetAt(pcmMeasureReadList.FindIndex(i));
			pcmMeasureReadList.RemoveTail();
			//delete [] pcmMeasure;
			free(pcmMeasure);
		}
		//while (pcmMeasureReadList.GetCount() != 0) pcmMeasureReadList.RemoveTail();

		while(!bSheetEnd)
		{
			if (g_pexSheets->GetCount() < nSheetIndex) break;
			g_pexSheet->AttachDispatch(g_pexSheets->GetItem(COleVariant((short)nSheetIndex))); // Get each sheet

			g_pexSheet->Activate(); // Set default sheet while opening file

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("B3"), COleVariant("B3")));
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)GAMMA_LEVEL_TOTAL), COleVariant((short)6)));

		   //Create the SAFEARRAY.
			COleSafeArray saRet;
			saRet = g_pexRange->GetValue2();

			UINT Dim = saRet.GetDim();
			UINT ElementSize = saRet.GetElemSize();

			LONG LBound1, UBound1;
			saRet.GetLBound(1, &LBound1);
			saRet.GetUBound(1, &UBound1);
			LONG LBound2, UBound2;
			saRet.GetLBound(2, &LBound2);
			saRet.GetUBound(2, &UBound2);

			UINT m = UBound1 - LBound1 + 1;
			UINT n = UBound2 - LBound2 + 1;

			double* Array = new double[2*m*n];

			double* pvData = NULL;
			saRet.AccessData((void**)&pvData);
			memcpy(Array, pvData, sizeof(double)*(2*m*n));
			saRet.UnaccessData();

			double Data[6][GAMMA_LEVEL_TOTAL];
			long nItem = 1;
			for (i = 0; i < 6; i++)
			{
				for (j = 0; j < GAMMA_LEVEL_TOTAL; j++)
				{
					Data[i][j] = Array[nItem];
					nItem = nItem+2;
				}
			}

			if (Data[0][0] == 0) bSheetEnd = TRUE;
			else
			{
				pcmMeasure = new CHROMATICITY[GAMMA_LEVEL_TOTAL];
				prgbGamma = new COLORRGB[GAMMA_LEVEL_TOTAL];

				for (j = 0; j < GAMMA_LEVEL_TOTAL; j++)
				{
					pcmMeasure[j].dx = Data[0][j];
					pcmMeasure[j].dy = Data[1][j];
					pcmMeasure[j].dY = Data[2][j];
					prgbGamma[j].dR = Data[3][j];
					prgbGamma[j].dG = Data[4][j];
					prgbGamma[j].dB = Data[5][j];
				}
				pcmMeasureReadList.AddTail(pcmMeasure);
				prgbGammaReadList.AddTail(prgbGamma);

				if (nSheetIndex == 1)
				{
					// Get Panel RGB
					sprintf_s(szCell, "H%d", 3);
					g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
					g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)9)));

					saRet = g_pexRange->GetValue2();

					Dim = saRet.GetDim();
					ElementSize = saRet.GetElemSize();

					//LONG LBound1, UBound1;
					saRet.GetLBound(1, &LBound1);
					saRet.GetUBound(1, &UBound1);
					//LONG LBound2, UBound2;
					saRet.GetLBound(2, &LBound2);
					saRet.GetUBound(2, &UBound2);

					m = UBound1 - LBound1 + 1;
					n = UBound2 - LBound2 + 1;

					double* ArrayRGB = new double[2*m*n];

					double* pvData = NULL;
					saRet.AccessData((void**)&pvData);
					memcpy(ArrayRGB, pvData, sizeof(double)*(2*m*n));
					saRet.UnaccessData();

					double PanelRGB[9][1024];
					long nItem = 1;
					for (i = 0; i < 9; i++)
					{
						for (j = 0; j < 1024; j++)
						{
							PanelRGB[i][j] = ArrayRGB[nItem];
							nItem = nItem+2;
						}
					}
					
					for (j = 0; j <1024; j++)
					{
						m_pcmReadMeasureR[j].dx = PanelRGB[0][j];
						m_pcmReadMeasureR[j].dy = PanelRGB[1][j];
						m_pcmReadMeasureR[j].dY = PanelRGB[2][j];
						m_pcmReadMeasureG[j].dx = PanelRGB[3][j];
						m_pcmReadMeasureG[j].dy = PanelRGB[4][j];
						m_pcmReadMeasureG[j].dY = PanelRGB[5][j];
						m_pcmReadMeasureB[j].dx = PanelRGB[6][j];
						m_pcmReadMeasureB[j].dy = PanelRGB[7][j];
						m_pcmReadMeasureB[j].dY = PanelRGB[8][j];
					}

					delete [] ArrayRGB;

					sprintf_s(szCell, "B%d", GAMMA_LEVEL_TOTAL + 4);
					g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
					g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));

					saRet = g_pexRange->GetValue2();

					Dim = saRet.GetDim();
					ElementSize = saRet.GetElemSize();

					//LONG LBound1, UBound1;
					saRet.GetLBound(1, &LBound1);
					saRet.GetUBound(1, &UBound1);
					//LONG LBound2, UBound2;
					saRet.GetLBound(2, &LBound2);
					saRet.GetUBound(2, &UBound2);

					m = UBound1 - LBound1 + 1;
					n = UBound2 - LBound2 + 1;

					double* ArrayMaxRGB = new double[2*m*n];

					pvData = NULL;
					saRet.AccessData((void**)&pvData);
					memcpy(ArrayMaxRGB, pvData, sizeof(double)*(2*m*n));
					saRet.UnaccessData();

					double MaxRGB[3][3];
					nItem = 1;
					for (i = 0; i < 3; i++)
					{
						for (j = 0; j < 3; j++)
						{
							MaxRGB[i][j] = ArrayMaxRGB[nItem];
							nItem = nItem+2;
						}
					}

					m_pcmReadMaxR.dx = MaxRGB[0][0];
					m_pcmReadMaxR.dy = MaxRGB[1][0];
					m_pcmReadMaxR.dY = MaxRGB[2][0];
					m_pcmReadMaxG.dx = MaxRGB[0][1];
					m_pcmReadMaxG.dy = MaxRGB[1][1];
					m_pcmReadMaxG.dY = MaxRGB[2][1];
					m_pcmReadMaxB.dx = MaxRGB[0][2];
					m_pcmReadMaxB.dy = MaxRGB[1][2];
					m_pcmReadMaxB.dY = MaxRGB[2][2];

					delete [] ArrayMaxRGB;

					if (m_pcmReadMaxR.dY > 0) m_bDrawReadResultAdv = TRUE;
					else m_bDrawReadResultAdv = FALSE;
				}
				nSheetIndex++;
			}

			delete [] Array;
			saRet.Detach();
		}

		m_nMaxReadPosition = pcmMeasureReadList.GetCount();
		m_nCurrentReadPosition = 0;
		Excel_Destroy();
		g_bExcelRunning = FALSE;
		return TRUE;
	}
	return FALSE;
}

bool CResultDlg::LoadMeasureCurveAdv()
{
	int i,j;
	char szFile[256];
	char szCell[32];
	
	CFileDialog dlg(TRUE, "tmp", "dump", OFN_FILEMUSTEXIST| OFN_HIDEREADONLY, "Dump Files (*.tmp)|*.tmp|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren
	
	if(dlg.DoModal() == IDOK)
	{
		bool bSheetEnd = FALSE;
		int nSheetIndex = 1;
		sprintf_s(szFile, "%s", (LPCTSTR)dlg.GetPathName());

		CHROMATICITY *pcmMeasure;
		COLORRGB *prgbGamma;

		g_bExcelRunning = TRUE;
		Excel_Init();
		Excel_OpenWorkBook(&g_pexBook, &g_pexSheets, szFile, "Gamma2008"); // Internal used

		int nCount;
		nCount = prgbGammaReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			prgbGamma = (COLORRGB*)prgbGammaReadList.GetAt(prgbGammaReadList.FindIndex(i));
			prgbGammaReadList.RemoveTail();
			//delete [] prgbGamma;
			free(prgbGamma);
		}
		//while (prgbGammaReadList.GetCount() != 0) prgbGammaReadList.RemoveTail();
		nCount = pcmMeasureReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			pcmMeasure = (CHROMATICITY*)pcmMeasureReadList.GetAt(pcmMeasureReadList.FindIndex(i));
			pcmMeasureReadList.RemoveTail();
			//delete [] pcmMeasure;
			free(pcmMeasure);
		}
		//while (pcmMeasureReadList.GetCount() != 0) pcmMeasureReadList.RemoveTail();

		while(!bSheetEnd)
		{
			if (g_pexSheets->GetCount() < nSheetIndex) break;
			g_pexSheet->AttachDispatch(g_pexSheets->GetItem(COleVariant((short)nSheetIndex))); // Get each sheet

			g_pexSheet->Activate(); // Set default sheet while opening file

			g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant("E3"), COleVariant("E3")));
			g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)GAMMA_LEVEL_TOTAL), COleVariant((short)33)));

		   //Create the SAFEARRAY.
			COleSafeArray saRet;
			saRet = g_pexRange->GetValue2();

			UINT Dim = saRet.GetDim();
			UINT ElementSize = saRet.GetElemSize();

			LONG LBound1, UBound1;
			saRet.GetLBound(1, &LBound1);
			saRet.GetUBound(1, &UBound1);
			LONG LBound2, UBound2;
			saRet.GetLBound(2, &LBound2);
			saRet.GetUBound(2, &UBound2);

			UINT m = UBound1 - LBound1 + 1;
			UINT n = UBound2 - LBound2 + 1;

			double* Array = new double[2*m*n];

			double* pvData = NULL;
			saRet.AccessData((void**)&pvData);
			memcpy(Array, pvData, sizeof(double)*(2*m*n));
			saRet.UnaccessData();

			double Data[33][GAMMA_LEVEL_TOTAL];
			long nItem = 1;
			for (i = 0; i < 33; i++)
			{
				for (j = 0; j < GAMMA_LEVEL_TOTAL; j++)
				{
					Data[i][j] = Array[nItem];
					nItem = nItem+2;
				}
			}

			if (Data[0][0] == 0) bSheetEnd = TRUE;
			else
			{
				pcmMeasure = new CHROMATICITY[GAMMA_LEVEL_TOTAL];
				prgbGamma = new COLORRGB[GAMMA_LEVEL_TOTAL];

				for (j = 0; j < GAMMA_LEVEL_TOTAL; j++)
				{
					pcmMeasure[j].dx = Data[0][j];
					pcmMeasure[j].dy = Data[1][j];
					pcmMeasure[j].dY = Data[2][j];
					prgbGamma[j].dR = Data[30][j];
					prgbGamma[j].dG = Data[31][j];
					prgbGamma[j].dB = Data[32][j];
				}
				pcmMeasureReadList.AddTail(pcmMeasure);
				prgbGammaReadList.AddTail(prgbGamma);


				if (nSheetIndex == 1)
				{
					// Get Panel RGB
					sprintf_s(szCell, "B%d", GAMMA_LEVEL_TOTAL + 17);
					g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
					g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)1024), COleVariant((short)9)));

					saRet = g_pexRange->GetValue2();

					Dim = saRet.GetDim();
					ElementSize = saRet.GetElemSize();

					//LONG LBound1, UBound1;
					saRet.GetLBound(1, &LBound1);
					saRet.GetUBound(1, &UBound1);
					//LONG LBound2, UBound2;
					saRet.GetLBound(2, &LBound2);
					saRet.GetUBound(2, &UBound2);

					m = UBound1 - LBound1 + 1;
					n = UBound2 - LBound2 + 1;

					double* ArrayRGB = new double[2*m*n];

					double* pvData = NULL;
					saRet.AccessData((void**)&pvData);
					memcpy(ArrayRGB, pvData, sizeof(double)*(2*m*n));
					saRet.UnaccessData();

					double PanelRGB[9][1024];
					long nItem = 1;
					for (i = 0; i < 9; i++)
					{
						for (j = 0; j < 1024; j++)
						{
							PanelRGB[i][j] = ArrayRGB[nItem];
							nItem = nItem+2;
						}
					}
					
					for (j = 0; j <1024; j++)
					{
						m_pcmReadMeasureR[j].dx = PanelRGB[0][j];
						m_pcmReadMeasureR[j].dy = PanelRGB[1][j];
						m_pcmReadMeasureR[j].dY = PanelRGB[2][j];
						m_pcmReadMeasureG[j].dx = PanelRGB[3][j];
						m_pcmReadMeasureG[j].dy = PanelRGB[4][j];
						m_pcmReadMeasureG[j].dY = PanelRGB[5][j];
						m_pcmReadMeasureB[j].dx = PanelRGB[6][j];
						m_pcmReadMeasureB[j].dy = PanelRGB[7][j];
						m_pcmReadMeasureB[j].dY = PanelRGB[8][j];
					}

					delete [] ArrayRGB;

					sprintf_s(szCell, "E%d", GAMMA_LEVEL_TOTAL + 4);
					g_pexRange->AttachDispatch(g_pexSheet->GetRange(COleVariant(szCell), COleVariant(szCell)));
					g_pexRange->AttachDispatch(g_pexRange->GetResize(COleVariant((short)3), COleVariant((short)3)));

					saRet = g_pexRange->GetValue2();

					Dim = saRet.GetDim();
					ElementSize = saRet.GetElemSize();

					//LONG LBound1, UBound1;
					saRet.GetLBound(1, &LBound1);
					saRet.GetUBound(1, &UBound1);
					//LONG LBound2, UBound2;
					saRet.GetLBound(2, &LBound2);
					saRet.GetUBound(2, &UBound2);

					m = UBound1 - LBound1 + 1;
					n = UBound2 - LBound2 + 1;

					double* ArrayMaxRGB = new double[2*m*n];

					pvData = NULL;
					saRet.AccessData((void**)&pvData);
					memcpy(ArrayMaxRGB, pvData, sizeof(double)*(2*m*n));
					saRet.UnaccessData();

					double MaxRGB[3][3];
					nItem = 1;
					for (i = 0; i < 3; i++)
					{
						for (j = 0; j < 3; j++)
						{
							MaxRGB[i][j] = ArrayMaxRGB[nItem];
							nItem = nItem+2;
						}
					}

					m_pcmReadMaxR.dx = MaxRGB[0][0];
					m_pcmReadMaxR.dy = MaxRGB[1][0];
					m_pcmReadMaxR.dY = MaxRGB[2][0];
					m_pcmReadMaxG.dx = MaxRGB[0][1];
					m_pcmReadMaxG.dy = MaxRGB[1][1];
					m_pcmReadMaxG.dY = MaxRGB[2][1];
					m_pcmReadMaxB.dx = MaxRGB[0][2];
					m_pcmReadMaxB.dy = MaxRGB[1][2];
					m_pcmReadMaxB.dY = MaxRGB[2][2];

					delete [] ArrayMaxRGB;

					if (m_pcmReadMaxR.dY > 0) m_bDrawReadResultAdv = TRUE;
					else m_bDrawReadResultAdv = FALSE;
				}
				nSheetIndex++;
			}

			delete [] Array;
			saRet.Detach();
		}

		m_nMaxReadPosition = pcmMeasureReadList.GetCount();
		m_nCurrentReadPosition = 0;
		Excel_Destroy();
		g_bExcelRunning = FALSE;
		return TRUE;
	}
	return FALSE;
}

void CResultDlg::CalcCIECurvePoint(CRect& rect, DPOINT& dptValue, DPOINT& dptMax, DPOINT& dptMin, CPoint &pt, double dptList[][2], int nPointNum, int nSplneClose)
{
	int i, j;
	POSITION pos;
	CFoldPointList *pSList, *pTList;
	CFoldPoint *pFold, *pFoldT;
	int nIndex = 0;
		
	pSList = new CFoldPointList;
	
	for (i = 0; i < nPointNum; i++)
	{
		pFold = new CFoldPoint(dptList[i][0], dptList[i][1]);
		pSList->AddTail(pFold);
	}
	
	pTList = new CFoldPointList;
	SPLine(pSList,pTList,nPointNum,nSplneClose);
	
	dptMin.x = 0;
	dptMin.y = 0;
	dptMax.x = 0.8;
	dptMax.y = 0.9;
	
	dptValue.x = dptList[0][0];
	dptValue.y = dptList[0][1];
	
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCCIE.MoveTo(pt);
	
	pos=pTList->FindIndex(0);
	while(nIndex < pTList->GetCount())
	{
		pFoldT=pTList->GetNext(pos);
		dptValue.x = pFoldT->X;
		dptValue.y = pFoldT->Y;
		
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		
		m_MemDCCIE.LineTo(pt);
		
		nIndex++;
	}
	
	pos=pTList->FindIndex(0);
	for (j = 0; j < pTList->GetCount(); j++)
	{
		pFoldT=pTList->GetNext(pos);
		free(pFoldT);
	}
	pTList->RemoveAll();
	delete pTList;
	
	pos=pSList->FindIndex(0);
	for (j = 0; j < pSList->GetCount(); j++)
	{
		pFold=pSList->GetNext(pos);
		free(pFold);
	}
	pSList->RemoveAll();
	delete pSList;
}

void CResultDlg::DrawMemCIE()
{
	// Intial CIEMem BackGround
	int i, j;
	CRect rect;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	GetDlgItem(IDC_CORRECT_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_CORRECT_CURVE)->GetDC();
	m_MemDCCIE.DeleteDC();
	m_MemDCCIE.CreateCompatibleDC(pDC);
	m_MemBitmapCIE.DeleteObject();
	m_MemBitmapCIE.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitCIE = m_MemDCCIE.SelectObject(&m_MemBitmapCIE);
	m_MemDCCIE.FillSolidRect(0, 0, rect.Width(), rect.Height(), RGB(0,0,0));

	CPen penBlackBold(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penBlueBold(PS_SOLID, 2, RGB(0, 0, 255));
	CPen penDarkYellow(PS_SOLID, 1, RGB(196, 196, 0));
	CPen penDarkCyan(PS_SOLID, 1, RGB(0, 196, 196));
	CPen penDarkPurple(PS_SOLID, 1, RGB(196, 0, 196));

	CHROMATICITY cm;
	COLORCIE pcie;
	COLORRGB prgb;
	double xp = (0.8-0)/(rect.right-rect.left);
	double yp = (0.9-0)/(rect.bottom-rect.top);

	//PIXELFORMATDESCRIPTOR pfd;
	//DescribePixelFormat(::GetDC(GetDesktopWindow()->GetSafeHwnd()), 1, sizeof(PIXELFORMATDESCRIPTOR), &pfd);
	BITMAP bmp;
	m_MemBitmapCIE.GetBitmap(&bmp);
	
	int nWidth = rect.Width();
	int nHeight = rect.Height();

	int nPixelNum = nWidth*nHeight;
	int nSizeBytes = nPixelNum*(bmp.bmBitsPixel/8);
	BYTE *crBG;
	
	crBG = new BYTE[nSizeBytes];
	m_MemBitmapCIE.GetBitmapBits(nSizeBytes, crBG);
	
	for (i = rect.left+1; i < rect.right-1; i++)
	{
		for (j = rect.top+1; j < rect.bottom-1; j++)
		{	
			cm.dx = xp*(i-rect.left)+0;
			cm.dy = 0.9-yp*(j-rect.top);
			cm.dY = 100;

			ComputeRGB(cm, &pcie, &prgb, (double *) g_dMatrixXYZ2RGB);
			if (prgb.dR<0) prgb.dR = 0;
			if (prgb.dG<0) prgb.dG = 0;
			if (prgb.dB<0) prgb.dB = 0;
			double maxRatio = max(max((prgb.dR/255), (prgb.dG/255)), (prgb.dB/255));

			prgb.dR = prgb.dR/maxRatio;
			prgb.dG = prgb.dG/maxRatio;
			prgb.dB = prgb.dB/maxRatio;

			//CIEMemDC.SetPixelV(i, j, RGB((int)prgb.dR, (int)prgb.dG, (int)prgb.dB));
			if (bmp.bmBitsPixel == 32)
				((DWORD*)crBG)[j*nWidth+i] = RGB((int)prgb.dB, (int)prgb.dG, (int)prgb.dR);
			else
				((WORD*)crBG)[j*nWidth+i] = RGB16_565((int)prgb.dB, (int)prgb.dG, (int)prgb.dR);
		}
	}
	m_MemBitmapCIE.SetBitmapBits(nSizeBytes, crBG);

// Get x, y
	CPen* ppenOld = m_MemDCCIE.SelectObject(&penBlackBold);
	{
		double dptList[10][2] = {{0.008, 0.539}, {0.045, 0.295}, {0.091, 0.133}, {0.124, 0.058}, {0.144, 0.030}, 
								{0.156, 0.018}, {0.164, 0.011}, {0.169, 0.007}, {0.171, 0.005}, {0.176, 0.005}};
		CalcCIECurvePoint(rect, dptValue, dptMax, dptMin, pt, dptList, 10, 1);
	}

	{

		double dptList[5][2] = {{0.008, 0.539}, {0.0039, 0.6548}, {0.0139, 0.7502}, {0.0389, 0.8120}, {0.0743, 0.8338}};
		CalcCIECurvePoint(rect, dptValue, dptMax, dptMin, pt, dptList, 5, 0);
	}

	{
		double dptList[18][2] = {{0.074, 0.834}, {0.155, 0.806}, {0.230, 0.754}, {0.302, 0.692}, {0.373, 0.625}, 
								{0.444, 0.555}, {0.512, 0.487}, {0.575, 0.424}, {0.627, 0.373}, {0.666, 0.334}, 
								{0.692, 0.308}, {0.708, 0.292}, {0.719, 0.281}, {0.726, 0.274}, {0.730, 0.270}, 
								{0.732, 0.268}, {0.733, 0.267}, {0.735, 0.265}};
		CalcCIECurvePoint(rect, dptValue, dptMax, dptMin, pt, dptList, 18, 1);

		dptValue.x = 0.176;
		dptValue.y = 0.005;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.MoveTo(pt);
		dptValue.x = 0.735;
		dptValue.y = 0.265;
		TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);
	}
	m_MemDCCIE.SelectObject(ppenOld);

	bool bDrawflag;
	int nSetState;
	int nIndex;

	dptValue.x = 0.735;
	dptValue.y = 0.265;
	TransferValuePoint(&dptValue, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);

	m_MemBitmapCIE.GetBitmapBits(nSizeBytes, crBG);

	for (i = rect.left+1; i < rect.right-1; i++)
	{
		bDrawflag = FALSE;
		nSetState = 1;
		for (j = rect.top+1; j < rect.bottom-1; j++)
		{	
			bool flag = FALSE;
			nIndex = j*nWidth+i;

			if (bmp.bmBitsPixel == 32)
			{
				if (0 ==((DWORD*)crBG)[nIndex]) flag = TRUE;
			}
			else
			{
				if (0 ==((WORD*)crBG)[nIndex]) flag = TRUE;
			}
			if (bDrawflag != flag) nSetState++;
			bDrawflag = flag;

			if (!(nSetState == 3 && i < (int)pt.x-1 && i > 1))
			{
				if (bmp.bmBitsPixel == 32)
					((DWORD*)crBG)[nIndex] = 0;
				else
					((WORD*)crBG)[nIndex] = 0;
			}
		}
	}
	m_MemBitmapCIE.SetBitmapBits(nSizeBytes, crBG);
	delete [] crBG;

	//NTSC
	if(m_nDrawColorSpace == 0)
	{
	DPOINT dptNTSCR, dptNTSCG, dptNTSCB;

	dptNTSCR.x = 0.67;
	dptNTSCR.y = 0.33;
	dptNTSCG.x = 0.21;
	dptNTSCG.y = 0.71;
	dptNTSCB.x = 0.14;
	dptNTSCB.y = 0.08;

	CPen* ppenOld = m_MemDCCIE.SelectObject(&penDarkYellow);

	m_MemDCCIE.SetBkMode(TRANSPARENT);

	TransferValuePoint(&dptNTSCR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCCIE.MoveTo(pt);
	TransferValuePoint(&dptNTSCG, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCCIE.LineTo(pt);
	TransferValuePoint(&dptNTSCB, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCCIE.LineTo(pt);
	TransferValuePoint(&dptNTSCR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
	m_MemDCCIE.LineTo(pt);

	m_MemDCCIE.SelectObject(ppenOld);
	}

	//sRGB
	else if(m_nDrawColorSpace == 1)
	{
		DPOINT dptsRGBR, dptsRGBG, dptsRGBB;

		dptsRGBR.x = 0.64;
		dptsRGBR.y = 0.33;
		dptsRGBG.x = 0.3;
		dptsRGBG.y = 0.6;
		dptsRGBB.x = 0.15;
		dptsRGBB.y = 0.06;

		CPen* ppenOld = m_MemDCCIE.SelectObject(&penDarkCyan);

		m_MemDCCIE.SetBkMode(TRANSPARENT);

		TransferValuePoint(&dptsRGBR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.MoveTo(pt);
		TransferValuePoint(&dptsRGBG, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);
		TransferValuePoint(&dptsRGBB, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);
		TransferValuePoint(&dptsRGBR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);

		m_MemDCCIE.SelectObject(ppenOld);
	}

	//DCI-P3
	else if(m_nDrawColorSpace == 2)
	{
		DPOINT dptsDCIR, dptsDCIG, dptsDCIB;

		dptsDCIR.x = 0.68;
		dptsDCIR.y = 0.32;
		dptsDCIG.x = 0.265;
		dptsDCIG.y = 0.69;
		dptsDCIB.x = 0.15;
		dptsDCIB.y = 0.06;

		CPen* ppenOld = m_MemDCCIE.SelectObject(&penDarkPurple);

		m_MemDCCIE.SetBkMode(TRANSPARENT);

		TransferValuePoint(&dptsDCIR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.MoveTo(pt);
		TransferValuePoint(&dptsDCIG, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);
		TransferValuePoint(&dptsDCIB, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);
		TransferValuePoint(&dptsDCIR, dptMin, dptMax, &pt, rect, VALUE_TO_POINT);
		m_MemDCCIE.LineTo(pt);

		m_MemDCCIE.SelectObject(ppenOld);
	}

	GetDlgItem(IDC_CORRECT_CURVE)->ReleaseDC(pDC);
}

void CResultDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	CHROMATICITY *pcmMeasure;
	COLORRGB *prgbGamma;

		int i, nCount;
		nCount = pcmMeasureReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			pcmMeasure = (CHROMATICITY*)pcmMeasureReadList.GetAt(pcmMeasureReadList.FindIndex(i));
			pcmMeasureReadList.RemoveTail();
			free(pcmMeasure);
		}
		nCount = prgbGammaReadList.GetCount();
		for (i = nCount-1; i >= 0; i--)
		{
			prgbGamma = (COLORRGB*)prgbGammaReadList.GetAt(prgbGammaReadList.FindIndex(i));
			prgbGammaReadList.RemoveTail();
			free(prgbGamma);
		}
}

BOOL CResultDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_COLORSPACE)
		{
			m_nDrawColorSpace = ((CComboBox *)GetDlgItem(IDC_COMBO_COLORSPACE))->GetCurSel();
			DrawMemCIE();
			DrawCorrectCurve();
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}
