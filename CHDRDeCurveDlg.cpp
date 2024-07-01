// CHDRDeCurveDlg.cpp: 实现文件
//

#include "Stdafx.h"
#include "ColorAdjustTool.h"
#include "afxdialogex.h"
#include "CHDRDeCurveDlg.h"


// CHDRDeCurveDlg 对话框

IMPLEMENT_DYNAMIC(CHDRDeCurveDlg, CDialog)

CHDRDeCurveDlg::CHDRDeCurveDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_DIALOG_GMMAP_DE_CURVE_LINE, pParent)
{
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.x = GAMMA_LEVEL_TOTAL - 1;
	m_dptMax.y = pow(2.0, 24) - 1;

	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = 1023;
	m_nRegionMaxY = pow(2.0, 24) - 1;
	m_bMouseDown = FALSE;
	memset(&m_dptCursor, 0, sizeof(m_dptCursor));
	memset(m_bPointEnableGamma, 0, sizeof(m_bPointEnableGamma));
	m_nCurveSelect = W_CURVE;
	m_nPointSelect = -1;
	m_bDropPointFlag = FALSE;
}

CHDRDeCurveDlg::~CHDRDeCurveDlg()
{
}

void CHDRDeCurveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PIC_GAMMAP_DE_CURVE_LINE, m_staticCurve);
}


BEGIN_MESSAGE_MAP(CHDRDeCurveDlg, CDialog)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CHDRDeCurveDlg 消息处理程序
void CHDRDeCurveDlg::DrawGammaLutCurve()
{
	char szText[256];
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC = m_staticCurve.GetDC();
	m_staticCurve.GetClientRect(&rect);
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

#define POINT_SIZE		2
#define POINT_SIZE_SEL	4
	// Draw Gamma-Curve
	//rect.DeflateRect(1, 1);
	ppenOld = MemDC.SelectObject(&penWhite);
	dptValue.x = 0;
	dptValue.y = m_pGamut_conv_para->degamma_lut_t[0];
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	MemDC.SetTextColor(RGB(255, 255, 255));
	for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = m_pGamut_conv_para->degamma_lut_t[i];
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
	m_staticCurve.ReleaseDC(pDC);
}
void CHDRDeCurveDlg::DrawMemDC()
{
	char szText[256];
	CRect rect, rectCenter, rectText;
	m_staticCurve.GetClientRect(&rect);
	CDC* pDC = m_staticCurve.GetDC();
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
	rectText.SetRect(rect.left, rect.top, rect.left + 130, rect.top + 18);
	sprintf_s(szText, "%d", m_nRegionMaxY);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.left, rect.bottom - 20, rect.left + 20, rect.bottom);
	sprintf_s(szText, "%d", 0);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.right - 30, rect.bottom - 18, rect.right, rect.bottom);
	sprintf_s(szText, "%d", 1023);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	m_MemDCGammaLut.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);
	m_MemDCGammaLut.SelectObject(&penGrayVirtual);
	for (INT i = 1; i < 16; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 16);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 16);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 16, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 16, rectCenter.bottom);
	}

	m_MemDCGammaLut.SelectObject(&penGrayLightVirtual);
	for (int i = 1; i < 4; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 4);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom - rectCenter.top) * i / 4);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 4, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left) * i / 4, rectCenter.bottom);
	}

	m_MemDCGammaLut.SelectObject(ppenOld);
	m_MemDCGrid.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGammaLut, 0, 0, SRCCOPY);   //copy grid for SCurve and 
	m_staticCurve.ReleaseDC(pDC);
}
void CHDRDeCurveDlg::GenIndexList()
{

}
void CHDRDeCurveDlg::SetConfig(GAMUT_CONV_PARA* pGamutConvPara, CONFIG_DATA_T* pConfig)
{
	m_pConfig = pConfig;
	m_pGamut_conv_para = pGamutConvPara;
}

void CHDRDeCurveDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	DrawGammaLutCurve();
}


BOOL CHDRDeCurveDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	DrawMemDC();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}
