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
// CMe10SubPsadNormDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe10Dlg.h"
#include "CMe10SubPsadNormDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMemcSubMe10Dlg *g_pMemcMe10;

/////////////////////////////////////////////////////////////////////////////
// CMe10SubPsadNormDlg dialog

CMe10SubPsadNormDlg::CMe10SubPsadNormDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMe10SubPsadNormDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMe10SubPsadNormDlg)
	//}}AFX_DATA_INIT
	m_dptMin.x = 0;
	m_dptMin.y = 0;
	m_dptMax.x = 1023;
	m_dptMax.y = 1023;
	m_bMouseDown = FALSE;
	g_nSelectPointType = SELECT_TYPE_XY1;
}

void CMe10SubPsadNormDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMe10SubPsadNormDlg)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMe10SubPsadNormDlg, CDialog)
	//{{AFX_MSG_MAP(CMe10SubPsadNormDlg)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMe10SubPsadNormDlg message handlers

BOOL CMe10SubPsadNormDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->GetWindowRect(&m_rectPsadNormCurve);
	m_rectFullCurve = m_rectPsadNormCurve;
	m_rectPsadNormCurve.SetRect(m_rectFullCurve.left+20, m_rectFullCurve.top+20, m_rectFullCurve.left+20+512, m_rectFullCurve.top+20+512);
	this->ScreenToClient(&m_rectPsadNormCurve);
	this->ScreenToClient(&m_rectFullCurve);
	DrawMemDC();
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMe10SubPsadNormDlg::SetDlgItem() 
{
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_X1, g_pMemcMe10->m_MemcMe10Param.psad_norm_x1);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_X2, g_pMemcMe10->m_MemcMe10Param.psad_norm_x2);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_X3, g_pMemcMe10->m_MemcMe10Param.psad_norm_x3);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_X4, g_pMemcMe10->m_MemcMe10Param.psad_norm_x4);

	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_Y1, g_pMemcMe10->m_MemcMe10Param.psad_norm_y1);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_Y2, g_pMemcMe10->m_MemcMe10Param.psad_norm_y2);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_Y3, g_pMemcMe10->m_MemcMe10Param.psad_norm_y3);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_Y4, g_pMemcMe10->m_MemcMe10Param.psad_norm_y4);

	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_SLOPE1, g_pMemcMe10->m_MemcMe10Param.psad_norm_slope1);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_SLOPE2, g_pMemcMe10->m_MemcMe10Param.psad_norm_slope2);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_NORM_SLOPE3, g_pMemcMe10->m_MemcMe10Param.psad_norm_slope3);
}

BOOL CMe10SubPsadNormDlg::CalculateSlope()
{
	DOUBLE Slope1, Slope2, Slope3;

	Slope1 = ((ceil(m_dptXy2.y) - ceil(m_dptXy1.y)) / (ceil(m_dptXy2.x) - ceil(m_dptXy1.x))) * pow(2.0, ME1_PSAD_NORM_GAIN_SHIFT_BIT);
	Slope2 = ((ceil(m_dptXy3.y) - ceil(m_dptXy2.y)) / (ceil(m_dptXy3.x) - ceil(m_dptXy2.x))) * pow(2.0, ME1_PSAD_NORM_GAIN_SHIFT_BIT);
	Slope3 = ((ceil(m_dptXy4.y) - ceil(m_dptXy3.y)) / (ceil(m_dptXy4.x) - ceil(m_dptXy3.x))) * pow(2.0, ME1_PSAD_NORM_GAIN_SHIFT_BIT);
	if(Slope1 < -16384 || Slope1 >16384 || Slope2 < -16384 || Slope2 >16384 || Slope3 < -16384 || Slope3 >16384)
	{
		return FALSE;
	}
    else
	{
		g_pMemcMe10->m_MemcMe10Param.psad_norm_slope1 = UINT16(Slope1 +  (Slope1<0 ? 32768 : 0));
		g_pMemcMe10->m_MemcMe10Param.psad_norm_slope2 = UINT16(Slope2 +  (Slope2<0 ? 32768 : 0));
		g_pMemcMe10->m_MemcMe10Param.psad_norm_slope3 = UINT16(Slope3 +  (Slope3<0 ? 32768 : 0));
		return TRUE;
	}
}

