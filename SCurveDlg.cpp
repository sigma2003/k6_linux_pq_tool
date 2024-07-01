/*
*SPDX-FileContributor:  CSCurveDlg implementation, save xml
*/

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "SCurveDlg.h"
#include "TargetDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CTargetDlg *g_pTarget;
/////////////////////////////////////////////////////////////////////////////
// CSCurveDlg dialog


CSCurveDlg::CSCurveDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSCurveDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSCurveDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_pProgress = NULL;
	m_pStaticPercent = NULL;
}


void CSCurveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSCurveDlg)
	DDX_Control(pDX, IDC_STATIC_PERCENT, m_ctrlStaticPercent);
	DDX_Control(pDX, IDC_PROGRESS, m_ctrlProgress);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSCurveDlg, CDialog)
	//{{AFX_MSG_MAP(CSCurveDlg)
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_SPLINE1, OnRadioSelectCurveType)
	ON_BN_CLICKED(IDC_BTN_RENEW, OnRenewGamma)
	ON_BN_CLICKED(IDC_BTN_SAVE_GAMMA, OnSaveGamma)
	ON_BN_CLICKED(IDC_BTN_UNDO, OnUndo)
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_SPLINE2, OnRadioSelectCurveType)
	ON_BN_CLICKED(IDC_RADIO_S_TYPE_BEZIER, OnRadioSelectCurveType)
	ON_BN_CLICKED(IDC_BTN_REDO, OnRedo)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSCurveDlg message handlers

