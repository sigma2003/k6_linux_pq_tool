/*
*SPDX-FileContributor:  CUserCurveDlg implementation
*/
// UserCurveDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "UserCurveDlg.h"

#pragma comment(lib,"msimg32.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CUserCurveDlg *g_pUserCurve;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CUserCurveDlg dialog

CUserCurveDlg::CUserCurveDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUserCurveDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CUserCurveDlg)
	//}}AFX_DATA_INIT

	g_pUserCurve = (CUserCurveDlg *)this;

	m_nTabSel = SUB_DLG_DC_NEW_SCENE_DET;


	m_dPixelNumNormalizeAvg = 0;
	memset(m_dHistogramDetail, 0, sizeof(m_dHistogramDetail));
	m_dDetailNumAvg = 0;

	m_dAvgY = 0;

	m_bDrawLumaHist = TRUE;
	m_bDrawLumaSlopeCurve = TRUE;
	m_bDrawChromaGainCurve = TRUE;

	m_bGetHistContinueMode = FALSE;
	m_bGetHistRunning = FALSE;


	m_bDrawRef = TRUE;
	m_bDrawFinalBin = TRUE;
	m_bDrawFinalBinNoUser = TRUE;
	
	
	int i;
	for (i = 0; i < 16; i++)
	{
		m_nBinIndex[i] = (i+1)*16-1;
		m_dOutput[i] = (i+1)*16-1;
		if (i>0) m_nFinalBinNoUser[i] = m_nFinalBin[i] = m_dOutput[i-1]*4;
		else m_nFinalBinNoUser[i] = m_nFinalBin[i] = 0;
		m_ulPixelNum[i] = 0;
	}

	
	m_bMouseDown = FALSE;


	// New DC
	m_bCanDropNewDC = FALSE;
	m_nNewDCDropSel = -1;

	m_nDCMode = DC_MODE_SCENE_DET;
	m_ulPixelNumTotal = 0;

	// Scene Detect DC
	m_nCurSceneSel = 0;
	m_bShowRealFinalCurve = FALSE;
	InitSceneDCValue();
	InitialMapSrcIndex(m_dcSWSceneDet.SrcIndex);
	m_nUserCurveSrcSel = MAP_SRC_DTV_SD;
	m_nUserCurveSrcIdxSel = m_dcSWSceneDet.SrcIndex[m_nUserCurveSrcSel];
}

void CUserCurveDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CUserCurveDlg)
	DDX_Control(pDX, IDC_TAB, m_ctrlTab);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CUserCurveDlg, CDialog)
	//{{AFX_MSG_MAP(CUserCurveDlg)
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(IDC_BTN_GET_HISTOGRAM, OnGetHistogram)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_SET_WINDOW, OnSetWindow)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BTN_VIRTUAL_PANEL, OnVirtualPanel)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB, OnSelchangeTab)
	ON_BN_CLICKED(IDC_BTN_USER_CURVE_SET_INDEX, OnBtnUserCurveSetIndex)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CUserCurveDlg message handlers

BOOL CUserCurveDlg::OnInitDialog() 
{
	CComboBox *pComboSrc = (CComboBox *)GetDlgItem(IDC_COMBO_USER_CURVE_SRC);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_USER_CURVE_SRC_INDEX);

	CDialog::OnInitDialog();

	m_dlgVirtualPanel.Create(IDD_DIALOG_VIRTUAL_PANEL, this);	
	m_dlgVirtualPanel.AttachCallbackWnd(VP_USER_CURVE, GetDataCall, this);

	CreatTab(m_nDCMode, TRUE);

	InitialComboMapSrcIndex(pComboSrcIndex, m_dcSWSceneDet.SrcIndex, FALSE);
	pComboSrcIndex->SetCurSel(m_nUserCurveSrcIdxSel);
	InitialComboMapSrc(pComboSrc, m_dcSWSceneDet.SrcIndex, TRUE);
	pComboSrc->SetCurSel(m_nUserCurveSrcSel);
	SetDlgItemInt(IDC_EDIT_USER_CURVE_SRC_INDEX, m_dcSWSceneDet.SrcIndex[m_nUserCurveSrcSel]);

	GetDlgItem(IDC_USER_CURVE)->GetWindowRect(&m_rectUserCurve);
	this->ScreenToClient(&m_rectUserCurve);

	m_MemDCBG.AttachWnd(GetDlgItem(IDC_USER_CURVE));
	DrawMemDCU();

	ChangeTabSel(m_nTabSel);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CUserCurveDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	DrawUserCurve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

