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
#include "CCmDlg.h"
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


int m_nREC601SpinID[12] =	{IDC_SPIN_CM_REC601_A11, IDC_SPIN_CM_REC601_A12, IDC_SPIN_CM_REC601_A13,
IDC_SPIN_CM_REC601_A21, IDC_SPIN_CM_REC601_A22, IDC_SPIN_CM_REC601_A23,
IDC_SPIN_CM_REC601_A31, IDC_SPIN_CM_REC601_A32, IDC_SPIN_CM_REC601_A33,
IDC_SPIN_CM_REC601_C1, IDC_SPIN_CM_REC601_C2, IDC_SPIN_CM_REC601_C3};

int m_nREC601EditID[12] =	{IDC_EDIT_CM_REC601_A11, IDC_EDIT_CM_REC601_A12, IDC_EDIT_CM_REC601_A13,
IDC_EDIT_CM_REC601_A21, IDC_EDIT_CM_REC601_A22, IDC_EDIT_CM_REC601_A23,
IDC_EDIT_CM_REC601_A31, IDC_EDIT_CM_REC601_A32, IDC_EDIT_CM_REC601_A33,
IDC_EDIT_CM_REC601_C1, IDC_EDIT_CM_REC601_C2, IDC_EDIT_CM_REC601_C3};

int m_nREC709SpinID[12] =	{IDC_SPIN_CM_REC709_A11, IDC_SPIN_CM_REC709_A12, IDC_SPIN_CM_REC709_A13,
IDC_SPIN_CM_REC709_A21, IDC_SPIN_CM_REC709_A22, IDC_SPIN_CM_REC709_A23,
IDC_SPIN_CM_REC709_A31, IDC_SPIN_CM_REC709_A32, IDC_SPIN_CM_REC709_A33,
IDC_SPIN_CM_REC709_C1, IDC_SPIN_CM_REC709_C2, IDC_SPIN_CM_REC709_C3};

int m_nREC709EditID[12] =	{IDC_EDIT_CM_REC709_A11, IDC_EDIT_CM_REC709_A12, IDC_EDIT_CM_REC709_A13,
IDC_EDIT_CM_REC709_A21, IDC_EDIT_CM_REC709_A22, IDC_EDIT_CM_REC709_A23,
IDC_EDIT_CM_REC709_A31, IDC_EDIT_CM_REC709_A32, IDC_EDIT_CM_REC709_A33,
IDC_EDIT_CM_REC709_C1, IDC_EDIT_CM_REC709_C2, IDC_EDIT_CM_REC709_C3};

int m_nRECFCCSpinID[12] =	{IDC_SPIN_CM_RECFCC_A11, IDC_SPIN_CM_RECFCC_A12, IDC_SPIN_CM_RECFCC_A13,
IDC_SPIN_CM_RECFCC_A21, IDC_SPIN_CM_RECFCC_A22, IDC_SPIN_CM_RECFCC_A23,
IDC_SPIN_CM_RECFCC_A31, IDC_SPIN_CM_RECFCC_A32, IDC_SPIN_CM_RECFCC_A33,
IDC_SPIN_CM_RECFCC_C1, IDC_SPIN_CM_RECFCC_C2, IDC_SPIN_CM_RECFCC_C3};

int m_nRECFCCEditID[12] =	{IDC_EDIT_CM_RECFCC_A11, IDC_EDIT_CM_RECFCC_A12, IDC_EDIT_CM_RECFCC_A13,
IDC_EDIT_CM_RECFCC_A21, IDC_EDIT_CM_RECFCC_A22, IDC_EDIT_CM_RECFCC_A23,
IDC_EDIT_CM_RECFCC_A31, IDC_EDIT_CM_RECFCC_A32, IDC_EDIT_CM_RECFCC_A33,
IDC_EDIT_CM_RECFCC_C1, IDC_EDIT_CM_RECFCC_C2, IDC_EDIT_CM_RECFCC_C3};

int m_nREC624SpinID[12] =	{IDC_SPIN_CM_REC624_A11, IDC_SPIN_CM_REC624_A12, IDC_SPIN_CM_REC624_A13,
IDC_SPIN_CM_REC624_A21, IDC_SPIN_CM_REC624_A22, IDC_SPIN_CM_REC624_A23,
IDC_SPIN_CM_REC624_A31, IDC_SPIN_CM_REC624_A32, IDC_SPIN_CM_REC624_A33,
IDC_SPIN_CM_REC624_C1, IDC_SPIN_CM_REC624_C2, IDC_SPIN_CM_REC624_C3};

int m_nREC624EditID[12] =	{IDC_EDIT_CM_REC624_A11, IDC_EDIT_CM_REC624_A12, IDC_EDIT_CM_REC624_A13,
IDC_EDIT_CM_REC624_A21, IDC_EDIT_CM_REC624_A22, IDC_EDIT_CM_REC624_A23,
IDC_EDIT_CM_REC624_A31, IDC_EDIT_CM_REC624_A32, IDC_EDIT_CM_REC624_A33,
IDC_EDIT_CM_REC624_C1, IDC_EDIT_CM_REC624_C2, IDC_EDIT_CM_REC624_C3};

int m_nREC240MSpinID[12] =	{IDC_SPIN_CM_REC240M_A11, IDC_SPIN_CM_REC240M_A12, IDC_SPIN_CM_REC240M_A13,
IDC_SPIN_CM_REC240M_A21, IDC_SPIN_CM_REC240M_A22, IDC_SPIN_CM_REC240M_A23,
IDC_SPIN_CM_REC240M_A31, IDC_SPIN_CM_REC240M_A32, IDC_SPIN_CM_REC240M_A33,
IDC_SPIN_CM_REC240M_C1, IDC_SPIN_CM_REC240M_C2, IDC_SPIN_CM_REC240M_C3};

int m_nREC240MEditID[12] =	{IDC_EDIT_CM_REC240M_A11, IDC_EDIT_CM_REC240M_A12, IDC_EDIT_CM_REC240M_A13,
IDC_EDIT_CM_REC240M_A21, IDC_EDIT_CM_REC240M_A22, IDC_EDIT_CM_REC240M_A23,
IDC_EDIT_CM_REC240M_A31, IDC_EDIT_CM_REC240M_A32, IDC_EDIT_CM_REC240M_A33,
IDC_EDIT_CM_REC240M_C1, IDC_EDIT_CM_REC240M_C2, IDC_EDIT_CM_REC240M_C3};

int m_nCurCmSpinID[12] =	{IDC_SPIN_CM_A11, IDC_SPIN_CM_A12, IDC_SPIN_CM_A13,
IDC_SPIN_CM_A21, IDC_SPIN_CM_A22, IDC_SPIN_CM_A23,
IDC_SPIN_CM_A31, IDC_SPIN_CM_A32, IDC_SPIN_CM_A33,
IDC_SPIN_CM_C1, IDC_SPIN_CM_C2, IDC_SPIN_CM_C3};

int m_nCurCmEditID[12] =	{IDC_EDIT_CM_A11, IDC_EDIT_CM_A12, IDC_EDIT_CM_A13,
IDC_EDIT_CM_A21, IDC_EDIT_CM_A22, IDC_EDIT_CM_A23,
IDC_EDIT_CM_A31, IDC_EDIT_CM_A32, IDC_EDIT_CM_A33,
IDC_EDIT_CM_C1, IDC_EDIT_CM_C2, IDC_EDIT_CM_C3};

