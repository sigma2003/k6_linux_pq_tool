/*
 * SPDX-FileCopyrightText: 2022 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2022 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
// Hdr.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CHdrSubRegamma.h"
#include "Hdr.h"
#include "CHDRCurveLine.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#define m_nREGAMMA_DIST_SCALE 1025
extern CFrmConnect *g_CFrmConnect;
CHdrRegammaDlg *g_HdrRegamma;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

CHdrRegammaDlg::CHdrRegammaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHdrRegammaDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(HDR_REGAMMA)

	//}}AFX_DATA_INIT
	
	g_HdrRegamma = (CHdrRegammaDlg *)this;
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.x = pow(2.0,16) - 1;
	m_dptMax.y = HDR_REGAMMA_LEVEL - 1;


	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = pow(2.0,16)-1;
	m_nRegionMaxY = 1024;
	m_bMouseDown = FALSE;
	memset(&m_dptCursor, 0, sizeof(m_dptCursor));
	memset(m_bPointEnableGamma, 0, sizeof(m_bPointEnableGamma));
	m_nCurveSelect = W_CURVE;
	m_nPointSelect = -1;
	m_bDropPointFlag = FALSE;

	m_bMouseMoved = FALSE;
	m_nHdrMode = 0;

	m_bPointInitialed = FALSE;
	m_bPointEnableGamma[0][0] = TRUE;
	m_bPointEnableGamma[0][1024] = TRUE;
	
	m_bPointEnableGamma[1][0] = TRUE;
	m_bPointEnableGamma[1][1024] = TRUE;
	
	m_bPointEnableGamma[2][0] = TRUE;
	m_bPointEnableGamma[2][1024] = TRUE;

	for(int i=0; i<3; i++)
	{
		m_hdrRgData.HdrRgParam[i].Step1 = REGAMMA_LUT_STEP_LEN_0;
		m_hdrRgData.HdrRgParam[i].Step2 = REGAMMA_LUT_STEP_LEN_1;
		m_hdrRgData.HdrRgParam[i].Step3 = REGAMMA_LUT_STEP_LEN_2;
		m_hdrRgData.HdrRgParam[i].Step4 = REGAMMA_LUT_STEP_LEN_3;
		m_hdrRgData.HdrRgParam[i].Lut_Step1 = REGAMMA_LUT_STEP_LEN_0;
		m_hdrRgData.HdrRgParam[i].Lut_Step2 = REGAMMA_LUT_STEP_LEN_1;
		m_hdrRgData.HdrRgParam[i].Lut_Step3 = REGAMMA_LUT_STEP_LEN_2;
		m_hdrRgData.HdrRgParam[i].Lut_Step4 = REGAMMA_LUT_STEP_LEN_3;
	}
	m_pConfig = (CONFIG_DATA_T*)malloc(sizeof(CONFIG_DATA_T));
	m_pGamut_conv_para = (GAMUT_CONV_PARA*)malloc(sizeof(GAMUT_CONV_PARA));
	memset(m_pConfig, 0, sizeof(CONFIG_DATA_T));
	memset(m_pGamut_conv_para, 0, sizeof(GAMUT_CONV_PARA));
	InitialPoint();
	GenRegammaLut();
}

CHdrRegammaDlg::~CHdrRegammaDlg()
{
	
}
void CHdrRegammaDlg::SetConfigList(CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* pConfigList)
{
	m_pConfigInfos = pConfigList;
	POSITION pos = m_pConfigInfos->GetHeadPosition();
	for (int i = 0; i < 3; i++)
	{
		HDR_CONFIG_FILE_ITEM *item;
		POSITION pos = m_pConfigInfos->GetHeadPosition();
		if (i < m_pConfigInfos->GetCount()) {
			for (int j = 0;j < i+1;j++) {
					item = &m_pConfigInfos->GetNext(pos);
			}
		}
		m_hdrRgData.HdrRgParam[i].Step1 = item->m_hdr_rg_data.HdrRgParam[i].Step1;
		m_hdrRgData.HdrRgParam[i].Step2 = item->m_hdr_rg_data.HdrRgParam[i].Step2;
		m_hdrRgData.HdrRgParam[i].Step3 = item->m_hdr_rg_data.HdrRgParam[i].Step3;
		m_hdrRgData.HdrRgParam[i].Step4 = item->m_hdr_rg_data.HdrRgParam[i].Step4;
		m_hdrRgData.HdrRgParam[i].Hdr_Reg_Type = item->m_hdr_rg_data.HdrRgParam[i].Hdr_Reg_Type;
		m_hdrRgData.HdrRgParam[i].Lut_Step1 = item->m_hdr_rg_data.HdrRgParam[i].Lut_Step1;
		m_hdrRgData.HdrRgParam[i].Lut_Step2 = item->m_hdr_rg_data.HdrRgParam[i].Lut_Step2;
		m_hdrRgData.HdrRgParam[i].Lut_Step3 = item->m_hdr_rg_data.HdrRgParam[i].Lut_Step3;
		m_hdrRgData.HdrRgParam[i].Lut_Step4 = item->m_hdr_rg_data.HdrRgParam[i].Lut_Step4;
	}
	GenRegammaLut();
}

void CHdrRegammaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)

	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_BUTTON_TV_REG_CURVE, m_btnTVCurve);
}

BEGIN_MESSAGE_MAP(CHdrRegammaDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_HDR_REGAMMA_SETVALUE, OnBTNSetValue)
	ON_BN_CLICKED(IDC_BTN_HDR_REGAMMA_GETVALUE, OnBTNGetValue)
	//}}AFX_MSG_MAP
	ON_WM_HOTKEY()
	ON_BN_CLICKED(IDC_BUTTON_TV_REG_CURVE, &CHdrRegammaDlg::OnBnClickedButtonTvRegCurve)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL CHdrRegammaDlg::OnInitDialog() 
{
	RegisterHotKey(GetSafeHwnd(), 1, MOD_CONTROL, 'D');
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetWindowRect(&m_rectLutCurve);
	this->ScreenToClient(&m_rectLutCurve);
	CDialog::OnInitDialog();
	((CComboBox *)GetDlgItem(IDC_COMBO_REGAMMA_SCENE))->AddString(_T("PQ"));
	((CComboBox *)GetDlgItem(IDC_COMBO_REGAMMA_SCENE))->AddString(_T("HLG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_REGAMMA_SCENE))->AddString(_T("Gamma2.2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_REGAMMA_SCENE))->SetCurSel(m_nHdrMode);

	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP1))->SetScrollRange(0, 16, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP2))->SetScrollRange(0, 16, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP3))->SetScrollRange(0, 16, TRUE);
	((CScrollBar *)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP4))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP1))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP2))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP3))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP4))->SetScrollRange(0, 16, TRUE);
	DrawMemDC();
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHdrRegammaDlg::InitialPoint()
{
	CFoldPoint *dptDrop;
	
	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[0].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1024;
	dptDrop->Y = 1024;
	m_DropPtListGamma[0].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[1].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1024;
	dptDrop->Y = 1024;
	m_DropPtListGamma[1].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[2].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1024;
	dptDrop->Y = 1024;
	m_DropPtListGamma[2].AddTail(dptDrop);
	
	CalcCurve(0);
	CalcCurve(1);
	CalcCurve(2);
	m_bPointInitialed = TRUE;
}

void CHdrRegammaDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DrawGammaLutCurve();

	// Do not call CDialog::OnPaint() for painting messages
}

void CHdrRegammaDlg::DrawMemDC()
{
	char szText[256];
	CRect rect, rectCenter, rectText;
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetDC();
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

	rectCenter.SetRect(rect.left+20, rect.top+20, rect.right-20, rect.bottom-20);
	m_MemDCGammaLut.Rectangle(rectCenter.left, rectCenter.top, rectCenter.right, rectCenter.bottom);

	m_MemDCGammaLut.SelectObject(pbrushOld);
	m_MemDCGammaLut.SelectObject(ppenOld);
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);
	
	// Draw Scalevalue
	m_MemDCGammaLut.SetTextColor(RGB(255, 255, 255));
	rectText.SetRect(rect.left, rect.top, rect.left+30, rect.top + 18);
	sprintf_s(szText, "%d", 1024);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.left, rect.bottom-20, rect.left+20, rect.bottom);
	sprintf_s(szText, "%d", 0);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.right-60, rect.bottom-18, rect.right, rect.bottom);
	sprintf_s(szText, "%d", 65535);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);
	
	m_MemDCGammaLut.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);
	m_MemDCGammaLut.SelectObject(&penGrayVirtual);
	INT i;
	for (i=1; i<16; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/16);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/16);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/16, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/16, rectCenter.bottom);
	}
	
	m_MemDCGammaLut.SelectObject(&penGrayLightVirtual);
	for (i=1; i<4; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/4);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/4);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/4, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/4, rectCenter.bottom);
	}
	
	m_MemDCGammaLut.SelectObject(ppenOld);	
	m_MemDCGrid.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGammaLut, 0, 0, SRCCOPY);   //copy grid for SCurve and 
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->ReleaseDC(pDC);
}

void CHdrRegammaDlg::DrawGammaLutCurve()
{

	char szText[256];
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetDC();
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	COLORREF crFontDefault = MemDC.GetTextColor();

	rectCenter.SetRect(rect.left+20, rect.top+20, rect.right-20, rect.bottom-20);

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

#define POINT_SIZE		3
#define POINT_SIZE_SEL	4
	// Draw Gamma-Curve
	//rect.DeflateRect(1, 1);
	ppenOld = MemDC.SelectObject(&penWhite);
	dptValue.x = 0;
	dptValue.y =  m_hdrRgData.HdrRegammaLut[m_nHdrMode][0];
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	MemDC.SetTextColor(RGB(100, 100, 100));
	for (i = 0 ; i < HDR_REGAMMA_LEVEL ; i++)
	{
		dptValue.x = (double)indexList[i];
		dptValue.y =  m_hdrRgData.HdrRegammaLut[m_nHdrMode][i];
		TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
		MemDC.LineTo(pt);
		if (m_bPointEnableGamma[m_nHdrMode][i])
		{
			MemDC.Ellipse(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
			if (m_nPointSelect == i && (m_nCurveSelect == W_CURVE))
			{
				MemDC.Ellipse(pt.x - POINT_SIZE_SEL, pt.y - POINT_SIZE_SEL, pt.x + POINT_SIZE_SEL, pt.y + POINT_SIZE_SEL);
				rectText.SetRect(pt.x+10, pt.y-10, rectCenter.right, pt.y+10);
				if (pt.x > 512) rectText.SetRect(pt.x-80, pt.y-15, rectCenter.right, pt.y+10);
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
		rectText.SetRect(pt.x+10, pt.y-10, rectCenter.right, pt.y+10);
		if (pt.x > 512) rectText.SetRect(pt.x-80, pt.y-15, rectCenter.right, pt.y+10);
		sprintf_s(szText, "(%d, %d)", ROUND(m_dptCursor.x), ROUND(m_dptCursor.y));
		MemDC.DrawText(szText, rectCenter, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	}
	MemDC.SelectObject(ppenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->ReleaseDC(pDC);
}

BOOL CHdrRegammaDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CHdrRegammaDlg::GetDropPtPos()
{
	int i, nCount;
	CFoldPoint *dptDrop;
	POSITION pos;
	
	switch(m_nCurveSelect)
	{
	case W_CURVE:
		{
			pos = m_DropPtListGamma[m_nHdrMode].FindIndex(0);
			nCount = m_DropPtListGamma[m_nHdrMode].GetCount();
			for(i = 0; i < nCount; i++)
			{
				m_posPointGamma = pos;
				dptDrop = (CFoldPoint *)m_DropPtListGamma[m_nHdrMode].GetNext(pos);
				if (ROUND(dptDrop->X) == m_nPointSelect)
					break;
			}
		}
		break;
	}
}

BOOL CHdrRegammaDlg::GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance)
{
	BOOL bResult = FALSE;
	int i;
	int nMin = nTolerance+1;
	int nRangeMin = nPointX-5;
	int nRangeMax = nPointX+5;
	for (i = nRangeMin; i <= nRangeMax; i++)
	{
		if (i>=0 && i<=(HDR_REGAMMA_LEVEL) && bPointEnable[i])
		{
			int nTemp = abs(i-nPointX);
			if (nTemp < nMin)
			{
				nMin = nTemp;
				nPointX = i;
			}
			bResult = TRUE;
		}
	}
	return bResult;
}

void CHdrRegammaDlg::CheckPoint(BOOL bAddPoint)
{
	int nPointX = ROUND(m_dptCursor.x);
	double dPointY;

	switch(m_nCurveSelect)
	{
	case W_CURVE:
		dPointY = m_hdrRgData.HdrRegammaLut[m_nHdrMode][nPointX];
		if (abs(dPointY-m_dptCursor.y) < SEL_TOLERANCE)
		{
			if (bAddPoint && !m_bPointEnableGamma[m_nHdrMode][nPointX])
			{
				m_bPointEnableGamma[m_nHdrMode][nPointX] = TRUE;
				AddPoint(nPointX);
				//AddQueue();
			}
			else if (!bAddPoint && GetXMatch(nPointX, m_bPointEnableGamma[m_nHdrMode], SEL_TOLERANCE))
			{
				m_nPointSelect = nPointX;
				GetDropPtPos();
				m_dYStartGamma = m_hdrRgData.HdrRegammaLut[m_nHdrMode][m_nPointSelect];
				m_bDropPointFlag = TRUE;
			}	
		}
		break;
	}
}

void CHdrRegammaDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetWindowRect(&m_rectLutCurve);
	ScreenToClient(m_rectLutCurve);

	if (m_rectLutCurve.PtInRect(point)) // Gamma table
	{
		m_ptDropStart = point;
		m_bMouseDown = TRUE;
		CalcCursorPoint(point);
		memcpy(&m_dptDropStart, &m_dptCursor, sizeof(DPOINT));
		CheckPoint(FALSE);
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CHdrRegammaDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectLutCurve.PtInRect(point)) // Gamma table
	{
		CalcCursorPoint(point);
		CheckPoint(TRUE);
		m_bDropPointFlag = FALSE;
	}	
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CHdrRegammaDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	//if (m_bMouseDown && m_bDropPointFlag && m_bMouseMoved)
		//AddQueue();
	m_bMouseDown = FALSE;
	m_bDropPointFlag = FALSE;
	m_bMouseMoved = FALSE;
	DrawGammaLutCurve();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CHdrRegammaDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	if (m_rectLutCurve.PtInRect(point))
	{
		if (m_bMouseDown)
		{
			if (m_bDropPointFlag)
			{
				CFoldPoint *dptDrop;
				dptDrop = (CFoldPoint *)m_DropPtListGamma[m_nHdrMode].GetAt(m_posPointGamma);
				CalcCursorPoint(point);
				dptDrop->Y = m_dYStartGamma+m_dptCursor.y-m_dptDropStart.y;
				//dptDrop->Y = m_dptCursor.y;
				CalcCurve(m_nHdrMode);	
				m_bMouseMoved = TRUE;
			}
			else
			{
				m_ptDropEnd = point;
				m_ptDropStart = point;
			}
		}
		
		CalcCursorPoint(point);
		DrawGammaLutCurve();
	}
	else
		m_bMouseDown = FALSE;
	
	CDialog::OnMouseMove(nFlags, point);
}

void CHdrRegammaDlg::CalcCursorPoint(CPoint &point)
{
	CRect rect, rectCenter;
	GetDlgItem(IDC_HDR_REGAMMA_CURVE)->GetClientRect(&rect);
	rectCenter.SetRect(rect.left+40 + 20, rect.top+40 + 20, rect.right+40 - 20, rect.bottom+40 - 20);
	DPOINT dptMin, dptMax;
	dptMin.x = m_nRegionMinX;
	dptMax.x = m_nRegionMaxX;
	dptMin.y = m_nRegionMinY;
	dptMax.y = m_nRegionMaxY;	
	TransferValuePoint(&m_dptCursor, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);
}

void CHdrRegammaDlg::AddPoint(int nIndex)
{
	int i, nCount;
	POSITION pos, posTemp;
	CFoldPoint *dptDrop;

	switch(m_nCurveSelect)
	{
	case W_CURVE:
		{
			pos = m_DropPtListGamma[m_nHdrMode].FindIndex(0);
			nCount = m_DropPtListGamma[m_nHdrMode].GetCount();
			for (i = 0; i < nCount; i++)
			{
				posTemp = pos;
				dptDrop = (CFoldPoint*)m_DropPtListGamma[m_nHdrMode].GetNext(pos);
				if (dptDrop->X > nIndex)
				{
					dptDrop = new CFoldPoint;
					dptDrop->X = nIndex;
					dptDrop->Y =  m_hdrRgData.HdrRegammaLut[m_nHdrMode][nIndex];
					m_DropPtListGamma[m_nHdrMode].InsertBefore(posTemp, dptDrop);
					break;
				}
			}
		}
		break;
	}
	CalcCurve(m_nHdrMode);
	DrawGammaLutCurve();
}

void CHdrRegammaDlg::CalcCurve(int HdrMode)
{
	int i;
	POSITION pos;
	CFoldPointList GammaPtList;
	CFoldPoint *dptGamma;
	
	// Calc GammaLut Curve
	SPLineContinueGamma(&m_DropPtListGamma[HdrMode],&GammaPtList);
	pos=GammaPtList.FindIndex(0);
	int nTListCount = GammaPtList.GetCount();
	for (i = 0; i < nTListCount; i++)
	{
		dptGamma=GammaPtList.GetNext(pos);
		 m_hdrRgData.HdrRegammaLut[HdrMode][(int)dptGamma->X] = UINT16(dptGamma->Y);
		if (m_hdrRgData.HdrRegammaLut[HdrMode][(int)dptGamma->X] < 0)  m_hdrRgData.HdrRegammaLut[HdrMode][(UINT16)dptGamma->X] = 0;
		else if ( m_hdrRgData.HdrRegammaLut[HdrMode][(int)dptGamma->X] > (HDR_REGAMMA_LEVEL)-1)  m_hdrRgData.HdrRegammaLut[HdrMode][(UINT16)dptGamma->X] = HDR_REGAMMA_LEVEL -1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();	
}


void CHdrRegammaDlg::OnRButtonDown(UINT nFlags, CPoint point) 
{
	if (m_rectLutCurve.PtInRect(point))
	{
		CMenu SubMenu;
		SubMenu.CreatePopupMenu();
		
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_RESET, "Reset Curve");
		SubMenu.AppendMenu(MF_SEPARATOR);
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_LOAD, "Load Curve");
		SubMenu.AppendMenu(MF_STRING,IDM_SCURVE_MENU_SAVE, "Save Curve");


		RECT rect;
		GetWindowRect(&rect);


		/*switch (SubMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD,point.x+rect.left,point.y+rect.top,this,NULL))
		{
		case IDM_SCURVE_MENU_RESET:
			m_dlgCurve.ShowWindow(SW_SHOW);
			//if (m_bMouseDown) AddQueue();
			m_bMouseDown = FALSE;
			m_dlgSCurve.m_bMouseDown = FALSE;
			break;
		case IDM_SCURVE_MENU_LOAD:
			m_dlgCurve.ShowWindow(SW_SHOW);
			//if (m_bMouseDown) AddQueue();
			m_bMouseDown = FALSE;
			m_dlgSCurve.m_bMouseDown = FALSE;
			break;
		case IDM_SCURVE_MENU_SAVE:
			m_dlgCurve.ShowWindow(SW_SHOW);
			//if (m_bMouseDown) AddQueue();
			m_bMouseDown = FALSE;
			m_dlgSCurve.m_bMouseDown = FALSE;
			break;
		default:
			;
		}*/
	}
}

