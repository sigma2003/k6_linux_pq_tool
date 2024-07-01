/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#include "stdafx.h"
//#include "PQTool.h"
#include "XChartStatic.h"
#include <math.h>


const int CXChartStatic::MARGIN = 10;
const DWORD CXChartStatic::DEFAULT_POINT_CLR     = RGB(254,254,254);
const DWORD CXChartStatic::DEFAULT_BAK_CLR       = RGB(172, 172, 172);//RGB(144, 144, 144);
const DWORD CXChartStatic::DEFAULT_AVG_BAK_CLR   = RGB(64, 81, 84);
const DWORD CXChartStatic::DEFAULT_AXIS_CLR      = RGB(255,255,255);//RGB(150,150,150);
const DWORD CXChartStatic::DEFAULT_FONT_CLR      = RGB(255,255,255);
const DWORD CXChartStatic::DEFAULT_ALIGNAXIS_CLR = RGB(200,50,50);
const COLORREF CXChartStatic::m_arrChartColor[]={
	        RGB( 24, 128,  24), RGB( 10, 10, 240), RGB(20, 200, 200), RGB(87, 80, 175), RGB(240, 20, 20),
	        RGB(105, 147, 188), RGB(255, 68, 255), RGB(255, 128, 64), RGB(193,166,170), RGB(153,211,148),
	        RGB(196,226,232),   RGB(236,123,140),  RGB(151,208,187),  RGB(105,6,138),   RGB(216,201,143),
	        RGB(228,252,175),   RGB(132,210,213),  RGB(194,166,165),  RGB(203,224,203), RGB(108,134,162)};
const DWORD CXChartStatic::MAX_COLOR_COUNT = sizeof(m_arrChartColor)/sizeof(m_arrChartColor[0]);


// CXChartStatic

IMPLEMENT_DYNCREATE(CXChartStatic, CStatic)

CXChartStatic::CXChartStatic()
        : m_fZoomX(1.0)
        , m_pParent(NULL)
        , m_pFnUpdateParentWnd(NULL)
{
	m_fontCoordinate.CreateFont( 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, _T("Courier New"));
	m_penCoordinate.CreatePen(PS_SOLID, 1, DEFAULT_AXIS_CLR);
	m_penAlignAxis.CreatePen(PS_SOLID,1,DEFAULT_ALIGNAXIS_CLR);
	m_penDotGray.CreatePen(PS_DOT,1, RGB(100,100,100));
	m_penDotWhite.CreatePen(PS_DOT,1, DEFAULT_AXIS_CLR);
	m_penSoldGray.CreatePen(PS_SOLID,1,RGB(100,100,100));
	m_penSoldRed.CreatePen(PS_SOLID,2,RGB(255,0,0));
	m_penSoldYellow.CreatePen(PS_SOLID,1,RGB(248,206,10));	

	m_nCurrentLine = -1;
	m_ptAvgStart.x = -1;
	m_ptAvgStart.y = 0;
	m_ptAvgEnd.x = -1;
	m_ptAvgEnd.y = 0;


	m_marginLeft	= 50;
	m_marginRight	= 50;
	m_marginTop		= 50;
	m_marginBottom	= 50;

	m_dwLegendWidth = 15;
	m_dwLegendHight = 5;

	m_bLMouseDwn	= FALSE;
	m_bSupportDrag  = FALSE;
	m_bShowPointInfo = FALSE;
	m_bSupportZoomUp = TRUE;
	m_bDragged		 = FALSE;

	m_hNormalCursor = (HCURSOR)AfxGetApp()->LoadStandardCursor(IDC_ARROW);
	m_hFocusCursor = (HCURSOR)AfxGetApp()->LoadStandardCursor(IDC_SIZENS);
	m_movePoint.x = 0;
	m_movePoint.y = 0;

	m_legendInfo.bShowCusor = FALSE;
	m_legendInfo.bShow = TRUE;
	InitializeCriticalSection(&m_csLineArray);
}

CXChartStatic::~CXChartStatic()
{
	m_fontCoordinate.DeleteObject();
	m_penCoordinate.DeleteObject();
	m_penAlignAxis.DeleteObject();
	m_penDotGray.DeleteObject();
	m_penDotWhite.DeleteObject();
	m_penSoldGray.DeleteObject();
	m_penSoldRed.DeleteObject();
	m_penSoldYellow.DeleteObject();
	ClearUp(FALSE);

	DeleteCriticalSection(&m_csLineArray);
}


BEGIN_MESSAGE_MAP(CXChartStatic, CStatic)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()