BOOL CMe10SubPsadNormDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam==VK_UP || pMsg->wParam==VK_DOWN || pMsg->wParam==VK_RIGHT || pMsg->wParam==VK_LEFT)
		{
			m_dptXy1.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x1;
			m_dptXy1.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y1;
			m_dptXy2.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x2;
			m_dptXy2.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y2;
			m_dptXy3.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x3;
			m_dptXy3.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y3;
			m_dptXy4.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x4;
			m_dptXy4.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y4;

			if(pMsg->wParam==VK_UP)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.y = m_dptXy1.y + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.y = m_dptXy2.y + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY3) m_dptXy3.y = m_dptXy3.y + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY4) m_dptXy4.y = m_dptXy4.y + 1;
				if ((m_dptXy4.y > m_dptMax.y)  ||  (m_dptXy4.y < 0) || (m_dptXy3.y > m_dptMax.y)  ||  (m_dptXy3.y < 0) || (m_dptXy2.y > m_dptMax.y)  ||  (m_dptXy2.y < 0) || (m_dptXy1.y > 1023)  ||  (m_dptXy1.y < 0) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_DOWN)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.y = m_dptXy1.y - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.y = m_dptXy2.y - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY3) m_dptXy3.y = m_dptXy3.y - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY4) m_dptXy4.y = m_dptXy4.y - 1;
				if ((m_dptXy4.y > m_dptMax.y)  ||  (m_dptXy4.y < 0) || (m_dptXy3.y > m_dptMax.y)  ||  (m_dptXy3.y < 0) || (m_dptXy2.y > m_dptMax.y)  ||  (m_dptXy2.y < 0) || (m_dptXy1.y >  m_dptMax.y)  ||  (m_dptXy1.y < 0) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_RIGHT)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.x = m_dptXy1.x + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.x = m_dptXy2.x + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY3) m_dptXy3.x = m_dptXy3.x + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY4) m_dptXy4.x = m_dptXy4.x + 1;
				if ((m_dptXy4.x >  m_dptMax.x)  ||  (m_dptXy4.x < 0) || (m_dptXy3.x >  m_dptMax.x)  ||  (m_dptXy3.x < 0) || (m_dptXy2.x >  m_dptMax.x)  ||  (m_dptXy2.x < 0) || (m_dptXy1.x >  m_dptMax.x)  ||  (m_dptXy1.x < 0) || (m_dptXy1.x >= m_dptXy2.x) || (m_dptXy2.x >= m_dptXy3.x) || (m_dptXy3.x >= m_dptXy4.x) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_LEFT)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.x = m_dptXy1.x - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.x = m_dptXy2.x - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY3) m_dptXy3.x = m_dptXy3.x - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY4) m_dptXy4.x = m_dptXy4.x - 1;
				if ((m_dptXy4.x >  m_dptMax.x)  ||  (m_dptXy4.x < 0) || (m_dptXy3.x >  m_dptMax.x)  ||  (m_dptXy3.x < 0) || (m_dptXy2.x >  m_dptMax.x)  ||  (m_dptXy2.x < 0) || (m_dptXy1.x >  m_dptMax.x)  ||  (m_dptXy1.x < 0) || (m_dptXy1.x >= m_dptXy2.x) || (m_dptXy2.x >= m_dptXy3.x) || (m_dptXy3.x >= m_dptXy4.x) || !CalculateSlope())
					return FALSE;
			}

			g_pMemcMe10->m_MemcMe10Param.psad_norm_x1 = UINT16(m_dptXy1.x);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_x2 = UINT16(m_dptXy2.x);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_x3 = UINT16(m_dptXy3.x);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_x4 = UINT16(m_dptXy4.x);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_y1 = UINT16(m_dptXy1.y);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_y2 = UINT16(m_dptXy2.y);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_y3 = UINT16(m_dptXy3.y);
			g_pMemcMe10->m_MemcMe10Param.psad_norm_y4 = UINT16(m_dptXy4.y);
			UpDataUI();
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMe10SubPsadNormDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	UpDataUI();
	// Do not call CDialog::OnPaint() for painting messages
}

void CMe10SubPsadNormDlg::UpDataUI()
{
	SetDlgItem();
	DrawCurve();
}