BOOL CHdrRegammaDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	
	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_REGAMMA_SCENE)
		{
			m_nHdrMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			UpDataUI();
		}
		break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_HDR_REGAMMA_STEP1:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP1))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step1);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_HDR_REGAMMA_STEP2:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step2 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP2))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step2);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_HDR_REGAMMA_STEP3:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step3 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP3))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step3);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_HDR_REGAMMA_STEP4:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step4 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP4))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step4);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_HDR_REGAMMA_LUT_STEP1:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP1))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1);

			break;
		case IDC_EDIT_HDR_REGAMMA_LUT_STEP2:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP2))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2);

			break;
		case IDC_EDIT_HDR_REGAMMA_LUT_STEP3:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP3))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3);

			break;
		case IDC_EDIT_HDR_REGAMMA_LUT_STEP4:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP4))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4);

			break;
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CHdrRegammaDlg::SetDlgItem()
{	
	//step
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP1))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step1);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_STEP1, m_hdrRgData.HdrRgParam[m_nHdrMode].Step1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP2))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step2);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_STEP2, m_hdrRgData.HdrRgParam[m_nHdrMode].Step2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP3))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step3);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_STEP3, m_hdrRgData.HdrRgParam[m_nHdrMode].Step3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_STEP4))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Step4);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_STEP4, m_hdrRgData.HdrRgParam[m_nHdrMode].Step4);
		//step
	((CComboBox*)GetDlgItem(IDC_COMBO_REGAMMA_SCENE))->SetCurSel(m_nHdrMode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP1))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_LUT_STEP1, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP2))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_LUT_STEP2, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP3))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_LUT_STEP3, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP4))->SetScrollPos(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4);
	SetDlgItemInt(IDC_EDIT_HDR_REGAMMA_LUT_STEP4, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4);
}

void CHdrRegammaDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
{
	int iPos = pScrollBar->GetScrollPos();
	int iID = pScrollBar->GetDlgCtrlID();
	
	switch(nSBCode)
	{
	case SB_LINERIGHT:
		iPos+=1;
		break;
	case SB_LINELEFT:
		iPos-=1;
		break;
	case SB_THUMBTRACK:

		iPos=nPos;
		break;
	default:
		break;
	}
	if(nSBCode!=SB_ENDSCROLL)
	{
		pScrollBar->SetScrollPos(iPos);	
	}

	switch(iID)
	{
		case IDC_SCROLLBAR_HDR_REGAMMA_STEP1:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step1 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Step1, 0, 16);

			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_STEP2:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step2 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Step2, 0, 16);

			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_STEP3:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step3 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Step3, 0, 16);

			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_STEP4:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Step4 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Step4, 0, 16);

			break;
		case IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP1:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1, 0, 16);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP2:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2, 0, 16);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP3:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3, 0, 16);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_HDR_REGAMMA_LUT_STEP4:
			m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4 = iPos;
			LIMIT_RANGE(m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4, 0, 16);
			GenRegammaLut();
			DrawGammaLutCurve();
			break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CHdrRegammaDlg::UpDataUI()
{
	SetDlgItem();
	GenRegammaLut();
	DrawGammaLutCurve();

}