// CXChartStatic 绘图
void CXChartStatic::OnPaint()
{
    CPaintDC dc(this); 
    CDC *pDC = (CDC *)&dc;

	CRect rectChart;
	GetClientRect(&rectChart);

	CDC memDC;          
	memDC.CreateCompatibleDC(NULL);

	CBitmap memBitmap; 
	memBitmap.CreateCompatibleBitmap(pDC, rectChart.Width(), rectChart.Height());

	CBitmap* pOldBit = memDC.SelectObject(&memBitmap);
 	static CBrush brhBk(RGB(255,255,255));
 	memDC.FillRect(rectChart, &brhBk);

	Lock();
	RefreshLayout();

    memDC.SetBkMode(TRANSPARENT);

    memDC.DrawText(m_strTitle, &m_rectCtrl, DT_EDITCONTROL|DT_WORDBREAK|DT_CENTER|DT_NOPREFIX);

	DrawBackground(&memDC);
    DrawCoordinateBackground(&memDC);
	DrawXCoordinate(&memDC);
	DrawYCoordinate(&memDC);
	DrawGrids(&memDC);
	DrawItem(&memDC);
	DrawZoomRect(&memDC);
	DrawPointInfo(&memDC);
	//DrawLegend(&memDC);
	Unlock();

	int nScrollPos = GetScrollPos(SB_VERT);
	pDC->BitBlt(0, nScrollPos, rectChart.Width(), rectChart.Height(), &memDC, 0, 0, SRCCOPY);

	memDC.SelectObject(pOldBit);
	memDC.DeleteDC();
	memBitmap.DeleteObject();
}


void CXChartStatic::RefreshLayout()
{
	// 更新空间区域
	GetClientRect(&m_rectCtrl);

	// 计算新的绘制曲线区域
    int nMargin = 50;
    int nMarginRight = 20;
	int nCount = (int)m_axisX.dMaxValue/m_axisX.dGap;
	int nLeft =  nCount ? (m_rectCtrl.Width()- 2*nMargin) % nCount : 0;
	m_rectChart.right	= m_rectCtrl.right - nMarginRight/* - nLeft/2*/;
	//if(m_legendInfo.bShow)
	//{
	//	nLeft =  nCount ? (m_rectCtrl.Width()- 2*nMargin - 20) % nCount : 0;
	//	m_rectChart.right	= m_rectCtrl.right - nMargin - 20 - nLeft/2;
	//}
	m_rectChart.left	= m_rectCtrl.left + nMargin + nLeft/2 + nLeft%2;
	
    int nMarginH = 25;
	m_rectChart.bottom	= m_rectCtrl.bottom - nMarginH;
	m_rectChart.top		= m_rectCtrl.top + nMarginH;
	int nYCount			= (m_axisY.dMaxValue -  m_axisY.dMinValue)/m_axisY.dGap;
	int nYLeft			= nYCount ? (int)(m_rectCtrl.Height()- 2*nMarginH) % nYCount : 0;
	m_rectChart.bottom	= m_rectCtrl.bottom - nMarginH - nYLeft/2;
	m_rectChart.top		= m_rectCtrl.top + nMarginH + nYLeft/2 + nYLeft%2;

	// 标题区域
	m_rectTitle.left	= m_rectChart.left;
	m_rectTitle.right	= m_rectTitle.left+m_rectChart.Width()/2;
	m_rectTitle.top		= m_marginTop/2-m_titleHight/2;
	m_rectTitle.bottom	= m_marginTop/2+m_titleHight/2;

	// 图例区域
	m_rectLegend.left	= m_rectChart.right + MARGIN;
	m_rectLegend.right	= m_rectLegend.left + m_dwLegendWidth;
	m_rectLegend.top	= m_rectChart.top + MARGIN;
	m_rectLegend.bottom	= m_rectLegend.top +m_dwLegendHight;

	//	计算每像素代表的坐标值
	//m_vppXAxis	= (m_axisX.GetAxisRange())/m_rectPlot.Width();
	//m_vppYAxis	= (m_axisY.GetAxisRange())/m_rectPlot.Height();

}

void CXChartStatic::DrawBackground(CDC* pDC)
{
	pDC->FillSolidRect ( &m_rectChart , DEFAULT_BAK_CLR ) ;
}

