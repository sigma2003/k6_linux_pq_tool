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
#include "CHdrSubDegamma.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFrmConnect *g_CFrmConnect;
CHdrDegammaDlg *g_HdrDegamma;
/////////////////////////////////////////////////////////////////////////////
// HDR dialog


CHdrDegammaDlg::CHdrDegammaDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHdrDegammaDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(UV_Function)

	//}}AFX_DATA_INIT

	g_HdrDegamma = (CHdrDegammaDlg *)this;
	m_dptMin.x = m_dptMin.y = 0;
	m_dptMax.x = m_dptMax.y = GAMMA_LEVEL_TOTAL - 1;

	m_nRegionMinX = 0;
	m_nRegionMinY = 0;
	m_nRegionMaxX = 1023;
	m_nRegionMaxY = 1023;
	m_bMouseDown = FALSE;
	memset(&m_dptCursor, 0, sizeof(m_dptCursor));
	memset(m_bPointEnableGamma, 0, sizeof(m_bPointEnableGamma));
	m_nCurveSelect = W_CURVE;
	m_nPointSelect = -1;
	m_bDropPointFlag = FALSE;

	m_hdrDgData.m_bDegamma_Bypass = TRUE;
	m_bMouseMoved = FALSE;
	m_nHdrMode = 0;
	m_bPointInitialed = FALSE;
	m_bPointEnableGamma[0][0] = TRUE;
	m_bPointEnableGamma[0][1023] = TRUE;
	m_bPointEnableGamma[1][0] = TRUE;
	m_bPointEnableGamma[1][1023] = TRUE;
	m_bPointEnableGamma[2][0] = TRUE;
	m_bPointEnableGamma[2][1023] = TRUE;

	InitialPoint();
	
}

CHdrDegammaDlg::~CHdrDegammaDlg()
{
	
}

void CHdrDegammaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHdrDegammaDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDBLCLK()
	ON_BN_CLICKED(IDC_BTN_HDR_DEGAMMA_SETVALUE, OnBTNSetValue)
	ON_BN_CLICKED(IDC_BTN_HDR_DEGAMMA_GETVALUE, OnBTNGetValue)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers


BOOL CHdrDegammaDlg::OnInitDialog() 
{
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetWindowRect(&m_rectLutCurve);
	this->ScreenToClient(&m_rectLutCurve);
	CDialog::OnInitDialog();
	((CComboBox *)GetDlgItem(IDC_COMBO_DEGAMMA_SCENE))->AddString(_T("PQ"));
	((CComboBox *)GetDlgItem(IDC_COMBO_DEGAMMA_SCENE))->AddString(_T("HLG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_DEGAMMA_SCENE))->AddString(_T("HDR10+"));
	((CComboBox*)GetDlgItem(IDC_COMBO_DEGAMMA_SCENE))->SetCurSel(m_nHdrMode);
	DrawMemDC();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CHdrDegammaDlg::InitialPoint()
{
	CFoldPoint *dptDrop;
	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[0].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListGamma[0].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[1].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListGamma[1].AddTail(dptDrop);

	dptDrop = new CFoldPoint;
	dptDrop->X = 0;
	dptDrop->Y = 0;
	m_DropPtListGamma[2].AddHead(dptDrop);
	dptDrop = new CFoldPoint;
	dptDrop->X = 1023;
	dptDrop->Y = 1023;
	m_DropPtListGamma[2].AddTail(dptDrop);

	
	CalcCurve(0);
	CalcCurve(1);
	CalcCurve(2);
	m_bPointInitialed = TRUE;
}

void CHdrDegammaDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	DrawGammaLutCurve();
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CHdrDegammaDlg::DrawMemDC()
{
	char szText[256];
	CRect rect, rectCenter, rectText;
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetDC();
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
	sprintf_s(szText, "%d", 1023);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.left, rect.bottom-20, rect.left+20, rect.bottom);
	sprintf_s(szText, "%d", 0);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);

	rectText.SetRect(rect.right-30, rect.bottom-18, rect.right, rect.bottom);
	sprintf_s(szText, "%d", 1023);
	m_MemDCGammaLut.DrawText(szText, rectText, DT_CENTER | DT_SINGLELINE);
	
	m_MemDCGammaLut.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDCGammaLut.SetBkMode(TRANSPARENT);
	m_MemDCGammaLut.SelectObject(&penGrayVirtual);
	for (INT i=1; i<16; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/16);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/16);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/16, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/16, rectCenter.bottom);
	}
	
	m_MemDCGammaLut.SelectObject(&penGrayLightVirtual);
	for (int i=1; i<4; i++)
	{
		m_MemDCGammaLut.MoveTo(rectCenter.left, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/4);
		m_MemDCGammaLut.LineTo(rectCenter.right, rectCenter.bottom - (rectCenter.bottom-rectCenter.top)*i/4);
		m_MemDCGammaLut.MoveTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/4, rectCenter.top);
		m_MemDCGammaLut.LineTo(rectCenter.left + (rectCenter.right - rectCenter.left)*i/4, rectCenter.bottom);
	}
	
	m_MemDCGammaLut.SelectObject(ppenOld);	
	m_MemDCGrid.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDCGammaLut, 0, 0, SRCCOPY);   //copy grid for SCurve and 
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->ReleaseDC(pDC);
}