void CHdrRegammaDlg::GenRegammaLut()
{
	double input[m_nREGAMMA_DIST_SCALE];
	double oetf,temp,oetf_nostep;
	double m1 = 2610.0/16384;
	double m2 = 2523.0/4096*128;
	double c1 = 3424.0/4096;
	double c2 = 2413.0/4096*32;
	double c3 = 2392.0/4096*32;
	double a = 0.17883277;
	double b = 0.02372241;
	double c = 1.00429347;

	int step1 = (int)pow(2.0, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step1);   //pow(2, 9);
	int step2 = (int)pow(2.0, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step2);   //pow(2, 14);
	int step3 = (int)pow(2.0, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step3);   //pow(2, 14);
	int step4 = (int)pow(2.0, m_hdrRgData.HdrRgParam[m_nHdrMode].Lut_Step4);   //pow(2, 15);

	int step_list[5] = {0,step1,step1+step2,step1+step2+step3,pow(2.0,16)-1};//pow(2.0,16)-1

	for(int j=1; j < 4; j++){
		if(step_list[j] > step_list[4])
			step_list[j] = step_list[4];
	}
	for (int index = 0; index < m_nREGAMMA_DIST_SCALE; index++)  //m_nREGAMMA_DIST_SCALE = 1025
	{
		if (index <= (m_nREGAMMA_DIST_SCALE / 4))
		{
			input[index] = step1*index;
			indexList[index] = (step_list[1] - step_list[0]) / (m_nREGAMMA_DIST_SCALE / 4) * index;
		}
		else if((index > (m_nREGAMMA_DIST_SCALE / 4)) && (index < (m_nREGAMMA_DIST_SCALE / 2)))
		{
			input[index] = input[index-1] + step2;
			indexList[index] = step_list[1] + (step_list[2] - step_list[1]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE / 4));
		}
		else if((index >= (m_nREGAMMA_DIST_SCALE / 2)) && (index < (m_nREGAMMA_DIST_SCALE * 3 / 4)))
		{
			input[index] = input[index-1] + step3;
			indexList[index] = step_list[2] + (step_list[3] - step_list[2]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE / 2));
		}
		else
		{
			input[index] = input[index-1] + step4;
			indexList[index] = step_list[3] + (step_list[4] - step_list[3]) / (m_nREGAMMA_DIST_SCALE / 4) * (index - (m_nREGAMMA_DIST_SCALE * 3 / 4));
		}
		if(m_nHdrMode == 0){
			oetf = pow((pow(input[index]/(pow(2.0,24)-1),m1)*c2+c1)/(1+c3*pow(input[index]/(pow(2.0,24)-1),m1)),m2)*1023;
			//oetf_nostep = pow((pow(index/1024.0, m1) * c2 + c1) / (1 + c3 * pow(index / 1024.0, m1)), m2) * 1023;
		}
		else if(m_nHdrMode == 1)
		{
			temp = input[index]/(pow(2.0,24)-1);
			if(temp <= 1.0/12)
				oetf = pow((3.0*temp),0.5)*1023;
			else
				oetf = (a*log(temp-b)+c)*1023;
		}
		else
		{
			temp = input[index]/(pow(2.0,24)-1);
			oetf = pow(temp,1.0/2.2)*1023;
		}


		if(oetf > 1023)
		{
			oetf = 1023;
			oetf_nostep = 1023;
		}
		DebugLogPrint("input[%d]%d,oetf: %f", index, input[index], oetf);
		m_hdrRgData.HdrRegammaLut[m_nHdrMode][index] = UINT16(floor(oetf + 0.5));
	}
}

