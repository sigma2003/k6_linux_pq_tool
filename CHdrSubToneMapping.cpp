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
// CHdrSubToneMapping.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CHdrSubToneMapping.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
CHdrToneMappingDlg *g_HdrToneMapping;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog

CHdrToneMappingDlg::CHdrToneMappingDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHdrToneMappingDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(UV_Function)

	//}}AFX_DATA_INIT

	g_HdrToneMapping = (CHdrToneMappingDlg *)this;
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.y =  HDR_TMLUT_LEVEL - 1;
	m_dptMax.x = pow(2.0, 24) - 1;
	m_nTM_DIST_SCALE = 1025;
	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = pow(2.0, 24) ;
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

//	memset(&m_hdrTMData, 0, sizeof(m_hdrTMData));
	for (int i=0; i < HDR_SCENE; i++)
	{
		m_hdrTMData.HdrTMParam[i].NormGain = (1<<12)-1;
		m_hdrTMData.HdrTMParam[i].BetaGain1 = 2;
		
		m_hdrTMData.HdrTMParam[i].UseSel = 1;
		m_hdrTMData.HdrTMParam[i].Step1 = 9;
		m_hdrTMData.HdrTMParam[i].Step2 = 14;
		m_hdrTMData.HdrTMParam[i].Step3 = 14;
		m_hdrTMData.HdrTMParam[i].Step4 = 15;
		m_hdrTMData.HdrTMParam[i].TMBypass = 1;
		m_hdrTMData.HdrTMParam[i].TMForceInRange = 0;
		m_hdrTMData.HdrTMParam[i].TMForceRwCur = 1;
		m_hdrTMData.HdrTMParam[i].TMG1 = 4; //Experience value
		m_hdrTMData.HdrTMParam[i].TMG2 = 2;
		m_hdrTMData.HdrTMParam[i].TMG3 = 1;
		m_hdrTMData.HdrTMParam[i].TMG4 = 1;
	}

	InitialPoint();
	GenTMLutNew();
}

CHdrToneMappingDlg::~CHdrToneMappingDlg()
{
	
}

void CHdrToneMappingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHdrToneMappingDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_HDR_TM_SETVALUE, OnBTNSetValue)
	ON_BN_CLICKED(IDC_BTN_HDR_TM_GETVALUE, OnBTNGetValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL CHdrToneMappingDlg::OnInitDialog() 
{
	GetDlgItem(IDC_HDR_TM_CURVE)->GetWindowRect(&m_rectLutCurve);
	this->ScreenToClient(&m_rectLutCurve);
	CDialog::OnInitDialog();
	((CComboBox *)GetDlgItem(IDC_COMBO_TM_SCENE))->AddString(_T("PQ"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_TM_SCENE))->AddString(_T("HLG"));
	//((CComboBox *)GetDlgItem(IDC_COMBO_TM_SCENE))->AddString(_T("HDR10+"));
	((CComboBox *)GetDlgItem(IDC_COMBO_TM_SCENE))->SetCurSel(m_nHdrMode);
	
	//normal region
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_NORM_GAIN))->SetScrollRange(0, 65535, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_BETA_GAIN1))->SetScrollRange(0, 63, TRUE);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_USE_SEL))->SetScrollRange(0, 3, TRUE);

	//step
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP1))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP2))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP3))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP4))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN1))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN2))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN3))->SetScrollRange(0, 16, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN4))->SetScrollRange(0, 16, TRUE);

	DrawMemDC();
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHdrToneMappingDlg::InitialPoint()
{
	CFoldPoint *dptDrop;
	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[0].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = HDR_TMLUT_LEVEL - 1;
	dptDrop->Y = HDR_TMLUT_LEVEL - 1;
	m_DropPtListGamma[0].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[1].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = HDR_TMLUT_LEVEL - 1;
	dptDrop->Y = HDR_TMLUT_LEVEL - 1;
	m_DropPtListGamma[1].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[2].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = HDR_TMLUT_LEVEL - 1;
	dptDrop->Y = HDR_TMLUT_LEVEL - 1;
	m_DropPtListGamma[2].AddTail(dptDrop);

	
	CalcCurve(0);
	CalcCurve(1);
	CalcCurve(2);
	m_bPointInitialed = TRUE;
}

void CHdrToneMappingDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DrawGammaLutCurve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CHdrToneMappingDlg::DrawMemDC()
{
	char szText[256];
	CRect rect, rectCenter, rectText;
	GetDlgItem(IDC_HDR_TM_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_HDR_TM_CURVE)->GetDC();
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
	sprintf(szText, "%d", 1024);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.left, rect.bottom-20, rect.left+20, rect.bottom);
	sprintf(szText, "%d", 0);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.right-30, rect.bottom-18, rect.right, rect.bottom);
	sprintf(szText, "%d", m_nRegionMaxX);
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
	GetDlgItem(IDC_HDR_TM_CURVE)->ReleaseDC(pDC);
}
void CHdrToneMappingDlg::SetConfigList(CList < HDR_CONFIG_FILE_ITEM, HDR_CONFIG_FILE_ITEM&>* pConfigList)
{
	m_pConfigInfos = pConfigList;
	for (int i = 0; i < 3; i++)
	{
		HDR_CONFIG_FILE_ITEM item;
		POSITION pos = m_pConfigInfos->GetHeadPosition();
		if (i < m_pConfigInfos->GetCount()) {
			for (int j = 0;j < i + 1;j++) {
				item = m_pConfigInfos->GetNext(pos);
			}
		}
	
		m_hdrTMData.HdrTMParam[i].NormGain = item.m_hdr_tm_data.HdrTMParam[i].NormGain;
			m_hdrTMData.HdrTMParam[i].BetaGain1 = item.m_hdr_tm_data.HdrTMParam[i].BetaGain1;
			m_hdrTMData.HdrTMParam[i].UseSel = item.m_hdr_tm_data.HdrTMParam[i].UseSel;
			m_hdrTMData.HdrTMParam[i].Step1 = item.m_hdr_tm_data.HdrTMParam[i].Step1;
			m_hdrTMData.HdrTMParam[i].Step2 = item.m_hdr_tm_data.HdrTMParam[i].Step2;
			m_hdrTMData.HdrTMParam[i].Step3 = item.m_hdr_tm_data.HdrTMParam[i].Step3;
			m_hdrTMData.HdrTMParam[i].Step4 = item.m_hdr_tm_data.HdrTMParam[i].Step4;
			m_hdrTMData.HdrTMParam[i].TMBypass = item.m_hdr_tm_data.HdrTMParam[i].TMBypass;
			m_hdrTMData.HdrTMParam[i].TMForceInRange = item.m_hdr_tm_data.HdrTMParam[i].TMForceInRange;
			m_hdrTMData.HdrTMParam[i].TMForceRwCur = item.m_hdr_tm_data.HdrTMParam[i].TMForceRwCur;
			m_hdrTMData.HdrTMParam[i].TMG1 = item.m_hdr_tm_data.HdrTMParam[i].TMG1;
			m_hdrTMData.HdrTMParam[i].TMG2 = item.m_hdr_tm_data.HdrTMParam[i].TMG2;
			m_hdrTMData.HdrTMParam[i].TMG3 = item.m_hdr_tm_data.HdrTMParam[i].TMG3;
			m_hdrTMData.HdrTMParam[i].TMG4 = item.m_hdr_tm_data.HdrTMParam[i].TMG4;
		

	}
}
void CHdrToneMappingDlg::DrawGammaLutCurve()
{

	char szText[256];
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(IDC_HDR_TM_CURVE)->GetDC();
	GetDlgItem(IDC_HDR_TM_CURVE)->GetClientRect(&rect);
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
	dptValue.y = m_hdrTMData.HdrTMLut[m_nHdrMode][0];
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	MemDC.SetTextColor(RGB(255, 255, 255));
	int input[HDR_TMLUT_LEVEL];
	int step1 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step1);   //pow(2, 9);
	int step2 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step2);   //pow(2, 14);
	int step3 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step3);   //pow(2, 14);
	int step4 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step4);   //pow(2, 15);
	double output[HDR_TMLUT_LEVEL];
	for (int index = 0; index < HDR_TMLUT_LEVEL; index++)  //m_nREGAMMA_DIST_SCALE = 1025
	{
		if (index <= (HDR_TMLUT_LEVEL / 4))
		{
			input[index] = step1 * index;
		}
		else if ((index > (HDR_TMLUT_LEVEL / 4)) && (index <= (HDR_TMLUT_LEVEL / 2)))
		{
			input[index] = input[index - 1] + step2;
		}
		else if ((index > (HDR_TMLUT_LEVEL / 2)) && (index <= (HDR_TMLUT_LEVEL * 3 / 4)))
		{
			input[index] = input[index - 1] + step3;
		}
		else
		{
			input[index] = input[index - 1] + step4;
		}
		output [index] = (input[index] / (pow(2.0, 24) - 1))* (m_hdrTMData.HdrTMLut[m_nHdrMode][index] / pow(2.0, 6))* (m_hdrTMData.HdrTMParam->NormGain / pow(2.0, 12))* (m_hdrTMData.HdrTMParam->BetaGain1 / pow(2.0, 2)) * 1023;
		if (output[index] > 1024) {
			output[index] = 1024;
		}
		output[index] = UINT16(floor(output[index] + 0.5));
	}
	for (i = 0 ; i < HDR_TMLUT_LEVEL ; i++)
	{
		dptValue.x = input[i];
		dptValue.y = output[i];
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
				sprintf(szText, "(%d, %d)", ROUND(dptValue.x), ROUND(dptValue.y));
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
		sprintf(szText, "(%d, %d)", ROUND(m_dptCursor.x), ROUND(m_dptCursor.y));
		MemDC.DrawText(szText, rectCenter, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	}
	MemDC.SelectObject(ppenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_HDR_TM_CURVE)->ReleaseDC(pDC);
}