int m_nColorConverterSpinID[3][3] =	{{IDC_SPIN_CM_COLOR_CONVERTER_A11, IDC_SPIN_CM_COLOR_CONVERTER_A12, IDC_SPIN_CM_COLOR_CONVERTER_A13},
{IDC_SPIN_CM_COLOR_CONVERTER_A21, IDC_SPIN_CM_COLOR_CONVERTER_A22, IDC_SPIN_CM_COLOR_CONVERTER_A23},
{IDC_SPIN_CM_COLOR_CONVERTER_A31, IDC_SPIN_CM_COLOR_CONVERTER_A32, IDC_SPIN_CM_COLOR_CONVERTER_A33}};

int m_nColorConverterEditID[3][3] =	{{IDC_EDIT_CM_COLOR_CONVERTER_A11, IDC_EDIT_CM_COLOR_CONVERTER_A12, IDC_EDIT_CM_COLOR_CONVERTER_A13},
{IDC_EDIT_CM_COLOR_CONVERTER_A21, IDC_EDIT_CM_COLOR_CONVERTER_A22, IDC_EDIT_CM_COLOR_CONVERTER_A23},
{IDC_EDIT_CM_COLOR_CONVERTER_A31, IDC_EDIT_CM_COLOR_CONVERTER_A32, IDC_EDIT_CM_COLOR_CONVERTER_A33}};


CCmDlg *g_Cm;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// ColorMatrix dialog


CCmDlg::CCmDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCmDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(ColorMatrix)
	m_bColorMatrix_Sync = FALSE;
	//}}AFX_DATA_INIT

	g_Cm = (CCmDlg *)this;

	m_nCurCmSelection = 0;
	m_nDataFormat = 0;
	m_nCurColorConverter = 0;

	InitialCmData();
	InitialColorMatrix();
	InitialConverterMatrix();
	m_nRed = 255;
	m_nGreen = 0;
	m_nBlue = 0;
	m_nY = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][0][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][0][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][0][2])/4096;
	m_nU = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][1][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][1][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][1][2])/4096;
	m_nV = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][2][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][2][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][2][2])/4096;
	m_color = RGB(m_nRed, m_nGreen, m_nBlue);
}

CCmDlg::~CCmDlg()
{	

}

void CCmDlg::InitialColorMatrix()
{
	m_curColorMatrix.a11 = 526;
	m_curColorMatrix.a12 = 1032;
	m_curColorMatrix.a13 = 201;
	m_curColorMatrix.a21 = 64;
	m_curColorMatrix.a22 = -305;
	m_curColorMatrix.a23 = -596;
	m_curColorMatrix.a31 = 899;
	m_curColorMatrix.a32 = 512;
	m_curColorMatrix.a33 = 899;
	m_curColorMatrix.c1 = -754;
	m_curColorMatrix.c2 = -145;
	m_curColorMatrix.c3 = 512;
}

void CCmDlg::InitialConverterMatrix()
{
	//BT709 Default
	m_converterMatrix.m_nRGB_YUV[1][0][0] = 4096;    // YUV2RGB
	m_converterMatrix.m_nRGB_YUV[1][0][1] = 0;
	m_converterMatrix.m_nRGB_YUV[1][0][2] = 6450;
	m_converterMatrix.m_nRGB_YUV[1][1][0] = 4096;
	m_converterMatrix.m_nRGB_YUV[1][1][1] = -767;
	m_converterMatrix.m_nRGB_YUV[1][1][2] = -1917;
	m_converterMatrix.m_nRGB_YUV[1][2][0] = 4096;
	m_converterMatrix.m_nRGB_YUV[1][2][1] = 7601;
	m_converterMatrix.m_nRGB_YUV[1][2][2] = 0;

	m_converterMatrix.m_nRGB_YUV[0][0][0] = 871;    //RGB2YUV
	m_converterMatrix.m_nRGB_YUV[0][0][1] = 2929;
	m_converterMatrix.m_nRGB_YUV[0][0][2] = 296;
	m_converterMatrix.m_nRGB_YUV[0][1][0] = -496;
	m_converterMatrix.m_nRGB_YUV[0][1][1] = -1579;
	m_converterMatrix.m_nRGB_YUV[0][1][2] = 2048;
	m_converterMatrix.m_nRGB_YUV[0][2][0] = 2048;
	m_converterMatrix.m_nRGB_YUV[0][2][1] = -1860;
	m_converterMatrix.m_nRGB_YUV[0][2][2] = -188;
}