void CXChartStatic::DrawXCoordinate(CDC* pDC)
{
    // 绘制X轴
	if (m_axisX.bShow)
	{
		
		CPen pen(m_axisX.nLineStyle, m_axisX.nLineWidth, m_axisX.color);
		CPen *oldPen = pDC->SelectObject(&pen);
		// 下方X轴
		pDC->MoveTo(m_rectChart.left, m_rectChart.bottom);
		pDC->LineTo(m_rectChart.right,m_rectChart.bottom);
		// 上方X轴
		pDC->MoveTo(m_rectChart.left, m_rectChart.top);
		pDC->LineTo(m_rectChart.right,m_rectChart.top);
        // title
        
		//写X轴刻度值
		CString str;
		int i = 0;
		if (m_axisX.dGap  && m_axisX.dMaxValue)
		{
			int nCount = (int)(GetXRange()/m_axisX.dGap);
            float fScale = nCount ? (float)(m_rectChart.Width())/(float)nCount:m_rectChart.Width();
			for(i = 0; i <= nCount; ++i)
			{
				 str = GetXAxisScale(m_axisX.dGap*i + m_axisX.dMinValue );
				 pDC ->TextOut(m_rectChart.left + i*fScale-5, m_rectChart.bottom+5, str);
				 //绘制X轴刻度
				 pDC ->MoveTo(m_rectChart.left + i*fScale, m_rectChart.bottom);
				 pDC ->LineTo(m_rectChart.left + i*fScale, m_rectChart.bottom+5);
			}
			if (0 == nCount)
			{
				str = GetXAxisScale(m_axisX.dMaxValue);
				pDC ->TextOut(m_rectChart.right - 5, m_rectChart.bottom+5, str);
				//绘制X轴刻度
				pDC ->MoveTo(m_rectChart.right, m_rectChart.bottom);
				pDC ->LineTo(m_rectChart.right, m_rectChart.bottom+5);
			}
		}

		// 恢复画笔
		pDC->SelectObject(oldPen);
	}
}

void CXChartStatic::DrawYCoordinate(CDC* pDC)
{
	if(m_axisY.bShow)
	{
		CPen pen(m_axisY.nLineStyle, m_axisY.nLineWidth, m_axisY.color);
		CPen *pOld = pDC->SelectObject(&pen);
		// 绘制左侧垂直线
		pDC->MoveTo(m_rectChart.left, m_rectChart.bottom);  
		pDC->LineTo(m_rectChart.left, m_rectChart.top); 

		// 绘制右侧侧垂直线
		pDC->MoveTo(m_rectChart.right, m_rectChart.bottom);  
		pDC->LineTo(m_rectChart.right, m_rectChart.top); 

		//写Y轴刻度值
		CString str;
		int j = 0;
		pDC->SelectObject(&m_penDotWhite);
		if (m_axisY.dGap  && m_axisY.dMaxValue)
		{
			int nCount = GetYRange()/m_axisY.dGap;
            float fScale = nCount ? (float)(m_rectChart.Height())/(float)nCount : m_rectChart.Height();
			for(j = 0; j <= nCount; ++j)
			{
				str = GetYAxisScale(m_axisY.dGap*j + m_axisY.dMinValue);

				//	str.Format(_T("%d"), (int)m_axisY.dGap*j);
				pDC ->TextOut(m_rectChart.left - 35, m_rectChart.bottom - j*fScale-7, str);
				//绘制Y轴刻度
				//pDC ->MoveTo(m_rectChart.left - 5, m_rectChart.bottom - j*nScale);
				//pDC ->LineTo(m_rectChart.left, m_rectChart.bottom - j*nScale);

			}
			if (0 == nCount)
			{
				str = GetYAxisScale(m_axisY.dMaxValue);

				//	str.Format(_T("%d"), (int)m_axisY.dGap*j);
				pDC ->TextOut(m_rectChart.left - 35, m_rectChart.top-7, str);
			}
		}

		// 恢复画笔
		pDC->SelectObject(pOld);
	}

}

void CXChartStatic::DrawGrids(CDC* pDC)
{
	CPen *pOld = pDC->SelectObject(&m_penDotWhite);

	//dot X
	if (m_axisY.dGap  && m_axisY.dMaxValue)
	{

		int nCount = GetYRange()/m_axisY.dGap;
		float fScale = nCount ? (float)(m_rectChart.Height())/(float)nCount : m_rectChart.Height();
		for(int j = 1; j <= nCount; ++j)
		{
			if ( nCount != j )
			{
				pDC->MoveTo(m_rectChart.left, m_rectChart.bottom - j*fScale );
				pDC->LineTo(m_rectChart.right, m_rectChart.bottom - j*fScale );
			}

		}
	}
	// dot Y
	if (m_axisX.dGap  && m_axisX.dMaxValue)
	{

		int nCount = GetXRange()/m_axisX.dGap;
		float fScale = nCount ? (float)(m_rectChart.Width())/(float)nCount:m_rectChart.Width();
		for(int i = 1; i < nCount; ++i)
		{
			pDC ->MoveTo(m_rectChart.left + i*fScale, m_rectChart.top);
			pDC ->LineTo(m_rectChart.left + i*fScale, m_rectChart.bottom);
		}
	}

	pDC->SelectObject(pOld);
}