BOOL CHdrToneMappingDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

void CHdrToneMappingDlg::GetDropPtPos()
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

BOOL CHdrToneMappingDlg::GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance)
{
	BOOL bResult = FALSE;
	int i;
	int nMin = nTolerance+1;
	int nRangeMin = nPointX-5;
	int nRangeMax = nPointX+5;
	for (i = nRangeMin; i <= nRangeMax; i++)
	{
		if (i>=0 && i<=HDR_TMLUT_LEVEL && bPointEnable[i])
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

void CHdrToneMappingDlg::CheckPoint(BOOL bAddPoint)
{

	int nPointX = ROUND(m_dptCursor.x);
	double dPointY;

	switch(m_nCurveSelect)
	{
	case W_CURVE:
		dPointY = m_hdrTMData.HdrTMLut[m_nHdrMode][nPointX];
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
				m_dYStartGamma = m_hdrTMData.HdrTMLut[m_nHdrMode][m_nPointSelect];
				m_bDropPointFlag = TRUE;
			}	
		}
		break;
	}
}

void CHdrToneMappingDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	GetDlgItem(IDC_HDR_TM_CURVE)->GetWindowRect(&m_rectLutCurve);
	ScreenToClient(m_rectLutCurve);

	if (m_rectLutCurve.PtInRect(point)) // Gamma table
	{
		m_ptDropStart = point;
		m_bMouseDown = TRUE;
		CalcCursorPoint(point);
		memcpy(&m_dptDropStart, &m_dptCursor, sizeof(DPOINT));
		//CheckPoint(FALSE);
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CHdrToneMappingDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectLutCurve.PtInRect(point)) // Gamma table
	{
		CalcCursorPoint(point);
		//CheckPoint(TRUE);
		m_bDropPointFlag = FALSE;
	}	
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CHdrToneMappingDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	//if (m_bMouseDown && m_bDropPointFlag && m_bMouseMoved)
		//AddQueue();
	m_bMouseDown = FALSE;
	m_bDropPointFlag = FALSE;
	m_bMouseMoved = FALSE;
	DrawGammaLutCurve();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CHdrToneMappingDlg::OnMouseMove(UINT nFlags, CPoint point) 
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
				//m_nRegionMinX -= (m_ptDropEnd.x-m_ptDropStart.x);
				//m_nRegionMinY += (m_ptDropEnd.y-m_ptDropStart.y);
				
				//if (m_nRegionMinX < 0) m_nRegionMinX = 0;
				//if (m_nRegionMinY < 0) m_nRegionMinY = 0;
				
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

