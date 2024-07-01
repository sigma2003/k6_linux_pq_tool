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
#pragma once
#pragma warning(disable : 4224 4100)
#include "XChartData.h"
#include "XChartDefine.h"

typedef void (__stdcall *FnUpdateParentWnd)(LPVOID pParent);

// CXChartStatic 视图
class CXChartStatic : public CStatic
{

public:
	virtual void Lock();
	virtual void Unlock();
	virtual void AddData(XCHART_DATA_PTR pData, BOOL bInvalidate = TRUE);
	virtual void ClearUp(BOOL bRedraw = TRUE);
	virtual int	 GetCount(int nLineIndex);
	virtual void GetValue(int nLineIndex, int iIndex,double &x, double &y,BOOL& bShowPoint);
	virtual void SetValue(int nLineIndex, int iIndex,double x, double y,BOOL bShowPoint);
	virtual void ChartFitted(int nLineIndex,int nPointIndex);

    FnUpdateParentWnd m_pFnUpdateParentWnd;
    LPVOID m_pParent;
    CLineInfoArray      m_lineArray;	
    BOOL	m_bShowPointInfo;
    BOOL    m_bSupportZoomUp;
    BOOL	m_bSupportDrag;
    int		m_nCurrentLine;
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

protected:
	virtual void Init();
protected:
	CXChartStatic();           // 动态创建所使用的受保护的构造函数
	DECLARE_DYNCREATE(CXChartStatic)
	virtual ~CXChartStatic();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	//virtual void OnInitialUpdate();     // 构造后的第一次
	virtual void OnPaint();      // 重写以绘制该视图
	virtual void DrawBackground(CDC* pDC);
	virtual void DrawXCoordinate(CDC* pDC);
	virtual void DrawYCoordinate(CDC* pDC);
	virtual void DrawGrids(CDC* pDC);		// 绘制网格
	virtual void DrawLegend(CDC* pDC);
	virtual void DrawItem(CDC* pDC);
	virtual void DrawZoomRect(CDC* pDC);
	virtual void DrawPointInfo(CDC* pDC);
    virtual void DrawCoordinateBackground(CDC* pDC);
	virtual	CString GetXAxisScale(double dScale);
	virtual	CString GetYAxisScale(double dScale);

	virtual void RefreshLayout();

	DECLARE_MESSAGE_MAP()
protected:
	inline int		GetPointX(double dX);
	inline int		GetPointY(double dY);
	inline double	GetXRange();
	inline double	GetYRange();

	inline double	PointY2Data(int nPointY);

	void    DrawLine(CDC* pDC, double x0,double y0,double x1,double y1, CRect &rect);
	inline double  GetValidNumber(double n, double nMin, double nMax);
	BOOL PointInData(const CPoint& point,BOOL bMark = TRUE);

	void  ScaleProcess();
	CRect IntersectionRect( const CRect& rect1,const CRect& rect2 );
	BOOL  PointInRect(const CRect& rect,const CPoint& point );

protected:
	AXISX_T             m_axisX;
	AXISX_T				m_axisY;
	float				m_fZoomX;

	static const int MARGIN;
	static const DWORD DEFAULT_BAK_CLR;
	static const DWORD DEFAULT_AVG_BAK_CLR;
	static const DWORD DEFAULT_POINT_CLR;
	static const DWORD DEFAULT_AXIS_CLR;
	static const DWORD DEFAULT_FONT_CLR;
	static const DWORD DEFAULT_ALIGNAXIS_CLR;
	static const DWORD MAX_COLOR_COUNT;
	static const COLORREF m_arrChartColor[];

	CRITICAL_SECTION m_csLineArray;
	CXChartData m_dataArray;


	CFont   m_fontCoordinate;
	CPen    m_penCoordinate;
	CPen    m_penAlignAxis;
	CPen    m_penDotGray;
	CPen    m_penDotWhite;
	CPen    m_penSoldGray;
	CPen    m_penSoldRed;
	CPen    m_penSoldYellow;
	CRect   m_rectAxisY;
	CRect   m_rectHeader;
	
	BOOL    m_bChartSelect;


	BOOL    m_bAutoScroll;
	// Average 
	BOOL    m_bShowAvg;
	CPoint  m_ptAvgStart;
	CPoint  m_ptAvgEnd;


	CHART_LEGEND_INFO m_legendInfo;

	// 布局相关
	CRect	m_rectCtrl;                 // 控件矩形区域
	CRect   m_rectChart;                // 绘图矩形区域
	CRect	m_rectTitle;				// 标题矩形区域
	CRect	m_rectLegend;				// 图例矩形区域
	int		m_marginLeft;				// 左侧留白宽度
	int		m_marginRight;				// 右侧留白宽度
	int		m_marginTop;				// 上部留白宽度
	int		m_marginBottom;				// 下部留白宽度
	int		m_titleHight;				// 标题高度
	DWORD   m_dwLegendWidth;
	DWORD   m_dwLegendHight;
	

	

	HCURSOR m_hNormalCursor;
	HCURSOR m_hFocusCursor;
	
    DRAG_POINT_INFO	m_tDragPoint;
public:
	BOOL	m_bLMouseDwn;
	BOOL	m_bDragged;
	CPoint	m_startPoint,m_endPoint;	// 鼠标左键起止点
	CPoint	m_movePoint;
protected:
	CString m_strTitle;


};