void CCmDlg::InitialCmData()
{
	//rgb_to_ycbcr

	//full
	m_cmData.rgb_to_ycbcr[0][0].a11 = 526;//bt_601
	m_cmData.rgb_to_ycbcr[0][0].a12 = 1032;
	m_cmData.rgb_to_ycbcr[0][0].a13 = 201;
	m_cmData.rgb_to_ycbcr[0][0].a21 = 64;
	m_cmData.rgb_to_ycbcr[0][0].a22 = -305;
	m_cmData.rgb_to_ycbcr[0][0].a23 = -596;
	m_cmData.rgb_to_ycbcr[0][0].a31 = 899;
	m_cmData.rgb_to_ycbcr[0][0].a32 = 512;
	m_cmData.rgb_to_ycbcr[0][0].a33 = 899;
	m_cmData.rgb_to_ycbcr[0][0].c1 = -754;
	m_cmData.rgb_to_ycbcr[0][0].c2 = -145;
	m_cmData.rgb_to_ycbcr[0][0].c3 = 512;

	m_cmData.rgb_to_ycbcr[0][1].a11 = 375;//bt_709
	m_cmData.rgb_to_ycbcr[0][1].a12 = 1257;
	m_cmData.rgb_to_ycbcr[0][1].a13 = 127;
	m_cmData.rgb_to_ycbcr[0][1].a21 = 64;
	m_cmData.rgb_to_ycbcr[0][1].a22 = -207;
	m_cmData.rgb_to_ycbcr[0][1].a23 = -692;
	m_cmData.rgb_to_ycbcr[0][1].a31 = 899;
	m_cmData.rgb_to_ycbcr[0][1].a32 = 512;
	m_cmData.rgb_to_ycbcr[0][1].a33 = 899;
	m_cmData.rgb_to_ycbcr[0][1].c1 = -817;
	m_cmData.rgb_to_ycbcr[0][1].c2 = -82;
	m_cmData.rgb_to_ycbcr[0][1].c3 = 512;
	//limit
	m_cmData.rgb_to_ycbcr[1][0].a11 = 612;
	m_cmData.rgb_to_ycbcr[1][0].a12 = 1202;
	m_cmData.rgb_to_ycbcr[1][0].a13 = 233;
	m_cmData.rgb_to_ycbcr[1][0].a21 = 0;
	m_cmData.rgb_to_ycbcr[1][0].a22 = -352;
	m_cmData.rgb_to_ycbcr[1][0].a23 = -694;
	m_cmData.rgb_to_ycbcr[1][0].a31 = 1046;
	m_cmData.rgb_to_ycbcr[1][0].a32 = 512;
	m_cmData.rgb_to_ycbcr[1][0].a33 = 1046;
	m_cmData.rgb_to_ycbcr[1][0].c1 = -876;
	m_cmData.rgb_to_ycbcr[1][0].c2 = -170;
	m_cmData.rgb_to_ycbcr[1][0].c3 = 512;

	m_cmData.rgb_to_ycbcr[1][1].a11 = 436;
	m_cmData.rgb_to_ycbcr[1][1].a12 = 1464;
	m_cmData.rgb_to_ycbcr[1][1].a13 = 147;
	m_cmData.rgb_to_ycbcr[1][1].a21 = 0;
	m_cmData.rgb_to_ycbcr[1][1].a22 = -240;
	m_cmData.rgb_to_ycbcr[1][1].a23 = -807;
	m_cmData.rgb_to_ycbcr[1][1].a31 = 1046;
	m_cmData.rgb_to_ycbcr[1][1].a32 = 512;
	m_cmData.rgb_to_ycbcr[1][1].a33 = 1046;
	m_cmData.rgb_to_ycbcr[1][1].c1 = -950;
	m_cmData.rgb_to_ycbcr[1][1].c2 = -96;
	m_cmData.rgb_to_ycbcr[1][1].c3 = 512;

	//ycbcr_to_rgb

	//full
	m_cmData.ycbcr_to_rgb[0][0].a11 = 1192;//bt_601
	m_cmData.ycbcr_to_rgb[0][0].a12 = 0;
	m_cmData.ycbcr_to_rgb[0][0].a13 = 1634;
	m_cmData.ycbcr_to_rgb[0][0].a21 = 1192;
	m_cmData.ycbcr_to_rgb[0][0].a22 = -401;
	m_cmData.ycbcr_to_rgb[0][0].a23 = -832;
	m_cmData.ycbcr_to_rgb[0][0].a31 = 1192;
	m_cmData.ycbcr_to_rgb[0][0].a32 = 2065;
	m_cmData.ycbcr_to_rgb[0][0].a33 = 0;
	m_cmData.ycbcr_to_rgb[0][0].c1 = 0;
	m_cmData.ycbcr_to_rgb[0][0].c2 = 0;
	m_cmData.ycbcr_to_rgb[0][0].c3 = 0;

	m_cmData.ycbcr_to_rgb[0][1].a11 = 1192;//bt_709
	m_cmData.ycbcr_to_rgb[0][1].a12 = 0;
	m_cmData.ycbcr_to_rgb[0][1].a13 = 1835;
	m_cmData.ycbcr_to_rgb[0][1].a21 = 1192;
	m_cmData.ycbcr_to_rgb[0][1].a22 = -218;
	m_cmData.ycbcr_to_rgb[0][1].a23 = -545;
	m_cmData.ycbcr_to_rgb[0][1].a31 = 1192;
	m_cmData.ycbcr_to_rgb[0][1].a32 = 2163;
	m_cmData.ycbcr_to_rgb[0][1].a33 = 0;
	m_cmData.ycbcr_to_rgb[0][1].c1 = 0;
	m_cmData.ycbcr_to_rgb[0][1].c2 = 0;
	m_cmData.ycbcr_to_rgb[0][1].c3 = 0;

	m_cmData.ycbcr_to_rgb[0][2].a11 = 1192;//bt_fcc
	m_cmData.ycbcr_to_rgb[0][2].a12 = 0;
	m_cmData.ycbcr_to_rgb[0][2].a13 = 1672;
	m_cmData.ycbcr_to_rgb[0][2].a21 = 1192;
	m_cmData.ycbcr_to_rgb[0][2].a22 = -395;
	m_cmData.ycbcr_to_rgb[0][2].a23 = -847;
	m_cmData.ycbcr_to_rgb[0][2].a31 = 1192;
	m_cmData.ycbcr_to_rgb[0][2].a32 = 2165;
	m_cmData.ycbcr_to_rgb[0][2].a33 = 0;
	m_cmData.ycbcr_to_rgb[0][2].c1 = 0;
	m_cmData.ycbcr_to_rgb[0][2].c2 = 0;
	m_cmData.ycbcr_to_rgb[0][2].c3 = 0;

	m_cmData.ycbcr_to_rgb[0][3].a11 = 1192;//bt_624
	m_cmData.ycbcr_to_rgb[0][3].a12 = 0;
	m_cmData.ycbcr_to_rgb[0][3].a13 = 1672;
	m_cmData.ycbcr_to_rgb[0][3].a21 = 1192;
	m_cmData.ycbcr_to_rgb[0][3].a22 = -409;
	m_cmData.ycbcr_to_rgb[0][3].a23 = -852;
	m_cmData.ycbcr_to_rgb[0][3].a31 = 1192;
	m_cmData.ycbcr_to_rgb[0][3].a32 = 2114;
	m_cmData.ycbcr_to_rgb[0][3].a33 = 0;
	m_cmData.ycbcr_to_rgb[0][3].c1 = 0;
	m_cmData.ycbcr_to_rgb[0][3].c2 = 0;
	m_cmData.ycbcr_to_rgb[0][3].c3 = 0;

	m_cmData.ycbcr_to_rgb[0][4].a11 = 1192;//t_240M
	m_cmData.ycbcr_to_rgb[0][4].a12 = 0;
	m_cmData.ycbcr_to_rgb[0][4].a13 = 1876;
	m_cmData.ycbcr_to_rgb[0][4].a21 = 1192;
	m_cmData.ycbcr_to_rgb[0][4].a22 = -270;
	m_cmData.ycbcr_to_rgb[0][4].a23 = -568;
	m_cmData.ycbcr_to_rgb[0][4].a31 = 1192;
	m_cmData.ycbcr_to_rgb[0][4].a32 = 2175;
	m_cmData.ycbcr_to_rgb[0][4].a33 = 0;
	m_cmData.ycbcr_to_rgb[0][4].c1 = 0;
	m_cmData.ycbcr_to_rgb[0][4].c2 = 0;
	m_cmData.ycbcr_to_rgb[0][4].c3 = 0;

	//limit
	m_cmData.ycbcr_to_rgb[1][0].a11 = 1024;//bt_601
	m_cmData.ycbcr_to_rgb[1][0].a12 = 0;
	m_cmData.ycbcr_to_rgb[1][0].a13 = 1403;
	m_cmData.ycbcr_to_rgb[1][0].a21 = 1024;
	m_cmData.ycbcr_to_rgb[1][0].a22 = -344;
	m_cmData.ycbcr_to_rgb[1][0].a23 = -714;
	m_cmData.ycbcr_to_rgb[1][0].a31 = 1024;
	m_cmData.ycbcr_to_rgb[1][0].a32 = 1774;
	m_cmData.ycbcr_to_rgb[1][0].a33 = 0;
	m_cmData.ycbcr_to_rgb[1][0].c1 = 0;
	m_cmData.ycbcr_to_rgb[1][0].c2 = 0;
	m_cmData.ycbcr_to_rgb[1][0].c3 = 0;

	m_cmData.ycbcr_to_rgb[1][1].a11 = 1024;
	m_cmData.ycbcr_to_rgb[1][1].a12 = 0;
	m_cmData.ycbcr_to_rgb[1][1].a13 = 1576;
	m_cmData.ycbcr_to_rgb[1][1].a21 = 1024;
	m_cmData.ycbcr_to_rgb[1][1].a22 = -187;
	m_cmData.ycbcr_to_rgb[1][1].a23 = -468;
	m_cmData.ycbcr_to_rgb[1][1].a31 = 1024;
	m_cmData.ycbcr_to_rgb[1][1].a32 = 1857;
	m_cmData.ycbcr_to_rgb[1][1].a33 = 0;
	m_cmData.ycbcr_to_rgb[1][1].c1 = 0;
	m_cmData.ycbcr_to_rgb[1][1].c2 = 0;
	m_cmData.ycbcr_to_rgb[1][1].c3 = 0;

	m_cmData.ycbcr_to_rgb[1][2].a11 = 1192;//bt_fcc
	m_cmData.ycbcr_to_rgb[1][2].a12 = 0;
	m_cmData.ycbcr_to_rgb[1][2].a13 = 1672;
	m_cmData.ycbcr_to_rgb[1][2].a21 = 1192;
	m_cmData.ycbcr_to_rgb[1][2].a22 = -395;
	m_cmData.ycbcr_to_rgb[1][2].a23 = -847;
	m_cmData.ycbcr_to_rgb[1][2].a31 = 1192;
	m_cmData.ycbcr_to_rgb[1][2].a32 = 2165;
	m_cmData.ycbcr_to_rgb[1][2].a33 = 0;
	m_cmData.ycbcr_to_rgb[1][2].c1 = 0;
	m_cmData.ycbcr_to_rgb[1][2].c2 = 0;
	m_cmData.ycbcr_to_rgb[1][2].c3 = 0;

	m_cmData.ycbcr_to_rgb[1][3].a11 = 1192;//bt_624
	m_cmData.ycbcr_to_rgb[1][3].a12 = 0;
	m_cmData.ycbcr_to_rgb[1][3].a13 = 1672;
	m_cmData.ycbcr_to_rgb[1][3].a21 = 1192;
	m_cmData.ycbcr_to_rgb[1][3].a22 = -409;
	m_cmData.ycbcr_to_rgb[1][3].a23 = -852;
	m_cmData.ycbcr_to_rgb[1][3].a31 = 1192;
	m_cmData.ycbcr_to_rgb[1][3].a32 = 2114;
	m_cmData.ycbcr_to_rgb[1][3].a33 = 0;
	m_cmData.ycbcr_to_rgb[1][3].c1 = 0;
	m_cmData.ycbcr_to_rgb[1][3].c2 = 0;
	m_cmData.ycbcr_to_rgb[1][3].c3 = 0;

	m_cmData.ycbcr_to_rgb[1][4].a11 = 1192;//t_240M
	m_cmData.ycbcr_to_rgb[1][4].a12 = 0;
	m_cmData.ycbcr_to_rgb[1][4].a13 = 1876;
	m_cmData.ycbcr_to_rgb[1][4].a21 = 1192;
	m_cmData.ycbcr_to_rgb[1][4].a22 = -270;
	m_cmData.ycbcr_to_rgb[1][4].a23 = -568;
	m_cmData.ycbcr_to_rgb[1][4].a31 = 1192;
	m_cmData.ycbcr_to_rgb[1][4].a32 = 2175;
	m_cmData.ycbcr_to_rgb[1][4].a33 = 0;
	m_cmData.ycbcr_to_rgb[1][4].c1 = 0;
	m_cmData.ycbcr_to_rgb[1][4].c2 = 0;
	m_cmData.ycbcr_to_rgb[1][4].c3 = 0;

}

void CCmDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(ColorMatrix)
	DDX_Check(pDX, IDC_CHECK_CM_SYNC, m_bColorMatrix_Sync);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CCmDlg, CDialog)
	//{{AFX_MSG_MAP(ColorMatrix)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CM_COPY, OnCmCopy)
	ON_BN_CLICKED(IDC_BTN_CM_PASTE, OnCmPaste)
	ON_BN_CLICKED(IDC_BTN_CM_EXPORT, OnBtnCmSaveParam)
	ON_BN_CLICKED(IDC_BTN_CM_IMPORT, OnBtnCmLoadParam)

	ON_BN_CLICKED(IDC_BTN_CM_RGB2YUV, OnBtnCmRgb2Yuv)
	ON_BN_CLICKED(IDC_BTN_CM_YUV2RGB, OnBtnCmYuv2Rgb)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC601_C3, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_C3, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_COLOR_CONVERTER_A33, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC709_C3, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_RECFCC_C3, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC624_C3, OnDeltaposSpin)

	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A11, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A12, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A13, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A21, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A22, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A23, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A31, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A32, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_A33, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_C1, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_C2, OnDeltaposSpin)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CM_REC240M_C3, OnDeltaposSpin)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// AISR message handlers


BOOL CCmDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CButton*)GetDlgItem(IDC_CHECK_CM_SYNC))->SetCheck(m_bColorMatrix_Sync);
	
	((CComboBox *)GetDlgItem(IDC_COMBO_CM_SELECTION))->SetCurSel(m_nCurCmSelection);
	((CComboBox *)GetDlgItem(IDC_COMBO_CM_COLORSPACE_CONVERTER))->SetCurSel(m_nCurColorConverter);

	((CButton *)GetDlgItem(IDC_RADIO_CM_RANGE_FULL))->SetCheck(m_nDataFormat == 0);
	((CButton *)GetDlgItem(IDC_RADIO_CM_RANGE_LIMIT))->SetCheck(m_nDataFormat == 1);

	SetDlgItemInt(IDC_EDIT_CM_Y, m_nY);
	SetDlgItemInt(IDC_EDIT_CM_U, m_nU);
	SetDlgItemInt(IDC_EDIT_CM_V, m_nV);
	SetDlgItemInt(IDC_EDIT_CM_RED, m_nRed);
	SetDlgItemInt(IDC_EDIT_CM_GREEN, m_nGreen);
	SetDlgItemInt(IDC_EDIT_CM_BLUE, m_nBlue);


	SetCmSelectionItem();
	SetCurCmItem();
	SetConverterMatrix();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

HBRUSH CCmDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	if(pWnd->GetDlgCtrlID() == IDC_STATIC_CM_COLOR)
	{
		hbr = CreateSolidBrush(m_color);
	}
	return hbr;
}

