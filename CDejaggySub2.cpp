// CDejaggySub2.cpp: 实现文件
//

#include "stdafx.h"
#include "ColorAdjustTool.h"

#include "CDejaggySub2.h"
#include "CDejaggyDlg.h"

// CDejaggySub2 对话框
static int getSlope(int y1, int y2, int x1, int x2) {
	if ((x2 - x1) == 0) return 0;
	return int((y2 - y1)*256) / (x2 - x1);
}
IMPLEMENT_DYNAMIC(CDejaggySub2, CDialog)
extern CDejaggyDlg* g_pDejaggyDlg;
CDejaggySub2::CDejaggySub2(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_DJG_SUB2, pParent)
{
	m_nCurIdx = 0;
	m_bDropStart = false;
	memset(&x, 0,6*sizeof(int));
    memset(&y, 0,6*sizeof(int));
    memset(&m_DJYSet, 0,MAP_Y_NUM*sizeof(DJY_SET));
}

CDejaggySub2::~CDejaggySub2()
{
}

void CDejaggySub2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_CURVE_TYPE, m_cmbCurveType);
	DDX_Control(pDX, IDC_CHECK_ENABLE, m_chkEnable);
	DDX_Control(pDX, IDC_SCROLLBAR_X0, m_scrollX0);
	DDX_Control(pDX, IDC_SCROLLBAR_X1, m_scrollX1);
	DDX_Control(pDX, IDC_SCROLLBAR_X2, m_scrollX2);
	DDX_Control(pDX, IDC_SCROLLBAR_X3, m_scrollX3);
	DDX_Control(pDX, IDC_SCROLLBAR_Y0, m_scrollY0);
	DDX_Control(pDX, IDC_SCROLLBAR_Y1, m_scrollY1);
	DDX_Control(pDX, IDC_SCROLLBAR_Y3, m_scrollY3);
	DDX_Control(pDX, IDC_SCROLLBAR_S0, m_scrollS0);
	DDX_Control(pDX, IDC_SCROLLBAR_S2, m_scrollS2);
}


BEGIN_MESSAGE_MAP(CDejaggySub2, CDialog)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_COMBO_CURVE_TYPE, &CDejaggySub2::OnCbnSelchangeComboCurveType)
	ON_WM_HSCROLL()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
//	ON_WM_MOVE()
ON_WM_MOUSEMOVE()
ON_BN_CLICKED(IDC_CHECK_ENABLE, &CDejaggySub2::OnBnClickedCheckEnable)
END_MESSAGE_MAP()



void CDejaggySub2::SetScrollRange() {
	// 设置所有 ScrollBar 的范围为 0 - 1023
	m_scrollX0.SetScrollRange(0, 1023);
	m_scrollX1.SetScrollRange(0, 1023);
	m_scrollX2.SetScrollRange(0, 1023);
	m_scrollX3.SetScrollRange(0, 1023);

	m_scrollY0.SetScrollRange(0, 1023);
	m_scrollY1.SetScrollRange(0, 1023);
	m_scrollY3.SetScrollRange(0, 1023);

	m_scrollS0.SetScrollRange(-65535, 65535);
	m_scrollS2.SetScrollRange(-65535, 65535);
	m_cmbCurveType.AddString(_T(" 颜色保护 (Cb) 斜率"));
	m_cmbCurveType.AddString(_T(" 颜色保护 (Cr) 斜率"));
}
// CDejaggySub2 消息处理程序


BOOL CDejaggySub2::OnInitDialog()
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_DJY_3STAGE_CURVE)->GetWindowRect(&m_rectCur);
	this->ScreenToClient(&m_rectCur);
	SetScrollRange();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