void CHdrRegammaDlg::OnBTNSetValue()
{

	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	SetValue();
}

void CHdrRegammaDlg::OnBTNGetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	GetValue();
	UpDataUI();
}

void CHdrRegammaDlg::GetValue()
{

	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_REGAMMALUT, BSL_CMD_READ_TUNING_MODULE, &m_hdrRgReg, sizeof(HDR_REGAMMA_REG));
	if (nRet != sizeof(HDR_REGAMMA_REG))
	{
		AfxMessageBox("Read HDR ReGamma Parameter Failed!");
		return;
	}
	m_nHdrMode = m_hdrRgReg.RgParam.Hdr_Reg_Type;
	memcpy(&m_hdrRgData.HdrRgParam[m_nHdrMode],&m_hdrRgReg.RgParam,sizeof(HDR_REGAMMA_PARAM));
	memcpy(m_hdrRgData.HdrRegammaLut[m_nHdrMode],m_hdrRgReg.RegammaLut,sizeof(UINT16)*HDR_REGAMMA_LEVEL);
	for (int i = 0;i < HDR_REGAMMA_LEVEL;i++) {
		m_pGamut_conv_para->regamma_lut_t[i] = m_hdrRgReg.RegammaLut[i];
	}
	AfxMessageBox("Read HDR ReGamma Parameter Successed!");
}