BOOL CUserCurveDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN)
	{
		if (pMsg->wParam==VK_ESCAPE) return TRUE;
		else if (pMsg->wParam==VK_CONTROL)  //Ctrl
		{
			g_bCtrlDown = TRUE;
		}
		else if (pMsg->wParam == 65)  //A
		{
			if (g_bCtrlDown)    
			{
				DrawUserCurve();    //Ctrl+A
			}
		}
	}
	else if (pMsg->message==WM_KEYUP)
	{
		if (pMsg->wParam==VK_CONTROL)
		{
			g_bCtrlDown = FALSE;
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}


void CUserCurveDlg::CreatTab(int nMode, BOOL bIsFirstInit/*=FALSE*/)
{
	CRect rect;

	if (nMode == m_nDCMode && !bIsFirstInit) return;

	m_ctrlTab.DeleteAllItems();

	m_ctrlTab.InsertItem(SUB_DLG_DC_NEW_SCENE_DET, "Dynamic Contrast");
	m_dlgDynamicContrastSceneDetect.Create(IDD_DIALOG_DYNAMIC_CONTRAST_SCENE_DETECT, this);

	GetDlgItem(IDC_TAB)->GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTab.AdjustRect(FALSE, &rect);

	m_dlgDynamicContrastSceneDetect.MoveWindow(&rect, TRUE);	
}

BOOL CUserCurveDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	CComboBox *pComboSrcIndex = (CComboBox *)GetDlgItem(IDC_COMBO_USER_CURVE_SRC_INDEX);

	switch (wNotify)
	{
		case CBN_SELCHANGE:
			if (nCtrlID == IDC_COMBO_USER_CURVE_SRC_INDEX)
			{
				int nSel = pComboSrcIndex->GetCurSel();
				if (m_nUserCurveSrcIdxSel == nSel) break;
				m_nUserCurveSrcIdxSel = nSel;

				m_dlgDynamicContrastSceneDetect.UpdateUIValue();
				m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[nSel].RefreshUI();
				m_dlgDynamicContrastSceneDetect.m_dlgSub1.UpdateUI();
				m_dlgDynamicContrastSceneDetect.m_dlgSub2.UpdateUI();
				if (g_CFrmConnect->m_bTvConnect && m_dlgDynamicContrastSceneDetect.m_bSync && DC_MODE_SCENE_DET == m_nDCMode) m_dlgDynamicContrastSceneDetect.SetValue();

				DrawUserCurve();
			}
			else if (nCtrlID == IDC_COMBO_USER_CURVE_SRC)
			{
				m_nUserCurveSrcSel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
				SetDlgItemInt(IDC_EDIT_USER_CURVE_SRC_INDEX, m_dcSWSceneDet.SrcIndex[m_nUserCurveSrcSel]);
			}
			else if(IDC_COMBO_SCENE_EN == nCtrlID)
			{
				m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_general_cfg.dcc_en =((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			}
			break;
		case CBN_DROPDOWN:
			if (nCtrlID == IDC_COMBO_USER_CURVE_SRC_INDEX)
			{
				InitialComboMapSrcIndex(pComboSrcIndex, m_dcSWSceneDet.SrcIndex, TRUE);
				pComboSrcIndex->SetCurSel(m_nUserCurveSrcIdxSel);
				AutoSetComboWidth(pComboSrcIndex, this);
			}
			break;
		case CBN_CLOSEUP:
			if (nCtrlID == IDC_COMBO_USER_CURVE_SRC_INDEX)
			{
				int nIndex = pComboSrcIndex->GetCurSel();
				InitialComboMapSrcIndex(pComboSrcIndex, m_dcSWSceneDet.SrcIndex, FALSE);
				pComboSrcIndex->SetCurSel(nIndex);
			}
			break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CUserCurveDlg::DrawMemDCU()
{
	int i, nTemp;
	char szText[32];
	CPoint ptStart, ptEnd;
	CRect rect, rectText;

	m_MemDCBG.SetCoord(-16, -32, 272, 272);
	m_MemDCBG.SetBkMode(TRANSPARENT);
	m_MemDCBG.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));
	m_MemDCBG.SelectObject(GetStockObject(DEFAULT_GUI_FONT));	

	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen* ppenOld = m_MemDCBG.SelectObject(&penGrayVirtual);
	for (i = -1; i < 256; i+=16)
	{
		nTemp = i<0?0:i;
		sprintf_s(szText, "%d", nTemp);

		ptStart = m_MemDCBG.ValueToPoint(nTemp, 255);
		ptEnd = m_MemDCBG.ValueToPoint(nTemp, 0);
		m_MemDCBG.DrawLine(ptStart, ptEnd);
		rectText.SetRect(ptEnd.x-20, ptEnd.y, ptEnd.x+20, ptEnd.y+20);
		m_MemDCBG.DrawText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE);

		ptStart = m_MemDCBG.ValueToPoint(255, nTemp);
		ptEnd = m_MemDCBG.ValueToPoint(0, nTemp);
		m_MemDCBG.DrawLine(ptStart, ptEnd);
		rectText.SetRect(ptEnd.x-25, ptEnd.y-20, ptEnd.x-2, ptEnd.y+20);
		m_MemDCBG.DrawText(szText,rectText,DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
	}
	m_MemDCBG.SelectObject(ppenOld);
}

void CUserCurveDlg::DrawUserCurve()
{
	int i;
	CPoint ptStart, ptEnd, ptTopLeft, ptBottomRight;

	CRect rect, rectText;
	CMemDCEx MemDC(GetDlgItem(IDC_USER_CURVE));
	MemDC.SetCoord(-16, -32, 272, 272);
	rect = MemDC.m_rect;
	MemDC.SetBkMode(TRANSPARENT);
	MemDC.SelectObject(GetStockObject(DEFAULT_GUI_FONT));
	char szText[256];

	// Draw entire region of S-curve
	MemDC.BitBlt(MemDC.m_rect.left+1, MemDC.m_rect.top+1, MemDC.m_rect.Width()-2, MemDC.m_rect.Height()-2,
			&m_MemDCBG, MemDC.m_rect.left+1, MemDC.m_rect.top+1, SRCCOPY);
	
	if (m_bDrawLumaHist)
	{
		// Draw Luma&Ditail Histogram
		if(m_dPixelNumNormalizeAvg > 0)
		{
			CBrush brushGray(RGB(128, 128, 128));
			CBrush brushLightMagenta(RGB(192, 128, 192));
			int nHistMode = HISTMODE_LUMA;
			
			for (i = 0 ; i < 16 ; i++)
			{
				switch(nHistMode)
				{
				case HISTMODE_LUMA:
					ptTopLeft = MemDC.ValueToPoint((i > 0)?(m_nBinIndex[i-1]+1):1, m_dHistogram[i]);
					ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
					MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushGray);
					break;
				case HISTMODE_Detail:
					ptTopLeft = MemDC.ValueToPoint(i?(m_nBinIndex[i-1]+1):0, m_dHistogramDetail[i]);
					ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
					MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushLightMagenta);
					break;
				case HISTMODE_LUMA_Detail:
					ptTopLeft = MemDC.ValueToPoint(i?(((double)m_nBinIndex[i-1]+m_nBinIndex[i])/2):(m_nBinIndex[i]/2), m_dHistogramDetail[i]);
					ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
					MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushLightMagenta);
					ptTopLeft = MemDC.ValueToPoint((i > 0)?(m_nBinIndex[i-1]+1):1, m_dHistogram[i]);
					ptBottomRight = MemDC.ValueToPoint(i?(((double)m_nBinIndex[i-1]+m_nBinIndex[i])/2):(m_nBinIndex[i]/2), 0);
					MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushGray);
					break;
				}
				
				if (nHistMode != HISTMODE_Detail)
				{
					// Draw Text
					ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
					rectText.SetRect(ptTopLeft.x-5, ptTopLeft.y+20, ptBottomRight.x+5, ptTopLeft.y);
					if (m_ulPixelNum[i] > 1000)
						sprintf_s(szText, "%dk", m_ulPixelNum[i]/1000);
					else
						sprintf_s(szText, "%d", m_ulPixelNum[i]);
					MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(64, 64, 64));
					rectText.top-=40;
					sprintf_s(szText, "%.1lf%%", m_dHistogramPer[i]);
					MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);
				}
			}
			if (m_dPixelNumNormalizeAvg > 0)
			{	
				if (HISTMODE_Detail != nHistMode)
				{
					MemDC.DrawValueColorLine(0, m_dPixelNumNormalizeAvg, 255, m_dPixelNumNormalizeAvg, PS_DASH, 1, CONST_COLOR_W);
					
					rectText.SetRect(MemDC.ValueToPoint(0, 272), MemDC.ValueToPoint(256, 256));
					sprintf_s(szText, "Pixel Avg = %.2f", m_dPixelNumAvg);
					MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(128, 128, 128));
				}
				else if (HISTMODE_LUMA != nHistMode)
				{
					MemDC.DrawValueColorLine(0, m_dDetailNumNormalizeAvg, 255, m_dDetailNumNormalizeAvg, PS_DASH, 1, RGB(255, 192, 255));
					
					rectText.SetRect(MemDC.ValueToPoint(64, 272), MemDC.ValueToPoint(256, 256));
					sprintf_s(szText, "Detail Avg = %.3f", m_dDetailNumAvg);
					MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 192, 255));
				}	
			}
		}

		{
			dcc_cfg *pdcSceneDet = &(m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel]);
			int nDrawNumType =  m_nNewDCDropSel/16;
			int nDrawNumIndex =  m_nNewDCDropSel%16;

			// Draw AvgY
			if (m_dAvgY != 0)
			{
				MemDC.DrawValueColorLine(m_dAvgY, 0, m_dAvgY, 255, PS_DASH, 1, RGB(160, 224, 160));
				
				rectText.SetRect(MemDC.ValueToPoint(192, 272), MemDC.ValueToPoint(272, 256));
				
				sprintf_s(szText, "Y Avg = %.3f", m_dAvgY);
				MemDC.DrawColorText(szText,rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(160, 224, 160));
			}

			// Draw New DC Slope 1 reference
			ptStart = MemDC.ValueToPoint(0, 128);
			ptEnd = MemDC.ValueToPoint(255, 128);
			MemDC.DrawColorLine(ptStart, ptEnd, PS_DOT, 1, RGB(192, 192, 96));
			rectText.SetRect(ptEnd.x+2, ptEnd.y-10, ptEnd.x+60, ptEnd.y+10);
			MemDC.DrawColorText("1.0",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(192, 192, 96));
			
			// Draw Dynamic Contrast Chroma Gain Curve (chroma compensation)
			if (m_bDrawChromaGainCurve)
			{

				for (i = 0; i < 16; i++)
				{				
					ptEnd = MemDC.ValueToPoint(i?((i<<4)-1):0, pdcSceneDet->dcc_slope[m_nCurSceneSel][1][i]);
					if (i) MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 1, RGB(255, 128, 64));
					ptStart = ptEnd;
					ptEnd = MemDC.ValueToPoint(((i+1)<<4)-1, pdcSceneDet->dcc_slope[m_nCurSceneSel][1][i]);
					MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 1, RGB(255, 128, 64));
					
					if (m_bCanDropNewDC && 2 == nDrawNumType && i == nDrawNumIndex && m_nNewDCDropSel > -1)
					{
						rectText.SetRect(ptStart.x, ptStart.y-20, ptEnd.x, ptEnd.y);
						MemDC.DrawColorText(_itoa(pdcSceneDet->dcc_slope[m_nCurSceneSel][1][i], szText, 10),rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(255, 128, 64));
					}
					ptStart = ptEnd;
				}
				rectText.SetRect(ptEnd.x+2, ptEnd.y-20, rect.right, ptEnd.y+20);
				MemDC.DrawColorText("CL",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 128, 64));			
			}

			// Draw Dynamic Contrast Max/Min Slope
			if (m_bDrawLumaSlopeCurve)
			{
				// Draw Curent Scene DC Slope
				int nCheckSum = 0;
				for (i = 0; i < 16; i++)
				{
					ptEnd = MemDC.ValueToPoint(i?((i<<4)-1):0, pdcSceneDet->dcc_slope[m_nCurSceneSel][0][i]);
					if (i) MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 1, RGB(128, 128, 255));
					ptStart = ptEnd;
					ptEnd = MemDC.ValueToPoint(((i+1)<<4)-1, pdcSceneDet->dcc_slope[m_nCurSceneSel][0][i]);
					MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 1, RGB(128, 128, 255));
					
					if (m_bCanDropNewDC && 0 == nDrawNumType && i == nDrawNumIndex && m_nNewDCDropSel > -1)
					{
						rectText.SetRect(ptStart.x, ptStart.y-20, ptEnd.x, ptEnd.y);
						MemDC.DrawColorText(_itoa(pdcSceneDet->dcc_slope[m_nCurSceneSel][0][i], szText, 10),rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(128, 128, 255));
					}
					ptStart = ptEnd;
					
					nCheckSum+=pdcSceneDet->dcc_slope[m_nCurSceneSel][0][i];
				}
				
				// Draw SceneIndex and CheckSum
				ptStart = MemDC.ValueToPoint(0, 223);
				ptEnd = MemDC.ValueToPoint(255, 207);
				rectText.SetRect(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
				sprintf_s(szText, "Current Scene No. %d", m_nCurSceneSel+1);
				MemDC->DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(160, 255, 160));
				ptStart = MemDC.ValueToPoint(65, 255);
				ptEnd = MemDC.ValueToPoint(145, 270);
				rectText.SetRect(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
				sprintf_s(szText, "Slope Check Sum (2048) %d", nCheckSum);
				MemDC->DrawColorText(szText, rectText, DT_LEFT | DT_VCENTER | DT_SINGLELINE, (nCheckSum == 2048)?CONST_COLOR_G:CONST_COLOR_R);
				

			} // end of if (m_bDrawLumaSlopeCurve)
		
		}
		

		// Draw Bin%d Text
		int nTemp;
		rectText.SetRect(MemDC.ValueToPoint(-16, -16), MemDC.ValueToPoint(0, -32));
		MemDC.DrawColorText("Bin",rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, GetSysColor(COLOR_ACTIVEBORDER));
		for (i = 1; i < 17; i++)
		{
			nTemp = (i<<4);
			rectText.SetRect(MemDC.ValueToPoint(nTemp-16, -16), MemDC.ValueToPoint(nTemp, -32));
			MemDC.DrawColorText(_itoa(i-1, szText, 10),rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, GetSysColor(COLOR_ACTIVEBORDER));
		}
	} 
	else if (m_dChromaPixelNumAvg > 0) // Draw Chroma Histogram
	{
		for (i = 1 ; i < 15 ; i++)
		{
			CBrush brushSat(RGB(96+(i-1)*159/13, (14-i)*96/13, (14-i)*96/13));			
			ptTopLeft = MemDC.ValueToPoint(m_nBinIndex[i-1]+1, m_dChromaHistogram[i-1]);
			ptBottomRight = MemDC.ValueToPoint(m_nBinIndex[i]-0.5, 0);
			MemDC.FillRect(CRect(ptTopLeft, ptBottomRight), &brushSat);
			
			// Draw Text
			rectText.SetRect(ptTopLeft.x-5, ptTopLeft.y+20, ptBottomRight.x+5, ptTopLeft.y);
			if (m_ulChromaPixelNum[i-1] > 1000)
				sprintf_s(szText, "%dk", m_ulChromaPixelNum[i-1]/1000);
			else
				sprintf_s(szText, "%d", m_ulChromaPixelNum[i-1]);
			MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(64, 64, 64));
			rectText.SetRect(ptTopLeft.x-10, ptTopLeft.y-20, ptBottomRight.x+10, ptTopLeft.y);
			sprintf_s(szText, "%.1f%%", m_dChromaHistPer[i-1]);
			MemDC.DrawColorText(szText,rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, RGB(192, 192, 192));
		}
		
		// Draw Bin%d Text
		int nTemp;
		rectText.SetRect(MemDC.ValueToPoint(-16, -16), MemDC.ValueToPoint(0, -32));
		MemDC.DrawColorText("Bin",rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, GetSysColor(COLOR_ACTIVEBORDER));
		for (i = 2; i < 16; i++)
		{
			nTemp = (i<<4);
			rectText.SetRect(MemDC.ValueToPoint(nTemp-16, -16), MemDC.ValueToPoint(nTemp, -32));
			MemDC.DrawColorText(_itoa(i-2, szText, 10),rectText,DT_CENTER | DT_VCENTER | DT_SINGLELINE, GetSysColor(COLOR_ACTIVEBORDER));
		}
	}

	if (m_bDrawLumaHist)
	{
		TCHAR szIconSel[2][4] = {"", "a"};
		// Draw Reference (for User Curve/DC Slope 1)
		if (m_bDrawRef) MemDC.DrawValueColorLine(0, 0, 255, 255, PS_SOLID, 2, RGB(0, 0, 192));
		ptTopLeft = MemDC.ValueToPoint(2, 253);
		ptBottomRight = MemDC.ValueToPoint(13, 241);
		rect.SetRect(ptTopLeft, ptBottomRight);
		MemDC.RectangleColor(rect, PS_SOLID, 2, RGB(0, 0, 192), 0xffffffff);
		if (rect.PtInRect(ptMouseClick)) {m_bDrawRef = !m_bDrawRef; ptMouseClick = 0;}
		rectText.SetRect(ptTopLeft.x-4, ptTopLeft.y-4, ptBottomRight.x, ptBottomRight.y);
		MemDC.DrawColorText(szIconSel[m_bDrawRef],rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(0, 0, 255), &g_ftWebdings);
		rectText.SetRect(ptBottomRight.x+6, ptTopLeft.y, ptBottomRight.x+200, ptBottomRight.y);
		MemDC.DrawColorText("Reference Line",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);

//#ifndef CUSTOMER
		// Draw Dynamic Contrast Curve
		if (DC_MODE_SCENE_DET == m_nDCMode)
		{
			if (m_bDrawFinalBinNoUser)
			{	
				if (DC_MODE_SCENE_DET == m_nDCMode)
				{
					dcc_cfg *pdcSceneDet = &(m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel]);
					double dStart = 0;
					ptStart = MemDC.ValueToPoint(0, 0);
					for (i = 0 ; i < 16 ; i++)
					{
						dStart = dStart+((double)(pdcSceneDet->dcc_slope[m_nCurSceneSel][0][i]*(i == 0?m_nBinIndex[i]:(m_nBinIndex[i]-m_nBinIndex[i-1])))/128);
						ptEnd = MemDC.ValueToPoint(m_nBinIndex[i], dStart);
						MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 2, RGB(255, 0, 255));
						ptStart = ptEnd;
					}
				}

			}
			
			ptTopLeft = MemDC.ValueToPoint(65, 237);
			ptBottomRight = MemDC.ValueToPoint(77, 225);
			rect.SetRect(ptTopLeft, ptBottomRight);
			MemDC.RectangleColor(rect, PS_SOLID, 2, RGB(255, 0, 255), 0xffffffff);
			if (rect.PtInRect(ptMouseClick)) {m_bDrawFinalBinNoUser = !m_bDrawFinalBinNoUser; ptMouseClick = 0;}
			rectText.SetRect(ptTopLeft.x-4, ptTopLeft.y-4, ptBottomRight.x, ptBottomRight.y);
			MemDC.DrawColorText(szIconSel[m_bDrawFinalBinNoUser],rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 0, 255), &g_ftWebdings);
			rectText.SetRect(ptBottomRight.x+6, ptTopLeft.y, ptBottomRight.x+200, ptBottomRight.y);
			MemDC.DrawColorText("Dynamic Contrast Curve",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);
		}