void CDejaggySub2::UpdateUI(int tableIdx ,int idx) {
	m_cmbCurveType.SetCurSel(idx);
	m_nCurIdx = idx;
	m_scrollX0.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_x0);
	char szText[32];
	sprintf(szText, "%d", m_scrollX0.GetScrollPos());
	SetDlgItemText(IDC_EDIT_X0, szText);
	m_scrollX1.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_x1);
	sprintf(szText, "%d", m_scrollX1.GetScrollPos());
	SetDlgItemText(IDC_EDIT_X1, szText);
	m_scrollX2.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_x2);
	sprintf(szText, "%d", m_scrollX2.GetScrollPos());
	SetDlgItemText(IDC_EDIT_X2, szText);
	m_scrollX3.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_x3);
	sprintf(szText, "%d", m_scrollX3.GetScrollPos());
	SetDlgItemText(IDC_EDIT_X3, szText);
	m_scrollY0.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_y0);
	sprintf(szText, "%d", m_scrollY0.GetScrollPos());
	SetDlgItemText(IDC_EDIT_Y0, szText);
	m_scrollY1.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_y1);
	sprintf(szText, "%d", m_scrollY1.GetScrollPos());
	SetDlgItemText(IDC_EDIT_Y1, szText);
	m_scrollY3.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_y3);
	sprintf(szText, "%d", m_scrollY3.GetScrollPos());
	SetDlgItemText(IDC_EDIT_Y3, szText);
	m_scrollS0.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_s0);
	sprintf(szText, "%d", m_scrollS0.GetScrollPos());
	SetDlgItemText(IDC_EDIT_S0, szText);
	m_scrollS2.SetScrollPos(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[tableIdx].config_3[idx].slope_s2);
	sprintf(szText, "%d", m_scrollS2.GetScrollPos());
	SetDlgItemText(IDC_EDIT_S2, szText);

	GenerateData();
	DrawDJYMapCurve();
}