void CHdrRegammaDlg::SetValue()
{
	if (m_nHdrMode == 2) {
		m_hdrRgData.HdrRgParam[m_nHdrMode].Hdr_Reg_Type = 5;
	}
	else {
		m_hdrRgData.HdrRgParam[m_nHdrMode].Hdr_Reg_Type = m_nHdrMode;
	}
	memcpy(&m_hdrRgReg.RgParam,&m_hdrRgData.HdrRgParam[m_nHdrMode],sizeof(HDR_REGAMMA_PARAM));
	memcpy(m_hdrRgReg.RegammaLut,m_hdrRgData.HdrRegammaLut[m_nHdrMode],sizeof(UINT16)*HDR_REGAMMA_LEVEL);

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_REGAMMALUT, BSL_CMD_WRITE_TUNING_MODULE, &m_hdrRgReg, sizeof(HDR_REGAMMA_REG));
	if (!bRet)
    {
        AfxMessageBox("Write HDR ReGamma Parameter Failed!");
		return;
    }
	AfxMessageBox("Write HDR ReGamma Parameter Successed!");
}


void CHdrRegammaDlg::OnHotKey(UINT nHotKeyId, UINT nKey1, UINT nKey2)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	m_btnTVCurve.ShowWindow(SW_SHOW);
	CDialog::OnHotKey(nHotKeyId, nKey1, nKey2);
}


void CHdrRegammaDlg::OnBnClickedButtonTvRegCurve()
{
	CHDRCurveLine curveLineDlg;
	curveLineDlg.SetConfig(m_pGamut_conv_para, m_pConfig);
	curveLineDlg.DoModal();
}