void CXChartStatic::DrawItem(CDC* pDC)
{
	int nLineCount = m_lineArray.GetSize();
	int x0 = -1;
	int y0 = -1;

	for(int i = 0; i < nLineCount; i++)
	{
		if (!m_lineArray[i].bShow)
		{
			continue;
		}
		int nCount = GetCount(i);
		if(nCount <= 0)
			continue;

		double	dX = 0;
		double	dY = 0;
		BOOL	bShowPoint = FALSE;

		CPen pen,*pOld;
		pen.CreatePen(m_lineArray[i].nLineStyle,m_lineArray[i].nLineWidth,m_lineArray[i].color);
		pOld = pDC->SelectObject(&pen);

		CBrush brush,*pOldBrush;
		brush.CreateSolidBrush(m_lineArray[i].color);
		pOldBrush=pDC->SelectObject(&brush);	

		for (int j=0; j<=nCount; ++j)
		{
			GetValue(i,j,dX,dY,bShowPoint);
			if (dY == XCHART_INVALID_DATA)
				continue;
			int x1 = GetPointX(dX);
			int y1 = GetPointY(dY);
			if (m_tDragPoint.bValidDrag && m_tDragPoint.nLineIndex == i && m_tDragPoint.nPointIndex == j)
			{	
				if (y1)
				{
					//double dNewY = m_tDragPoint.endPoint.y/y1 * dY;
					double dNewY = PointY2Data(m_tDragPoint.endPoint.y);
					SetValue(i,j,dX,dNewY,bShowPoint);
				}
				x1 = m_tDragPoint.endPoint.x;
				y1 = m_tDragPoint.endPoint.y;
				
			}
			
			if (-1.0 != x0 && -1 != y0 && -1 != x1 && -1 != y1)
			{
				DrawLine(pDC, x0, y0, x1, y1, m_rectChart);		
				x0 = x1;
				y0 = y1;
			}
			x0 = x1;
			y0 = y1;
			
			if (-1.0 != x0 && -1 != y0 && bShowPoint)
			{
                
				CPoint point0(x0,y0);
				if (PointInRect(m_rectChart, point0))
				{
                    if (m_bDragged)
                    {
                        TRACE(_T("Ellipse %d %d\n"), x0, y0);
                    }
					pDC->Ellipse(x0-3,y0-3,x0+3,y0+3);
				}
				
			}
			
		}
		x0 = -1;
		y0 = -1;
		pDC->SelectObject(pOldBrush);
		pDC->SelectObject(pOld);		
		pen.DeleteObject();
		brush.DeleteObject();
	}
}