BOOL CCmDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_CM_SELECTION)
		{
			m_nCurCmSelection = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
			IsShowYcbcr_to_rgbExtItem(m_nCurCmSelection);
			SetCmSelectionItem();
		}
		else if(nCtrlID == IDC_COMBO_CM_COLORSPACE_CONVERTER)
		{
			m_nCurColorConverter = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			SetConverterMatrix();
		}
		break;	
		
	case BN_CLICKED:
		cm_reg colorMatrixRegInfo;
		colorMatrixRegInfo.cm_type = m_nCurCmSelection;//0:rgb2ycbcr 1:ycbcr2rgb
		if (nCtrlID == IDC_RADIO_CM_RANGE_LIMIT || nCtrlID == IDC_RADIO_CM_RANGE_FULL)
		{
			RadioRange(nCtrlID);
		}
		else if (nCtrlID == IDC_BTN_CM_REC601_SET_VALUE)
		{
			if(m_nCurCmSelection)
				memcpy(&colorMatrixRegInfo.cmt, &m_cmData.ycbcr_to_rgb[m_nDataFormat][0], 12*sizeof(short));
			else
				memcpy(&colorMatrixRegInfo.cmt, &m_cmData.rgb_to_ycbcr[m_nDataFormat][0], 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,TRUE);
		}
		else if (nCtrlID == IDC_BTN_CM_REC709_SET_VALUE)
		{
			if(m_nCurCmSelection)
				memcpy(&colorMatrixRegInfo.cmt, &m_cmData.ycbcr_to_rgb[m_nDataFormat][1], 12*sizeof(short));
			else
				memcpy(&colorMatrixRegInfo.cmt, &m_cmData.rgb_to_ycbcr[m_nDataFormat][1], 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,TRUE);
		}
		else if (nCtrlID == IDC_BTN_CM_RECFCC_SET_VALUE)
		{
			memcpy(&colorMatrixRegInfo.cmt, &m_cmData.ycbcr_to_rgb[m_nDataFormat][2], 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,TRUE);
		}
		else if (nCtrlID == IDC_BTN_CM_REC624_SET_VALUE)
		{
			memcpy(&colorMatrixRegInfo.cmt, &m_cmData.ycbcr_to_rgb[m_nDataFormat][3], 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,TRUE);
		}
		else if (nCtrlID == IDC_BTN_CM_REC240M_SET_VALUE)
		{
			memcpy(&colorMatrixRegInfo.cmt, &m_cmData.ycbcr_to_rgb[m_nDataFormat][4], 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,TRUE);
		}
		else if (nCtrlID == IDC_BTN_CM_SET_VALUE)
		{
			memcpy(&colorMatrixRegInfo.cmt, &m_curColorMatrix, 12*sizeof(short));
			SetMatrix(&colorMatrixRegInfo,FALSE);
		}
		else if (nCtrlID == IDC_BTN_CM_GET_VALUE)
		{
			GetMatrix(&colorMatrixRegInfo);
			memcpy(&m_curColorMatrix, &colorMatrixRegInfo.cmt, 12*sizeof(short));
			SetCurCmItem();
			//m_nCurCmSelection = colorMatrixRegInfo.cm_type;
			//((CComboBox *)GetDlgItem(IDC_COMBO_CM_SELECTION))->SetCurSel(m_nCurCmSelection);
			//IsShowYcbcr_to_rgbExtItem(m_nCurCmSelection);
		}
		else if(nCtrlID == IDC_BUTTON_CM_READXML)
		{
			ReadXml(&m_cmData);
			SetCmSelectionItem();	
		}
		else if(nCtrlID == IDC_BUTTON_CM_WRITEXML)
		{
			WriteXml(&m_cmData);
		}
		break;
	case EN_CHANGE:
		if(nCtrlID == IDC_EDIT_CM_RED)
		{

		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CCmDlg::RadioRange(UINT nID) 
{
	int nIDRadio[2] = {IDC_RADIO_CM_RANGE_LIMIT, IDC_RADIO_CM_RANGE_FULL};
	for (int i = 0; i < 2; i++)
	{
		((CButton*)GetDlgItem(nIDRadio[i]))->SetCheck(nIDRadio[i]==nID);
	}
	
	switch(nID)
	{
	case IDC_RADIO_CM_RANGE_FULL:
		m_nDataFormat = 0;
		SetCmSelectionItem();
		break;
	case IDC_RADIO_CM_RANGE_LIMIT:
		m_nDataFormat = 1;
		SetCmSelectionItem();
		break;
	
	}
}

void CCmDlg::ReadXml(cm_common* pColorMatrix)
{	
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE_XML, pColorMatrix, sizeof(cm_common));
		if (nRet != sizeof(cm_common))
		{
			AfxMessageBox("Read ColorMatrix XML Failed!");
			return;
		}
		else
		{
			AfxMessageBox("Read ColorMatrix XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}

void CCmDlg::WriteXml(cm_common* pColorMatrix)
{
	if (g_CFrmConnect->m_bTvConnect) 
	{
		BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrix, BSL_CMD_WRITE_TUNING_MODULE_XML, pColorMatrix, sizeof(cm_common));
		if (!bRet)
		{
			AfxMessageBox("Write ColorMatrix XML Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Write ColorMatrix XML Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}

void CCmDlg::GetMatrix(cm_reg* pColorMatrix)
{	
	if (g_CFrmConnect->m_bTvConnect) 
	{
		INT nRet = g_CFrmConnect->m_pfReadTuningModule(E_ColorMatrix, BSL_CMD_READ_TUNING_MODULE, pColorMatrix, sizeof(cm_reg));
		if (nRet != sizeof(cm_reg))
		{
			AfxMessageBox("Read ColorMatrix Parameter Failed!");
			return;
		}
		else 
		{
			AfxMessageBox("Read ColorMatrix Parameter Successed!");
		}
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}

void CCmDlg::SetMatrix(cm_reg* pColorMatrix,BOOL isDefault)
{
	BOOL bRet = FALSE;
	if (g_CFrmConnect->m_bTvConnect) 
	{
		if(isDefault)
		{
			bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrix, BSL_CMD_WRITE_TUNING_MODULE, pColorMatrix, sizeof(cm_reg));
			bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrixDefault, BSL_CMD_WRITE_TUNING_MODULE, pColorMatrix, sizeof(cm_reg));
		}else
		{
			bRet = g_CFrmConnect->m_pfWriteTuningModule(E_ColorMatrix, BSL_CMD_WRITE_TUNING_MODULE, pColorMatrix, sizeof(cm_reg));
		}
		if (!bRet)
		{
			AfxMessageBox("Write ColorMatrix Parameter Failed!");
			return;
		}
		else
			AfxMessageBox("Write ColorMatrix Parameter Successed!");
	}
	else
	{
		AfxMessageBox("Please Connect Tv!", MB_ICONERROR);
		return;
	}
}
void CCmDlg::IsShowYcbcr_to_rgbExtItem(BOOL visible) 
{
	GetDlgItem(IDC_STATIC_FCC_SOURCE)->ShowWindow(visible);
	GetDlgItem(IDC_STATIC_624_SOURCE)->ShowWindow(visible);
	GetDlgItem(IDC_STATIC_240M_SOURCE)->ShowWindow(visible);
	GetDlgItem(IDC_BTN_CM_RECFCC_SET_VALUE)->ShowWindow(visible);
	GetDlgItem(IDC_BTN_CM_REC624_SET_VALUE)->ShowWindow(visible);
	GetDlgItem(IDC_BTN_CM_REC240M_SET_VALUE)->ShowWindow(visible);
	GetDlgItem(IDC_STATIC_FCC_OFFSET)->ShowWindow(visible);
	GetDlgItem(IDC_STATIC_624_OFFSET)->ShowWindow(visible);
	GetDlgItem(IDC_STATIC_240M_OFFSET)->ShowWindow(visible);
	
	for(int i=0; i < 12; i++)
	{
		GetDlgItem(m_nRECFCCEditID[i])->ShowWindow(visible);
		GetDlgItem(m_nRECFCCSpinID[i])->ShowWindow(visible);
		GetDlgItem(m_nREC624EditID[i])->ShowWindow(visible);
		GetDlgItem(m_nREC624SpinID[i])->ShowWindow(visible);
		GetDlgItem(m_nREC240MEditID[i])->ShowWindow(visible);
		GetDlgItem(m_nREC240MSpinID[i])->ShowWindow(visible);
	}

}
void CCmDlg::SetCmSelectionItem() 
{
	if(m_nCurCmSelection == 0)
	{
		SetDlgItemInt(IDC_EDIT_CM_REC601_A11, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A12, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A13, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A21, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A22, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A23, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A31, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A32, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A33, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C1, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C2, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C3, m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c3);

		SetDlgItemInt(IDC_EDIT_CM_REC709_A11, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A12, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A13, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A21, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A22, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A23, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A31, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A32, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A33, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C1, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C2, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C3, m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c3);
	}else{
		SetDlgItemInt(IDC_EDIT_CM_REC601_A11, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A12, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A13, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A21, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A22, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A23, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A31, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A32, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC601_A33, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C1, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C2, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC601_C3, m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c3);

		SetDlgItemInt(IDC_EDIT_CM_REC709_A11, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A12, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A13, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A21, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A22, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A23, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A31, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A32, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC709_A33, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C1, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C2, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC709_C3, m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c3);

		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A11, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a11);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A12, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a12);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A13, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a13);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A21, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a21);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A22, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a22);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A23, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a23);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A31, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a31);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A32, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a32);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_A33, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a33);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_C1, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c1);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_C2, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c2);
		SetDlgItemInt(IDC_EDIT_CM_RECFCC_C3, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c3);

		SetDlgItemInt(IDC_EDIT_CM_REC624_A11, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A12, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A13, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A21, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A22, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A23, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A31, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A32, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC624_A33, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC624_C1, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC624_C2, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC624_C3, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c3);

		SetDlgItemInt(IDC_EDIT_CM_REC240M_A11, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a11);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A12, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a12);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A13, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a13);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A21, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a21);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A22, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a22);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A23, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a23);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A31, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a31);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A32, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a32);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_A33, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a33);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_C1, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c1);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_C2, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c2);
		SetDlgItemInt(IDC_EDIT_CM_REC240M_C3, m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c3);
	}
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A11, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a11);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A12, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a12);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A13, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a13);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A21, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a21);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A22, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a22);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A23, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a23);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A31, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a31);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A32, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a32);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_A33, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].a33);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_C1, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].c1);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_C2, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].c2);
	//SetDlgItemInt(IDC_EDIT_CM_REC601_C3, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][0].c3);

	//SetDlgItemInt(IDC_EDIT_CM_REC709_A11, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a11);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A12, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a12);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A13, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a13);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A21, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a21);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A22, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a22);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A23, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a23);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A31, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a31);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A32, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a32);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_A33, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].a33);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_C1, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].c1);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_C2, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].c2);
	//SetDlgItemInt(IDC_EDIT_CM_REC709_C3, m_cmData.cm[m_nCurCmSelection][m_nDataFormat][1].c3);
}