//#endif
		// Draw Final Curve
		if (m_bShowRealFinalCurve)
		{
			if (m_bDrawFinalBin)
			{
				ptStart = MemDC.ValueToPoint(0, (double)m_nFinalBin[0]/4);
				for (i = 1 ; i < 16 ; i++)
				{
					ptEnd = MemDC.ValueToPoint(m_nBinIndex[i-1], (double)m_nFinalBin[i]/4);
					MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 2, RGB(255, 255, 255));
					ptStart = ptEnd;
				}
				ptEnd = MemDC.ValueToPoint(m_nBinIndex[15], 255);
				MemDC.DrawColorLine(ptStart, ptEnd, PS_SOLID, 2, RGB(255, 255, 255));
			}
			
			ptTopLeft = MemDC.ValueToPoint(65, 253);
			ptBottomRight = MemDC.ValueToPoint(77, 241);
			rect.SetRect(ptTopLeft, ptBottomRight);
			MemDC.RectangleColor(rect, PS_SOLID, 2, RGB(255, 255, 255), 0xffffffff);
			if (rect.PtInRect(ptMouseClick)) {m_bDrawFinalBin = !m_bDrawFinalBin; ptMouseClick = 0;}
			rectText.SetRect(ptTopLeft.x-4, ptTopLeft.y-4, ptBottomRight.x, ptBottomRight.y);
			MemDC.DrawColorText(szIconSel[m_bDrawFinalBin],rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, RGB(255, 255, 255), &g_ftWebdings);
			rectText.SetRect(ptBottomRight.x+6, ptTopLeft.y, ptBottomRight.x+200, ptBottomRight.y);
			MemDC.DrawColorText("Final Contrast Curve",rectText,DT_LEFT | DT_VCENTER | DT_SINGLELINE, CONST_COLOR_W);
		}

		
	}

}