void CXChartStatic::DrawLegend(CDC* pDC)
{
	if(!m_legendInfo.bShow)
		return;

	int nLineCount = m_lineArray.GetSize();
	if (nLineCount <= 0)
	{
		return;
	}
	//COLORREF oldCR = pDC->SetBkColor(DEFAULT_BAK_CLR);
	pDC->SetTextColor(DEFAULT_FONT_CLR);
	CFont* pOldFnt = pDC->SelectObject(&m_fontCoordinate);
	pDC->SelectObject(pOldFnt);

	int nSpace = 2;    
	int nAvgH = pDC->GetTextExtent(m_lineArray[0].strName).cy;
	int nAvgW = pDC->GetTextExtent(m_lineArray[0].strName).cx;
	for(int k=1;k< nLineCount;k++)
	{
		int nW =  pDC->GetTextExtent(m_lineArray[k].strName).cx;
		if( nW > nAvgW)
		{
			nAvgW = nW;
		}
	}

	for(int i = 0 ; i< m_lineArray.GetSize(); i++)
	{
		if (!m_lineArray[i].bShow)
		{
			continue;
		}
		CPen pen,*pOld;
		pen.CreatePen(m_lineArray[i].nLineStyle,m_lineArray[i].nLineWidth,m_lineArray[i].color);
		pOld = pDC->SelectObject(&pen);

		CBrush brush,*pOldBrush;
		brush.CreateSolidBrush(m_lineArray[i].color);
		pOldBrush=pDC->SelectObject(&brush);	

		CRect rect(m_rectLegend);
		
		rect.top += (nAvgH + nSpace)*i + nAvgH*3/8;
		rect.bottom = rect.top +  nAvgH*3/8;

		pDC->FillRect(&rect,&brush);

		pDC->TextOut(rect.right+8,m_rectLegend.top + (nAvgH + nSpace)*i,m_lineArray[i].strName);

		pDC->SelectObject(pOldBrush);
		pDC->SelectObject(pOld);		
		pen.DeleteObject();
		brush.DeleteObject();

	}

	pDC->SelectObject(pOldFnt);

}
void CXChartStatic::DrawZoomRect(CDC* pDC)
{

	if (m_bLMouseDwn)
	{
		CRect rect;	// 鼠标拖动的区域
		if(m_startPoint.x>m_endPoint.x)
		{
			rect.left	= m_endPoint.x;
			rect.right	= m_startPoint.x;
		}
		else
		{
			rect.left	= m_startPoint.x;
			rect.right	= m_endPoint.x;
		}

		if (m_startPoint.y>m_endPoint.y)
		{
			rect.top	= m_endPoint.y;
			rect.bottom	= m_startPoint.y;
		}
		else
		{
			rect.top	= m_startPoint.y;
			rect.bottom	= m_endPoint.y;
		}

		CPen *pOld = pDC->SelectObject(&m_penDotWhite);		
				
		pDC->MoveTo(rect.left, rect.top );
		pDC->LineTo(rect.right, rect.top);
		pDC->LineTo(rect.right, rect.bottom);
		pDC->LineTo(rect.left, rect.bottom);
		pDC->LineTo(rect.left, rect.top);			

		pDC->SelectObject(pOld);
	}
}
void CXChartStatic::DrawPointInfo(CDC* pDC)
{
	if (!m_bShowPointInfo)
	{
		return;
	}
	int nLineCount = m_lineArray.GetSize();
	int x0 = -1;
	int y0 = -1;
	CFont* pOldFnt = pDC->SelectObject(&m_fontCoordinate);
	for(int i=0;i<nLineCount;i++)
	{
		if (!m_lineArray[i].bShow)
		{
			continue;
		}
		int nAxisYIndex = m_lineArray[i].nAxisYIndex;
		int nCount = GetCount(i);
		if(nCount <= 0)
			continue;

		double	dX = 0;
		double	dY = 0;
		BOOL	bShowPoint = FALSE;

		for (int j=0; j<=nCount; ++j)
		{
			GetValue(i,j,dX,dY,bShowPoint);
			if (dY == XCHART_INVALID_DATA)
				continue;
			int x1 = GetPointX(dX);
			int y1 = GetPointY(dY);
			if (x1-3 <= m_movePoint.x  && x1+3 >= m_movePoint.x)
			{
				CString str;
				str.Format(_T("X=%d,Y=%.3f"),(int)dX,dY);
				int nAvgH = pDC->GetTextExtent(str).cy;
				pDC->SetTextColor(m_lineArray[i].color);
				pDC->TextOut(m_rectChart.left +10, m_rectChart.top + 10 + i*15 + nAvgH, str);
				break;
			}

		}
	}
	pDC->SelectObject(pOldFnt);
}
inline  double CXChartStatic::GetValidNumber(double n, double nMin, double nMax)
{
	if(n < nMin)
		n = nMin;
	else if(n > nMax)
		n = nMax;
	return n;
}