void CHdrDegammaDlg::DrawGammaLutCurve()
{
	char szText[256];
	int i;
	CPoint pt;
	DPOINT dptValue, dptMax, dptMin;
	CRect rect, rectCenter, rectText;
	CDC* pDC=GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetDC();
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetClientRect(&rect);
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
	dptValue.y = m_hdrDgData.HdrDegammaLut[m_nHdrMode][0];
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	MemDC.SetTextColor(RGB(255, 255, 255));
	for (i = 0 ; i < GAMMA_LEVEL_TOTAL ; i++)
	{
		dptValue.x = (double)i;
		dptValue.y = m_hdrDgData.HdrDegammaLut[m_nHdrMode][i];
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
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->ReleaseDC(pDC);
}

BOOL CHdrDegammaDlg::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CDialog::PreTranslateMessage(pMsg);
}

void CHdrDegammaDlg::GetDropPtPos()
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

BOOL CHdrDegammaDlg::GetXMatch(int &nPointX, BOOL *bPointEnable, int nTolerance)
{
	BOOL bResult = FALSE;
	int i;
	int nMin = nTolerance+1;
	int nRangeMin = nPointX-5;
	int nRangeMax = nPointX+5;
	for (i = nRangeMin; i <= nRangeMax; i++)
	{
		if (i>=0 && i<=GAMMA_LEVEL_TOTAL && bPointEnable[i])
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

void CHdrDegammaDlg::CheckPoint(BOOL bAddPoint)
{
	int nPointX = ROUND(m_dptCursor.x);
	double dPointY;

	switch(m_nCurveSelect)
	{
	case W_CURVE:
		dPointY = m_hdrDgData.HdrDegammaLut[m_nHdrMode][nPointX];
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
				m_dYStartGamma = m_hdrDgData.HdrDegammaLut[m_nHdrMode][m_nPointSelect];
				m_bDropPointFlag = TRUE;
			}	
		}
		break;
	}
}

void CHdrDegammaDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetWindowRect(&m_rectLutCurve);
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

void CHdrDegammaDlg::OnLButtonDblClk(UINT nFlags, CPoint point) 
{
	if (m_rectLutCurve.PtInRect(point)) // Gamma table
	{
		CalcCursorPoint(point);
		CheckPoint(TRUE);
		m_bDropPointFlag = FALSE;
	}	
	CDialog::OnLButtonDblClk(nFlags, point);
}

void CHdrDegammaDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	//if (m_bMouseDown && m_bDropPointFlag && m_bMouseMoved)
		//AddQueue();
	m_bMouseDown = FALSE;
	m_bDropPointFlag = FALSE;
	m_bMouseMoved = FALSE;
	DrawGammaLutCurve();
	
	CDialog::OnLButtonUp(nFlags, point);
}

void CHdrDegammaDlg::OnMouseMove(UINT nFlags, CPoint point) 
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