void CHdrToneMappingDlg::CalcCursorPoint(CPoint &point)
{
	CRect rect, rectCenter;
	GetDlgItem(IDC_HDR_TM_CURVE)->GetClientRect(&rect);
	rectCenter.SetRect(rect.left+40 + 20, rect.top+40 + 20, rect.right+40 - 20, rect.bottom+40 - 20);
	DPOINT dptMin, dptMax;
	dptMin.x = m_nRegionMinX;
	dptMax.x = m_nRegionMaxX;
	dptMin.y = m_nRegionMinY;
	dptMax.y = m_nRegionMaxY;	
	TransferValuePoint(&m_dptCursor, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);
}

void CHdrToneMappingDlg::AddPoint(int nIndex)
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
					dptDrop->Y = m_hdrTMData.HdrTMLut[m_nHdrMode][nIndex];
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

void CHdrToneMappingDlg::CalcCurve(INT HdrMode)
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
		m_hdrTMData.HdrTMLut[HdrMode][(int)dptGamma->X] = INT(dptGamma->Y);
		if (m_hdrTMData.HdrTMLut[HdrMode][(int)dptGamma->X] < 0) m_hdrTMData.HdrTMLut[HdrMode][(int)dptGamma->X] = 0;
		else if (m_hdrTMData.HdrTMLut[HdrMode][(int)dptGamma->X] > HDR_TMLUT_LEVEL-1) m_hdrTMData.HdrTMLut[HdrMode][(int)dptGamma->X] = HDR_TMLUT_LEVEL-1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();	
}

void CHdrToneMappingDlg::OnRButtonDown(UINT nFlags, CPoint point) 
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

BOOL CHdrToneMappingDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_TM_SCENE)
		{
			m_nHdrMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			DrawGammaLutCurve();
			SetDlgItem();
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_TM_BYPASS)
		{
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMBypass = ((CButton*)GetDlgItem(IDC_CHECK_TM_BYPASS))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_TM_FORCE_IN_RANGE)
		{
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMForceInRange = ((CButton*)GetDlgItem(IDC_CHECK_TM_FORCE_IN_RANGE))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_TM_FORCE_RW_CUR)
		{
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMForceRwCur = ((CButton*)GetDlgItem(IDC_CHECK_TM_FORCE_RW_CUR))->GetCheck();
		}
	break;
	case EN_CHANGE:
		switch(nCtrlID)
		{
		case IDC_EDIT_TM_NORM_GAIN:
			m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_NORM_GAIN))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain);
			break;
		case IDC_EDIT_TM_BETA_GAIN1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_BETA_GAIN1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1);
			break;
		case IDC_EDIT_TM_USE_SEL:
			m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_USE_SEL))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel);
			break;
		case IDC_EDIT_TM_STEP1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step1);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_STEP2:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step2 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP2))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step2);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_STEP3:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step3 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP3))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step3);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_STEP4:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step4 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP4))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step4);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_GAIN1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_GAIN2:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN2))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_GAIN3:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN3))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_EDIT_TM_GAIN4:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4 = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN4))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CHdrToneMappingDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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

		if(pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_TM_NORM_GAIN || pScrollBar->GetDlgCtrlID() == IDC_SCROLLBAR_TM_BETA_GAIN1)
		{
			SCROLLINFO si;
			memset(&si, 0, sizeof(SCROLLINFO));
			si.cbSize = sizeof(SCROLLINFO);
			pScrollBar->GetScrollInfo(&si);
			iPos = si.nTrackPos;	
		}
		else	
		{
			iPos=nPos;
		}

		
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
		case IDC_SCROLLBAR_TM_NORM_GAIN:
			m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain, 0, 65535);
			break;

		case IDC_SCROLLBAR_TM_BETA_GAIN1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1, 0, 63);
			break;

		case IDC_SCROLLBAR_TM_USE_SEL:
			m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel, 0, 3);
			break;

		case IDC_SCROLLBAR_TM_STEP1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step1 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].Step1, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_STEP2:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step2 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].Step2, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_STEP3:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step3 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].Step3, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_STEP4:
			m_hdrTMData.HdrTMParam[m_nHdrMode].Step4 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].Step4, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
		case IDC_SCROLLBAR_TM_GAIN1:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_GAIN2:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_GAIN3:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;

		case IDC_SCROLLBAR_TM_GAIN4:
			m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4 = iPos;
			LIMIT_RANGE(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4, 0, 16);
			GenTMLutNew();
			DrawGammaLutCurve();
			break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CHdrToneMappingDlg::SetDlgItem()
{

	//TM CHECK
	((CButton*)GetDlgItem(IDC_CHECK_TM_BYPASS))->SetCheck(m_hdrTMData.HdrTMParam[m_nHdrMode].TMBypass);
	((CButton*)GetDlgItem(IDC_CHECK_TM_FORCE_IN_RANGE))->SetCheck(m_hdrTMData.HdrTMParam[m_nHdrMode].TMForceInRange);
	((CButton*)GetDlgItem(IDC_CHECK_TM_FORCE_RW_CUR))->SetCheck(m_hdrTMData.HdrTMParam[m_nHdrMode].TMForceRwCur);


	//normal region
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_NORM_GAIN))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain);
	SetDlgItemInt(IDC_EDIT_TM_NORM_GAIN, m_hdrTMData.HdrTMParam[m_nHdrMode].NormGain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_BETA_GAIN1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1);
	SetDlgItemInt(IDC_EDIT_TM_BETA_GAIN1, m_hdrTMData.HdrTMParam[m_nHdrMode].BetaGain1);
	
	//step
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_USE_SEL))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel);
	SetDlgItemInt(IDC_EDIT_TM_USE_SEL, m_hdrTMData.HdrTMParam[m_nHdrMode].UseSel);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step1);
	SetDlgItemInt(IDC_EDIT_TM_STEP1, m_hdrTMData.HdrTMParam[m_nHdrMode].Step1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP2))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step2);
	SetDlgItemInt(IDC_EDIT_TM_STEP2, m_hdrTMData.HdrTMParam[m_nHdrMode].Step2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP3))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step3);
	SetDlgItemInt(IDC_EDIT_TM_STEP3, m_hdrTMData.HdrTMParam[m_nHdrMode].Step3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_STEP4))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].Step4);
	SetDlgItemInt(IDC_EDIT_TM_STEP4, m_hdrTMData.HdrTMParam[m_nHdrMode].Step4);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN1))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1);
	SetDlgItemInt(IDC_EDIT_TM_GAIN1, m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN2))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2);
	SetDlgItemInt(IDC_EDIT_TM_GAIN2, m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN3))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3);
	SetDlgItemInt(IDC_EDIT_TM_GAIN3, m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_TM_GAIN4))->SetScrollPos(m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4);
	SetDlgItemInt(IDC_EDIT_TM_GAIN4, m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4);

}