void CCmDlg::SetCurCmItem()
{
	SetDlgItemInt(IDC_EDIT_CM_A11, m_curColorMatrix.a11);
	SetDlgItemInt(IDC_EDIT_CM_A12, m_curColorMatrix.a12);
	SetDlgItemInt(IDC_EDIT_CM_A13, m_curColorMatrix.a13);
	SetDlgItemInt(IDC_EDIT_CM_A21, m_curColorMatrix.a21);
	SetDlgItemInt(IDC_EDIT_CM_A22, m_curColorMatrix.a22);
	SetDlgItemInt(IDC_EDIT_CM_A23, m_curColorMatrix.a23);
	SetDlgItemInt(IDC_EDIT_CM_A31, m_curColorMatrix.a31);
	SetDlgItemInt(IDC_EDIT_CM_A32, m_curColorMatrix.a32);
	SetDlgItemInt(IDC_EDIT_CM_A33, m_curColorMatrix.a33);
	SetDlgItemInt(IDC_EDIT_CM_C1, m_curColorMatrix.c1);
	SetDlgItemInt(IDC_EDIT_CM_C2, m_curColorMatrix.c2);
	SetDlgItemInt(IDC_EDIT_CM_C3, m_curColorMatrix.c3);
} 

void CCmDlg::SetConverterMatrix()
{
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A11, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][0][0]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A12, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][0][1]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A13, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][0][2]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A21, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][1][0]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A22, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][1][1]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A23, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][1][2]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A31, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][2][0]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A32, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][2][1]);
	SetDlgItemInt(IDC_EDIT_CM_COLOR_CONVERTER_A33, m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][2][2]);
}

BOOL CCmDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->message==WM_KEYDOWN && pMsg->wParam==VK_ESCAPE) 
		return TRUE;
	else	
		return CDialog::PreTranslateMessage(pMsg);
}

VOID CCmDlg::OnBtnCmLoadParam()
{
	CFileDialog dlg(TRUE, _T("xml"), NULL, OFN_FILEMUSTEXIST,_T("ColorMatrix Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
    if (IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Open xml File Fail"));
		return;
    }
	
	USES_CONVERSION;
	xml_document doc;
    if (!doc.load_file(dlg.GetPathName().GetBuffer(0))) 
	{ //¼ÓÔØxmlÎÄ¼þ
         AfxMessageBox(_T("Load ColorMatrix Param Fail"));
		 return;
    }

	//string CmConverterMode[2] = {"rgb_to_ycbcr", "ycbcr_to_rgb"};
	string DataFormat[2] = {"full", "limit"};
	//root
	xml_node root = doc.child("root");

	xml_node enhance = root.first_child();
	m_cmData.nMajorVersion = atoi(enhance.attribute("major_version").value());
	enhance = enhance.next_sibling();
	char* ptr;
	m_cmData.version = strtoul(enhance.attribute("version").value(),&ptr, 10);

	xml_node rgb_and_ycrcb = root.child("mode");

	xml_node data_format = rgb_and_ycrcb.child("data_format");   // Full Limit

	for(int format = 0; format < 2; format++)
	{
		xml_node bt = data_format.first_child();// child("bt_601");
		for(int rec = 0; rec < 2; rec++)
		{
			xml_node paramnode = bt.first_child();
			m_cmData.rgb_to_ycbcr[format][rec].a11 = atoi(paramnode.attribute("DecValue").value());//a11

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a12 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a13 = atoi(paramnode.attribute("DecValue").value());//a13

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a21 = atoi(paramnode.attribute("DecValue").value());//a21

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a22 = atoi(paramnode.attribute("DecValue").value());//a22

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a23 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a31 = atoi(paramnode.attribute("DecValue").value());//a31

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a32 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].a33 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].c1 = atoi(paramnode.attribute("DecValue").value());//c1

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].c2 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.rgb_to_ycbcr[format][rec].c3 = atoi(paramnode.attribute("DecValue").value());

			bt = bt.next_sibling(); //709
		}

			data_format = data_format.next_sibling();
	}

	rgb_and_ycrcb = rgb_and_ycrcb.next_sibling();
	data_format = rgb_and_ycrcb.child("data_format");//full
	for(int format = 0; format < 2; format++)
	{
		xml_node bt = data_format.first_child();// child("bt_601");
		for(int rec = 0; rec < 5; rec++)
		{
			xml_node paramnode = bt.first_child();
			m_cmData.ycbcr_to_rgb[format][rec].a11 = atoi(paramnode.attribute("DecValue").value());//a11

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a12 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a13 = atoi(paramnode.attribute("DecValue").value());//a13

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a21 = atoi(paramnode.attribute("DecValue").value());//a21

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a22 = atoi(paramnode.attribute("DecValue").value());//a22

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a23 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a31 = atoi(paramnode.attribute("DecValue").value());//a31

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a32 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].a33 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].c1 = atoi(paramnode.attribute("DecValue").value());//c1

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].c2 = atoi(paramnode.attribute("DecValue").value());

			paramnode = paramnode.next_sibling();
			m_cmData.ycbcr_to_rgb[format][rec].c3 = atoi(paramnode.attribute("DecValue").value());

			bt = bt.next_sibling(); //709
		}

		data_format = data_format.next_sibling();
	}

	AfxMessageBox(_T("Import ColorMatrix Parameter Successed!"));
	SetCmSelectionItem();	
}