void CXChartStatic::DrawLine(CDC* pDC, double x0,double y0,double x1,double y1, CRect &rect)
{ 
	CPoint point0(x0,y0);
	CPoint point1(x1,y1);
	if (!PointInRect(rect,point0) || !PointInRect(rect,point1))
	{
		return;
	}

    CRect rc(rect);
	y0= -y0;
	y1= -y1;
	rc.top = -rc.top;
	rc.bottom = -rc.bottom;

	double a = 0;
	double b = 0;
	if(x0!=x1)
	{
		a = (y0-y1)/(x0-x1);
		b = (x0*y1-x1*y0)/(x0-x1);
	}

	double nLX = x0;
	double nRX = x1;
	double nLY = y0;
	double nRY = y1;

	if(x0 < rect.left) //左边界
	{
		if( x1>rect.right ) //两点都在区域外
		{
			nLX = rc.left;
			nRX = rc.right;
			nLY = a*nLX + b;
			nRY = a*nRX + b;			
		}
		else
		{
			nLX = rc.left;
			nLY = a*nLX + b;
		}
	}
	else if (x1 > rect.right) //右边界
	{
		nRX = rc.right;
		nRY = a*nRX + b;
		if(x0 > rect.right)
		{
			nLX = rc.right;
			nLY = a*nLX + b;
		}
	}

    if (a != 0)
	{
		double nTouchTopX = (rc.top-b)/a;
		double nTouchBottomX = (rc.bottom-b)/a;

		if(nTouchTopX>=nLX && nTouchTopX<=nRX)
		{	
			if(nTouchBottomX>=nLX && nTouchBottomX<=nRX)
			{
				if(nTouchBottomX <= nTouchTopX )
				{
					pDC->MoveTo(nLX,-rc.bottom);
					pDC->LineTo(nTouchBottomX,-rc.bottom);
					pDC->LineTo(nTouchTopX,-rc.top);			
					pDC->LineTo(nRX,-rc.top);
                }
				else
				{
					pDC->MoveTo(nLX,-rc.top);
					pDC->LineTo(nTouchTopX,-rc.top);
					pDC->LineTo(nTouchBottomX,-rc.bottom);			
					pDC->LineTo(nRX,-rc.bottom);
                }			
			}
			else
			{
				if( nLY >= rc.top )
				{
					nRY = GetValidNumber(nRY,rc.bottom,rc.top);			
					pDC->MoveTo(nLX,-rc.top);
					pDC->LineTo(nTouchTopX,-rc.top);						
					pDC->LineTo(nRX,-nRY);
                }
				else
				{
					nLY = GetValidNumber(nLY,rc.bottom,rc.top);	
					pDC->MoveTo(nLX,-nLY);
					pDC->LineTo(nTouchTopX,-rc.top);						
					pDC->LineTo(nRX,-rc.top);
                }		
			}
		}
		else if(nTouchBottomX >= nLX && nTouchBottomX <= nRX)
		{
			if(nLY >= rc.bottom  && nRY<= rc.bottom)
			{				
				nLY = GetValidNumber(nLY,rc.bottom,rc.top);		
				pDC->MoveTo(nLX,-nLY);
				pDC->LineTo(nTouchBottomX,-rc.bottom);						
				pDC->LineTo(nRX,-rc.bottom);			

			}
			else if( nLY<= rc.bottom && nRY>= rc.bottom)
			{								
				nRY = GetValidNumber(nRY,rc.bottom,rc.top);		
				pDC->MoveTo(nLX,-rc.bottom);
				pDC->LineTo(nTouchBottomX,-rc.bottom);						
				pDC->LineTo(nRX,-nRY);			
            }	
			else
			{
				nLY = GetValidNumber(nLY,rc.bottom,rc.top);	
				nRY = GetValidNumber(nRY,rc.bottom,rc.top);	
				pDC->MoveTo(nLX,-nLY);								
				pDC->LineTo(nRX,-nLY);
            }
		}
		else
		{
			nLY = GetValidNumber(nLY,rc.bottom,rc.top);
			nRY = GetValidNumber(nRY,rc.bottom,rc.top);
			pDC->MoveTo(nLX,-nLY);
			pDC->LineTo(nRX,-nRY);			
        }
	}
	else
	{
		nLY = GetValidNumber(nLY,rc.bottom,rc.top);
		nRY = GetValidNumber(nRY,rc.bottom,rc.top);
		pDC->MoveTo(nLX,-nLY);
		pDC->LineTo(nRX,-nRY);	
    }	
}

double CXChartStatic::GetXRange()
{
	return m_axisX.dMaxValue-m_axisX.dMinValue;
}

CString CXChartStatic::GetXAxisScale(double dScale)
{
	CString str;
	str.Format(_T("%d"),(int)(dScale));
	return str;
}

CString CXChartStatic::GetYAxisScale(double dScale)
{
	CString str;
	str.Format(_T("%d"),(int)(dScale));
	return str;
}

double CXChartStatic::GetYRange()
{
	return m_axisY.dMaxValue-m_axisY.dMinValue;
}

int CXChartStatic::GetPointX(double dX)
{
	int x = -1;
	if(GetXRange())
	{
		x = (int)(m_rectChart.right-((m_axisX.dMaxValue-dX)/GetXRange()*m_rectChart.Width()));
	}
	return x;
}

int	CXChartStatic::GetPointY(double dY)
{
	int y = -1;
	if (GetYRange())
	{
		y = (int)(m_rectChart.bottom - ((dY-m_axisY.dMinValue)/GetYRange()*m_rectChart.Height()));
	}
	
	return y;
}
double CXChartStatic::PointY2Data(int nPointY)
{
	double dy = XCHART_INVALID_DATA;
	dy = (double)(m_rectChart.bottom - nPointY)/m_rectChart.Height() * GetYRange() + m_axisY.dMinValue;
	return dy;
}