void CMe10SubPsadNormDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	int nTolerance=4;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax, &point, m_rectPsadNormCurve, POINT_TO_VALUE);
	m_bMouseDown = TRUE;
	if (m_rectPsadNormCurve.PtInRect(point))
	{
		m_dptXy1.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x1;
		m_dptXy1.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y1;
		m_dptXy2.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x2;
		m_dptXy2.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y2;
		m_dptXy3.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x3;
		m_dptXy3.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y3;
		m_dptXy4.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x4;
		m_dptXy4.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y4;

		if (dpoint.x > m_dptXy1.x-nTolerance && dpoint.x < m_dptXy1.x+nTolerance && dpoint.y > m_dptXy1.y-nTolerance && dpoint.y < m_dptXy1.y+nTolerance)
		{
			if (g_nSelectPointType != SELECT_TYPE_XY1)
			{
				g_nSelectPointType = SELECT_TYPE_XY1;
				return;
			}
		}
		else if (dpoint.x > m_dptXy2.x-nTolerance && dpoint.x < m_dptXy2.x+nTolerance && dpoint.y > m_dptXy2.y-nTolerance && dpoint.y < m_dptXy2.y+nTolerance)
		{
			if (g_nSelectPointType != SELECT_TYPE_XY2)
			{
				g_nSelectPointType = SELECT_TYPE_XY2;
				return;
			}
		}
		else if (dpoint.x > m_dptXy3.x-nTolerance && dpoint.x < m_dptXy3.x+nTolerance && dpoint.y > m_dptXy3.y-nTolerance && dpoint.y < m_dptXy3.y+nTolerance)
		{
			if (g_nSelectPointType != SELECT_TYPE_XY3)
			{
				g_nSelectPointType = SELECT_TYPE_XY3;
				return;
			}
		}
		else if (dpoint.x > m_dptXy4.x-nTolerance && dpoint.x < m_dptXy4.x+nTolerance && dpoint.y > m_dptXy4.y-nTolerance && dpoint.y < m_dptXy4.y+nTolerance)
		{
			if (g_nSelectPointType != SELECT_TYPE_XY4)
			{
				g_nSelectPointType = SELECT_TYPE_XY4;
				return;
			}
		}
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CMe10SubPsadNormDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax,  &point, m_rectPsadNormCurve, POINT_TO_VALUE);

	if (m_rectFullCurve.PtInRect(point)) // curve
	{
		if (m_bMouseDown)
		{
			m_dptXy1.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x1;
			m_dptXy1.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y1;
			m_dptXy2.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x2;
			m_dptXy2.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y2;
			m_dptXy3.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x3;
			m_dptXy3.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y3;
			m_dptXy4.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x4;
			m_dptXy4.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y4;

			if (g_nSelectPointType == SELECT_TYPE_XY1)
			{
				TransferValuePoint(&m_dptXy1, m_dptMin, m_dptMax, &point, m_rectPsadNormCurve, POINT_TO_VALUE);

				if ((dpoint.x >= m_dptXy2.x) || (dpoint.x < 0)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !(CalculateSlope()) )
					return;
				g_pMemcMe10->m_MemcMe10Param.psad_norm_x1 = UINT16(m_dptXy1.x);
				g_pMemcMe10->m_MemcMe10Param.psad_norm_y1 = UINT16(m_dptXy1.y);
			}
			else if (g_nSelectPointType == SELECT_TYPE_XY2)
			{
				TransferValuePoint(&m_dptXy2,m_dptMin, m_dptMax, &point, m_rectPsadNormCurve, POINT_TO_VALUE);
				if ((dpoint.x >= m_dptXy3.x) || (dpoint.x <= m_dptXy1.x + 1)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !(CalculateSlope()))
					return;

				g_pMemcMe10->m_MemcMe10Param.psad_norm_x2 = UINT16(m_dptXy2.x);
				g_pMemcMe10->m_MemcMe10Param.psad_norm_y2 = UINT16(m_dptXy2.y);
			}
			else if (g_nSelectPointType == SELECT_TYPE_XY3)
			{
				TransferValuePoint(&m_dptXy3, m_dptMin, m_dptMax, &point, m_rectPsadNormCurve, POINT_TO_VALUE);
				if ((dpoint.x >= m_dptXy4.x) || (dpoint.x <= m_dptXy2.x + 1)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !(CalculateSlope()))
					return;

				g_pMemcMe10->m_MemcMe10Param.psad_norm_x3 = UINT16(m_dptXy3.x);
				g_pMemcMe10->m_MemcMe10Param.psad_norm_y3 = UINT16(m_dptXy3.y);
			}

			else if (g_nSelectPointType == SELECT_TYPE_XY4)
			{
				TransferValuePoint(&m_dptXy4,m_dptMin, m_dptMax, &point, m_rectPsadNormCurve, POINT_TO_VALUE);
				if ((dpoint.x >= m_dptMax.x) || (dpoint.x <= m_dptXy3.x + 1)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !(CalculateSlope()))
					return;

				g_pMemcMe10->m_MemcMe10Param.psad_norm_x4 = UINT16(m_dptXy4.x);
				g_pMemcMe10->m_MemcMe10Param.psad_norm_y4 = UINT16(m_dptXy4.y);
			}
			UpDataUI();
		}
		else
		{
			return;
		}
	}
	else
	{
		m_bMouseDown = FALSE;
	}

	CDialog::OnMouseMove(nFlags, point);
}

void CMe10SubPsadNormDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown = FALSE;
	if (m_rectFullCurve.PtInRect(point)) // curve
	{
		DrawCurve();
	}
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL CMe10SubPsadNormDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	return CDialog::OnCommand(wParam, lParam);
}