BOOL CUserCurveDlg::CheckPointSceneDC(CPoint point)
{	
	
	dcc_cfg *pdcBase = &(m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel]);

	DPOINT dpointSlope = m_MemDCBG.PointToValue(point);
	DPOINT dpointChroma = m_MemDCBG.PointToValue(point);
	
	if (dpointSlope.x < 255 && dpointSlope.x > 0)
	{
		int nIndexNewDCx = ((int)dpointSlope.x+1)/16;
		
		

		double dDiffSlope = abs(pdcBase->dcc_slope[m_nCurSceneSel][0][nIndexNewDCx]-dpointSlope.y);
		double dDiffChroma = abs(pdcBase->dcc_slope[m_nCurSceneSel][1][nIndexNewDCx]-dpointChroma.y);
		
		double dDiff = min(dDiffSlope, dDiffChroma);
		if (dDiff >= 2.5) return FALSE;
		else if (IsSHIFTpressed() && dDiffSlope < 2.5) m_nNewDCDropSel = nIndexNewDCx;
		else if (IsALTpressed() && dDiffChroma < 2.5) m_nNewDCDropSel = nIndexNewDCx+32;
		else if (dDiff < 2.5) m_nNewDCDropSel = dDiff == dDiffSlope?nIndexNewDCx:(nIndexNewDCx+32);
		return TRUE;
	}
	return FALSE;
}

void CUserCurveDlg::MoveSceneDC(CPoint point)
{	
	dcc_cfg *pdcBase = &(m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel]);
	DPOINT dpointSlope = m_MemDCBG.PointToValue(point);
	DPOINT dpointChroma = m_MemDCBG.PointToValue(point);
	
	int nBin = m_nNewDCDropSel%16;
	switch(m_nNewDCDropSel/16)
	{
	case 0:
		if (dpointSlope.y > 255) dpointSlope.y = 255;
		if (dpointSlope.y < 0) dpointSlope.y = 0;
		pdcBase->dcc_slope[m_nCurSceneSel][0][nBin] = (int)dpointSlope.y;
		break;
	case 2:
		if (dpointChroma.y > 255) dpointChroma.y = 255;
		if (dpointChroma.y < 0) dpointChroma.y = 0;
		pdcBase->dcc_slope[m_nCurSceneSel][1][nBin] = (int)dpointChroma.y;
		break;
	}
}

void CUserCurveDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectUserCurve.PtInRect(point) && m_bDrawLumaHist)
	{
		SetFocus();

		m_ptSelStart = m_ptSelEnd = ptMouseClick = m_MemDCBG.TransMousePt(point);

		m_bCanDropNewDC = CheckPointSceneDC(m_ptSelStart);

		m_bMouseDown = TRUE;
		DrawUserCurve();
	}
	
	CDialog::OnLButtonDown(nFlags, point);
}

void CUserCurveDlg::OnMouseMove(UINT nFlags, CPoint point) 
{	
	if (m_rectUserCurve.PtInRect(point) && m_bMouseDown)
	{
		m_ptSelEnd = m_MemDCBG.TransMousePt(point);


		MoveSceneDC(m_ptSelEnd);
		DrawUserCurve();
	}
	CDialog::OnMouseMove(nFlags, point);
}

void CUserCurveDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	if (m_rectUserCurve.PtInRect(point) && m_bMouseDown)
	{

		if (DC_MODE_SCENE_DET == m_nDCMode)
		{
			if (m_bCanDropNewDC)
			{
				
				m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[m_nUserCurveSrcIdxSel].AddQueue();
				//if (m_dlgDynamicContrastNewHW.m_bSync && m_nNewDCDropSel >= 0)
				if (m_dlgDynamicContrastSceneDetect.m_bSync&& m_nNewDCDropSel >= 0)
				{
					m_dlgDynamicContrastSceneDetect.SetValue();
				}
			}
		}
	}

	m_bMouseDown = FALSE;
	m_bCanDropNewDC = FALSE;
	DrawUserCurve();
	CDialog::OnLButtonUp(nFlags, point);
}



void CUserCurveDlg::OnGetHistogram() 
{
	
	if (m_bGetHistRunning)
	{
		m_bGetHistRunning = FALSE;   //Stop Thread
		SetDlgItemText(IDC_BTN_GET_HISTOGRAM, "Get Histogram");
		return;
	}

	if (g_bThreadRunning) return;   //if other model is Threadrunning, return.

	if (m_bGetHistContinueMode)
	{
		HANDLE hGetHistogramThread;
		g_bThreadRunning = TRUE;
		hGetHistogramThread = (HANDLE)_beginthreadex(0 , 0 , CUserCurveDlg::GetHistogramThread , (LPVOID)this , 0 , 0);
		if (hGetHistogramThread != NULL)
		{
			SetDlgItemText(IDC_BTN_GET_HISTOGRAM, "Stop");
			CloseHandle(hGetHistogramThread);
		}
	}
	else
		GetHistogramAll();
}

