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
// CMe11SubRmvUnconfDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe11Dlg.h"
#include "CMe11SubRmvUnconfDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMemcSubMe11Dlg *g_pMemcMe11;

/////////////////////////////////////////////////////////////////////////////
// CMe11SubRmvUnconfDlg dialog

CMe11SubRmvUnconfDlg::CMe11SubRmvUnconfDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMe11SubRmvUnconfDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMe11SubRmvUnconfDlg)
	//}}AFX_DATA_INIT
	m_dptMin.x = 0;
	m_dptMin.y = 0;
	m_dptMax.x = 4095;
	m_dptMax.y = 4095;
	g_nSelectPointType = SELECT_TYPE_XY1;
	m_bMouseDown = FALSE;
}

void CMe11SubRmvUnconfDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMe11SubRmvUnconfDlg)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMe11SubRmvUnconfDlg, CDialog)
	//{{AFX_MSG_MAP(CMe11SubRmvUnconfDlg)
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMe11SubRmvUnconfDlg message handlers

BOOL CMe11SubRmvUnconfDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->GetWindowRect(&m_rectRmvUnconfCurve);
	m_rectFullCurve = m_rectRmvUnconfCurve;
	m_rectRmvUnconfCurve.SetRect(m_rectFullCurve.left+20, m_rectFullCurve.top+20, m_rectFullCurve.left+20+512, m_rectFullCurve.top+20+512);
	this->ScreenToClient(&m_rectRmvUnconfCurve);
	this->ScreenToClient(&m_rectFullCurve);
	DrawMemDC();
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMe11SubRmvUnconfDlg::SetDlgItem() 
{
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_UNCONF_X1, g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_UNCONF_X2, g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_UNCONF_Y1, g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_UNCONF_Y2, g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2);
	SetDlgItemInt(IDC_EDIT_ME1_1_RMV_UNCONF_SLOPE, g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_slope);
}

BOOL CMe11SubRmvUnconfDlg::CalculateSlope()
{
	DOUBLE Slope;

	Slope = ((ceil(m_dptXy2.y) - ceil(m_dptXy1.y)) / (ceil(m_dptXy2.x) - ceil(m_dptXy1.x))) * pow(2.0, ME1_RMV_UNCONF_SHIFT_BIT);

	if(Slope < -512 || Slope >512)
	{
		return FALSE;
	}
	else
	{
		g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_slope = INT32(Slope + (Slope<0 ? 1024 : 0));
		return TRUE;
	}
}

BOOL CMe11SubRmvUnconfDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam==VK_UP || pMsg->wParam==VK_DOWN || pMsg->wParam==VK_RIGHT || pMsg->wParam==VK_LEFT)
		{
			m_dptXy1.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1;
			m_dptXy1.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1;
			m_dptXy2.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2;
			m_dptXy2.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2;

			if(pMsg->wParam==VK_UP)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.y = m_dptXy1.y + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.y = m_dptXy2.y + 1;

				if ((m_dptXy2.y > m_dptMax.y)  ||  (m_dptXy2.y < 0) || (m_dptXy1.y > m_dptMax.y)  ||  (m_dptXy1.y < 0) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_DOWN)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.y = m_dptXy1.y - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.y = m_dptXy2.y - 1;

				if ((m_dptXy2.y > m_dptMax.y)  ||  (m_dptXy2.y < 0) || (m_dptXy1.y > m_dptMax.y)  ||  (m_dptXy1.y < 0) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_RIGHT)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.x = m_dptXy1.x + 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.x = m_dptXy2.x + 1;

				if ((m_dptXy2.x > m_dptMax.x)  ||  (m_dptXy2.x < 0) || (m_dptXy1.x > m_dptMax.x)  ||  (m_dptXy1.x < 0) || (m_dptXy1.x >= m_dptXy2.x) || !CalculateSlope())
					return FALSE;
			}

			if(pMsg->wParam==VK_LEFT)
			{
				if (g_nSelectPointType == SELECT_TYPE_XY1) m_dptXy1.x = m_dptXy1.x - 1;
				if (g_nSelectPointType == SELECT_TYPE_XY2) m_dptXy2.x = m_dptXy2.x - 1;

				if ((m_dptXy2.x > m_dptMax.x)  ||  (m_dptXy2.x < 0) || (m_dptXy1.x > m_dptMax.x)  ||  (m_dptXy1.x < 0) || (m_dptXy1.x >= m_dptXy2.x)|| !CalculateSlope())
					return FALSE;
			}

			g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1 = INT32(m_dptXy1.x);
			g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2 = INT32(m_dptXy2.x);
			g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1 = INT32(m_dptXy1.y);
			g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2 = INT32(m_dptXy2.y);

			DrawCurve();
			SetDlgItem();
		}
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMe11SubRmvUnconfDlg::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	UpDataUI();
	// Do not call CDialog::OnPaint() for painting messages
}