void CHdrDegammaDlg::CalcCursorPoint(CPoint &point)
{
	CRect rect, rectCenter;
	GetDlgItem(IDC_HDR_DEGAMMA_CURVE)->GetClientRect(&rect);
	rectCenter.SetRect(rect.left+40 + 20, rect.top+40 + 20, rect.right+40 - 20, rect.bottom+40 - 20);
	DPOINT dptMin, dptMax;
	dptMin.x = m_nRegionMinX;
	dptMax.x = m_nRegionMaxX;
	dptMin.y = m_nRegionMinY;
	dptMax.y = m_nRegionMaxY;	
	TransferValuePoint(&m_dptCursor, dptMin, dptMax, &point, rectCenter, POINT_TO_VALUE);
}

void CHdrDegammaDlg::AddPoint(int nIndex)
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
					dptDrop->Y = m_hdrDgData.HdrDegammaLut[m_nHdrMode][nIndex];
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

void CHdrDegammaDlg::CalcCurve(INT HdrMode)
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
		m_hdrDgData.HdrDegammaLut[HdrMode][(int)dptGamma->X] = INT(dptGamma->Y);
		if (m_hdrDgData.HdrDegammaLut[HdrMode][(int)dptGamma->X] < 0) m_hdrDgData.HdrDegammaLut[HdrMode][(int)dptGamma->X] = 0;
		else if (m_hdrDgData.HdrDegammaLut[HdrMode][(int)dptGamma->X] > GAMMA_LEVEL_TOTAL-1) m_hdrDgData.HdrDegammaLut[HdrMode][(int)dptGamma->X] = GAMMA_LEVEL_TOTAL-1;
		free(dptGamma);
	}
	GammaPtList.RemoveAll();	
}

void CHdrDegammaDlg::OnRButtonDown(UINT nFlags, CPoint point) 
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

BOOL CHdrDegammaDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_DEGAMMA_SCENE)
		{
			m_nHdrMode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			DrawGammaLutCurve();
		}
		break;
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_HDR_DEGAMMA_BYPASS)
		{
			m_hdrDgData.m_bDegamma_Bypass = ((CButton*)GetDlgItem(IDC_CHECK_HDR_DEGAMMA_BYPASS))->GetCheck();
		}

		break;
	break;

	}
	return CDialog::OnCommand(wParam, lParam);
}

void CHdrDegammaDlg::UpDataUI()
{
	DrawGammaLutCurve();
	((CButton*)GetDlgItem(IDC_CHECK_HDR_DEGAMMA_BYPASS))->SetCheck(m_hdrDgData.m_bDegamma_Bypass);
}

void CHdrDegammaDlg::OnBTNSetValue()
{

	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	SetValue();
}

void CHdrDegammaDlg::OnBTNGetValue()
{
	if (g_bThreadRunning) return;
	
	if (!g_CFrmConnect->m_bTvConnect)
	{
		AfxMessageBox("Please connect TV first.");
		return;
	}
	GetValue();

}

void CHdrDegammaDlg::SetValue()
{
	g_CFrmConnect->WriteRegByAddr(reg_hdr_rd10, (g_CFrmConnect->ReadRegByAddr(reg_hdr_rd10) & 0xffffffdf) + (m_hdrDgData.m_bDegamma_Bypass << 9));
    BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_HDR_DEGAMMALUT, BSL_CMD_WRITE_TUNING_MODULE, &m_hdrDgData.HdrDegammaLut[m_nHdrMode], sizeof(m_hdrDgData.HdrDegammaLut[m_nHdrMode]));
	if (!bRet)
    {
        AfxMessageBox("Write HDR DegammaLut Parameter Failed!");
    }
}

void CHdrDegammaDlg::GetValue()
{
	m_hdrDgData.m_bDegamma_Bypass = ((g_CFrmConnect->ReadRegByAddr(reg_hdr_rd10)) & 0x00000020) >> 9;
	INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_HDR_DEGAMMALUT, BSL_CMD_READ_TUNING_MODULE, &m_hdrDgData.HdrDegammaLut[m_nHdrMode], sizeof(m_hdrDgData.HdrDegammaLut[m_nHdrMode]));
	if (nRet != sizeof(m_hdrDgData.HdrDegammaLut[m_nHdrMode]))
    {
        AfxMessageBox("Read HDR DegammaLut Parameter Failed!");
		return;
    }
	UpDataUI();
}