void CHdrToneMappingDlg::UpDataUI()
{
	DrawGammaLutCurve();
	SetDlgItem();
}

void CHdrToneMappingDlg::GenTMLutNew()
{
    #define DIST_TONE_SCALE 1024
	int input;
	int output = 0;
	int data;
	int step_min;
	int index;
	int step1 = m_hdrTMData.HdrTMParam[m_nHdrMode].Step1; //pow(2, 9);
	int step2 = m_hdrTMData.HdrTMParam[m_nHdrMode].Step2; //pow(2, 14);
	int step3 = m_hdrTMData.HdrTMParam[m_nHdrMode].Step3;//pow(2, 14);
	int step4 = m_hdrTMData.HdrTMParam[m_nHdrMode].Step4; //pow(2, 15);
	int scale = 0;
	int slope[4] = { 0 };
	int gain[4] = { 0 };
	int tm_gain[4] = { 0 };
	int section[4] = { 0 };
	step_min = (step1 <= step2) ? step1 : step2;
	step_min = (step_min <= step3) ? step_min : step3;
	step_min = (step_min <= step4) ? step_min : step4;
	if (m_hdrTMData.HdrTMParam->BetaGain1 < 1)
	{
		m_hdrTMData.HdrTMParam->BetaGain1 = 1;
	}
	else if (m_hdrTMData.HdrTMParam->BetaGain1 > 63)
	{
		m_hdrTMData.HdrTMParam->BetaGain1 = 63;
	}
	step1 = 1 << (step1 - step_min);
	step2 = 1 << (step2 - step_min);
	step3 = 1 << (step3 - step_min);
	step4 = 1 << (step4 - step_min);
	gain[0] = m_hdrTMData.HdrTMParam->TMG1 << 8;
	gain[1] = m_hdrTMData.HdrTMParam->TMG2 << 8;
	gain[2] = m_hdrTMData.HdrTMParam->TMG3 << 8;
	gain[3] = m_hdrTMData.HdrTMParam->TMG4 << 8;

	scale = 0x100 / m_hdrTMData.HdrTMParam->BetaGain1;

	tm_gain[0] = gain[0] / m_hdrTMData.HdrTMParam->BetaGain1;
	tm_gain[1] = gain[1] / m_hdrTMData.HdrTMParam->BetaGain1;
	tm_gain[2] = gain[2] / m_hdrTMData.HdrTMParam->BetaGain1;
	tm_gain[3] = gain[3] / m_hdrTMData.HdrTMParam->BetaGain1;

	section[0] = step1 * (DIST_TONE_SCALE / 4);
	section[1] = (step1 + step2) * (DIST_TONE_SCALE / 4);
	section[2] = (step1 + step2 + step3) * (DIST_TONE_SCALE / 4);
	section[3] = (step1 + step2 + step3 + step4) * (DIST_TONE_SCALE / 4);

	slope[0] = tm_gain[0];
	slope[1] = (section[1] * tm_gain[1] - section[0] * tm_gain[0])/(section[1]-section[0]);
	slope[2] = (section[2] * tm_gain[2] - section[1] * tm_gain[1]) / (section[2] - section[1]);
	slope[3] = (section[3] * tm_gain[3] - section[2] * tm_gain[2]) / (section[3] - section[2]);
	m_hdrTMData.HdrTMLut[m_nHdrMode][0] = 0;
	for (int index = 1; index <= DIST_TONE_SCALE; index++)
	{
		if (index <= DIST_TONE_SCALE / 4)
		{
			input = step1 * index;
			output = input * slope[0] / scale;
			data = output * scale / input;
		}
		else if ((index > (DIST_TONE_SCALE / 4)) && (index <= (DIST_TONE_SCALE / 2)))
		{
			input = step1 * (DIST_TONE_SCALE / 4) + step2 * (index - (DIST_TONE_SCALE / 4));
			output = ((input - section[0]) * slope[1] + section[0] * tm_gain[0]) / scale;
			data = output * scale / input;
		}
		else if ((index > (DIST_TONE_SCALE / 2)) && (index <= (DIST_TONE_SCALE * 3 / 4)))
		{
			input = (step1 + step2) * (DIST_TONE_SCALE / 4) + step3 * (index - (DIST_TONE_SCALE / 2));
			output = ((input - section[1]) * slope[2] + section[1] * tm_gain[1]) / scale;
			data = output * scale / input;
		}
		else
		{
			input = (step1 + step2 + step3) * (DIST_TONE_SCALE / 4) + step4 * (index - (DIST_TONE_SCALE * 3 / 4));
			output = ((input - section[2]) * slope[3] + section[2] * tm_gain[2]) / scale;
		}
		m_hdrTMData.HdrTMLut[m_nHdrMode][index] = data;
	}
	int test = m_hdrTMData.HdrTMLut[m_nHdrMode][0] = 0;
}
/*void CHdrToneMappingDlg::GenTMLut()
{
	double input;
	long Y;
	double output, remap;
	float gamma;	
	
	int step1 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step1);   //pow(2, 9);
	int step2 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step2);   //pow(2, 14);
	int step3 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step3);   //pow(2, 14);
	int step4 = (int)pow(2.0, m_hdrTMData.HdrTMParam[m_nHdrMode].Step4);   //pow(2, 15);
	long total = (int)pow(2.0, 24) - 1; //(step1+step2+step3+step4) * (Regamma_dist_scale/4);
	
	gamma = float(0.4);
	
	for (int index = 0; index < m_nTM_DIST_SCALE; index++)
	{
		if (index <= (m_nTM_DIST_SCALE / 4))
		{
			input = step1*index;
		}
		else if((index > (m_nTM_DIST_SCALE / 4)) && (index <= (m_nTM_DIST_SCALE / 2)))
		{
			input = step1*(m_nTM_DIST_SCALE / 4) + step2*(index - (m_nTM_DIST_SCALE / 4));
		}
		else if((index > (m_nTM_DIST_SCALE / 2)) && (index <= (m_nTM_DIST_SCALE * 3 / 4)))
		{
			input = (step1 + step2)*(m_nTM_DIST_SCALE / 4) + step3*(index - (m_nTM_DIST_SCALE / 2));
		}
		else
		{
			input = (step1 + step2 + step3)*(m_nTM_DIST_SCALE / 4) + step4 * (index - (m_nTM_DIST_SCALE * 3 / 4));
		}
		
		if(input >= total)
		{
			remap = total;
		}
		else
		{
			remap = input;
		}
		output = pow(double(remap/total), double(1/gamma)) * 1024;
		
		if(output > 1024)
		{
			output = 1024;
		}
		Y = long(floor(output + 0.5));
		
		m_hdrTMData.HdrTMLut[m_nHdrMode][index] = int(Y);	
	}
	m_hdrTMData.HdrTMParam[m_nHdrMode].TMG1 = 4; //Experience value
	m_hdrTMData.HdrTMParam[m_nHdrMode].TMG2 = 2;
	m_hdrTMData.HdrTMParam[m_nHdrMode].TMG3 = 1;
	m_hdrTMData.HdrTMParam[m_nHdrMode].TMG4 = 1;

}*/