void CMe11SubRmvUnconfDlg::UpDataUI()
{
	SetDlgItem();
	DrawCurve();
}

void CMe11SubRmvUnconfDlg::OnLButtonDown(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	int nTolerance=9;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax, &point, m_rectRmvUnconfCurve, POINT_TO_VALUE);
	m_bMouseDown = TRUE;
	if (m_rectRmvUnconfCurve.PtInRect(point))
	{
		m_dptXy1.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1;
		m_dptXy1.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1;
		m_dptXy2.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2;
		m_dptXy2.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2;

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
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CMe11SubRmvUnconfDlg::OnMouseMove(UINT nFlags, CPoint point) 
{
	DPOINT dpoint;
	TransferValuePoint(&dpoint, m_dptMin, m_dptMax,  &point, m_rectRmvUnconfCurve, POINT_TO_VALUE);

	if (m_rectFullCurve.PtInRect(point)) // curve
	{
		if (m_bMouseDown)
		{
			m_dptXy1.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1;
			m_dptXy1.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1;
			m_dptXy2.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2;
			m_dptXy2.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2;
			if (g_nSelectPointType == SELECT_TYPE_XY1)
			{
				TransferValuePoint(&m_dptXy1, m_dptMin, m_dptMax, &point, m_rectRmvUnconfCurve, POINT_TO_VALUE);
				if ((dpoint.x >= m_dptXy2.x) || (dpoint.x < 0)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !CalculateSlope())
					return;

				g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1 = INT32(m_dptXy1.x);
				g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1 = INT32(m_dptXy1.y);
			}

			else if (g_nSelectPointType == SELECT_TYPE_XY2)
			{
				TransferValuePoint(&m_dptXy2,m_dptMin, m_dptMax, &point, m_rectRmvUnconfCurve, POINT_TO_VALUE);
				if ((dpoint.x >= m_dptMax.x) || (dpoint.x <= m_dptXy1.x + 1)  ||  (dpoint.y > m_dptMax.y)  ||  (dpoint.y < 0) || !CalculateSlope())
					return;

				g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2 = INT32(m_dptXy2.x);
				g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2 = INT32(m_dptXy2.y);
			}
			UpDataUI();
		}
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

void CMe11SubRmvUnconfDlg::OnLButtonUp(UINT nFlags, CPoint point) 
{
	m_bMouseDown = FALSE;
	if (m_rectFullCurve.PtInRect(point)) // curve
	{
		DrawCurve();
	}
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL CMe11SubRmvUnconfDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	return CDialog::OnCommand(wParam, lParam);
}

void CMe11SubRmvUnconfDlg::DrawMemDC()
{
	int i;
	CPoint pt;
	CRect rect;
	GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->GetClientRect(&rect);
	CDC* pDC=GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->GetDC();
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
	for (i=0; i<=8; i++)
	{
		m_MemDC.MoveTo(0+20, 512*i/2+20);
		m_MemDC.LineTo(512+20, 512*i/2+20);
		m_MemDC.MoveTo(512*i/2+20, 0+20);
		m_MemDC.LineTo(512*i/2+20, 512+20);
	}
	m_MemDC.SelectObject(ppenOld);
}

void CMe11SubRmvUnconfDlg::DrawCurve()
{
	CPoint pt;
	DPOINT dptValue;
	CRect rect, rectPoint;
	CDC* pDC=GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->GetDC();
	GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->GetClientRect(&rect);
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
	dptValue.x = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x1;
	dptValue.y = g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y1;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.MoveTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY1?&brushGreen:&brushDarkGreen);

	dptValue.x =  g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_x2;
	dptValue.y =  g_pMemcMe11->m_MemcMe11Param.me1_rmv_unconf_y2;
	TransferValuePoint(&dptValue, m_dptMin, m_dptMax, &pt, rectCenter, VALUE_TO_POINT);
	MemDC.LineTo(pt);
	rectPoint = CRect(pt.x - POINT_SIZE, pt.y - POINT_SIZE, pt.x + POINT_SIZE, pt.y + POINT_SIZE);
	MemDC.FillRect(rectPoint, g_nSelectPointType == SELECT_TYPE_XY2?&brushGreen:&brushDarkGreen);


	MemDC.SelectObject(ppenOld);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBit);
	MemBitmap.DeleteObject();
	GetDlgItem(IDC_FRAME_ME11_RMV_UNCONF)->ReleaseDC(pDC);
}

