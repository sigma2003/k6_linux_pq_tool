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
// GammaSelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "GammaSelDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CGammaSelDlg dialog


CGammaSelDlg::CGammaSelDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CGammaSelDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CGammaSelDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CGammaSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CGammaSelDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CGammaSelDlg, CDialog)
	//{{AFX_MSG_MAP(CGammaSelDlg)
	ON_BN_CLICKED(IDC_BTN_GAMMA_1, OnBtnGamma1)
	ON_BN_CLICKED(IDC_BTN_GAMMA_2, OnBtnGamma2)
	ON_BN_CLICKED(IDC_BTN_GAMMA_3, OnBtnGamma3)
	ON_BN_CLICKED(IDC_BTN_GAMMA_4, OnBtnGamma4)
	ON_BN_CLICKED(IDC_BTN_GAMMA_5, OnBtnGamma5)
	ON_BN_CLICKED(IDC_BTN_GAMMA_6, OnBtnGamma6)
	ON_BN_CLICKED(IDC_BTN_GAMMA_7, OnBtnGamma7)
	ON_BN_CLICKED(IDC_BTN_GAMMA_8, OnBtnGamma8)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CGammaSelDlg message handlers

void CGammaSelDlg::OnBtnGamma1() 
{
	int nRet = 100;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma2() 
{
	int nRet = 101;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma3() 
{
	int nRet = 102;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma4()
{
	int nRet = 103;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma5()
{
	int nRet = 104;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma6()
{
	int nRet = 105;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma7()
{
	int nRet = 106;
	EndDialog(nRet);
}

void CGammaSelDlg::OnBtnGamma8()
{
	int nRet = 107;
	EndDialog(nRet);
}
