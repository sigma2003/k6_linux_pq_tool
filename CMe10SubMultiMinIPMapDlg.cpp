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
// CMe10SubMultiMinIPMapDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe10Dlg.h"
#include "CMe10SubMultiMinIPMapDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMemcSubMe10Dlg *g_pMemcMe10;
/////////////////////////////////////////////////////////////////////////////
// CMe10SubMultiMinIPMapDlg dialog


CMe10SubMultiMinIPMapDlg::CMe10SubMultiMinIPMapDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMe10SubMultiMinIPMapDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CMe10SubMultiMinIPMapDlg)
	// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

void CMe10SubMultiMinIPMapDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMe10SubMultiMinIPMapDlg)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMe10SubMultiMinIPMapDlg, CDialog)
	//{{AFX_MSG_MAP(CMe10SubMultiMinIPMapDlg)
	ON_WM_HSCROLL()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMe10SubMultiMinIPMapDlg message handlers

BOOL CMe10SubMultiMinIPMapDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_SLOPE))->SetScrollRange(0,  64, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_BASE))->SetScrollRange(0, 8191, TRUE);
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CMe10SubMultiMinIPMapDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		iPos=nPos;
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
	case IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_SLOPE:
		g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_slope = iPos;
		LIMIT_RANGE(g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_slope, 0, 64);
		break;

	case IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_BASE:
		g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_base = iPos;
		LIMIT_RANGE(g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_base, 0, 8191);
		break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CMe10SubMultiMinIPMapDlg::SetDlgItem()
{
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_SLOPE))->SetScrollPos(g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_slope);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_MM_SADTH_SLOPE,g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_slope);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_SADTH_BASE))->SetScrollPos(g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_base);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_MM_SADTH_BASE, g_pMemcMe10->m_MemcMe10Param.ip_mm_sadth_base);
}

void CMe10SubMultiMinIPMapDlg::UpDataUI()
{
	SetDlgItem();
}