unsigned __stdcall CUserCurveDlg::GetHistogramThread(LPVOID arg)
{
	CUserCurveDlg* apThis = (CUserCurveDlg*)arg;
	apThis->m_bGetHistRunning = TRUE;
	while(apThis->m_bGetHistRunning && g_CFrmConnect->m_bTvConnect)
	{
		apThis->GetHistogramAll();
	}
	g_bThreadRunning = FALSE;
	return 0;
}

void CUserCurveDlg::GetLumaHistogram()
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	m_dPixelNumAvg = 0; m_dPixelNumNormalizeAvg = 0; m_ulPixelNumTotal= 0;
	g_CFrmConnect->WriteRegByAddr(0x5840ca98, (g_CFrmConnect->ReadRegByAddr(0x5840ca98)&0xfffeffff)+0x10000); // 0 : after DC, 1 : before DC
	int nIndex = 0;
	unsigned long ulMaxPixelNum = 0;
	unsigned long ulAddress = 0x5840c6dc;
	while(nIndex < 16)
	{
		m_ulPixelNum[nIndex] = g_CFrmConnect->ReadRegByAddr(ulAddress)<<1;

		m_ulPixelNumTotal += m_ulPixelNum[nIndex];

		if (m_ulPixelNum[nIndex] > ulMaxPixelNum) ulMaxPixelNum = m_ulPixelNum[nIndex];
		nIndex++;
		ulAddress = ulAddress + 4;
	}

	// Calc Pixel Num Average
	m_dPixelNumAvg = (double)m_ulPixelNumTotal/16;
	m_dPixelNumNormalizeAvg = m_dPixelNumAvg*192/ulMaxPixelNum;

	nIndex = 0;
	while(nIndex < 16)
	{
		m_dHistogramPer[nIndex] = (double)m_ulPixelNum[nIndex]*100/m_ulPixelNumTotal;
		m_dHistogram[nIndex] = (double)m_ulPixelNum[nIndex]*192/ulMaxPixelNum;
		nIndex++;
	}
}

void CUserCurveDlg::GetChromaHistogram()
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	m_dChromaPixelNumAvg = 0; m_dChromaPixelNumNormalizeAvg = 0;

	unsigned long ulMaxChromaPixelNum = 0 , ulChromaPixelNumTotal = 0;
	int nIndex = 0;
	unsigned long ulAddress = 0x5840c890;
	m_nDynSatMax = g_CFrmConnect->ReadRegByAddr(reg_dpy_sat_max)&0xff;
	m_nDynSatMin = g_CFrmConnect->ReadRegByAddr(reg_dpy_sat)&0xff;
	while(nIndex < 14)
	{
		m_ulChromaPixelNum[nIndex] = g_CFrmConnect->ReadRegByAddr(ulAddress)*8;

		ulChromaPixelNumTotal += m_ulChromaPixelNum[nIndex];

		if (m_ulChromaPixelNum[nIndex] > ulMaxChromaPixelNum) ulMaxChromaPixelNum = m_ulChromaPixelNum[nIndex];
		nIndex++;
		ulAddress = ulAddress + 4;
	}
	m_nDynSatCur = g_CFrmConnect->ReadRegByAddr(sta_dpy_dyn_sat)&0xff0000;

	m_dChromaPixelNumAvg = (double)ulChromaPixelNumTotal/14;
	m_dChromaPixelNumNormalizeAvg = m_dChromaPixelNumAvg*192/ulMaxChromaPixelNum;

	nIndex = 0;
	while(nIndex < 14)
	{
		m_dChromaHistogram[nIndex] = (double)m_ulChromaPixelNum[nIndex]*192/ulMaxChromaPixelNum;
		m_dChromaHistPer[nIndex] = (double)m_ulChromaPixelNum[nIndex]*100/ulChromaPixelNumTotal;
		nIndex++;
	}

	memset (m_dChromaW, 0, sizeof(m_dChromaW));
	UINT nValue = g_CFrmConnect->ReadRegByAddr(0x5840c824)&0xff0000;
	m_dChromaW[0] = (double)(nValue&0x7)/8;
	m_dChromaW[1] = (double)((nValue>>8)&0x7)/8;
	m_dChromaW[2] = (double)((nValue>>16)&0x7)/8;
	m_dChromaW[3] = (double)((nValue>>24)&0x7)/8;
	nValue = g_CFrmConnect->ReadRegByAddr(0x5840c828)&0xff0000;
	m_dChromaW[4] = (double)(nValue&0x7)/8;
	m_dChromaW[5] = (double)((nValue>>8)&0x7)/8;
	m_nDynSatTh = g_CFrmConnect->ReadRegByAddr(0x5840c830)<<4;

	nIndex = 0;
	m_dDynSatCurState = 0;
	while (nIndex < 5)
	{
		m_dDynSatCurState += (m_dChromaW[nIndex]*m_ulChromaPixelNum[nIndex+8]/8);
		nIndex++;
	}
	m_dDynSatCurState += (3*m_dChromaW[nIndex]*m_ulChromaPixelNum[nIndex+8]/8);

	m_dDynSatCurStateNormalize = m_dDynSatCurState*192/m_nDynSatTh;
}

void CUserCurveDlg::GetAvgY()
{
	if (!g_CFrmConnect->m_bTvConnect) return;

	if (0 == m_ulPixelNumTotal)
	{
		int nWidth = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hde)-g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hds);
		int nHight = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vde)-g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vds);
		m_ulPixelNumTotal = (nWidth*nHight)<<1;
	}
	UINT nSumY = g_CFrmConnect->ReadRegByAddr(0x5840c8c8);
	m_dAvgY = (double)(nSumY<<9)/m_ulPixelNumTotal;
}

void CUserCurveDlg::GetFinalCurve()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	int nIndex = 0;
	unsigned long ulAddress = 0x5840c71c;
	while(nIndex < 16)
	{
		m_nFinalBin[nIndex] = g_CFrmConnect->ReadRegByAddr(ulAddress)>>4;

		nIndex++;
		ulAddress = ulAddress + 4;
	}
}

void CUserCurveDlg::GetHistogramAll(BOOL bLuma/*=TRUE*/, BOOL bChroma/*=TRUE*/) 
{
	if(!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	if (bLuma)
	{
		// Get Luma Histogram
		GetLumaHistogram();
		// Get Final Curve
		GetFinalCurve();
		// Get Avg Y;
		GetAvgY();
	
	}
	if (bChroma)
	{
		// Get Chroma Histogram
		GetChromaHistogram();
	}

	DrawUserCurve();
}

BOOL CUserCurveDlg::CheckNewDCRButtonDown(CPoint point)
{
	if (DC_MODE_SCENE_DET == m_nDCMode)
	{
		dcc_cfg *pdcSceneDet = &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel];
		
		DPOINT dpointMinMax = m_MemDCBG.PointToValue(m_MemDCBG.TransMousePt(point));
		DPOINT dpointChroma = m_MemDCBG.PointToValue(m_MemDCBG.TransMousePt(point));
		
		if (dpointMinMax.x < 255 && dpointMinMax.x > 0)
		{
			int nIndexNewDCx = ((int)dpointMinMax.x+1)/16;
			
			double dDiffSlope = abs(pdcSceneDet->dcc_slope[m_nCurSceneSel][0][nIndexNewDCx]-dpointMinMax.y);
			double dDiffChroma = abs(pdcSceneDet->dcc_slope[m_nCurSceneSel][1][nIndexNewDCx]-dpointChroma.y);
			
			int nSel = 0;
			double dDiff = min(dDiffSlope, dDiffChroma);
			if (dDiffSlope < 2.5) nSel += SLOPE_SEL_MAX;
			if (dDiffChroma < 2.5) nSel += SLOPE_SEL_CHROMA;
			if (nSel > 0)
			{
				PopupSceneDCSubMenu(pdcSceneDet, nSel, nIndexNewDCx, point);
				return TRUE;
			}
		}
	}
	return FALSE;
}

void CUserCurveDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectUserCurve.PtInRect(point))
	{
		if (g_bThreadRunning) return;

		if (m_bDrawLumaHist) 
			if (CheckNewDCRButtonDown(point)) return;

		int i;
		CMenu SubMenu;
		UINT nSubMenuHistModeID = 0;
		SubMenu.CreatePopupMenu();

		SubMenu.AppendMenu(MF_STRING,107, m_bDrawLumaHist?"Change to Chroma Histogram":"Change to Luma Histogram");
		SubMenu.AppendMenu(MF_SEPARATOR);

		if (m_bDrawLumaHist)
		{
			SubMenu.AppendMenu(MF_STRING | (m_bDrawLumaSlopeCurve?MFS_CHECKED:0),105, "Show Dynamic Slope Curve");
			SubMenu.AppendMenu(MF_STRING | (m_bDrawChromaGainCurve?MFS_CHECKED:0),106, "Show EQ Chroma Gain Curve");
		}
		SubMenu.AppendMenu(MF_STRING | (m_bGetHistContinueMode?MFS_CHECKED:0),108, "Get Histogram Continue");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING,200, "Copy Histogram Info. to Clipboard");

		RECT rect;
		GetWindowRect(&rect);

		int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);

		switch (nSelection)
		{
		
		case 105:
			m_bDrawLumaSlopeCurve = !m_bDrawLumaSlopeCurve;
			break;
		case 106:
			m_bDrawChromaGainCurve = !m_bDrawChromaGainCurve;
			break;
		case 107:
			m_bDrawLumaHist = !m_bDrawLumaHist;
			break;
		case 108:
			m_bGetHistContinueMode = !m_bGetHistContinueMode;
			break;
	
		case 200:
			{
				char str[MAX_PATH];
				memset(str, 0, sizeof(char)*MAX_PATH);
				for (i = 0; i < 16; i++)
				{
					sprintf_s(str, "%sBin%d\t0x%lx\r\n", str, i, m_ulPixelNum[i]);
				}
				SaveToClipboard(str);
			}
		default:
			;
		}
		DrawUserCurve();
	}
	CDialog::OnRButtonDown(nFlags, point);
}

void CUserCurveDlg::OnSetWindow() 
{
	if (g_bThreadRunning) return;

	SetWindow();
}

void CUserCurveDlg::SetWindow()
{
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}

	HANDLE hSetWindow;
	g_bThreadRunning = TRUE;
	hSetWindow = (HANDLE)_beginthreadex(0 , 0 , CUserCurveDlg::SetWindowThread , (LPVOID)this , 0 , 0);	
	if (hSetWindow != NULL)
	{
		CloseHandle(hSetWindow);
	}
}

void CUserCurveDlg::SetWindowFunc()
{
	DPOINT dptTopLeft;

	//	if (m_dlgVirtualPanel.IsWindowVisible())
	{
		double dWidth, dHeight;
		dWidth = fabs(m_dlgVirtualPanel.m_dptStart.x-m_dlgVirtualPanel.m_dptEnd.x);
		dHeight = fabs(m_dlgVirtualPanel.m_dptStart.y-m_dlgVirtualPanel.m_dptEnd.y);

		UINT nPHStart, nPHEnd, nPVStart, nPVEnd;
		UINT nHHStartOrg, nHHEndOrg, nHVStartOrg, nHVEndOrg;
		UINT nHHStart, nHHEnd, nHVStart, nHVEnd;
		UINT nHistHTotal, nHistVTotal;
		BOOL bHistSlr = FALSE;

		g_CFrmConnect->WriteRegByAddr(0x5840c09b, (g_CFrmConnect->ReadRegByAddr(0x5840c09b)&0xfffffffe));

		nPHStart = g_CFrmConnect->ReadRegByAddr(0x5840c400);
		nPVStart = g_CFrmConnect->ReadRegByAddr(0x5840c404);
		nPHEnd = g_CFrmConnect->ReadRegByAddr(0x5840c408);
		nPVEnd = g_CFrmConnect->ReadRegByAddr(0x5840c40c);

		bHistSlr = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_slr_en)&0x100;
		if (bHistSlr)
		{
			UINT nHeightMMC = 0, nWidthMMC = 0;
			UINT nGfxVdiAddr = 0;
			BOOL bInterlace = FALSE;

			RegReadWord(reg_gfx_vdi_addr, &nGfxVdiAddr);
			nGfxVdiAddr&= 0xff;
			if( nGfxVdiAddr==0 )
			{
				RegReadWord(reg_gfx_line, &nHeightMMC);
			}
			else
			{
				RegReadWord(reg_picx_line, &nHeightMMC);
				RegReadWord(reg_vdi_hsize_2pix, &nWidthMMC);
			}

			bInterlace= (g_CFrmConnect->ReadRegByAddr(reg_vdi_6000) & 0x8)?TRUE:FALSE;
			nWidthMMC= ((nWidthMMC&0xfff)+1);
			if (nGfxVdiAddr&&bInterlace) nHeightMMC <<= 1;

			nHistHTotal = nWidthMMC;
			nHistVTotal = nHeightMMC;
		}
		else
		{
			nHistHTotal = nPHEnd-nPHStart;
			nHistVTotal = nPVEnd-nPVStart;
		}

		nHHStartOrg = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hds);
		nHHEndOrg = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_hde);
		nHVStartOrg = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vds);
		nHVEndOrg = g_CFrmConnect->ReadRegByAddr(reg_dpy_hist_vde);

		if (m_dlgVirtualPanel.m_dptStart.x > m_dlgVirtualPanel.m_dptEnd.x)
		{
			dptTopLeft.x = m_dlgVirtualPanel.m_dptEnd.x;
			nHHStart = (unsigned int)(nPHStart+m_dlgVirtualPanel.m_dptEnd.x/100*nHistHTotal);
			nHHEnd = (unsigned int)(nPHStart+m_dlgVirtualPanel.m_dptStart.x/100*nHistHTotal);
		}
		else
		{
			dptTopLeft.x = m_dlgVirtualPanel.m_dptStart.x;
			nHHStart = (unsigned int)(nPHStart+m_dlgVirtualPanel.m_dptStart.x/100*nHistHTotal);
			nHHEnd = (unsigned int)(nPHStart+m_dlgVirtualPanel.m_dptEnd.x/100*nHistHTotal);
		}

		if (m_dlgVirtualPanel.m_dptStart.y > m_dlgVirtualPanel.m_dptEnd.y)
		{
			dptTopLeft.y = m_dlgVirtualPanel.m_dptEnd.y;
			nHVStart = (unsigned int)(nPVStart+m_dlgVirtualPanel.m_dptEnd.y/100*nHistVTotal);
			nHVEnd = (unsigned int)(nPVStart+m_dlgVirtualPanel.m_dptStart.y/100*nHistVTotal);
		}
		else
		{
			dptTopLeft.y = m_dlgVirtualPanel.m_dptStart.y;
			nHVStart = (unsigned int)(nPVStart+m_dlgVirtualPanel.m_dptStart.y/100*nHistVTotal);
			nHVEnd = (unsigned int)(nPVStart+m_dlgVirtualPanel.m_dptEnd.y/100*nHistVTotal);
		}

		g_CFrmConnect->WriteRegByAddr(0x5840c6c4, nHHStart);
		g_CFrmConnect->WriteRegByAddr(0x5840c6c8, nHHEnd);
		g_CFrmConnect->WriteRegByAddr(0x5840c6cc, nHVStart);
		g_CFrmConnect->WriteRegByAddr(0x5840c6d0, nHVEnd);

		g_bFreezeInput = TRUE;
		FreezeInput();
		if (bHistSlr) Sleep(200);
		if (!g_bFreezeInput) GetHistogramAll();

		g_CFrmConnect->WriteRegByAddr(0x5840c6c4, nHHStartOrg);
		g_CFrmConnect->WriteRegByAddr(0x5840c6c8, nHHEndOrg);
		g_CFrmConnect->WriteRegByAddr(0x5840c6cc, nHVStartOrg);
		g_CFrmConnect->WriteRegByAddr(0x5840c6d0, nHVEndOrg);
	}
}