BOOL CSCurveDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_S_CURVE)->GetWindowRect(&m_rectSCurve);
	m_rectSCurveFull = m_rectSCurve;
	m_rectSCurve.SetRect(m_rectSCurve.left+32, m_rectSCurve.top+32, m_rectSCurve.left+32+512, m_rectSCurve.top+32+512);
	this->ScreenToClient(&m_rectSCurve);
	this->ScreenToClient(&m_rectSCurveFull);

	DrawMemDCS();

	m_pProgress = &m_ctrlProgress;
	m_pProgress->SetRange(0, 100);
	m_pStaticPercent = &m_ctrlStaticPercent;
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CSCurveDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	((CButton*)GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA))->SetCheck(CT_REF_TYPE_MANUAL_GAMMA == g_pTarget->m_nTargetCTRefType);
	((CButton*)GetDlgItem(IDC_RADIO_S_CT_TARGET_XY))->SetCheck(CT_REF_TYPE_TARGET_XY == g_pTarget->m_nTargetCTRefType);
	((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);

		if (((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->GetCheck())
		{
			GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA)->EnableWindow(TRUE);
			GetDlgItem(IDC_RADIO_S_CT_TARGET_XY)->EnableWindow(TRUE);
			GetDlgItem(IDC_BTN_RENEW)->EnableWindow(TRUE);
			GetDlgItem(IDC_BTN_SAVE_GAMMA)->EnableWindow(TRUE);
		}
		else
		{
			GetDlgItem(IDC_RADIO_S_CT_MANUAL_GAMMA)->EnableWindow(FALSE);
			GetDlgItem(IDC_RADIO_S_CT_TARGET_XY)->EnableWindow(FALSE);
			GetDlgItem(IDC_BTN_RENEW)->EnableWindow(FALSE);
			GetDlgItem(IDC_BTN_SAVE_GAMMA)->EnableWindow(FALSE);
		}

		g_pTarget->SetRadioCurve(g_nSCurveType);

	DrawSCurve(g_nLoadLvType);
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CSCurveDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
		case BN_CLICKED: // Escape empty screen issue while cursor on EDIT/COMBO control
			if (nCtrlID == 1)
				return TRUE;
			else if (nCtrlID == IDC_CHECK_SCURVE_ON_TIME)
			{
				if (!((CButton*)GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->GetCheck())
				{
					g_nSCurveColor = SELECT_COLOR_WHITE;
					((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(0);
				}
				else
					((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(1);
				g_pTarget->Invalidate(FALSE);
				Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_RADIO_S_CT_MANUAL_GAMMA)
			{
				g_pTarget->m_nTargetCTRefType = CT_REF_TYPE_MANUAL_GAMMA;
				g_pTarget->Invalidate(FALSE);
				Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_RADIO_S_CT_TARGET_XY)
			{
				g_pTarget->m_nTargetCTRefType = CT_REF_TYPE_TARGET_XY;
				g_nSCurveColor = SELECT_COLOR_WHITE;
				g_pTarget->Invalidate(FALSE);
				Invalidate(FALSE);
			}
			else if (nCtrlID == IDC_CHECK_POINT_EXT)
			{
				if (((CButton*)GetDlgItem(IDC_CHECK_POINT_EXT))->GetCheck())
				{
					if (g_pTarget->m_bExtendPointAdv)
						g_nSPointExtend = 2;
					else
						g_nSPointExtend = 1;
				}
				else
				{
					g_nSPointExtend = 0;
				}
				((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_POINT_EXT))->SetCheck(g_nSPointExtend);
				g_pTarget->Invalidate(FALSE);
				Invalidate(FALSE);
			}
			break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

void CSCurveDlg::DrawMemDCS()
{
	int i;
	CPoint pt;
	CRect rect;
	GetDlgItem(IDC_S_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_S_CURVE)->GetDC();
	m_MemDC.DeleteDC();
	m_MemDC.CreateCompatibleDC(pDC);
	m_MemBitmap.DeleteObject();
	m_MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBit = m_MemDC.SelectObject(&m_MemBitmap);
	m_MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Modufy by Ren begin
	// Create pen and brush
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region of S-curve 
	CPen* ppenOld = m_MemDC.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDC.SelectObject(&brushBlack);

	m_MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDC.SelectObject(pbrushOld);
	m_MemDC.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDC.SetBkMode(TRANSPARENT);
	ppenOld = m_MemDC.SelectObject(&penGrayVirtual);

	for (i=0; i<=32; i++)
	{
		m_MemDC.MoveTo(32, 512*i/32+32);
		m_MemDC.LineTo(32+512, 512*i/32+32);
		m_MemDC.MoveTo(512*i/32+32, 32);
		m_MemDC.LineTo(512*i/32+32, 32+512);
	}

//	char szText[32];
//	sprintf(szText, "%d", rect.right-rect.left);
//	AfxMessageBox(szText);
	m_MemDC.SelectObject(&penGrayLightVirtual);
	for (i=0; i<=8; i++)
	{
		m_MemDC.MoveTo(32, 512*i/8+32);
		m_MemDC.LineTo(32+512, 512*i/8+32);
		m_MemDC.MoveTo(512*i/8+32, 32);
		m_MemDC.LineTo(512*i/8+32, 32+512);
	}

	m_MemDC.SelectObject(ppenOld);
}

void CSCurveDlg::DrawSCurve(int nLoadType)
{
	int i, j;
	CPoint pt;
	DPOINT dptValue;
	BOOL bFindLeft = FALSE, bFindMid = FALSE, bFindRight = FALSE;
	BOOL bFindLeftExt = FALSE, bFindMidLeft = FALSE, bFindMidRight = FALSE, bFindRightExt = FALSE; // Extend
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_S_CURVE)->GetDC();
	GetDlgItem(IDC_S_CURVE)->GetClientRect(&rect);
	CPen *penRGB[4], *penDarkRGB[4];
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	// Modify by Ren begin
	// Create pen and brush
	CPen penCyanDash(PS_DASH, 1, RGB(0, 255, 255));
	CPen penDarkGreenDash(PS_DASH, 1, RGB(0, 128, 0));
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penWhite(PS_SOLID, 2, RGB(255, 255, 255));
	CPen penDarkGreen(PS_SOLID, 2, RGB(0, 128, 0));
	penDarkRGB[0] = new CPen(PS_SOLID, 2, RGB(128, 128, 128));
	penDarkRGB[1] = new CPen(PS_SOLID, 2, RGB(128, 0, 0));
	penDarkRGB[2] = new CPen(PS_SOLID, 2, RGB(0, 128, 0));
	penDarkRGB[3] = new CPen(PS_SOLID, 2, RGB(0, 0, 128));
	penRGB[0] = new CPen(PS_SOLID, 2, RGB(255, 255, 255));
	penRGB[1] = new CPen(PS_SOLID, 2, RGB(255, 0, 0));
	penRGB[2] = new CPen(PS_SOLID, 2, RGB(0, 255, 0));
	penRGB[3] = new CPen(PS_SOLID, 2, RGB(0, 0, 255));
	CBrush brushBlack(RGB(0, 0, 0));
	CBrush brushWhite(RGB(255, 255, 255));
	CBrush brushDarkGreen(RGB(0, 128, 0));
	CBrush brushGreen(RGB(0, 255, 0));
	CBrush brushCyan(RGB(0, 255, 255));

	CPen* ppenOld;
	CBrush* pbrushOld;

	// Draw entire region of S-curve
	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDC, 0, 0, SRCCOPY);

	MemDC.SetBkMode(TRANSPARENT);

	if (nLoadType == SELECT_TYPE_LV_CURVE)
	{
		double g_pdGammaIdxSTemp[4][GAMMA_LEVEL_TOTAL];
		int nColorStart, nColorEnd;

//		if (g_bIsNeedUpdateGlobalPoints) UpdateGlobalPoints();

		for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
		{
			g_pdGammaIdxSTemp[0][i] = g_pdGammaIdxS[i];
			g_pdGammaIdxSTemp[1][i] = g_pdGammaIdxSR[i];
			g_pdGammaIdxSTemp[2][i] = g_pdGammaIdxSG[i];
			g_pdGammaIdxSTemp[3][i] = g_pdGammaIdxSB[i];
		}

		if (g_nSCurveColor == SELECT_COLOR_WHITE)
		{
			nColorStart = 0; nColorEnd = 0;
		}
		else if (g_bSCurveShowRGB)
		{
			nColorStart = 1; nColorEnd = 3;
		}
		else if (g_nSCurveColor == SELECT_COLOR_RED)
		{
			nColorStart = 1; nColorEnd = 1;
		}
		else if (g_nSCurveColor == SELECT_COLOR_GREEN)
		{
			nColorStart = 2; nColorEnd = 2;
		}
		else if (g_nSCurveColor == SELECT_COLOR_BLUE)
		{
			nColorStart = 3; nColorEnd = 3;
		}

		CRect rectCenter(rect.left+32, rect.top+32, rect.left+32+512, rect.top+32+512);

		//rectCenter.DeflateRect(1, 1);
		for (j = nColorStart; j <= nColorEnd; j++)
		{
			if (j+100 == g_nSCurveColor)
				ppenOld = MemDC.SelectObject(penRGB[j]);
			else
				ppenOld = MemDC.SelectObject(penDarkRGB[j]);

			dptValue.x = 0;
			dptValue.y = g_pdGammaIdxSTemp[j][0];

			TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
			{
				dptValue.x = (double)i;
				dptValue.y = g_pdGammaIdxSTemp[j][i];

				TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);

				MemDC.LineTo(pt);

				if (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2)
				{
					// Extend
					if ((i == ROUND(g_pTarget->m_dptLeftExt.x)) && !bFindLeft && g_nSPointExtend > 0)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_LEFT_EXT?&brushCyan:&brushDarkGreen);

						bFindLeftExt = TRUE;
					}

					if ((i == ROUND(g_pTarget->m_dptLeft.x)) && !bFindLeft)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_LEFT?&brushCyan:&brushDarkGreen);

						bFindLeft = TRUE;
					}

					// Extend
					if ((i == ROUND(g_pTarget->m_dptMidLeft.x)) && !bFindMidLeft && g_nSPointExtend > 1)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID_LEFT?&brushCyan:&brushDarkGreen);

						bFindMidLeft = TRUE;
					}

					if ((i == ROUND(g_pTarget->m_dptMid.x)) && !bFindMid)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID?&brushCyan:&brushDarkGreen);

						bFindMid = TRUE;
					}

					// Extend
					if ((i == ROUND(g_pTarget->m_dptMidRight.x)) && !bFindMidRight && g_nSPointExtend > 1)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_MID_RIGHT?&brushCyan:&brushDarkGreen);

						bFindMidRight = TRUE;
					}

					if ((i == ROUND(g_pTarget->m_dptRight.x)) && !bFindRight)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_RIGHT?&brushCyan:&brushDarkGreen);

						bFindRight = TRUE;
					}

					// Extend
					if ((i == ROUND(g_pTarget->m_dptRightExt.x)) && !bFindRightExt && g_nSPointExtend > 0)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, g_nSPointType == SELECT_TYPE_S_RIGHT_EXT?&brushCyan:&brushDarkGreen);

						bFindRightExt = TRUE;
					}
				}

				if (j+100 == g_nSCurveColor)
				{
					int npStart, npEnd;

					if (g_nSCurveColor == SELECT_COLOR_WHITE) 
					{
						npStart = ROUND(g_pTarget->m_dptStart.x);
						npEnd = ROUND(g_pTarget->m_dptEnd.x);
					}
					else if (g_nSCurveColor == SELECT_COLOR_RED) 
					{
						npStart = ROUND(g_pTarget->m_dptStartR.x);
						npEnd = ROUND(g_pTarget->m_dptEndR.x);
					}
					else if (g_nSCurveColor == SELECT_COLOR_GREEN) 
					{
						npStart = ROUND(g_pTarget->m_dptStartG.x);
						npEnd = ROUND(g_pTarget->m_dptEndG.x);
					}
					else if (g_nSCurveColor == SELECT_COLOR_BLUE) 
					{
						npStart = ROUND(g_pTarget->m_dptStartB.x);
						npEnd = ROUND(g_pTarget->m_dptEndB.x);
					}

					if (i == ROUND(g_pTarget->m_dptStart.x) && g_nSPointType == SELECT_TYPE_S_START)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, &brushCyan);
					}

					if (i == ROUND(g_pTarget->m_dptEnd.x) && g_nSPointType == SELECT_TYPE_S_END)
					{
						rectPoint = CRect(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);
						MemDC.FillRect(&rectPoint, &brushCyan);
					}
				}
			}
			MemDC.SelectObject(ppenOld);
		}

		if (g_nSCurveType == SELECT_TYPE_CURVE_BEZIER)
		{
			// Draw Reference Point
			ppenOld = MemDC.SelectObject(&penCyanDash);
			pbrushOld = (CBrush*)MemDC.SelectStockObject(NULL_BRUSH);

			dptValue.x = 0;
			dptValue.y = g_pdGammaIdxSTemp[g_nSCurveColor-100][0];
			TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			switch (g_nSCurveColor)
			{
			case SELECT_COLOR_WHITE:
				dptValue.x = g_pTarget->m_dptLeft.x;
				dptValue.y = g_pTarget->m_dptLeft.y;
				break;
			case SELECT_COLOR_RED:
				dptValue.x = g_pTarget->m_dptLeftR.x;
				dptValue.y = g_pTarget->m_dptLeftR.y;
				break;
			case SELECT_COLOR_GREEN:
				dptValue.x = g_pTarget->m_dptLeftG.x;
				dptValue.y = g_pTarget->m_dptLeftG.y;
				break;
			case SELECT_COLOR_BLUE:
				dptValue.x = g_pTarget->m_dptLeftB.x;
				dptValue.y = g_pTarget->m_dptLeftB.y;
				break;
			default:
				;
			}
			TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
			if (g_nSPointType == SELECT_TYPE_S_LEFT) MemDC.SelectObject(&penCyanDash);
			else MemDC.SelectObject(&penDarkGreenDash);
			MemDC.LineTo(pt);
			MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);

			dptValue.x = GAMMA_LEVEL_TOTAL-1;
			dptValue.y = g_pdGammaIdxSTemp[g_nSCurveColor-100][GAMMA_LEVEL_TOTAL-1];
			TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
			MemDC.MoveTo(pt);

			switch (g_nSCurveColor)
			{
			case SELECT_COLOR_WHITE:
				dptValue.x = g_pTarget->m_dptRight.x;
				dptValue.y = g_pTarget->m_dptRight.y;
				break;
			case SELECT_COLOR_RED:
				dptValue.x = g_pTarget->m_dptRightR.x;
				dptValue.y = g_pTarget->m_dptRightR.y;
				break;
			case SELECT_COLOR_GREEN:
				dptValue.x = g_pTarget->m_dptRightG.x;
				dptValue.y = g_pTarget->m_dptRightG.y;
				break;
			case SELECT_COLOR_BLUE:
				dptValue.x = g_pTarget->m_dptRightB.x;
				dptValue.y = g_pTarget->m_dptRightB.y;
				break;
			default:
				;
			}
			TransferValuePoint(&dptValue, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
			if (g_nSPointType == SELECT_TYPE_S_RIGHT) MemDC.SelectObject(&penCyanDash);
			else MemDC.SelectObject(&penDarkGreenDash);
			MemDC.LineTo(pt);
			MemDC.Ellipse(pt.x - 3, pt.y - 3, pt.x + 3, pt.y + 3);

			MemDC.SelectObject(pbrushOld);
			MemDC.SelectObject(ppenOld);
		}
	}

	GetDlgItem(IDC_S_CURVE)->GetClientRect(&rect);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);

	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();

	GetDlgItem(IDC_S_CURVE)->ReleaseDC(pDC);

	for (i = 0; i < 4; i++)
	{
		penRGB[i]->DeleteObject();
		delete penRGB[i];
		penDarkRGB[i]->DeleteObject();
		delete penDarkRGB[i];
	}
}

void CSCurveDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	DPOINT m_dptStartTemp, m_dptLeftTemp, m_dptMidTemp, m_dptRightTemp, m_dptEndTemp;
	DPOINT m_dptLeftExtTemp, m_dptMidLeftTemp, m_dptMidRightTemp, m_dptRightExtTemp; // Extend
	int nTolerance=30;
	TransferValuePoint(&dpoint, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);

	if (m_rectSCurveFull.PtInRect(point))
	{
		if (g_nSCurveColor == SELECT_COLOR_WHITE)
		{
			m_dptStartTemp.x = g_pTarget->m_dptStart.x;
			m_dptStartTemp.y = g_pTarget->m_dptStart.y;
			m_dptLeftTemp.x = g_pTarget->m_dptLeft.x;
			m_dptLeftTemp.y = g_pTarget->m_dptLeft.y;
			m_dptMidTemp.x = g_pTarget->m_dptMid.x;
			m_dptMidTemp.y = g_pTarget->m_dptMid.y;
			m_dptRightTemp.x = g_pTarget->m_dptRight.x;
			m_dptRightTemp.y = g_pTarget->m_dptRight.y;
			m_dptEndTemp.x = g_pTarget->m_dptEnd.x;
			m_dptEndTemp.y = g_pTarget->m_dptEnd.y;

			// Extend
			m_dptLeftExtTemp.x = g_pTarget->m_dptLeftExt.x;
			m_dptLeftExtTemp.y = g_pTarget->m_dptLeftExt.y;
			m_dptMidLeftTemp.x = g_pTarget->m_dptMidLeft.x;
			m_dptMidLeftTemp.y = g_pTarget->m_dptMidLeft.y;
			m_dptMidRightTemp.x = g_pTarget->m_dptMidRight.x;
			m_dptMidRightTemp.y = g_pTarget->m_dptMidRight.y;
			m_dptRightExtTemp.x = g_pTarget->m_dptRightExt.x;
			m_dptRightExtTemp.y = g_pTarget->m_dptRightExt.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_RED)
		{
			m_dptStartTemp.x = g_pTarget->m_dptStartR.x;
			m_dptStartTemp.y = g_pTarget->m_dptStartR.y;
			m_dptLeftTemp.x = g_pTarget->m_dptLeftR.x;
			m_dptLeftTemp.y = g_pTarget->m_dptLeftR.y;
			m_dptMidTemp.x = g_pTarget->m_dptMidR.x;
			m_dptMidTemp.y = g_pTarget->m_dptMidR.y;
			m_dptRightTemp.x = g_pTarget->m_dptRightR.x;
			m_dptRightTemp.y = g_pTarget->m_dptRightR.y;
			m_dptEndTemp.x = g_pTarget->m_dptEndR.x;
			m_dptEndTemp.y = g_pTarget->m_dptEndR.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_GREEN)
		{
			m_dptStartTemp.x = g_pTarget->m_dptStartG.x;
			m_dptStartTemp.y = g_pTarget->m_dptStartG.y;
			m_dptLeftTemp.x = g_pTarget->m_dptLeftG.x;
			m_dptLeftTemp.y = g_pTarget->m_dptLeftG.y;
			m_dptMidTemp.x = g_pTarget->m_dptMidG.x;
			m_dptMidTemp.y = g_pTarget->m_dptMidG.y;
			m_dptRightTemp.x = g_pTarget->m_dptRightG.x;
			m_dptRightTemp.y = g_pTarget->m_dptRightG.y;
			m_dptEndTemp.x = g_pTarget->m_dptEndG.x;
			m_dptEndTemp.y = g_pTarget->m_dptEndG.y;
		}
		else if (g_nSCurveColor == SELECT_COLOR_BLUE)
		{
			m_dptStartTemp.x = g_pTarget->m_dptStartB.x;
			m_dptStartTemp.y = g_pTarget->m_dptStartB.y;
			m_dptLeftTemp.x = g_pTarget->m_dptLeftB.x;
			m_dptLeftTemp.y = g_pTarget->m_dptLeftB.y;
			m_dptMidTemp.x = g_pTarget->m_dptMidB.x;
			m_dptMidTemp.y = g_pTarget->m_dptMidB.y;
			m_dptRightTemp.x = g_pTarget->m_dptRightB.x;
			m_dptRightTemp.y = g_pTarget->m_dptRightB.y;
			m_dptEndTemp.x = g_pTarget->m_dptEndB.x;
			m_dptEndTemp.y = g_pTarget->m_dptEndB.y;
		}

		if (dpoint.x > m_dptStartTemp.x-nTolerance && dpoint.x < m_dptStartTemp.x+nTolerance && dpoint.y > m_dptStartTemp.y-nTolerance && dpoint.y < m_dptStartTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_START)
			{
				g_nSPointType = SELECT_TYPE_S_START;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptLeftExtTemp.x-nTolerance && dpoint.x < m_dptLeftExtTemp.x+nTolerance && dpoint.y > m_dptLeftExtTemp.y-nTolerance && dpoint.y < m_dptLeftExtTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_LEFT_EXT && g_nSPointExtend > 0)
			{
				g_nSPointType = SELECT_TYPE_S_LEFT_EXT;
				return;
			}
		}
		else if (dpoint.x > m_dptLeftTemp.x-nTolerance && dpoint.x < m_dptLeftTemp.x+nTolerance && dpoint.y > m_dptLeftTemp.y-nTolerance && dpoint.y < m_dptLeftTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_LEFT)
			{
				g_nSPointType = SELECT_TYPE_S_LEFT;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptMidLeftTemp.x-nTolerance && dpoint.x < m_dptMidLeftTemp.x+nTolerance && dpoint.y > m_dptMidLeftTemp.y-nTolerance && dpoint.y < m_dptMidLeftTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID_LEFT && g_nSPointExtend > 1)
			{
				g_nSPointType = SELECT_TYPE_S_MID_LEFT;
				return;
			}
		}
		else if (dpoint.x > m_dptMidTemp.x-nTolerance && dpoint.x < m_dptMidTemp.x+nTolerance && dpoint.y > m_dptMidTemp.y-nTolerance && dpoint.y < m_dptMidTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID)
			{
				g_nSPointType = SELECT_TYPE_S_MID;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptMidRightTemp.x-nTolerance && dpoint.x < m_dptMidRightTemp.x+nTolerance && dpoint.y > m_dptMidRightTemp.y-nTolerance && dpoint.y < m_dptMidRightTemp.y+nTolerance && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_MID_RIGHT && g_nSPointExtend > 1)
			{
				g_nSPointType = SELECT_TYPE_S_MID_RIGHT;
				return;
			}
		}
		else if (dpoint.x > m_dptRightTemp.x-nTolerance && dpoint.x < m_dptRightTemp.x+nTolerance && dpoint.y > m_dptRightTemp.y-nTolerance && dpoint.y < m_dptRightTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_RIGHT)
			{
				g_nSPointType = SELECT_TYPE_S_RIGHT;
				return;
			}
		}
		// Extend
		else if (dpoint.x > m_dptRightExtTemp.x-nTolerance && dpoint.x < m_dptRightExtTemp.x+nTolerance && dpoint.y > m_dptRightExtTemp.y-nTolerance && dpoint.y < m_dptRightExtTemp.y+nTolerance  && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
		{
			if (g_nSPointType != SELECT_TYPE_S_RIGHT_EXT && g_nSPointExtend > 0)
			{
				g_nSPointType = SELECT_TYPE_S_RIGHT_EXT;
				return;
			}
		}
		else if (dpoint.x > m_dptEndTemp.x-nTolerance && dpoint.x < m_dptEndTemp.x+nTolerance && dpoint.y > m_dptEndTemp.y-nTolerance && dpoint.y < m_dptEndTemp.y+nTolerance)
		{
			if (g_nSPointType != SELECT_TYPE_S_END)
			{
				g_nSPointType = SELECT_TYPE_S_END;
				return;
			}
		}
	}

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if ((m_rectSCurve.PtInRect(point)) && ((dpoint.x <= g_nPatternLevel) && (dpoint.y <= g_nPatternLevel))) // S-curve
		{
			// Extend
			if (g_nSPointType == SELECT_TYPE_S_LEFT_EXT)
			{
				if ((dpoint.x > m_dptLeftTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{	
//					AfxMessageBox("Left point should be in the left of mid point, please choose again!");
					return;
				}
				else
					TransferValuePoint(&m_dptLeftExtTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			if (g_nSPointType == SELECT_TYPE_S_LEFT)
			{
				if ((dpoint.x < m_dptLeftExtTemp.x+1) || (dpoint.x > m_dptMidLeftTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{	
//					AfxMessageBox("Left point should be in the left of mid point, please choose again!");
					return;
				}
				else
					TransferValuePoint(&m_dptLeftTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			// Extend
			else if (g_nSPointType == SELECT_TYPE_S_MID_LEFT)
			{
				if ((dpoint.x < m_dptLeftTemp.x+1) || (dpoint.x > m_dptMidTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidLeftTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_MID)
			{
				if ((dpoint.x < m_dptMidLeftTemp.x+1) || (dpoint.x > m_dptMidRightTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			// Extend
			else if (g_nSPointType == SELECT_TYPE_S_MID_RIGHT)
			{
				if ((dpoint.x < m_dptMidTemp.x+1) || (dpoint.x > m_dptRightTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Mid point should be between left and right point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptMidRightTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_RIGHT)
			{
				if ((dpoint.x < m_dptMidRightTemp.x+1) || (dpoint.x > m_dptRightExtTemp.x-1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Right point should be in the right of mid point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptRightTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}
			else if (g_nSPointType == SELECT_TYPE_S_RIGHT_EXT)
			{
				if ((dpoint.x < m_dptRightTemp.x+1) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
				{
//					AfxMessageBox("Right point should be in the right of mid point, please choose again!");
					return;
				}
					TransferValuePoint(&m_dptRightExtTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
			}

			if (g_nSCurveColor == SELECT_COLOR_WHITE)
			{
				g_pTarget->m_dptStart.x = m_dptStartTemp.x;
				g_pTarget->m_dptStart.y = m_dptStartTemp.y;
				g_pTarget->m_dptLeft.x = m_dptLeftTemp.x;
				g_pTarget->m_dptLeft.y = m_dptLeftTemp.y;
				g_pTarget->m_dptMid.x = m_dptMidTemp.x;
				g_pTarget->m_dptMid.y = m_dptMidTemp.y;
				g_pTarget->m_dptRight.x = m_dptRightTemp.x;
				g_pTarget->m_dptRight.y = m_dptRightTemp.y;
				g_pTarget->m_dptEnd.x = m_dptEndTemp.x;
				g_pTarget->m_dptEnd.y = m_dptEndTemp.y;

				// Extend
				g_pTarget->m_dptLeftExt.x = m_dptLeftExtTemp.x;
				g_pTarget->m_dptLeftExt.y = m_dptLeftExtTemp.y;
				g_pTarget->m_dptMidLeft.x = m_dptMidLeftTemp.x;
				g_pTarget->m_dptMidLeft.y = m_dptMidLeftTemp.y;
				g_pTarget->m_dptMidRight.x = m_dptMidRightTemp.x;
				g_pTarget->m_dptMidRight.y = m_dptMidRightTemp.y;
				g_pTarget->m_dptRightExt.x = m_dptRightExtTemp.x;
				g_pTarget->m_dptRightExt.y = m_dptRightExtTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_RED)
			{
				g_pTarget->m_dptStartR.x = m_dptStartTemp.x;
				g_pTarget->m_dptStartR.y = m_dptStartTemp.y;
				g_pTarget->m_dptLeftR.x = m_dptLeftTemp.x;
				g_pTarget->m_dptLeftR.y = m_dptLeftTemp.y;
				g_pTarget->m_dptMidR.x = m_dptMidTemp.x;
				g_pTarget->m_dptMidR.y = m_dptMidTemp.y;
				g_pTarget->m_dptRightR.x = m_dptRightTemp.x;
				g_pTarget->m_dptRightR.y = m_dptRightTemp.y;
				g_pTarget->m_dptEndR.x = m_dptEndTemp.x;
				g_pTarget->m_dptEndR.y = m_dptEndTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_GREEN)
			{
				g_pTarget->m_dptStartG.x = m_dptStartTemp.x;
				g_pTarget->m_dptStartG.y = m_dptStartTemp.y;
				g_pTarget->m_dptLeftG.x = m_dptLeftTemp.x;
				g_pTarget->m_dptLeftG.y = m_dptLeftTemp.y;
				g_pTarget->m_dptMidG.x = m_dptMidTemp.x;
				g_pTarget->m_dptMidG.y = m_dptMidTemp.y;
				g_pTarget->m_dptRightG.x = m_dptRightTemp.x;
				g_pTarget->m_dptRightG.y = m_dptRightTemp.y;
				g_pTarget->m_dptEndG.x = m_dptEndTemp.x;
				g_pTarget->m_dptEndG.y = m_dptEndTemp.y;
			}
			else if (g_nSCurveColor == SELECT_COLOR_BLUE)
			{
				g_pTarget->m_dptStartB.x = m_dptStartTemp.x;
				g_pTarget->m_dptStartB.y = m_dptStartTemp.y;
				g_pTarget->m_dptLeftB.x = m_dptLeftTemp.x;
				g_pTarget->m_dptLeftB.y = m_dptLeftTemp.y;
				g_pTarget->m_dptMidB.x = m_dptMidTemp.x;
				g_pTarget->m_dptMidB.y = m_dptMidTemp.y;
				g_pTarget->m_dptRightB.x = m_dptRightTemp.x;
				g_pTarget->m_dptRightB.y = m_dptRightTemp.y;
				g_pTarget->m_dptEndB.x = m_dptEndTemp.x;
				g_pTarget->m_dptEndB.y = m_dptEndTemp.y;
			}

			m_bMouseDown = TRUE;

			g_pTarget->UpdateGammaIndex();
			DrawSCurve(g_nLoadLvType);
			g_pTarget->DrawSCurve(g_nLoadLvType);
			g_pTarget->DrawTargetLvCurve(g_nLoadLvType);
		}
		else if (m_rectSCurveFull.PtInRect(point) && (g_nSPointType == SELECT_TYPE_S_START || g_nSPointType == SELECT_TYPE_S_END))
		{
			m_bMouseDown = TRUE;
		}
	}

	CDialog::OnLButtonDown(nFlags, point);
}


void CSCurveDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, g_pTarget->m_dptMin, g_pTarget->m_dptMax,  &point, m_rectSCurve, POINT_TO_VALUE);

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if (m_rectSCurveFull.PtInRect(point)) // S-curve
		{
			if (m_bMouseDown)
			{
				DPOINT m_dptStartTemp, m_dptLeftTemp, m_dptMidTemp, m_dptRightTemp, m_dptEndTemp;
				DPOINT m_dptLeftExtTemp, m_dptMidLeftTemp, m_dptMidRightTemp, m_dptRightExtTemp; // Extend

				if (g_nSCurveColor == SELECT_COLOR_WHITE)
				{
					m_dptStartTemp.x = g_pTarget->m_dptStart.x;
					m_dptStartTemp.y = g_pTarget->m_dptStart.y;
					m_dptLeftTemp.x = g_pTarget->m_dptLeft.x;
					m_dptLeftTemp.y = g_pTarget->m_dptLeft.y;
					m_dptMidTemp.x = g_pTarget->m_dptMid.x;
					m_dptMidTemp.y = g_pTarget->m_dptMid.y;
					m_dptRightTemp.x = g_pTarget->m_dptRight.x;
					m_dptRightTemp.y = g_pTarget->m_dptRight.y;
					m_dptEndTemp.x = g_pTarget->m_dptEnd.x;
					m_dptEndTemp.y = g_pTarget->m_dptEnd.y;

					// Extend
					m_dptLeftExtTemp.x = g_pTarget->m_dptLeftExt.x;
					m_dptLeftExtTemp.y = g_pTarget->m_dptLeftExt.y;
					m_dptMidLeftTemp.x = g_pTarget->m_dptMidLeft.x;
					m_dptMidLeftTemp.y = g_pTarget->m_dptMidLeft.y;
					m_dptMidRightTemp.x = g_pTarget->m_dptMidRight.x;
					m_dptMidRightTemp.y = g_pTarget->m_dptMidRight.y;
					m_dptRightExtTemp.x = g_pTarget->m_dptRightExt.x;
					m_dptRightExtTemp.y = g_pTarget->m_dptRightExt.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_RED)
				{
					m_dptStartTemp.x = g_pTarget->m_dptStartR.x;
					m_dptStartTemp.y = g_pTarget->m_dptStartR.y;
					m_dptLeftTemp.x = g_pTarget->m_dptLeftR.x;
					m_dptLeftTemp.y = g_pTarget->m_dptLeftR.y;
					m_dptMidTemp.x = g_pTarget->m_dptMidR.x;
					m_dptMidTemp.y = g_pTarget->m_dptMidR.y;
					m_dptRightTemp.x = g_pTarget->m_dptRightR.x;
					m_dptRightTemp.y = g_pTarget->m_dptRightR.y;
					m_dptEndTemp.x = g_pTarget->m_dptEndR.x;
					m_dptEndTemp.y = g_pTarget->m_dptEndR.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_GREEN)
				{
					m_dptStartTemp.x = g_pTarget->m_dptStartG.x;
					m_dptStartTemp.y = g_pTarget->m_dptStartG.y;
					m_dptLeftTemp.x = g_pTarget->m_dptLeftG.x;
					m_dptLeftTemp.y = g_pTarget->m_dptLeftG.y;
					m_dptMidTemp.x = g_pTarget->m_dptMidG.x;
					m_dptMidTemp.y = g_pTarget->m_dptMidG.y;
					m_dptRightTemp.x = g_pTarget->m_dptRightG.x;
					m_dptRightTemp.y = g_pTarget->m_dptRightG.y;
					m_dptEndTemp.x = g_pTarget->m_dptEndG.x;
					m_dptEndTemp.y = g_pTarget->m_dptEndG.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_BLUE)
				{
					m_dptStartTemp.x = g_pTarget->m_dptStartB.x;
					m_dptStartTemp.y = g_pTarget->m_dptStartB.y;
					m_dptLeftTemp.x = g_pTarget->m_dptLeftB.x;
					m_dptLeftTemp.y = g_pTarget->m_dptLeftB.y;
					m_dptMidTemp.x = g_pTarget->m_dptMidB.x;
					m_dptMidTemp.y = g_pTarget->m_dptMidB.y;
					m_dptRightTemp.x = g_pTarget->m_dptRightB.x;
					m_dptRightTemp.y = g_pTarget->m_dptRightB.y;
					m_dptEndTemp.x = g_pTarget->m_dptEndB.x;
					m_dptEndTemp.y = g_pTarget->m_dptEndB.y;
				}

				// Extend
				if (g_nSPointType == SELECT_TYPE_S_LEFT_EXT)
				{
					if (dpoint.x > m_dptLeftTemp.x-1 && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptLeftExtTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				if (g_nSPointType == SELECT_TYPE_S_LEFT)
				{
					if (((dpoint.x < m_dptLeftExtTemp.x+1) || (dpoint.x > m_dptMidLeftTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptLeftTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_MID_LEFT)
				{
					if (((dpoint.x < m_dptLeftTemp.x+1) || (dpoint.x > m_dptMidTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidLeftTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_MID)
				{
					if (((dpoint.x < m_dptMidLeftTemp.x+1) || (dpoint.x > m_dptMidRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_MID_RIGHT)
				{
					if (((dpoint.x < m_dptMidTemp.x+1) || (dpoint.x > m_dptRightTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptMidRightTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_RIGHT)
				{
					if (((dpoint.x < m_dptMidRightTemp.x+1) || (dpoint.x > m_dptRightExtTemp.x-1)) && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptRightTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				// Extend
				else if (g_nSPointType == SELECT_TYPE_S_RIGHT_EXT)
				{
					if (dpoint.x < m_dptRightTemp.x+1 && (g_nSCurveType == SELECT_TYPE_CURVE_SPLINE1 || g_nSCurveType == SELECT_TYPE_CURVE_SPLINE2))
						return;

					TransferValuePoint(&m_dptRightExtTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
				}
				else if (g_nSPointType == SELECT_TYPE_S_START)
				{
					TransferValuePoint(&m_dptStartTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
					m_dptStartTemp.x = 0;
				}
				else if (g_nSPointType == SELECT_TYPE_S_END)
				{
					TransferValuePoint(&m_dptEndTemp, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);
					m_dptEndTemp.x = 1023;
				}

				if (g_nSCurveColor == SELECT_COLOR_WHITE)
				{
					g_pTarget->m_dptStart.x = m_dptStartTemp.x;
					g_pTarget->m_dptStart.y = m_dptStartTemp.y;
					g_pTarget->m_dptLeft.x = m_dptLeftTemp.x;
					g_pTarget->m_dptLeft.y = m_dptLeftTemp.y;
					g_pTarget->m_dptMid.x = m_dptMidTemp.x;
					g_pTarget->m_dptMid.y = m_dptMidTemp.y;
					g_pTarget->m_dptRight.x = m_dptRightTemp.x;
					g_pTarget->m_dptRight.y = m_dptRightTemp.y;
					g_pTarget->m_dptEnd.x = m_dptEndTemp.x;
					g_pTarget->m_dptEnd.y = m_dptEndTemp.y;

					// Extend
					g_pTarget->m_dptLeftExt.x = m_dptLeftExtTemp.x;
					g_pTarget->m_dptLeftExt.y = m_dptLeftExtTemp.y;
					g_pTarget->m_dptMidLeft.x = m_dptMidLeftTemp.x;
					g_pTarget->m_dptMidLeft.y = m_dptMidLeftTemp.y;
					g_pTarget->m_dptMidRight.x = m_dptMidRightTemp.x;
					g_pTarget->m_dptMidRight.y = m_dptMidRightTemp.y;
					g_pTarget->m_dptRightExt.x = m_dptRightExtTemp.x;
					g_pTarget->m_dptRightExt.y = m_dptRightExtTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_RED)
				{
					g_pTarget->m_dptStartR.x = m_dptStartTemp.x;
					g_pTarget->m_dptStartR.y = m_dptStartTemp.y;
					g_pTarget->m_dptLeftR.x = m_dptLeftTemp.x;
					g_pTarget->m_dptLeftR.y = m_dptLeftTemp.y;
					g_pTarget->m_dptMidR.x = m_dptMidTemp.x;
					g_pTarget->m_dptMidR.y = m_dptMidTemp.y;
					g_pTarget->m_dptRightR.x = m_dptRightTemp.x;
					g_pTarget->m_dptRightR.y = m_dptRightTemp.y;
					g_pTarget->m_dptEndR.x = m_dptEndTemp.x;
					g_pTarget->m_dptEndR.y = m_dptEndTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_GREEN)
				{
					g_pTarget->m_dptStartG.x = m_dptStartTemp.x;
					g_pTarget->m_dptStartG.y = m_dptStartTemp.y;
					g_pTarget->m_dptLeftG.x = m_dptLeftTemp.x;
					g_pTarget->m_dptLeftG.y = m_dptLeftTemp.y;
					g_pTarget->m_dptMidG.x = m_dptMidTemp.x;
					g_pTarget->m_dptMidG.y = m_dptMidTemp.y;
					g_pTarget->m_dptRightG.x = m_dptRightTemp.x;
					g_pTarget->m_dptRightG.y = m_dptRightTemp.y;
					g_pTarget->m_dptEndG.x = m_dptEndTemp.x;
					g_pTarget->m_dptEndG.y = m_dptEndTemp.y;
				}
				else if (g_nSCurveColor == SELECT_COLOR_BLUE)
				{
					g_pTarget->m_dptStartB.x = m_dptStartTemp.x;
					g_pTarget->m_dptStartB.y = m_dptStartTemp.y;
					g_pTarget->m_dptLeftB.x = m_dptLeftTemp.x;
					g_pTarget->m_dptLeftB.y = m_dptLeftTemp.y;
					g_pTarget->m_dptMidB.x = m_dptMidTemp.x;
					g_pTarget->m_dptMidB.y = m_dptMidTemp.y;
					g_pTarget->m_dptRightB.x = m_dptRightTemp.x;
					g_pTarget->m_dptRightB.y = m_dptRightTemp.y;
					g_pTarget->m_dptEndB.x = m_dptEndTemp.x;
					g_pTarget->m_dptEndB.y = m_dptEndTemp.y;
				}

				g_pTarget->UpdateGammaIndex();
				DrawSCurve(g_nLoadLvType);
				g_pTarget->DrawSCurve(g_nLoadLvType);
				g_pTarget->DrawTargetLvCurve(g_nLoadLvType);
			}
		}
		else
		{
			m_bMouseDown = FALSE;
		}
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CSCurveDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, g_pTarget->m_dptMin, g_pTarget->m_dptMax, &point, m_rectSCurve, POINT_TO_VALUE);

	if (g_nLoadLvType == SELECT_TYPE_LV_CURVE)
	{
		if (m_rectSCurveFull.PtInRect(point)) // S-curve
		{
			//UpdateGammaIndex();
			DrawSCurve(g_nLoadLvType);
			g_pTarget->DrawSCurve(g_nLoadLvType);
			//DrawTargetLvCurve(g_nLoadLvType);
			if (m_bMouseDown) g_pTarget->AddQueue();

			m_bMouseDown = FALSE;
		}
	}

	CDialog::OnLButtonUp(nFlags, point);
}

void CSCurveDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectSCurve.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_RESET, "Reset Curve");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_LOAD, "Load S-Curve");
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_SAVE, "Save S-Curve");
		if (g_nSCurveType == SELECT_TYPE_CURVE_BEZIER)
		{
			SubMenu.AppendMenu(MF_SEPARATOR);
			SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_WHITE?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_WHITE, "WHITE");
			if (((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->GetCheck() && CT_REF_TYPE_MANUAL_GAMMA == g_pTarget->m_nTargetCTRefType)
			{
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_RED?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_RED, "RED");
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_GREEN?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_GREEN, "GREEN");
				SubMenu.AppendMenu(MF_STRING | (g_nSCurveColor == SELECT_COLOR_BLUE?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_BLUE, "BLUE");
				SubMenu.AppendMenu(MF_SEPARATOR);
				SubMenu.AppendMenu(MF_STRING | (g_bSCurveShowRGB?MFS_CHECKED:0),IDM_SCURVE_MENU_COLOR_RGB, "ViewRGB");
				SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_COLOR_RGB_TO_WHITE, "RGB->WHITE");
			}
		}
		else if (g_nSPointExtend > 0)
		{
			SubMenu.AppendMenu(MF_SEPARATOR);
			SubMenu.AppendMenu(MF_STRING | (g_pTarget->m_bExtendPointAdv?0:MFS_CHECKED) ,IDM_SCURVE_MENU_EXTEND_POINT, "Extend 2 Points");
			SubMenu.AppendMenu(MF_STRING | (g_pTarget->m_bExtendPointAdv?MFS_CHECKED:0) ,IDM_SCURVE_MENU_EXTEND_POINT_ADV, "Extend 4 Points");
		}

		RECT rect;
		GetWindowRect(&rect);
		int i = 0;
		char szFile[256];

		CFileDialog dlgload(TRUE, "cuv", "SCurve", OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, "Curve Files (*.cuv)|*.cuv|All Files (*.*)|*.*||", this);
		CFileDialog dlgsave(FALSE, "cuv", "SCurve", OFN_OVERWRITEPROMPT, "Curve Files (*.cuv)|*.cuv|All Files (*.*)|*.*||", this);

		switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case IDM_SCURVE_MENU_RESET:

			g_dptLeftR.x = g_dptLeftG.x = g_dptLeftB.x = g_dptLeft.x = g_pTarget->m_dptLeft.x = GAMMA_LEVEL_TOTAL/4-1;
			g_dptMidR.x = g_dptMidG.x = g_dptMidB.x = g_dptMid.x = g_pTarget->m_dptMid.x = GAMMA_LEVEL_TOTAL/2-1;
			g_dptRightR.x = g_dptRightG.x = g_dptRightB.x = g_dptRight.x = g_pTarget->m_dptRight.x = GAMMA_LEVEL_TOTAL*3/4-1;
			g_dptLeftR.y = g_dptLeftG.y = g_dptLeftB.y = g_dptLeft.y = g_pTarget->m_dptLeft.y = GAMMA_LEVEL_TOTAL/4-1;
			g_dptMidR.y = g_dptMidG.y = g_dptMidB.y = g_dptMid.y = g_pTarget->m_dptMid.y = GAMMA_LEVEL_TOTAL/2-1;
			g_dptRightR.y = g_dptRightG.y = g_dptRightB.y = g_dptRight.y = g_pTarget->m_dptRight.y = GAMMA_LEVEL_TOTAL*3/4-1;

			// Extend
			g_dptLeftExt.x = g_dptLeftExt.y = g_pTarget->m_dptLeftExt.x = g_pTarget->m_dptLeftExt.y = GAMMA_LEVEL_TOTAL/8-1;
			g_dptMidLeft.x = g_dptMidLeft.y = g_pTarget->m_dptMidLeft.x = g_pTarget->m_dptMidLeft.y = GAMMA_LEVEL_TOTAL*3/8-1;
			g_dptMidRight.x = g_dptMidRight.y = g_pTarget->m_dptMidRight.x = g_pTarget->m_dptMidRight.y = GAMMA_LEVEL_TOTAL*5/8-1;
			g_dptRightExt.x = g_dptRightExt.y = g_pTarget->m_dptRightExt.x = g_pTarget->m_dptRightExt.y = GAMMA_LEVEL_TOTAL*7/8-1;

			g_dptStartR.x = g_dptStartG.x = g_dptStartB.x = g_dptStart.x = 0; 
			g_dptStartR.y = g_dptStartG.y = g_dptStartB.y = g_dptStart.y = 0;
			g_dptEndR.x = g_dptEndG.x = g_dptEndB.x = g_dptEnd.x = 1023;
			g_dptEndR.y = g_dptEndG.y = g_dptEndB.y = g_dptEnd.y = 1023;

			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				g_pdGammaIdxSR[i] = g_pdGammaIdxSG[i] = g_pdGammaIdxSB[i] = g_pdGammaIdxS[i] = i;
			}
			g_bIsNeedUpdateGlobalPoints = TRUE;
			g_pTarget->AddQueue();
			break;
		case IDM_SCURVE_MENU_LOAD:
			if (g_bUseWorkDirDefault) dlgload.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

			if(dlgload.DoModal() == IDOK)
			{
				sprintf(szFile, "%s", (LPCTSTR)dlgload.GetPathName());
				LoadSCurve(szFile);
			}
			if (g_nSCurveColor != SELECT_COLOR_WHITE)
			{
				((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_SCURVE_ON_TIME))->SetCheck(1);				
			}
			if (g_bAutoTargetLv)
				((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(1);
			else
				((CButton*)g_pTarget->GetDlgItem(IDC_CHECK_TARGET_LV_AUTO))->SetCheck(0);

			Invalidate(FALSE);
			g_pTarget->Invalidate(FALSE);
			g_pTarget->SetRadioCurve(g_nSCurveType);
			g_pTarget->AddQueue();
			break;
		case IDM_SCURVE_MENU_SAVE:
			if (g_bUseWorkDirDefault) dlgsave.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

			if(dlgsave.DoModal() == IDOK)
			{
				sprintf(szFile, "%s", (LPCTSTR)dlgsave.GetPathName());
				SaveSCurve(szFile);
			}
			break;
		case IDM_SCURVE_MENU_COLOR_WHITE:
			g_nSCurveColor = SELECT_COLOR_WHITE;
			break;
		case IDM_SCURVE_MENU_COLOR_RED:
			g_nSCurveColor = SELECT_COLOR_RED;
			break;
		case IDM_SCURVE_MENU_COLOR_GREEN:
			g_nSCurveColor = SELECT_COLOR_GREEN;
			break;
		case IDM_SCURVE_MENU_COLOR_BLUE:
			g_nSCurveColor = SELECT_COLOR_BLUE;
			break;
		case IDM_SCURVE_MENU_COLOR_RGB:
			g_bSCurveShowRGB = !g_bSCurveShowRGB;
			if (g_bSCurveShowRGB && g_nSCurveColor == SELECT_COLOR_WHITE) g_nSCurveColor = SELECT_COLOR_RED;
			break;
		case IDM_SCURVE_MENU_COLOR_RGB_TO_WHITE:
			g_dptLeftR.x = g_dptLeftG.x = g_dptLeftB.x = g_dptLeft.x = g_pTarget->m_dptLeft.x;
			g_dptMidR.x = g_dptMidG.x = g_dptMidB.x = g_dptMid.x = g_pTarget->m_dptMid.x;
			g_dptRightR.x = g_dptRightG.x = g_dptRightB.x = g_dptRight.x = g_pTarget->m_dptRight.x;
			g_dptLeftR.y = g_dptLeftG.y = g_dptLeftB.y = g_dptLeft.y = g_pTarget->m_dptLeft.y;
			g_dptMidR.y = g_dptMidG.y = g_dptMidB.y = g_dptMid.y = g_pTarget->m_dptMid.y;
			g_dptRightR.y = g_dptRightG.y = g_dptRightB.y = g_dptRight.y = g_pTarget->m_dptRight.y;

			g_dptStartR.x = g_dptStartG.x = g_dptStartB.x = g_dptStart.x = g_pTarget->m_dptStart.x;
			g_dptStartR.y = g_dptStartG.y = g_dptStartB.y = g_dptStart.y = g_pTarget->m_dptStart.y;
			g_dptEndR.x = g_dptEndG.x = g_dptEndB.x = g_dptEnd.x = g_pTarget->m_dptEnd.x;
			g_dptEndR.y = g_dptEndG.y = g_dptEndB.y = g_dptEnd.y = g_pTarget->m_dptEnd.y;
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				g_pdGammaIdxSR[i] = g_pdGammaIdxSG[i] = g_pdGammaIdxSB[i] = g_pdGammaIdxS[i];
			}
			g_bIsNeedUpdateGlobalPoints = TRUE;
			break;
		case IDM_SCURVE_MENU_EXTEND_POINT:
			g_nSPointExtend = 1;
			g_pTarget->m_bExtendPointAdv = FALSE;
			break;
		case IDM_SCURVE_MENU_EXTEND_POINT_ADV:
			g_nSPointExtend = 2;
			g_pTarget->m_bExtendPointAdv = TRUE;
			break;
		default:
			;
		}
		g_pTarget->DrawSCurve(g_nLoadLvType);
		g_pTarget->DrawTargetLvCurve(g_nLoadLvType);
		DrawSCurve(g_nLoadLvType);
	}
	
	CDialog::OnRButtonDown(nFlags, point);
}

void CSCurveDlg::OnRadioSelectCurveType() 
{
	if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE1))->GetCheck())
	{
		g_dptLeft.y = g_pdGammaIdxS[ROUND(g_dptLeft.x)];
		g_dptMid.y = g_pdGammaIdxS[ROUND(g_dptMid.x)];
		g_dptRight.y = g_pdGammaIdxS[ROUND(g_dptRight.x)];
		g_nSCurveType = SELECT_TYPE_CURVE_SPLINE1;
		g_nSCurveColor = SELECT_COLOR_WHITE;
		g_bIsNeedUpdateGlobalPoints = TRUE;
	}
	else if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_SPLINE2))->GetCheck())
	{
		g_dptLeft.y = g_pdGammaIdxS[ROUND(g_dptLeft.x)];
		g_dptMid.y = g_pdGammaIdxS[ROUND(g_dptMid.x)];
		g_dptRight.y = g_pdGammaIdxS[ROUND(g_dptRight.x)];
		g_nSCurveType = SELECT_TYPE_CURVE_SPLINE2;
		g_nSCurveColor = SELECT_COLOR_WHITE;
		g_bIsNeedUpdateGlobalPoints = TRUE;
	}
	else if (((CButton*)GetDlgItem(IDC_RADIO_S_TYPE_BEZIER))->GetCheck())
	{
		if (g_nSPointType == SELECT_TYPE_S_MID)
			g_nSPointType = SELECT_TYPE_S_LEFT;
		g_nSCurveType = SELECT_TYPE_CURVE_BEZIER;
	}
	g_pTarget->SetRadioCurve(g_nSCurveType);
	g_pTarget->DrawSCurve(g_nLoadLvType);
	DrawSCurve(g_nLoadLvType);
}

void CSCurveDlg::OnRenewGamma() 
{
	if (g_bThreadRunning) return;
	//else if (!Connect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	// Enable Gamma Table effect
	// Enable dithering effect
	// Enable TNR effect

	HANDLE hReNewGamma;
	g_bThreadRunning = TRUE;
	hReNewGamma = (HANDLE)_beginthreadex(0 , 0 , CSCurveDlg::ReNewFunc , (LPVOID)this , 0 , 0);
	if (hReNewGamma != NULL)
	{
		CloseHandle(hReNewGamma);
	}
}

unsigned _stdcall CSCurveDlg::ReNewFunc(LPVOID arg)
{
	int i;
	CSCurveDlg* apThis = (CSCurveDlg*)arg;

	apThis->m_pProgress->SetPos(0);
	apThis->m_pStaticPercent->SetWindowText("0");

	if (CT_REF_TYPE_MANUAL_GAMMA == g_pTarget->m_nTargetCTRefType)
	{
		COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];

		if (g_nSCurveColor == SELECT_COLOR_WHITE)
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++) prgbGamma[i].dR = prgbGamma[i].dB = prgbGamma[i].dG = g_pdGammaIdxS[i];
		else 
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				prgbGamma[i].dR = g_pdGammaIdxSR[i];
				prgbGamma[i].dG = g_pdGammaIdxSG[i];
				prgbGamma[i].dB = g_pdGammaIdxSB[i];
			}
		}


		WriteGamma_1024(prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, apThis->m_pProgress, apThis->m_pStaticPercent);
	}
	else if (((CButton*)apThis->GetDlgItem(IDC_RADIO_S_CT_TARGET_XY))->GetCheck())
	{
		if (g_cmMeasureList.GetCount() == 0)
		{
			AfxMessageBox("No Panel Measured Data!!");
			g_bThreadRunning = FALSE;
			return 1;
		} 
		else
		{
			g_pcmMeasure = (CHROMATICITY*)g_cmMeasureList.GetAt(g_cmMeasureList.FindIndex(0));
			g_prgbMeasure = (COLORRGB*)g_rgbMeasureList.GetAt(g_rgbMeasureList.FindIndex(0));
			g_prgbMax = (COLORRGB*)g_rgbMaxList.GetAt(g_rgbMaxList.FindIndex(0));
			g_prgbMin = (COLORRGB*)g_rgbMinList.GetAt(g_rgbMinList.FindIndex(0));

			ResetData((LPVOID*)&g_prgbGamma, DATA_TYPE_RGB, GAMMA_LEVEL_TOTAL, -100);
			g_prgbGammaOrg = g_prgbGamma;

			CorrectGamma(g_prgbCorrect, g_pdLvCorrect);
			SetTargetChroma(g_pcmTarget, g_prgbTarget);
			GammaColorTempCorrection(g_pcmEstimate, g_prgbEstimate);
			CorrectByTargetRGB(g_prgbGamma, g_prgbEstimate, g_prgbGammaOrg, g_prgbMeasure, GAMMA_LEVEL_TOTAL, g_nPatternLevel);

			WriteGamma_1024(g_prgbGamma, 0, GAMMA_LEVEL_TOTAL - 1, NULL, apThis->m_pProgress, apThis->m_pStaticPercent);

		}
	}

	g_bThreadRunning = FALSE;
	return 0;
}

void CSCurveDlg::OnSaveGamma() 
{
	int i;
	COLORRGB prgbGamma[GAMMA_LEVEL_TOTAL];

	CFileDialog dlg(FALSE, "xml", "Gamma", OFN_OVERWRITEPROMPT, "Gamma Files (*.xml)|*.xml|All Files (*.*)|*.*||", this);
	if (g_bUseWorkDirDefault) dlg.m_ofn.lpstrInitialDir = g_szWorkDir; // Add by Ren

	if(dlg.DoModal() == IDOK)
	{
		if (CT_REF_TYPE_MANUAL_GAMMA == g_pTarget->m_nTargetCTRefType)
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				if (g_nSCurveColor == SELECT_COLOR_WHITE)
					prgbGamma[i].dR = prgbGamma[i].dG = prgbGamma[i].dB = g_pdGammaIdxS[i];
				else
				{
					prgbGamma[i].dR = g_pdGammaIdxSR[i];
					prgbGamma[i].dG = g_pdGammaIdxSG[i];
					prgbGamma[i].dB = g_pdGammaIdxSB[i];
				}
			}
		}
		else if (((CButton*)GetDlgItem(IDC_RADIO_S_CT_TARGET_XY))->GetCheck())
		{
			for (i = 0; i < GAMMA_LEVEL_TOTAL; i++)
			{
				prgbGamma[i].dR = g_prgbGamma[i].dR;
				prgbGamma[i].dG = g_prgbGamma[i].dG;
				prgbGamma[i].dB = g_prgbGamma[i].dB;
			}
		}
		char szFile[256], szFileDrv[256], szFileXml[256];
		CString szName = dlg.GetPathName();

		sprintf_s(szFile, "%s.txt", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileDrv, "%s.bin", (LPCTSTR)szName.Left(szName.Find(".xml")));
		sprintf_s(szFileXml, "%s.xml", (LPCTSTR)szName.Left(szName.Find(".xml")));
		SaveGammaTable(szFile, szFileDrv, szFileXml, prgbGamma);
	}
	
}

void CSCurveDlg::OnUndo() 
{
	g_pTarget->Undo();
}

void CSCurveDlg::OnRedo() 
{
	g_pTarget->Redo();
}