VOID CCmDlg::OnBtnCmSaveParam()
{
	CFileDialog dlg(FALSE, _T("xml"), _T("ColorMatrix.xml"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, _T("Color Matrix Tuning Data(*.xml)|*.xml|All Files (*.*)|*.*||"),this);
	if(IDOK != dlg.DoModal())
    {
        AfxMessageBox(_T("Save Param Fail!"));
		return;
    }
	xml_document doc;
	//declaration
	xml_node declaration_node = doc.append_child(pugi::node_declaration);
    declaration_node.append_attribute("version") = "1.0";
    declaration_node.append_attribute("encoding") = "UTF-8";
	declaration_node.append_attribute("standalone") = "yes";

	string CmBtType[5] = {"bt_601", "bt_709","bt_fcc","bt_624","bt_240M"};
	string DataFormat[2] = {"full", "limit"};
	//root
	xml_node root = doc.append_child("root");

	xml_node enhance0 = root.append_child("enhance");
	enhance0.append_attribute("major_version") = m_cmData.nMajorVersion;

	xml_node enhance1 = root.append_child("enhance");
	enhance1.append_attribute("version") = GetCurrentTimeByMinite();

	xml_node rgb_and_ycrcb = root.append_child("mode");
	rgb_and_ycrcb.append_attribute("Name") = "rgb_to_ycbcr";

	for(int format = 0; format < 2; format++)
	{
		xml_node data_format = rgb_and_ycrcb.append_child("data_format");
		data_format.append_attribute("range") = DataFormat[format].c_str();
		for(int rec = 0; rec < 2; rec++)
		{
			xml_node bt = data_format.append_child("config");
			bt.append_attribute("Name") = CmBtType[rec].c_str();

			xml_node paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a11";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a11;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a12";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a12;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a13";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a13;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a21";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a21;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a22";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a22;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a23";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a23;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a31";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a31;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a32";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a32;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a33";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].a33;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c1";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].c1;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c2";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].c2;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c3";
			paramnode.append_attribute("DecValue") = m_cmData.rgb_to_ycbcr[format][rec].c3;
		}
	}	

	rgb_and_ycrcb = root.append_child("mode");
	rgb_and_ycrcb.append_attribute("Name") = "ycbcr_to_rgb";

	for(int format = 0; format < 2; format++)
	{
		xml_node data_format = rgb_and_ycrcb.append_child("data_format");
		data_format.append_attribute("range") = DataFormat[format].c_str();
		for(int rec = 0; rec < 5; rec++)
		{
			xml_node bt = data_format.append_child("config");
			bt.append_attribute("Name") = CmBtType[rec].c_str();

			xml_node paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a11";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a11;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a12";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a12;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a13";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a13;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a21";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a21;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a22";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a22;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a23";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a23;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a31";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a31;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a32";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a32;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "a33";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].a33;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c1";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].c1;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c2";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].c2;

			paramnode = bt.append_child("param");
			paramnode.append_attribute("Name") = "c3";
			paramnode.append_attribute("DecValue") = m_cmData.ycbcr_to_rgb[format][rec].c3;
		}
	}	

	//Save Xml file
	AfxMessageBox(_T("Export Color Matrix Parameter Successed!"));
    doc.save_file(dlg.GetPathName());
}

void CCmDlg::OnCmCopy()
{
	CMenu SubCopyMenu;
	SubCopyMenu.CreatePopupMenu();
	SubCopyMenu.AppendMenu(MF_STRING, 100, "From Rec601 Matrix");
	SubCopyMenu.AppendMenu(MF_STRING, 101, "From Rec709 Matrix");
	if(m_nCurCmSelection){
		SubCopyMenu.AppendMenu(MF_STRING, 102, "From RecFcc Matrix");
		SubCopyMenu.AppendMenu(MF_STRING, 103, "From Rec624 Matrix");
		SubCopyMenu.AppendMenu(MF_STRING, 104, "From Rec240M Matrix");
	}
	POINT curPos;
	::GetCursorPos(&curPos);
	INT nSelection = SubCopyMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

	switch(nSelection)
	{
	case 100:
		if(m_nCurCmSelection){
			memcpy(&m_curColorMatrix, &m_cmData.ycbcr_to_rgb[m_nDataFormat][0], sizeof(short)*12);
		}
		else
		{
			memcpy(&m_curColorMatrix, &m_cmData.rgb_to_ycbcr[m_nDataFormat][0], sizeof(short)*12);
		}
		break;
	case 101:
		if(m_nCurCmSelection){
			memcpy(&m_curColorMatrix, &m_cmData.ycbcr_to_rgb[m_nDataFormat][1], sizeof(short)*12);
		}
		else
		{
			memcpy(&m_curColorMatrix, &m_cmData.rgb_to_ycbcr[m_nDataFormat][1], sizeof(short)*12);
		}
		break;
	case 102:
		memcpy(&m_curColorMatrix, &m_cmData.ycbcr_to_rgb[m_nDataFormat][2], sizeof(short)*12);
		break;
	case 103:
		memcpy(&m_curColorMatrix, &m_cmData.ycbcr_to_rgb[m_nDataFormat][3], sizeof(short)*12);
		break;
	case 104:
		memcpy(&m_curColorMatrix, &m_cmData.ycbcr_to_rgb[m_nDataFormat][4], sizeof(short)*12);
		break;
	}
	SetCurCmItem();
}

void CCmDlg::OnCmPaste()
{
	CMenu SubPasteMenu;
	SubPasteMenu.CreatePopupMenu();
	SubPasteMenu.AppendMenu(MF_STRING, 100, "To Rec601 Matrix");
	SubPasteMenu.AppendMenu(MF_STRING, 101, "To Rec709 Matrix");
	if(m_nCurCmSelection){
		SubPasteMenu.AppendMenu(MF_STRING, 102, "To RecFcc Matrix");
		SubPasteMenu.AppendMenu(MF_STRING, 103, "To Rec624 Matrix");
		SubPasteMenu.AppendMenu(MF_STRING, 104, "To Rec240M Matrix");
	}
	POINT curPos;
	::GetCursorPos(&curPos);
	INT nSelection = SubPasteMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD, curPos.x, curPos.y, this, NULL);

	switch(nSelection)
	{
	case 100:
		if(m_nCurCmSelection){
			memcpy(&m_cmData.ycbcr_to_rgb[m_nDataFormat][0], &m_curColorMatrix, sizeof(short)*12);
		}
		else
		{
			memcpy(&m_cmData.rgb_to_ycbcr[m_nDataFormat][0], &m_curColorMatrix, sizeof(short)*12);
		}
		break;
	case 101:
		if(m_nCurCmSelection){
			memcpy(&m_cmData.ycbcr_to_rgb[m_nDataFormat][1], &m_curColorMatrix, sizeof(short)*12);
		}
		else
		{
			memcpy(&m_cmData.rgb_to_ycbcr[m_nDataFormat][1], &m_curColorMatrix, sizeof(short)*12);
		}
		break;
	case 102:
		memcpy(&m_cmData.ycbcr_to_rgb[m_nDataFormat][2], &m_curColorMatrix, sizeof(short)*12);
		break;
	case 103:
		memcpy(&m_cmData.ycbcr_to_rgb[m_nDataFormat][3], &m_curColorMatrix, sizeof(short)*12);
		break;
	case 104:
		memcpy(&m_cmData.ycbcr_to_rgb[m_nDataFormat][4], &m_curColorMatrix, sizeof(short)*12);
		break;
	}
	SetCmSelectionItem();
}