unsigned __stdcall CUserCurveDlg::SetWindowThread(LPVOID arg)
{
	CUserCurveDlg* apThis = (CUserCurveDlg*)arg;
	apThis->SetWindowFunc();

	g_bThreadRunning = FALSE;
	return 0;
}

void CUserCurveDlg::OnDestroy() 
{
	CDialog::OnDestroy();
	
	m_dlgVirtualPanel.DestroyWindow();
}

void CUserCurveDlg::OnVirtualPanel() 
{
	m_dlgVirtualPanel.ShowWindow(!m_dlgVirtualPanel.IsWindowVisible());
	m_dlgVirtualPanel.EnableBorder(m_dlgVirtualPanel.IsWindowVisible());
}

void CUserCurveDlg::DcApplyToScene() 
{
	int i;
	CMenu SubMenu;
	char szText[36] = "";
	SubMenu.CreatePopupMenu();

	for (i = 0; i < 36; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, _itoa(i+1, szText, 10));
	}
	SubMenu.AppendMenu(MF_STRING, 200, "ALL");
	POINT curPos;
	::GetCursorPos(&curPos);

	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
	
	if(nSelection==200)
	{
		for(i=0;i<32;i++)
		{
			memcpy(&m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[i][0], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[m_nCurSceneSel][0], 16);
		}
		m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[m_nUserCurveSrcIdxSel].AddQueue();
	}
	else if (nSelection >= 100)
	{
		memcpy(&m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[nSelection - 100][0], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[m_nCurSceneSel][0], 16);
		m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[m_nUserCurveSrcIdxSel].AddQueue();
	}
}
void CUserCurveDlg::DcApplyToSceneChroma() 
{
	int i;
	CMenu SubMenu;
	char szText[36] = "";

	SubMenu.CreatePopupMenu();
	
	for (i = 0; i < 36; i++)
	{
		SubMenu.AppendMenu(MF_STRING, 100+i, _itoa(i+1, szText, 10));
	}
	SubMenu.AppendMenu(MF_STRING, 200, "ALL");
	POINT curPos;
	::GetCursorPos(&curPos);
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);
	
	if(nSelection==200)
	{
		for(i=0;i<32;i++)
		{
			memcpy(&m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[i][1], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[m_nCurSceneSel][1], 16);
		}
	}
	else if (nSelection >= 100)
	{
		memcpy(&m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[nSelection-100][1], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel].dcc_slope[m_nCurSceneSel][1], 16);
	}

}

void CUserCurveDlg::SceneDCApplyAll() 
{
	if (IDYES!=AfxMessageBox("Do you want to apply the setting to all source?",MB_YESNO|MB_ICONQUESTION)) return;
	
	int i;
	
	for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		memcpy(&m_dcSWSceneDet.dcc_config[i], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel], sizeof(dcc_cfg));
		
		if (i != m_nUserCurveSrcIdxSel) m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[i].AddQueue();
	}
}

void CUserCurveDlg::SceneDCApplyTo() 
{
	int i;
	CMenu SubMenu;
	SubMenu.CreatePopupMenu();

	InitialCMenuMapSrc(&SubMenu, m_dcSWSceneDet.SrcIndex, 100);

	POINT curPos;
	::GetCursorPos(&curPos);
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,curPos.x,curPos.y,this,NULL);

	if (nSelection >= 100 && nSelection <= (100+MAP_SRCINDEX_MAX_NUM))
	{
		int nIndex = nSelection-100;
		if (nIndex == MAP_SRCINDEX_MAX_NUM)
		{
			for (i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
			{
				if (i == m_nUserCurveSrcIdxSel) continue;
				memcpy(&m_dcSWSceneDet.dcc_config[i], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel], sizeof(dcc_cfg));
				m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[i].AddQueue();
			}
		}
		else
		{
			memcpy(&m_dcSWSceneDet.dcc_config[nIndex], &m_dcSWSceneDet.dcc_config[m_nUserCurveSrcIdxSel], sizeof(dcc_cfg));
			m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[nIndex].AddQueue();
		}
	}
}

void CALLBACK CUserCurveDlg::GetDataCall(CWnd* pParentWnd)
{
	CUserCurveDlg* pThis = (CUserCurveDlg*)pParentWnd;
	pThis->SetWindow();
}

void CUserCurveDlg::OnSelchangeTab(NMHDR* pNMHDR, LRESULT* pResult) 
{
	ChangeTabSel(TAB_SEL_AUTO);
	*pResult = 0;
}

void CUserCurveDlg::ChangeTabSel(int nSel)
{
	if (TAB_SEL_AUTO == nSel)
		nSel = m_ctrlTab.GetCurSel();
	else
		m_ctrlTab.SetCurSel(nSel);

	//if (m_nTabSel == nSel) return;
	m_nTabSel = nSel;

	BOOL bDCSceneDet = FALSE;

	switch(m_nDCMode)
	{
	case DC_MODE_SCENE_DET:
		bDCSceneDet = TRUE;
		if (::IsWindow(m_dlgDynamicContrastSceneDetect.GetSafeHwnd()))
		{
			m_dlgDynamicContrastSceneDetect.EnableWindow(bDCSceneDet);
			m_dlgDynamicContrastSceneDetect.ShowWindow(bDCSceneDet?SW_SHOW:SW_HIDE);
		}
		break;
	}
}


inline void CUserCurveDlg::SyncSceneDC()
{
	if (!m_dlgDynamicContrastSceneDetect.m_bSync) return;
	
	m_dlgDynamicContrastSceneDetect.SetValue();
}

