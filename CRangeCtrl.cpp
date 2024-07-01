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
#include "ColorAdjustTool.h"
#include "CRangeCtrl.h"


// CRangeCtrl dialog

IMPLEMENT_DYNAMIC(CRangeCtrl, CDialog)
CRangeCtrl *g_pRangeCtrl;

CRangeCtrl::CRangeCtrl(CWnd* pParent /*=NULL*/)
	: CDialog(CRangeCtrl::IDD, pParent)
{
}

CRangeCtrl::~CRangeCtrl()
{

}

void CRangeCtrl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_RANGE, m_RangeCtrl);
}

BEGIN_MESSAGE_MAP(CRangeCtrl, CDialog)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_RANGE, &CRangeCtrl::OnSelchangeTabAIPQ)
END_MESSAGE_MAP()

BOOL CRangeCtrl::OnInitDialog() 
{	
	CDialog::OnInitDialog();
	CreateSubWindow();
	ChangeTabSel(0);

	return TRUE; 
}



void CRangeCtrl::ChangeTabSel(int nIndex) 
{
	BOOL bSub1 = FALSE, bSub2 = FALSE;

	if (TAB_SEL_AUTO == nIndex)
		nIndex = m_RangeCtrl.GetCurSel();
	else
		m_RangeCtrl.SetCurSel(nIndex);

	m_RangeCtrl_TabSel = nIndex;

	switch(nIndex)
	{
	case 0:
		bSub1 = TRUE;
		break;
	case 1:
		bSub2 = TRUE;
		break;
	default:
		break;
	}


	m_dlgRange.EnableWindow(bSub1);
	m_dlgRange.ShowWindow(bSub1 ? SW_SHOW : SW_HIDE);

	m_dlgAIPQ.EnableWindow(bSub2);
	m_dlgAIPQ.ShowWindow(bSub2 ? SW_SHOW : SW_HIDE);
}

void CRangeCtrl::CreateSubWindow()
{
	TCHAR szSubName[2][20] = {"ImageQuality", "AIPQ"};
	CRect rect;
	int i = 0, num = 2;

	for (i=0; i<num; i++)
	{
		m_RangeCtrl.InsertItem(i, szSubName[i]);
	}
	m_RangeCtrl.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_RangeCtrl.AdjustRect(FALSE, &rect);

	m_dlgRange.Create(IDD_DIALOG_RANGE, this);
	m_dlgRange.MoveWindow(&rect, FALSE);

	m_dlgAIPQ.Create(IDD_DIALOG_AIPQ, this);
	m_dlgAIPQ.MoveWindow(&rect, FALSE);
}
// CRangeCtrl message handlers

void CRangeCtrl::OnSelchangeTabAIPQ(NMHDR *pNMHDR, LRESULT *pResult)
{
	ChangeTabSel(m_RangeCtrl.GetCurSel());
	*pResult = 0;
}