void CCmDlg::OnDeltaposSpin(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_UPDOWN* pNMUpDown = (NM_UPDOWN*)pNMHDR;
	char szText[32];
	INT Step;
	Step = 1;
	
	for (int i = 0; i < 12; i++)
	{
			if (m_nREC601SpinID[i] == pNMHDR->idFrom)
			{
				if(!m_nCurCmSelection)
				{
					switch (i)
					{
					case 0:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a11 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a11);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 1:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a12 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a12);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 2:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a13 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a13);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 3:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a21 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a21);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 4:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a22 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a22);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 5:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a23 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a23);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 6:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a31 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a31);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 7:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a32 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a32);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 8:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a33 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].a33);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 9:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c1 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c1);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 10:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c2 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c2);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 11:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c3 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][0].c3);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					}

				}
				else//
				{
					switch (i)
					{
					case 0:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a11 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a11);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 1:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a12 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a12);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 2:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a13 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a13);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 3:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a21 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a21);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 4:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a22 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a22);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 5:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a23 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a23);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 6:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a31 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a31);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 7:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a32 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a32);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 8:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a33 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].a33);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 9:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c1 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c1);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 10:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c2 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c2);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					case 11:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c3 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][0].c3);
						SetDlgItemText(m_nREC601EditID[i], szText);
						break;
					}

				}
			}
			else if (m_nREC709SpinID[i] == pNMHDR->idFrom)
			{
				if(!m_nCurCmSelection)
				{
					switch (i)
					{
					case 0:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a11 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a11);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 1:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a12 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a12);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 2:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a13 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a13);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 3:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a21 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a21);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 4:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a22 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a22);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 5:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a23 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a23);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 6:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a31 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a31);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 7:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a32 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a32);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 8:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a33 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].a33);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 9:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c1 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c1);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 10:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c2 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c2);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 11:
						m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c3 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.rgb_to_ycbcr[m_nDataFormat][1].c3);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					}

				}
				else//
				{
					switch (i)
					{
					case 0:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a11 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a11);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 1:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a12 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a12);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 2:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a13 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a13);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 3:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a21 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a21);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 4:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a22 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a22);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 5:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a23 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a23);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 6:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a31 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a31);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 7:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a32 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a32);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 8:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a33 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].a33);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 9:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c1 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c1);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 10:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c2 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c2);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					case 11:
						m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c3 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][1].c3);
						SetDlgItemText(m_nREC709EditID[i], szText);
						break;
					}

				}
			}
			else if (m_nRECFCCSpinID[i] == pNMHDR->idFrom)
			{
				switch (i)
				{
				case 0:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a11 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a11);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 1:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a12 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a12);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 2:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a13 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a13);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 3:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a21 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a21);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 4:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a22 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a22);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 5:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a23 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a23);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 6:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a31 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a31);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 7:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a32 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a32);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 8:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a33 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].a33);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 9:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c1 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c1);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 10:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c2 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c2);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				case 11:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c3 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][2].c3);
					SetDlgItemText(m_nRECFCCEditID[i], szText);
					break;
				}
			}
			else if (m_nREC624SpinID[i] == pNMHDR->idFrom)
			{
				switch (i)
				{
				case 0:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a11 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a11);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 1:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a12 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a12);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 2:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a13 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a13);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 3:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a21 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a21);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 4:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a22 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a22);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 5:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a23 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a23);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 6:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a31 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a31);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 7:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a32 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a32);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 8:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a33 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].a33);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 9:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c1 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c1);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 10:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c2 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c2);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				case 11:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c3 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][3].c3);
					SetDlgItemText(m_nREC624EditID[i], szText);
					break;
				}
			}
			else if (m_nREC240MSpinID[i] == pNMHDR->idFrom)
			{
				switch (i)
				{
				case 0:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a11 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a11);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 1:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a12 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a12);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 2:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a13 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a13);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 3:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a21 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a21);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 4:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a22 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a22);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 5:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a23 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a23);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 6:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a31 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a31);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 7:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a32 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a32);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 8:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a33 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].a33);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 9:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c1 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c1);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 10:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c2 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c2);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				case 11:
					m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c3 -= pNMUpDown->iDelta*Step;
					sprintf_s(szText, "%d", m_cmData.ycbcr_to_rgb[m_nDataFormat][4].c3);
					SetDlgItemText(m_nREC240MEditID[i], szText);
					break;
				}
			}
			else if (m_nCurCmSpinID[i] == pNMHDR->idFrom)
			{
				switch (i)
				{
					case 0:
						m_curColorMatrix.a11 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a11);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 1:
						m_curColorMatrix.a12 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a12);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 2:
						m_curColorMatrix.a13 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a13);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 3:
						m_curColorMatrix.a21 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a21);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 4:
						m_curColorMatrix.a22 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a22);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 5:
						m_curColorMatrix.a23 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a23);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 6:
						m_curColorMatrix.a31 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a31);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 7:
						m_curColorMatrix.a32 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a32);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 8:
						m_curColorMatrix.a33 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.a33);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 9:
						m_curColorMatrix.c1 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.c1);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 10:
						m_curColorMatrix.c2 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.c2);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
					case 11:
						m_curColorMatrix.c3 -= pNMUpDown->iDelta*Step;
						sprintf_s(szText, "%d", m_curColorMatrix.c3);
						SetDlgItemText(m_nCurCmEditID[i], szText);
						break;
				}
			}		
		
	}

	for(int i = 0; i < 3; i++)
	{
		for (int j= 0; j < 3; j++)
		{
			if (m_nColorConverterSpinID[i][j] == pNMHDR->idFrom)
			{
				m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][i][j] -= pNMUpDown->iDelta*Step;
				sprintf_s(szText, "%d", m_converterMatrix.m_nRGB_YUV[m_nCurColorConverter][i][j]);
				SetDlgItemText(m_nColorConverterEditID[i][j], szText);				
			}
		}
	}

	//if (m_bColorMatrix_Sync)	SetMatrix(cm_reg);
	
	*pResult = 0;
}

void CCmDlg::OnBtnCmRgb2Yuv()

{
	CString R, G, B;
	GetDlgItemText(IDC_EDIT_CM_RED, R);
	GetDlgItemText(IDC_EDIT_CM_GREEN, G);
	GetDlgItemText(IDC_EDIT_CM_BLUE, B);
	m_nRed = _ttoi(R);
	m_nGreen = _ttoi(G);
	m_nBlue = _ttoi(B);
	m_nY = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][0][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][0][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][0][2])/4096;
	m_nU = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][1][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][1][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][1][2])/4096;
	m_nV = (m_nRed*m_converterMatrix.m_nRGB_YUV[0][2][0] + m_nGreen*m_converterMatrix.m_nRGB_YUV[0][2][1]  + m_nBlue*m_converterMatrix.m_nRGB_YUV[0][2][2])/4096;
	SetDlgItemInt(IDC_EDIT_CM_Y, m_nY);
	SetDlgItemInt(IDC_EDIT_CM_U, m_nU);
	SetDlgItemInt(IDC_EDIT_CM_V, m_nV);
	m_color = RGB(m_nRed, m_nGreen, m_nBlue);
	//((CStatic *)GetDlgItem(IDC_STATIC_CM_COLOR))->GetClientRect(&RectColor);
	//InvalidateRect(RectColor);
	Invalidate();
}

void CCmDlg::OnBtnCmYuv2Rgb()
{
	CString Y, U, V;
	GetDlgItemText(IDC_EDIT_CM_Y, Y);
	GetDlgItemText(IDC_EDIT_CM_U, U);
	GetDlgItemText(IDC_EDIT_CM_V, V);
	m_nY = _ttoi(Y);
	m_nU = _ttoi(U);
	m_nV = _ttoi(V);
	m_nRed = (m_nY*m_converterMatrix.m_nRGB_YUV[1][0][0] + m_nU*m_converterMatrix.m_nRGB_YUV[1][0][1]  + m_nV*m_converterMatrix.m_nRGB_YUV[1][0][2])/4096;
	m_nGreen = (m_nY*m_converterMatrix.m_nRGB_YUV[1][1][0] + m_nU*m_converterMatrix.m_nRGB_YUV[1][1][1]  + m_nV*m_converterMatrix.m_nRGB_YUV[1][1][2])/4096;
	m_nBlue = (m_nY*m_converterMatrix.m_nRGB_YUV[1][2][0] + m_nU*m_converterMatrix.m_nRGB_YUV[1][2][1]  + m_nV*m_converterMatrix.m_nRGB_YUV[1][2][2])/4096;
	SetDlgItemInt(IDC_EDIT_CM_RED, m_nRed);
	SetDlgItemInt(IDC_EDIT_CM_GREEN, m_nGreen);
	SetDlgItemInt(IDC_EDIT_CM_BLUE, m_nBlue);
	m_color = RGB(m_nRed, m_nGreen, m_nBlue);
	//((CStatic *)GetDlgItem(IDC_STATIC_CM_COLOR))->GetClientRect(&RectColor);
	//InvalidateRect(RectColor);
	Invalidate();
}