void CDejaggySub2::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();

	switch (nSBCode)
	{
	case SB_LINERIGHT:
	case SB_PAGERIGHT:
		iPos += 1;
		break;
	case SB_LINELEFT:
	case SB_PAGELEFT:
		iPos -= 1;
		break;
	case SB_THUMBTRACK:
		iPos = nPos;
		break;
	case SB_ENDSCROLL:
		break;
	default:
		;
	}
	pScrollBar->SetScrollPos(iPos);
	char szText[32];
	sprintf(szText, "%d", pScrollBar->GetScrollPos());
	switch (pScrollBar->GetDlgCtrlID())
	{
	case IDC_SCROLLBAR_X0:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x0 = pScrollBar->GetScrollPos();
		//m_pkCur.nH1 = m_pkCustom.nH1 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH1 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_X0, szText);
		break;
	case IDC_SCROLLBAR_X1:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x1 = pScrollBar->GetScrollPos();
		//m_pkCur.nH2 = m_pkCustom.nH2 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH2 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_X1, szText);
		break;
	case IDC_SCROLLBAR_X2:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x2 = pScrollBar->GetScrollPos();
		//m_pkCur.nH3 = m_pkCustom.nH3 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH3 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_X2, szText);
		break;
	case IDC_SCROLLBAR_X3:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x3 = pScrollBar->GetScrollPos();
		//m_pkCur.nH4 = m_pkCustom.nH4 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH4 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_X3, szText);
		break;
	case IDC_SCROLLBAR_Y0:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y0 = pScrollBar->GetScrollPos();
		//m_pkCur.nH5 = m_pkCustom.nH5 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH5 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_Y0, szText);
		break;
	case IDC_SCROLLBAR_Y1:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y1 = pScrollBar->GetScrollPos();
		//m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_Y1, szText);
		break;
	case IDC_SCROLLBAR_Y3:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y3 = pScrollBar->GetScrollPos();
		//m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_Y3, szText);
		break;
	case IDC_SCROLLBAR_S0:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_s0 = pScrollBar->GetScrollPos();
		//m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_S0, szText);
		break;
	case IDC_SCROLLBAR_S2:
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_s2 = pScrollBar->GetScrollPos();
		//m_pkCur.nH6 = m_pkCustom.nH6 = m_pk[m_nRes][m_nPeakingSrcIdxSel].nH6 = pScrollBar->GetScrollPos();
		SetDlgItemText(IDC_EDIT_S2, szText);

		break;
	default:
		break;
		
	}
	m_scrollS0.SetScrollPos(getSlope(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y0,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y1,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x0,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x1));
	sprintf(szText, "%d", m_scrollS0.GetScrollPos());
	SetDlgItemText(IDC_EDIT_S0, szText);
	int s2 = getSlope(g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y1,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_y3,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x2,
		g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[m_nCurIdx].slope_x3);
	m_scrollS2.SetScrollPos(s2);
	sprintf(szText, "%d", m_scrollS2.GetScrollPos());
	SetDlgItemText(IDC_EDIT_S2, szText);
	GenerateData();
	DrawDJYMapCurve();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CDejaggySub2::DrawDJYMapCurve()
{
	DJY_SET* pTNRSet = &m_DJYSet[m_nCurIdx];
	CMemDCEx MemDC(GetDlgItem(IDC_DJY_3STAGE_CURVE), GetSysColor(COLOR_ACTIVEBORDER));
	CRect rectPoint;
	CPoint pt;
	DPOINT dptValue;
	int i, j, penStyle, penThin, brushSize, tmpValue;
	double thrVal = 0, facVal = 0;
	COLORREF penColor;

	MemDC.SetCoord(0, 0, X_MAXVAL + 1, Y_MAXVAL);

	tmpValue = Y_MAXVAL * 2 / 3;
	MemDC.DrawValueColorLine(0, tmpValue, X_MAXVAL, tmpValue, PS_SOLID, 1, 0);
	double yValue[6];
	for (i = 0; i < 6; i++)
	{
		if (m_nSetPtSel == i)
		{
			if (m_bMovePt)
			{
				pt.x = abs(m_ptDropCur.x - m_rectCur.left);
				pt.y = abs(m_ptDropCur.y - m_rectCur.top);
				dptValue = MemDC.PointToValue(pt);
				dptValue.y = TransferValue(TRUE, dptValue.y);
				pTNRSet->y[i] = dptValue.y;
				if (i == 0) {
					m_scrollY0.SetScrollPos(dptValue.y);
				}
				if (i > 0)
					pTNRSet->x[i] = dptValue.x;

				if (i == 1)
				{ 
					pTNRSet->y[0] = dptValue.y;
					m_scrollX0.SetScrollPos(dptValue.x);
					m_scrollY0.SetScrollPos(dptValue.y);
				}
				if (i == 2 || i == 3)
				{
					pTNRSet->y[2] = dptValue.y;
					pTNRSet->y[3] = dptValue.y;
					if (i == 2) {
						m_scrollX1.SetScrollPos(dptValue.x);
						m_scrollY1.SetScrollPos(dptValue.y);
					}
					else {
						m_scrollX2.SetScrollPos(dptValue.x);
						m_scrollY1.SetScrollPos(dptValue.y);
					}

				}
				if (i == 4 || i == 5)
				{
					pTNRSet->y[4] = dptValue.y;
					pTNRSet->y[5] = dptValue.y;
					if (i == 4) {
						m_scrollX3.SetScrollPos(dptValue.x);
						m_scrollY3.SetScrollPos(dptValue.y);
					}
					else {

						m_scrollY3.SetScrollPos(dptValue.y);
					}
				}
				//m_pDlgTNR[m_nTNRTabSel].CalcSlope(pTNRSet);
			}
			else
			{
				dptValue.x =  (double)pTNRSet->x[i];
				dptValue.y = (double)pTNRSet->y[i];
				pt = MemDC.ValueToPoint(dptValue.x, TransferValue(FALSE, dptValue.y));
			}

			pt.Offset(-50, -20);
			if (pt.x < 0) pt.x = 0;
			else if (pt.x + 100 > MemDC.m_rect.right) pt.x = MemDC.m_rect.right - 100;
			if (pt.y < 0) pt.y = 0;
			else if (pt.y + 15 > MemDC.m_rect.bottom) pt.x = MemDC.m_rect.bottom - 15;

			TCHAR szText[30] = _T("");
			CMemDCEx magMemDC(GetDlgItem(IDC_DJY_3STAGE_CURVE), CONST_COLOR_Y, CRect(pt, CSize(100, 15)));
			magMemDC.SetAutoBltBack(FALSE);
			magMemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
			if (i == 0)
				sprintf_s(szText, _T("X=%d,Fac%d=%d"), 0, i, (DWORD)dptValue.y);
			else
				sprintf_s(szText, _T("Thr%d=%d,Fac%d=%d"), i - 1, (DWORD)dptValue.x, i, (DWORD)dptValue.y);
			magMemDC.DrawColorText(szText, magMemDC.m_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE, 0);

			BLENDFUNCTION blend;
			blend.BlendOp = AC_SRC_OVER;
			blend.BlendFlags = 0;
			blend.SourceConstantAlpha = 160;
			blend.AlphaFormat = 0;

			AlphaBlend(MemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(),
				magMemDC.m_hDC, magMemDC.m_rect.left, magMemDC.m_rect.top, magMemDC.m_rect.Width(), magMemDC.m_rect.Height(), blend);
		}
	}
	
	//Draw Slope
	for (i = 0; i < 1; i++)
	{
		pTNRSet = & m_DJYSet[m_nCurIdx];
		penStyle = PS_SOLID;
		penThin = 2;
		brushSize =  3;

		penColor = RGB(145, 44, 238);
		for (j = 0; j < 6; j++)
		{
			yValue[j] = TransferValue(FALSE, pTNRSet->y[j]);

		}
		MemDC.DrawValueColorLine(pTNRSet->x[0], yValue[0], pTNRSet->x[1], yValue[1], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(pTNRSet->x[1], yValue[1], pTNRSet->x[2], yValue[2], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(pTNRSet->x[2], yValue[2], pTNRSet->x[3], yValue[3], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(pTNRSet->x[3], yValue[3], pTNRSet->x[4], yValue[4], penStyle, penThin, penColor);
		MemDC.DrawValueColorLine(pTNRSet->x[4], yValue[4], pTNRSet->x[5], yValue[5], penStyle, penThin, penColor);

		MemDC.DrawValueColorLine(pTNRSet->x[1], 0, pTNRSet->x[1], yValue[1], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(pTNRSet->x[2], 0, pTNRSet->x[2], yValue[2], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(0, yValue[2], pTNRSet->x[2], yValue[2], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(pTNRSet->x[3], 0, pTNRSet->x[3], yValue[3], PS_DOT, 1, 0);

		MemDC.DrawValueColorLine(pTNRSet->x[4], 0, pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
		MemDC.DrawValueColorLine(0, yValue[4], pTNRSet->x[4], yValue[4], PS_DOT, 1, 0);
		for (j = 0; j < 6; j++)
		{
			pt = MemDC.ValueToPoint(pTNRSet->x[j], yValue[j]);
			if (pTNRSet->x[j] == 0)
				rectPoint = CRect(pt.x, pt.y - brushSize, pt.x + brushSize, pt.y + brushSize);
			else if (yValue[j] == Y_MAXVAL)
				rectPoint = CRect(pt.x - brushSize, pt.y, pt.x + brushSize, pt.y + brushSize);
			else
				rectPoint = CRect(pt.x - (brushSize - 1), pt.y - (brushSize - 1), pt.x + (brushSize - 1), pt.y + (brushSize - 1));

			MemDC.FillRectColor(rectPoint, penColor);

		}


	}
}

BOOL CDejaggySub2::CheckIsPoint(CPoint point)
{
	
	DJY_SET* pTNRSet = &m_DJYSet[m_nCurIdx];
	CCalcDCValue calcDC(GetDlgItem(IDC_DJY_3STAGE_CURVE));
	calcDC.SetCoord(0, 0, X_MAXVAL + 1, Y_MAXVAL);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int thrVal, facVal;
	int dTolerance = 5;
	int i;

	dpoint.y = TransferValue(TRUE, dpoint.y);

	for (i = 0; i <6 ; i++)
	{
		thrVal =(double)pTNRSet->x[i] ;
		facVal = (double)pTNRSet->y[i];

		if (abs(thrVal - dpoint.x) < dTolerance && abs(facVal - dpoint.y) < dTolerance)
		{
			m_nSetPtSel = i;
			return TRUE;
		}
	}
	
	return FALSE;
}
double CDejaggySub2::TransferValue(BOOL bPointToValue, double value)
{
	if (bPointToValue)
	{
		if (value <= X_MAXVAL * 2 / 3)//reduce
		{
			value = value * 3 / 4;
		}
		else//enlarge
		{
			value = value - (X_MAXVAL * 2 / 3);
			value = (X_MAXVAL / 2) + (value * 3 / 2);
		}
	}
	else
	{
		if (value <= X_MAXVAL / 2)//enlarge
		{
			value = value * 4 / 3;
		}
		else//reduce
		{
			value = value - ((X_MAXVAL + 1) / 2);
			value = (X_MAXVAL * 2 / 3) + value * 2 / 3;
		}
	}

	return value;
}
void CDejaggySub2::GenerateData()
{
	for (int i = 0; i < 2; i++)
	{ 
		m_DJYSet[i].x[0] = 0;
        m_DJYSet[i].x[1] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_x0);
		m_DJYSet[i].x[2] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_x1);
		m_DJYSet[i].x[3] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_x2);
		m_DJYSet[i].x[4] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_x3);
		m_DJYSet[i].x[5] = TransferValue(FALSE, 1023);

		m_DJYSet[i].y[0] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y0);
		m_DJYSet[i].y[1] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y0);
		m_DJYSet[i].y[2] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y1);
		m_DJYSet[i].y[3] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y1);
		m_DJYSet[i].y[4] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y3);
		m_DJYSet[i].y[5] = TransferValue(FALSE, g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].config_3[i].slope_y3);
       
	}
}