void CMe10SubPsadNormDlg::DrawMemDC()
{
	int i;
	CPoint pt;
	CRect rect;
	GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->GetDC();
	m_MemDC.DeleteDC();
	m_MemDC.CreateCompatibleDC(pDC);
	m_MemBitmap.DeleteObject();
	m_MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	m_pOldBit = m_MemDC.SelectObject(&m_MemBitmap);
	m_MemDC.SetTextColor(GetSysColor(COLOR_ACTIVEBORDER));

	// Create pen and brush
	CPen penBlack(PS_SOLID, 1, RGB(0, 0, 0));
	CPen penGrayVirtual(PS_SOLID, 1, RGB(56, 56, 48));
	CPen penGrayLightVirtual(PS_SOLID, 1, RGB(72, 72, 64));
	CPen penSys(PS_SOLID, 1, GetSysColor(COLOR_3DDKSHADOW));
	CBrush brushBlack(RGB(0, 0, 0));

	// Draw entire region of curve 
	CPen* ppenOld = m_MemDC.SelectObject(&penSys);
	CBrush* pbrushOld = m_MemDC.SelectObject(&brushBlack);

	m_MemDC.Rectangle(rect.left, rect.top, rect.right, rect.bottom);

	m_MemDC.SelectObject(pbrushOld);
	m_MemDC.SelectObject(ppenOld);

	// Draw Virtual Line
	m_MemDC.SetBkMode(TRANSPARENT);
	ppenOld = m_MemDC.SelectObject(&penGrayVirtual);

	for (i=0; i<=8; i++)
	{
		m_MemDC.MoveTo(0+20, 512*i/8+20);
		m_MemDC.LineTo(512+20, 512*i/8+20);
		m_MemDC.MoveTo(512*i/8+20, 0+20);
		m_MemDC.LineTo(512*i/8+20, 512+20);
	}

	m_MemDC.SelectObject(&penGrayLightVirtual);
	for (i=0; i<=2; i++)
	{
		m_MemDC.MoveTo(0+20, 512*i/2+20);
		m_MemDC.LineTo(512+20, 512*i/2+20);
		m_MemDC.MoveTo(512*i/2+20, 0+20);
		m_MemDC.LineTo(512*i/2+20, 512+20);
	}
	m_MemDC.SelectObject(ppenOld);
}

void CMe10SubPsadNormDlg::DrawCurve()
{
	CPoint pt;
	DPOINT dptValue;
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->GetDC();
	GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->GetClientRect(&rect);
	CDC MemDC;
	CBitmap MemBitmap, *pOldBit;
	MemDC.CreateCompatibleDC(pDC);
	MemBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pOldBit = MemDC.SelectObject(&MemBitmap);

	COLORREF crFontDefault = MemDC.GetTextColor();

	// Create pen and brush
	CPen penWhite(PS_SOLID, 1, RGB(255, 255, 255));
	CBrush brushDarkGreen(RGB(0, 96, 0));
	CBrush brushGreen(RGB(0, 255, 0));

	// Draw entire region of curve 
	CPen* ppenOld;

	MemDC.BitBlt(0, 0, rect.Width(), rect.Height(), &m_MemDC, 0, 0, SRCCOPY);
	MemDC.SetBkMode(TRANSPARENT);

	// DrawCurve
	CRect rectCenter(rect.left+20, rect.top+20, rect.left+20+512, rect.top+20+512);
	ppenOld = MemDC.SelectObject(&penWhite);
	dptValue.x = g_pMemcMe10->m_MemcMe10Param.psad_norm_x1;
	dptValue.y = g_pMemcMe10->m_MemcMe10Param.psad_norm_y1;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY1?&brushGreen:&brushDarkGreen);

	dptValue.x =  g_pMemcMe10->m_MemcMe10Param.psad_norm_x2;
	dptValue.y =  g_pMemcMe10->m_MemcMe10Param.psad_norm_y2;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.LineTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY2?&brushGreen:&brushDarkGreen);

	dptValue.x =  g_pMemcMe10->m_MemcMe10Param.psad_norm_x3;
	dptValue.y =  g_pMemcMe10->m_MemcMe10Param.psad_norm_y3;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.LineTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY3?&brushGreen:&brushDarkGreen);

	dptValue.x =  g_pMemcMe10->m_MemcMe10Param.psad_norm_x4;
	dptValue.y =  g_pMemcMe10->m_MemcMe10Param.psad_norm_y4;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.LineTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY4?&brushGreen:&brushDarkGreen);


	MemDC.SelectObject(ppenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_FRAME_ME10_PSAD_NORM)->ReleaseDC(pDC);
}