void CUserCurveDlg::PopupSceneDCSubMenu(dcc_cfg *pdcBase, int nSel, int nIndex, CPoint &point)
{
	int i, j;
	UINT8* pucSlope = NULL;


	int nSelCnt = 0;
	CString str;
	BOOL bSlope = FALSE, bChroma = FALSE;
	TCHAR szName[3][32] = {"Slope", "Slope", "Chroma"};
	
	if (nSel < 1) return;
	
	if ((nSel & SLOPE_SEL_MIN) || (nSel & SLOPE_SEL_MAX)) bSlope = TRUE;
	if (nSel & SLOPE_SEL_CHROMA) bChroma = TRUE;
	
	nSelCnt = bSlope+bChroma;
	
	CMenu SubMenu, *pSubSel[3], *pSubFlat[3], *pSubInterpolation[3];
	UINT nSubMenuHistModeID = 0;
	SubMenu.CreatePopupMenu();
	
	for (j = 0; j < 3; j++)
	{
		if (1 == j) continue;
		if (!bSlope && j < 2) continue;
		else if (!bChroma && j == 2) continue;
		if (nSelCnt > 1)
		{
			SubMenu.AppendMenu(MF_POPUP,(UINT)SubMenu.m_hMenu, szName[j]);
			pSubSel[j] = SubMenu.GetSubMenu(SubMenu.GetMenuItemCount()-1);
		}
		else if (nSelCnt == 1) pSubSel[j] = &SubMenu;
		
		pSubSel[j]->AppendMenu(MF_STRING,100+1000*j, "Flat All");
		pSubSel[j]->AppendMenu(MF_STRING,101+1000*j, "Flat Before");
		pSubSel[j]->AppendMenu(MF_STRING,102+1000*j, "Flat After");
		pSubSel[j]->AppendMenu(MF_POPUP,(UINT)pSubSel[j]->m_hMenu, "Flat To");
		pSubFlat[j] = pSubSel[j]->GetSubMenu(pSubSel[j]->GetMenuItemCount()-1);
		for (i = 0; i < 16; i++)
		{
			str.Format("Bin%d", i);
			pSubFlat[j]->AppendMenu(MF_STRING, 110+i+1000*j, str);
		}
		pSubSel[j]->AppendMenu(MF_STRING,200+1000*j, "Interpolation To Start");
		pSubSel[j]->AppendMenu(MF_STRING,201+1000*j, "Interpolation To End");
		pSubSel[j]->AppendMenu(MF_POPUP,(UINT)pSubSel[j]->m_hMenu, "Interpolation To");
		pSubInterpolation[j] = pSubSel[j]->GetSubMenu(pSubSel[j]->GetMenuItemCount()-1);
		for (i = 0; i < 16; i++)
		{
			str.Format("Bin%d", i);
			pSubInterpolation[j]->AppendMenu(MF_STRING, 210+i+1000*j, str);
		}
		
	}

	RECT rect;
	GetWindowRect(&rect);
	
	int nRealSel = nIndex;
	
	int nSelection = SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL);
	
	
	switch(nSelection/1000)
	{
	case 0:
	case 1:
		pucSlope = pdcBase->dcc_slope[m_nCurSceneSel][0];
		break;
	case 2:
		pucSlope = pdcBase->dcc_slope[m_nCurSceneSel][1];
		break;
	}
	
	if (NULL == pucSlope) return;
	
	switch (nSelection%1000)
	{
	case 100:
		for (i = 0; i < 16; i++)
			pucSlope[i] = pucSlope[nRealSel];
		break;
	case 101:
		for (i = 0; i < nRealSel; i++)
			pucSlope[i] = pucSlope[nRealSel];
		break;
	case 102:
		for (i = nRealSel; i < 16; i++)
			pucSlope[i] = pucSlope[nRealSel];
		break;
	case 200:
		{
			double dStep = (double)(pucSlope[nRealSel]-pucSlope[0])/nRealSel;
			for (i = 1; i < nRealSel; i++)
			{
				pucSlope[i] = ROUND(pucSlope[0]+dStep*i);
			}
		}
		break;
	case 201:
		{
			double dStep = (double)(pucSlope[15]-pucSlope[nRealSel])/(15-nRealSel);
			for (i = nRealSel+1; i < 15; i++)
			{
				pucSlope[i] = ROUND(pucSlope[nRealSel]+dStep*(i-nRealSel));
			}
		}
		break;
	default:
		;
	}

	int nSelSub = nSelection%1000;

	if (nSelSub >= 110 && nSelSub < 126)
	{
		if ((nSelSub-110)>nRealSel)
		{
			for (i = nRealSel; i <= (nSelSub-110); i++)
				pucSlope[i] = pucSlope[nRealSel];
		}
		else if ((nSelSub-110)<nRealSel)
		{
			for (i = (nSelSub-110); i < nRealSel; i++)
				pucSlope[i] = pucSlope[nRealSel];
		}
	}
	else if (nSelSub >= 210 && nSelSub < 226)
	{
		int nSelTarget = nSelSub-210;
		double dStep;


		if (nSelTarget>nRealSel)
		{
			dStep = (double)(pucSlope[nSelTarget]-pucSlope[nRealSel])/(nSelTarget-nRealSel);
			for (i = nRealSel+1; i < nSelTarget; i++)
			{
				pucSlope[i] = ROUND(pucSlope[nRealSel]+dStep*(i-nRealSel));
			}
		}
		else
		{
			dStep = (double)(pucSlope[nRealSel]-pucSlope[nSelTarget])/(nRealSel-nSelTarget);
			for (i = nSelTarget+1; i < nRealSel; i++)
			{
				pucSlope[i] = ROUND(pucSlope[nRealSel]-dStep*(nRealSel-i));
			}
		}
	}

	if (nSelSub >= 100 && nSelSub < 226)
	{
		m_dlgDynamicContrastSceneDetect.m_undoQueueSceneDC[m_nUserCurveSrcIdxSel].AddQueue();
		SyncSceneDC();
	}

	DrawUserCurve();
}

void CUserCurveDlg::InitSceneDCValue()
{
	int iSrc, iScene;
	BYTE ucHistSlopeDefault[16] = {128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128};
	BYTE ucHistChromaDefault[16] = {128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128};
	dcc_cfg *pdcBase;

	
	for (iSrc=0; iSrc<MAP_SRCINDEX_MAX_NUM; iSrc++)
	{
		pdcBase = &(m_dcSWSceneDet.dcc_config[iSrc]);
		for (iScene=0; iScene<36; iScene++)
		{
			memcpy(pdcBase->dcc_slope[iScene][0], ucHistSlopeDefault, sizeof(ucHistSlopeDefault));
			memcpy(pdcBase->dcc_slope[iScene][1], ucHistChromaDefault, sizeof(ucHistChromaDefault));	
		}
		pdcBase->dcc_general_cfg.contrast_lv = 256;
		pdcBase->dcc_general_cfg.chroma_lv = 256;
		pdcBase->dcc_general_cfg.dcc_en = 1;
		pdcBase->dcc_general_cfg.ratio_0 = 358;
		pdcBase->dcc_general_cfg.ratio_1 = 154;
		pdcBase->dcc_general_cfg.ratio_2 = 307;
		pdcBase->dcc_general_cfg.ratio_3 = 205;
		pdcBase->dcc_general_cfg.ratio_4 = 282;
		pdcBase->dcc_general_cfg.ratio_5 = 282;

		pdcBase->dcc_general_cfg.var_cond_en = 0xff;
		pdcBase->dcc_general_cfg.factor_0 = 200;
		pdcBase->dcc_general_cfg.factor_1 = 200;
		pdcBase->dcc_general_cfg.factor_2 = 200;
		pdcBase->dcc_general_cfg.factor_3 = 512;
		pdcBase->dcc_general_cfg.factor_4 = 512;
		pdcBase->dcc_general_cfg.alpha = 254;

		pdcBase->dcc_general_cfg.static_alpha_0 = 128;
		pdcBase->dcc_general_cfg.static_alpha_1 = 128;
		pdcBase->dcc_general_cfg.static_alpha_2 = 128;
		pdcBase->dcc_general_cfg.static_alpha_3 = 128;
	}
}

void CUserCurveDlg::OnBtnUserCurveSetIndex() 
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_USER_CURVE_SRC);
	int nIndex = GetDlgItemInt(IDC_EDIT_USER_CURVE_SRC_INDEX);

	if (nIndex >= MAP_SRCINDEX_MAX_NUM)
	{
		AfxMessageBox("we only have 0~5 tables!! retry again.");
		return;
	}
	m_dcSWSceneDet.SrcIndex[m_nUserCurveSrcSel] = nIndex;
	InitialComboMapSrc(pCombo, m_dcSWSceneDet.SrcIndex, TRUE);
	pCombo->SetCurSel(m_nUserCurveSrcSel);
}

void CUserCurveDlg::ResetComboMapSrc()
{
	CComboBox *pCombo = (CComboBox *)GetDlgItem(IDC_COMBO_USER_CURVE_SRC);
	InitialComboMapSrc(pCombo, m_dcSWSceneDet.SrcIndex, TRUE);
	pCombo->SetCurSel(m_nUserCurveSrcSel);
	SetDlgItemInt(IDC_EDIT_USER_CURVE_SRC_INDEX, m_dcSWSceneDet.SrcIndex[m_nUserCurveSrcSel]);
}