void CXChartStatic::Init()
{	
}

int CXChartStatic::GetCount(int nLineIndex)
{
	return m_dataArray.GetSize();
}

void CXChartStatic::GetValue(int nLineIndex, int iIndex, double &x, double &y,BOOL& bShowPoint)
{
	x = 0.0;
	bShowPoint = FALSE;
	y = XCHART_INVALID_DATA;
	if(iIndex < 0 || iIndex>=GetCount(nLineIndex))
		return;
}
void CXChartStatic::SetValue(int nLineIndex, int iIndex,double x, double y,BOOL bShowPoint)
{
	if(iIndex < 0 || iIndex>=GetCount(nLineIndex))
		return;
}
void CXChartStatic::ClearUp(BOOL bRedraw)
{
	if(bRedraw)
	{
		SetRedraw(FALSE);
	}
	m_dataArray.RemoveAll(); 
	if(bRedraw)
	{
		SetRedraw(TRUE);
		Invalidate(FALSE);
	}	
}
void CXChartStatic::AddData(XCHART_DATA_PTR pData, BOOL bInvalidate)
{
	m_dataArray.Add(*pData);

	if (bInvalidate)
	{
		Invalidate(FALSE);
	}
}
void CXChartStatic::Lock()
{
	EnterCriticalSection(&m_csLineArray);
}

void CXChartStatic::Unlock()
{
	LeaveCriticalSection(&m_csLineArray);
}

// CXChartStatic 诊断

#ifdef _DEBUG
void CXChartStatic::AssertValid() const
{
	CWnd::AssertValid();
}

#ifndef _WIN32_WCE
void CXChartStatic::Dump(CDumpContext& dc) const
{
	CWnd::Dump(dc);
}
#endif
#endif //_DEBUG

BOOL CXChartStatic::PointInData(const CPoint& point,BOOL bMark /*= TRUE*/)
{
	BOOL bRet = FALSE;
	BOOL bBreaked = FALSE;
	if (bMark)
	{
		m_tDragPoint.Clear();
	}
	int nLineCount = m_lineArray.GetSize();
	if (0 >= nLineCount)
	{
		return FALSE;
	}

	for(int i = nLineCount-1; i >=0 && !bBreaked;--i)
	{
		if (-1 != m_nCurrentLine && m_nCurrentLine != i)
		{
			continue;
		}
		int nCount = GetCount(i);
		if(nCount <= 0)
			continue;

		double	dX = 0;
		double	dY = 0;
		BOOL	bShowPoint = FALSE;
		for (int j=0; j<=nCount; ++j)
		{
			GetValue(i,j,dX,dY,bShowPoint);
			if (dY == XCHART_INVALID_DATA)
				continue;
			int x = GetPointX(dX);
			int y = GetPointY(dY);
			if(bShowPoint && x-3 <= point.x && x +3 >= point.x && y-3 <= point.y && y+3 >= point.y)
			//if(bShowPoint && x == point.x && y <= point.y)
			{
				if (bMark)
				{
					m_tDragPoint.nLineIndex = i;
					m_tDragPoint.nPointIndex = j;
					m_tDragPoint.startPoint.x = x;
					m_tDragPoint.startPoint.y = y;

					m_tDragPoint.bValidDrag = TRUE;
				}
				
				bRet = TRUE;
				bBreaked = TRUE;
				break;
			}
		}

	}
	return bRet;
}
// CXChartStatic 消息处理程序
void CXChartStatic::ChartFitted(int nLineIndex,int nPointIndex)
{

}
void CXChartStatic::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	if (m_bSupportDrag && m_rectChart.PtInRect(point))
	{
		m_bDragged = PointInData(point);
		if (m_bDragged)
		{
			SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hFocusCursor); 
		}
 		
	}
	
	if (m_bSupportZoomUp && !m_bDragged)
	{
		m_bLMouseDwn = TRUE;
		m_startPoint = point;
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CXChartStatic::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_bSupportZoomUp && !m_bDragged && m_bLMouseDwn)
	{
		m_endPoint = point;
		ScaleProcess();
		m_bLMouseDwn = FALSE;
	}

	if (m_bSupportDrag && m_bDragged)
	{
		ChartFitted(m_tDragPoint.nLineIndex, m_tDragPoint.nPointIndex);
        
        if (m_pParent != NULL && m_pFnUpdateParentWnd != NULL)
            m_pFnUpdateParentWnd(m_pParent);

		m_bDragged = FALSE;
		SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hNormalCursor);  
		m_tDragPoint.bValidDrag = FALSE;
	}
	
	
	CWnd::OnLButtonUp(nFlags, point);
}

void CXChartStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	BOOL bRefresh = FALSE;
	if (m_bSupportDrag && m_rectChart.PtInRect(point) && PointInData(point,FALSE))
	{
		SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hFocusCursor);  	
	}
	else if (m_bSupportDrag && !m_bDragged)
	{
		SetClassLong(GetSafeHwnd(), GCL_HCURSOR, (LONG)m_hNormalCursor);  
	}

    if (m_bSupportDrag && m_bDragged && m_tDragPoint.bValidDrag && m_rectChart.PtInRect(point))
	{	
		CPoint tmpPoint(point);
		tmpPoint.x = m_tDragPoint.startPoint.x;
		m_tDragPoint.endPoint = tmpPoint;
		bRefresh = TRUE;	
	}

	if (m_bShowPointInfo && m_rectChart.PtInRect(point))
	{
        m_movePoint = point;
		bRefresh = TRUE;
	}
	if (m_bSupportZoomUp && !m_bDragged)
	{
		m_endPoint = point;
	}
	if (bRefresh)
	{
		Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}


void CXChartStatic::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	if (m_bSupportZoomUp)
	{
		m_axisX.ResetAxisRange();
		m_axisY.ResetAxisRange();
		Invalidate(FALSE);
	}
	
	CWnd::OnLButtonDblClk(nFlags, point);
}


void CXChartStatic::ScaleProcess()
{
	CRect rect;	// 鼠标拖动的区域
	if(m_startPoint.x>m_endPoint.x)
	{
		rect.left	= m_endPoint.x;
		rect.right	= m_startPoint.x;
	}
	else
	{
		rect.left	= m_startPoint.x;
		rect.right	= m_endPoint.x;
	}

	if (m_startPoint.y>m_endPoint.y)
	{
		rect.top	= m_endPoint.y;
		rect.bottom	= m_startPoint.y;
	}
	else
	{
		rect.top	= m_startPoint.y;
		rect.bottom	= m_endPoint.y;
	}
	// rect 与 m_rectPlot的交集
	CRect rectScale = IntersectionRect(rect,m_rectChart);

	// 选择区域过小，不进行缩放
	if(rectScale.Width()<10||rectScale.Height()<10)
	{
		return;
	}
	// 缩放处理
	float newXAxisLwLmt,newXAxisUpLmt;
	float newYAxisLwLmt,newYAxisUpLmt;
	newXAxisLwLmt = m_axisX.dMinValue + (double)(rectScale.left-m_rectChart.left)*GetXRange()/m_rectChart.Width();
	newXAxisUpLmt = m_axisX.dMinValue + (double)(rectScale.right-m_rectChart.left)*GetXRange()/m_rectChart.Width();
	newYAxisLwLmt = m_axisY.dMinValue + (double)(m_rectChart.bottom-rectScale.bottom)*GetYRange()/m_rectChart.Height();
	newYAxisUpLmt = m_axisY.dMinValue + (double)(m_rectChart.bottom-rectScale.top)*GetYRange()/m_rectChart.Height();
	m_axisX.SetAxisRange(newXAxisLwLmt,newXAxisUpLmt);
	m_axisY.SetAxisRange(newYAxisLwLmt,newYAxisUpLmt);
	RefreshLayout();
	Invalidate(FALSE);
	//m_bAdjustable = FALSE;
}

CRect CXChartStatic::IntersectionRect( const CRect& rect1,const CRect& rect2 )
{
	CRect interRect;	//交集矩形
	interRect.left		=	(rect1.left<rect2.left)?(rect2.left):(rect1.left);
	interRect.right		=	(rect1.right<rect2.right)?(rect1.right):(rect2.right);
	interRect.top		=	(rect1.top<rect2.top)?(rect2.top):(rect1.top);
	interRect.bottom	=	(rect1.bottom<rect2.bottom)?(rect1.bottom):(rect2.bottom);	
	return interRect;
}

BOOL CXChartStatic::PointInRect(const CRect& rect,const CPoint& point )
{
	BOOL bRet = FALSE;
	if( rect.left <= point.x
		&& point.x <= rect.right
		&& rect.top <= point.y
		&& point.y<= rect.bottom
	  )
	{
		bRet = TRUE;

	}

	return bRet;
}


void CXChartStatic::DrawCoordinateBackground(CDC* pDC)
{

}