void CHdrToneMappingDlg::OnBTNSetValue()
{
	if (g_bThreadRunning) return;

	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	SetValue();
}

void CHdrToneMappingDlg::OnBTNGetValue()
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
void CHdrToneMappingDlg::GetValue()
{
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_TMLUT, BSL_CMD_READ_TUNING_MODULE, &tmReg, sizeof(tmReg));
	if (nRet != sizeof(tmReg))
	{
		AfxMessageBox("Read HDR ToneMapping Param Failed!");
		return;
	}
	memcpy(&m_hdrTMData.HdrTMParam[m_nHdrMode],&tmReg.HdrTMParam,sizeof(tmReg.HdrTMParam));
	nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_TM_LUT_DATA, BSL_CMD_READ_TUNING_MODULE, &m_hdrTmLutData, sizeof(m_hdrTmLutData));
	if (nRet != sizeof(m_hdrTmLutData))
	{
		AfxMessageBox("Read HDR TM LUT DATA Failed!");
		return;
	}
	for (int i = 0;i < 1025;i++) {
		m_hdrTMData.HdrTMLut[m_nHdrMode][i] = m_hdrTmLutData.HdrTMLut[i];
	}
	//memcpy(m_hdrTMData.HdrTMLut[m_nHdrMode], m_hdrTmLutData.HdrTMLut, sizeof(m_hdrTmLutData));

	AfxMessageBox("Read HDR ToneMapping Param Successed!");
}