void CDejaggySub2::OnCbnSelchangeComboCurveType()
{
	m_nCurIdx = m_cmbCurveType.GetCurSel();
	UpdateUI(g_pDejaggyDlg->m_nTableIdx, m_nCurIdx);
}





void CDejaggySub2::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: 在此处添加消息处理程序代码
	// 不为绘图消息调用 CDialog::OnPaint()
	GenerateData();
	DrawDJYMapCurve();
}


void CDejaggySub2::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_rectCur.PtInRect(point) && CheckIsPoint(point))
	{
		GetDlgItem(IDC_DJY_3STAGE_CURVE)->SetFocus();
		m_bDropStart = TRUE;
		DrawDJYMapCurve();
	}
	CDialog::OnLButtonDown(nFlags, point);
}


void CDejaggySub2::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_bDropStart)
	{
		if (m_bMovePt)
		{
			m_bMovePt = FALSE;
			//m_pDlgTNR[m_nTNRTabSel].SetDlgItem(ID_ALL);
			//SetModifiedValue(m_nSetPtSelTNR);
		}
		m_bDropStart = FALSE;
	}
	CDialog::OnLButtonUp(nFlags, point);
}


//void CDejaggySub2::OnMove(int x, int y)
//{
//	CDialog::OnMove(x, y);
//
	// TODO: 在此处添加消息处理程序代码
//}

BOOL CDejaggySub2::CheckRange(CPoint point)
{
	DJY_SET* pTNRSet = &m_DJYSet[m_nCurIdx];
	CCalcDCValue calcDC(GetDlgItem(IDC_DJY_3STAGE_CURVE));
	calcDC.SetCoord(0, 0, 1023, 1024);
	DPOINT dpoint = calcDC.PointToValue(point, TRUE);
	int thrVal, facVal;
	BYTE PtSel = m_nSetPtSel;
	BOOL bOverRange = FALSE;

	dpoint.y = TransferValue(TRUE, dpoint.y);

	return bOverRange;
}
void CDejaggySub2::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_rectCur.PtInRect(point) && m_bDropStart)
	{
		if (!CheckRange(point))
		{
			m_bMovePt = TRUE;
			m_ptDropCur = point;
			DrawDJYMapCurve();
		}
	}


	CDialog::OnMouseMove(nFlags, point);
}


void CDejaggySub2::OnBnClickedCheckEnable()
{
	// TODO: 在此添加控件通知处理程序代码
	g_pDejaggyDlg->m_strXmlData.dejaggy_arr[g_pDejaggyDlg->m_nTableIdx].reg_djg_enable = m_chkEnable.GetCheck();
}
