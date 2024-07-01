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
#include "XChartData.h"

typedef struct _AXISX_T
{
    CString strName;
    BOOL  bSelected;
    float fZoom;
    BOOL  bShow;
    int	nLineWidth;
    int	 nLineStyle;
    double dMinValue; 
    double dMaxValue;
    double dOrgMin;
    double dOrgMax;
    double dStart;
    double dGap;
    COLORREF color;

    _AXISX_T()
    {
        strName = _T("");
        bSelected = FALSE;
        fZoom = 1.0;
        bShow = TRUE;
        nLineWidth = 1;
        nLineStyle = PS_SOLID;
        dMinValue = 0;
        dMaxValue = 256; 
        dOrgMin = 0;
        dOrgMax = 256;
        dGap = 32;
        dStart = 0;
        color = RGB(255,255,255);

    }
    void SetOrgAxisRange(double dMinValue,double dMaxValue)
    {
        this->dMinValue = dMinValue;
        this->dMaxValue = dMaxValue;
        this->dOrgMin = dMinValue;
        this->dOrgMax = dMaxValue;
    }
    void ResetAxisRange()
    {
        this->dMinValue = this->dOrgMin;
        this->dMaxValue = this->dOrgMax ;
    }
    void SetAxisRange(double dMinValue,double dMaxValue)
    {
        this->dMinValue = dMinValue;
        this->dMaxValue = dMaxValue;
    }

    void Clear()
    {
        dStart = 0;
    }
}AXISX_T;

typedef enum _LINE_TYPE_E{    
    E_POLY_LINE = 0,  
    E_SQUARE_WAVE, 
    E_CURVED_LINE, 
    E_LINE_MAX		
}LINE_TYPE_E;

typedef struct _LINE_INFO_T
{
    CString strName;
    int nAxisYIndex;
    int nLineWidth;
    int nLineStyle;
    COLORREF color;
    BOOL bShow;
    LINE_TYPE_E eLineType;
    double  nMin;
    double  nMax;

    _LINE_INFO_T()
    {
        strName = "0";
        nAxisYIndex = 0;
        color = 0xFFFFFF;
        bShow = TRUE;
        nLineWidth = 1;
        nLineStyle = PS_SOLID;
        nMin = 0;
        nMax = 0;
        eLineType = E_POLY_LINE;
    }

    _LINE_INFO_T(LPCTSTR strName,COLORREF color,BOOL bShow)
    {
        this->strName = strName;
        this->nAxisYIndex = 0;
        this->color = color;
        this->bShow = bShow;
        this->nLineWidth = 1;
        this->nLineStyle = PS_SOLID;
        this->nMin = 0;
        this->nMax = 0;
        eLineType = E_POLY_LINE;
    }

}LINE_INFO_T;


typedef struct _CHART_LEGEND_INFO
{
    CRect rect;
    COLORREF color;
    BOOL bShow;
    BOOL bShowCusor;
}CHART_LEGEND_INFO;


typedef struct _DRAG_POINT_INFO
{
    CPoint startPoint;
    CPoint endPoint;
    int nLineIndex;
    int nPointIndex;
    BOOL bValidDrag;
    _DRAG_POINT_INFO()
    {
        ZeroMemory(this,sizeof(_DRAG_POINT_INFO));
    }
    void Clear()
    {
        ZeroMemory(this,sizeof(_DRAG_POINT_INFO));
    }
}DRAG_POINT_INFO;

typedef CArray<LINE_INFO_T,LINE_INFO_T>	CLineInfoArray;
#define XCHART_INVALID_DATA  (short)(0x7FFF)


#define HSV_GRAY_GAIN			(180)
#define HSV_HUE_GAIN			(180)
#define HSV_SATURATION_GAIN		(2048)

enum E_HSV_CATEGORY{    
    E_HSV_HUE_LINE0 = 0,  
    E_HSV_HUE_LINE1,
    E_HSV_HUE_LINE2,
    E_HSV_CATEGORY_MAX		
};

typedef struct _HSV_INFO_T:XCHART_DATA
{
    double agHsv[E_HSV_CATEGORY_MAX];
    _HSV_INFO_T()
    {
        memset(this,0,sizeof(_HSV_INFO_T));
        this->dwSize = sizeof(_HSV_INFO_T);
        agHsv[E_HSV_HUE_LINE0]	= XCHART_INVALID_DATA;
        agHsv[E_HSV_HUE_LINE1]	= XCHART_INVALID_DATA;
        agHsv[E_HSV_HUE_LINE2]	= XCHART_INVALID_DATA;
    }

}HSV_INFO_T,*PHSV_INFO_PTR;