void CHdrToneMappingDlg::SetValue()
{
	BOOL bRet = 0;
	//memset(&tmReg,0,sizeof(tmReg));
	memcpy(&tmReg.HdrTMParam,&m_hdrTMData.HdrTMParam[m_nHdrMode],sizeof(tmReg.HdrTMParam));
	bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_TMLUT, BSL_CMD_WRITE_TUNING_MODULE, &tmReg, sizeof(tmReg));
	if (!bRet)
	{
		AfxMessageBox("Write HDR ToneMapping Param Failed!");
		return;
	}
	for (int i = 0;i < 1025;i++) {
		DebugLogPrint("wanyc_tm:read i=%d\n", m_hdrTMData.HdrTMLut[m_nHdrMode][i]);
	}
	for (int i = 0;i < 1025;i++) {
		m_hdrTmLutData.HdrTMLut[i] = m_hdrTMData.HdrTMLut[m_nHdrMode][i];
	}
	//memcpy(m_hdrTmLutData.HdrTMLut, m_hdrTMData.HdrTMLut[m_nHdrMode], sizeof(m_hdrTmLutData.HdrTMLut));
	bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_TM_LUT_DATA, BSL_CMD_WRITE_TUNING_MODULE, &m_hdrTmLutData, sizeof(m_hdrTmLutData));
	if (!bRet)
	{
		AfxMessageBox("Write HDR ToneMapping tm lut data Failed!");
		return;
	}
	for (int i = 0;i < 1025;i++) {
		DebugLogPrint("wanyc_tm:i=%d\n", m_hdrTmLutData.HdrTMLut[i]);
	}

	AfxMessageBox("Write HDR ToneMapping Param Successed!");
}
