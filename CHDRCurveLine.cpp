// CHDRCurveLine.cpp: 实现文件
//
#include "Stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CHDRCurveLine.h"


// CHDRCurveLine 对话框

IMPLEMENT_DYNAMIC(CHDRCurveLine, CDialog)

CHDRCurveLine::CHDRCurveLine(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_GMMAP_CURVE_LINE, pParent)
{
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.x = pow(2.0, 16) - 1;
	m_dptMax.y = HDR_REGAMMA_LEVEL - 1;


	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = pow(2.0, 16) - 1;
	m_nRegionMaxY = 1024;
	m_bMouseDown = FALSE;
	memset(&m_dptCursor, 0, sizeof(m_dptCursor));
	memset(m_bPointEnableGamma, 0, sizeof(m_bPointEnableGamma));
	m_nCurveSelect = W_CURVE;
	m_nPointSelect = -1;
	m_bDropPointFlag = TRUE;
}

CHDRCurveLine::~CHDRCurveLine()
{
}

void CHDRCurveLine::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CHDRCurveLine, CDialog)
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CHDRCurveLine::SetConfig(GAMUT_CONV_PARA* pGamutConvPara, CONFIG_DATA_T* pConfig)
{
	m_pConfig = pConfig;
	m_pGamut_conv_para = pGamutConvPara;
	GenIndexList();
}
// CHDRCurveLine 消息处理程序
void CHDRCurveLine::DrawGammaLutCurve()
{

	char szText[256];
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC = GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->GetDC();
	GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, * pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	COLORREF crFontDefault = MemDC.GetTextColor();

	rectCenter.SetRect(rect.left + 20, rect.top + 20, rect.right - 20, rect.bottom - 20);

	// Create pen and brush
	CPen penWhite(PS_SOLID, 1, RGB(255, 255, 255));

	dptMin.x = m_nRegionMinX;
	dptMax.x = m_nRegionMaxX;
	dptMin.y = m_nRegionMinY;
	dptMax.y = m_nRegionMaxY;

	// Draw entire region of GammaLut-curve 
	CPen* ppenOld;

	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGammaLut, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

#define POINT_SIZE		1
#define POINT_SIZE_SEL	1
	// Draw Gamma-Curve
	//rect.DeflateRect(1, 1);
	ppenOld = MemDC.SelectObject(&penWhite);
	dptValue.x = 0;
	dptValue.y = m_pGamut_conv_para->regamma_lut_t[0];
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	MemDC.SetTextColor(RGB(100, 100, 100));
	for (i = 0; i < HDR_REGAMMA_LEVEL; i++)
	{
		dptValue.x = (double)indexList[i];
		dptValue.y = m_pGamut_conv_para->regamma_lut_t[i];
		TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.LineTo(pt);
		if (true)
		{
			MemDC.Ellipse(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
			if (m_nPointSelect == i && (m_nCurveSelect == W_CURVE))
			{
				MemDC.Ellipse(pt.x - POINT_SIZE_SEL, pt.y - POINT_SIZE_SEL, pt.x + POINT_SIZE_SEL, pt.y + POINT_SIZE_SEL);
				rectText.SetRect(pt.x + 10, pt.y - 10, rectCenter.right, pt.y + 10);
				if (pt.x > 512) rectText.SetRect(pt.x - 80, pt.y - 15, rectCenter.right, pt.y + 10);
				sprintf_s(szText, "(%d, %d)", ROUND(dptValue.x), ROUND(dptValue.y));
				MemDC.DrawText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
			}
		}
	}

	// DrawCursor
	MemDC.SetTextColor(RGB(200, 200, 200));
	if (!m_bDropPointFlag)
	{
		TransferValuePoint(&m_dptCursor, dptMin, dptMax, &pt, rectCenter, VALUE_TO_POINT);
		rectText.SetRect(pt.x + 10, pt.y - 10, rectCenter.right, pt.y + 10);
		if (pt.x > 512) rectText.SetRect(pt.x - 80, pt.y - 15, rectCenter.right, pt.y + 10);
		sprintf_s(szText, "(%d, %d)", ROUND(m_dptCursor.x), ROUND(m_dptCursor.y));
		MemDC.DrawText(szText, rectCenter, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	}
	MemDC.SelectObject(ppenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->ReleaseDC(pDC);
}
void CHDRCurveLine::DrawMemDC()
{
	char szText[256];
	CRect rect, rectCenter, rectText;
	GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->GetClientRect(&rect);
	CDC* pDC = GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->GetDC();
	m_MemDCGammaLut.DeleteDC();
	m_MemDCGammaLut.CreateCompatibleDC(pDC);
	m_MemBitmapGammaLut.DeleteObject();
	m_MemBitmapGammaLut.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitGammaLut = m_MemDCGammaLut.SelectObject(&m_MemBitmapGammaLut);
	m_MemDCGammaLut.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	m_MemDCGrid.DeleteDC();
	m_MemDCGrid.CreateCompatibleDC(pDC);
	m_MemBitmapGrid.DeleteObject();
	m_MemBitmapGrid.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBitGrid = m_MemDCGrid.SelectObject(&m_MemBitmapGrid);

	// Create pen and brush
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region of S-curve 
	CPen* ppenOld = m_MemDCGammaLut.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDCGammaLut.SelectObject(&brushBlack);

	rectCenter.SetRect(rect.left + 20, rect.top + 20, rect.right - 20, rect.bottom - 20);
	m_MemDCGammaLut.Rectangle(rectCenter.left, rectCenter.top, rectCenter.right, rectCenter.bottom);

	m_MemDCGammaLut.SelectObject(pbrushOld);
	m_MemDCGammaLut.SelectObject(ppenOld);
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);

	// Draw Scalevalue
	m_MemDCGammaLut.SetTextColor(RGB(255, 255, 255));
	rectText.SetRect(rect.left, rect.top, rect.left + 30, rect.top + 18);
	sprintf_s(szText, "%d", 1024);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.left, rect.bottom - 20, rect.left + 20, rect.bottom);
	sprintf_s(szText, "%d", 0);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.right - 60, rect.bottom - 18, rect.right, rect.bottom);
	sprintf_s(szText, "%d", 65535);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	m_MemDCGammaLut.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);
	m_MemDCGammaLut.SelectObject(&penGrayVirtual);
	INT i;
	for (i = 1; i < 16; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 16);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 16);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 16, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 16, rectCenter.bottom);
	}

	m_MemDCGammaLut.SelectObject(&penGrayLightVirtual);
	for (i = 1; i < 4; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 4);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 4);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 4, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 4, rectCenter.bottom);
	}

	m_MemDCGammaLut.SelectObject(ppenOld);
	m_MemDCGrid.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGammaLut, 0, 0, SRCCOPY);   //copy grid for SCurve and 
	GetDlgItem(IDC_PIC_GAMMAP_CURVE_LINE)->ReleaseDC(pDC);
}
void CHDRCurveLine::GenIndexList()
{
	double input[1025];
	double oetf, temp, oetf_nostep;
	double m1 = 2610.0 / 16384;
	double m2 = 2523.0 / 4096 * 128;
	double c1 = 3424.0 / 4096;
	double c2 = 2413.0 / 4096 * 32;
	double c3 = 2392.0 / 4096 * 32;
	double a = 0.17883277;
	double b = 0.02372241;
	double c = 1.00429347;

	int step1 = (int)pow(2.0, m_pConfig->regamma_step1);   //pow(2, 9);
	int step2 = (int)pow(2.0, m_pConfig->regamma_step2);   //pow(2, 14);
	int step3 = (int)pow(2.0, m_pConfig->regamma_step3);   //pow(2, 14);
	int step4 = (int)pow(2.0, m_pConfig->regamma_step4);   //pow(2, 15);

	int step_list[5] = { 0,step1,step1 + step2,step1 + step2 + step3,pow(2.0,16) - 1 };//pow(2.0,16)-1

	for (int j = 1; j < 4; j++) {
		if (step_list[j] > step_list[4])
			step_list[j] = step_list[4];
	}
	for (int index = 0; index < m_nREGAMMA_DIST_SCALE; index++)  //m_nREGAMMA_DIST_SCALE = 1025
	{
		if (index <= (m_nREGAMMA_DIST_SCALE / 4))
		{
			//input[index] = step1 * index;
			indexList[index] = (step_list[1] - step_list[0]) / (m_nREGAMMA_DIST_SCALE / 4) * index;
		}
		else if ((index > (m_nREGAMMA_DIST_SCALE / 4)) && (index < (m_nREGAMMA_DIST_SCALE / 2)))
		{
			//input[index] = input[index - 1] + step2;
			indexList[index] = step_list[1] + (step_list[2] - step_list[1]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE / 4));
		}
		else if ((index >= (m_nREGAMMA_DIST_SCALE / 2)) && (index < (m_nREGAMMA_DIST_SCALE * 3 / 4)))
		{
			//input[index] = input[index - 1] + step3;
			indexList[index] = step_list[2] + (step_list[3] - step_list[2]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE / 2));
		}
		else
		{
			//input[index] = input[index - 1] + step4;
			indexList[index] = step_list[3] + (step_list[4] - step_list[3]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE * 3 / 4));
		}
	}
}

BOOL CHDRCurveLine::OnInitDialog()
{
	CDialog::OnInitDialog();

	DrawMemDC();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CHDRCurveLine::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	DrawGammaLutCurve();
}
