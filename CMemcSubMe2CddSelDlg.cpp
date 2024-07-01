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
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe2CddSelDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int m_nPfCheckID[5][5] =  {{IDC_CHECK_ME2_CDDSEL_PF0, IDC_CHECK_ME2_CDDSEL_PF1, IDC_CHECK_ME2_CDDSEL_PF2, IDC_CHECK_ME2_CDDSEL_PF3, IDC_CHECK_ME2_CDDSEL_PF4},
												{IDC_CHECK_ME2_CDDSEL_PF5, IDC_CHECK_ME2_CDDSEL_PF6, IDC_CHECK_ME2_CDDSEL_PF7, IDC_CHECK_ME2_CDDSEL_PF8, IDC_CHECK_ME2_CDDSEL_PF9},
												{IDC_CHECK_ME2_CDDSEL_PF10, IDC_CHECK_ME2_CDDSEL_PF11, IDC_CHECK_ME2_CDDSEL_PF12, IDC_CHECK_ME2_CDDSEL_PF13, IDC_CHECK_ME2_CDDSEL_PF14},
												{IDC_CHECK_ME2_CDDSEL_PF15, IDC_CHECK_ME2_CDDSEL_PF16, IDC_CHECK_ME2_CDDSEL_PF17, IDC_CHECK_ME2_CDDSEL_PF18, IDC_CHECK_ME2_CDDSEL_PF19},
												{IDC_CHECK_ME2_CDDSEL_PF20, IDC_CHECK_ME2_CDDSEL_PF21, IDC_CHECK_ME2_CDDSEL_PF22, IDC_CHECK_ME2_CDDSEL_PF23, IDC_CHECK_ME2_CDDSEL_PF24}};
int m_nPfvCheckID[5][5] =  {{IDC_CHECK_ME2_CDDSEL_PFV0, IDC_CHECK_ME2_CDDSEL_PFV1, IDC_CHECK_ME2_CDDSEL_PFV2, IDC_CHECK_ME2_CDDSEL_PFV3, IDC_CHECK_ME2_CDDSEL_PFV4},
												{IDC_CHECK_ME2_CDDSEL_PFV5, IDC_CHECK_ME2_CDDSEL_PFV6, IDC_CHECK_ME2_CDDSEL_PFV7, IDC_CHECK_ME2_CDDSEL_PFV8, IDC_CHECK_ME2_CDDSEL_PFV9},
												{IDC_CHECK_ME2_CDDSEL_PFV10, IDC_CHECK_ME2_CDDSEL_PFV11, IDC_CHECK_ME2_CDDSEL_PFV12, IDC_CHECK_ME2_CDDSEL_PFV13, IDC_CHECK_ME2_CDDSEL_PFV14},
												{IDC_CHECK_ME2_CDDSEL_PFV15, IDC_CHECK_ME2_CDDSEL_PFV16, IDC_CHECK_ME2_CDDSEL_PFV17, IDC_CHECK_ME2_CDDSEL_PFV18, IDC_CHECK_ME2_CDDSEL_PFV19},
												{IDC_CHECK_ME2_CDDSEL_PFV20, IDC_CHECK_ME2_CDDSEL_PFV21, IDC_CHECK_ME2_CDDSEL_PFV22, IDC_CHECK_ME2_CDDSEL_PFV23, IDC_CHECK_ME2_CDDSEL_PFV24}};

int m_nPpfvCheckID[5][5] =  {{IDC_CHECK_ME2_CDDSEL_PPFV0, IDC_CHECK_ME2_CDDSEL_PPFV1, IDC_CHECK_ME2_CDDSEL_PPFV2, IDC_CHECK_ME2_CDDSEL_PPFV3, IDC_CHECK_ME2_CDDSEL_PPFV4},
												{IDC_CHECK_ME2_CDDSEL_PPFV5, IDC_CHECK_ME2_CDDSEL_PPFV6, IDC_CHECK_ME2_CDDSEL_PPFV7, IDC_CHECK_ME2_CDDSEL_PPFV8, IDC_CHECK_ME2_CDDSEL_PPFV9},
												{IDC_CHECK_ME2_CDDSEL_PPFV10, IDC_CHECK_ME2_CDDSEL_PPFV11, IDC_CHECK_ME2_CDDSEL_PPFV12, IDC_CHECK_ME2_CDDSEL_PPFV13, IDC_CHECK_ME2_CDDSEL_PPFV14},
												{IDC_CHECK_ME2_CDDSEL_PPFV15, IDC_CHECK_ME2_CDDSEL_PPFV16, IDC_CHECK_ME2_CDDSEL_PPFV17, IDC_CHECK_ME2_CDDSEL_PPFV18, IDC_CHECK_ME2_CDDSEL_PPFV19},
												{IDC_CHECK_ME2_CDDSEL_PPFV20, IDC_CHECK_ME2_CDDSEL_PPFV21, IDC_CHECK_ME2_CDDSEL_PPFV22, IDC_CHECK_ME2_CDDSEL_PPFV23, IDC_CHECK_ME2_CDDSEL_PPFV24}};
int m_nPfCandEditID[5][5] =	{{IDC_EDIT_ME2_CDDSEL_PF0, IDC_EDIT_ME2_CDDSEL_PF1, IDC_EDIT_ME2_CDDSEL_PF2, IDC_EDIT_ME2_CDDSEL_PF3, IDC_EDIT_ME2_CDDSEL_PF4},
												{IDC_EDIT_ME2_CDDSEL_PF5, IDC_EDIT_ME2_CDDSEL_PF6, IDC_EDIT_ME2_CDDSEL_PF7, IDC_EDIT_ME2_CDDSEL_PF8, IDC_EDIT_ME2_CDDSEL_PF9},
												{IDC_EDIT_ME2_CDDSEL_PF10, IDC_EDIT_ME2_CDDSEL_PF11, IDC_EDIT_ME2_CDDSEL_PF12, IDC_EDIT_ME2_CDDSEL_PF13, IDC_EDIT_ME2_CDDSEL_PF14},
												{IDC_EDIT_ME2_CDDSEL_PF15, IDC_EDIT_ME2_CDDSEL_PF16, IDC_EDIT_ME2_CDDSEL_PF17, IDC_EDIT_ME2_CDDSEL_PF18, IDC_EDIT_ME2_CDDSEL_PF19},
												{IDC_EDIT_ME2_CDDSEL_PF20, IDC_EDIT_ME2_CDDSEL_PF21, IDC_EDIT_ME2_CDDSEL_PF22, IDC_EDIT_ME2_CDDSEL_PF23, IDC_EDIT_ME2_CDDSEL_PF24}};

int m_nPfvCandEditID[5][5] =	{{IDC_EDIT_ME2_CDDSEL_PFV0, IDC_EDIT_ME2_CDDSEL_PFV1, IDC_EDIT_ME2_CDDSEL_PFV2, IDC_EDIT_ME2_CDDSEL_PFV3, IDC_EDIT_ME2_CDDSEL_PFV4},
												{IDC_EDIT_ME2_CDDSEL_PFV5, IDC_EDIT_ME2_CDDSEL_PFV6, IDC_EDIT_ME2_CDDSEL_PFV7, IDC_EDIT_ME2_CDDSEL_PFV8, IDC_EDIT_ME2_CDDSEL_PFV9},
												{IDC_EDIT_ME2_CDDSEL_PFV10, IDC_EDIT_ME2_CDDSEL_PFV11, IDC_EDIT_ME2_CDDSEL_PFV12, IDC_EDIT_ME2_CDDSEL_PFV13, IDC_EDIT_ME2_CDDSEL_PFV14},
												{IDC_EDIT_ME2_CDDSEL_PFV15, IDC_EDIT_ME2_CDDSEL_PFV16, IDC_EDIT_ME2_CDDSEL_PFV17, IDC_EDIT_ME2_CDDSEL_PFV18, IDC_EDIT_ME2_CDDSEL_PFV19},
												{IDC_EDIT_ME2_CDDSEL_PFV20, IDC_EDIT_ME2_CDDSEL_PFV21, IDC_EDIT_ME2_CDDSEL_PFV22, IDC_EDIT_ME2_CDDSEL_PFV23, IDC_EDIT_ME2_CDDSEL_PFV24}};

int m_nPpfvCandEditID[5][5] ={{IDC_EDIT_ME2_CDDSEL_PPFV0, IDC_EDIT_ME2_CDDSEL_PPFV1, IDC_EDIT_ME2_CDDSEL_PPFV2, IDC_EDIT_ME2_CDDSEL_PPFV3, IDC_EDIT_ME2_CDDSEL_PPFV4},
												{IDC_EDIT_ME2_CDDSEL_PPFV5, IDC_EDIT_ME2_CDDSEL_PPFV6, IDC_EDIT_ME2_CDDSEL_PPFV7, IDC_EDIT_ME2_CDDSEL_PPFV8, IDC_EDIT_ME2_CDDSEL_PPFV9},
												{IDC_EDIT_ME2_CDDSEL_PPFV10, IDC_EDIT_ME2_CDDSEL_PPFV11, IDC_EDIT_ME2_CDDSEL_PPFV12, IDC_EDIT_ME2_CDDSEL_PPFV13, IDC_EDIT_ME2_CDDSEL_PPFV14},
												{IDC_EDIT_ME2_CDDSEL_PPFV15, IDC_EDIT_ME2_CDDSEL_PPFV16, IDC_EDIT_ME2_CDDSEL_PPFV17, IDC_EDIT_ME2_CDDSEL_PPFV18, IDC_EDIT_ME2_CDDSEL_PPFV19},
												{IDC_EDIT_ME2_CDDSEL_PPFV20, IDC_EDIT_ME2_CDDSEL_PPFV21, IDC_EDIT_ME2_CDDSEL_PPFV22, IDC_EDIT_ME2_CDDSEL_PPFV23, IDC_EDIT_ME2_CDDSEL_PPFV24}};

extern CColorAdjustToolApp *g_ColorAdjust;
CMemcSubMe2CddSelDlg *g_pMemcMe2CddSel;

CMemcSubMe2CddSelDlg::CMemcSubMe2CddSelDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubMe2CddSelDlg::IDD, pParent)
{
	m_bCheckState = FALSE;
	memset(&m_Me2CddSelParam, 0, sizeof(m_Me2CddSelParam));

	m_Me2CddSelParam.vbuf_ph_candi_nums = 5;
	m_Me2CddSelParam.vbuf_pfv_candi_nums = 5;
	m_Me2CddSelParam.vbuf_ppfv_candi_nums = 5;
	m_Me2CddSelParam.vbuf_candi_x_offset[0] = 7;
	m_Me2CddSelParam.vbuf_candi_y_offset[0] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[1] = 0;
	m_Me2CddSelParam.vbuf_candi_y_offset[1] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[2] = 1;
	m_Me2CddSelParam.vbuf_candi_y_offset[2] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[3] = 6;
	m_Me2CddSelParam.vbuf_candi_y_offset[3] = 2;
	m_Me2CddSelParam.vbuf_candi_x_offset[4] = 2;
	m_Me2CddSelParam.vbuf_candi_y_offset[4] = 2;
	m_Me2CddSelParam.vbuf_candi_x_offset[5] = 0;//
	m_Me2CddSelParam.vbuf_candi_y_offset[5] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[6] = 7;
	m_Me2CddSelParam.vbuf_candi_y_offset[6] = 0;
	m_Me2CddSelParam.vbuf_candi_x_offset[7] = 0;
	m_Me2CddSelParam.vbuf_candi_y_offset[7] = 0;
	m_Me2CddSelParam.vbuf_candi_x_offset[8] = 1;
	m_Me2CddSelParam.vbuf_candi_y_offset[8] = 0;
	m_Me2CddSelParam.vbuf_candi_x_offset[9] = 0;
	m_Me2CddSelParam.vbuf_candi_y_offset[9] = 1;
	m_Me2CddSelParam.vbuf_candi_x_offset[10] = 7;//
	m_Me2CddSelParam.vbuf_candi_y_offset[10] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[11] = 1;
	m_Me2CddSelParam.vbuf_candi_y_offset[11] = 7;
	m_Me2CddSelParam.vbuf_candi_x_offset[12] = 0;
	m_Me2CddSelParam.vbuf_candi_y_offset[12] = 0;
	m_Me2CddSelParam.vbuf_candi_x_offset[13] = 7;
	m_Me2CddSelParam.vbuf_candi_y_offset[13] = 1;
	m_Me2CddSelParam.vbuf_candi_x_offset[14] = 1;
	m_Me2CddSelParam.vbuf_candi_y_offset[14] = 1;
	m_Me2CddSelParam.vbuf_candi_x_offset[15] = 2;
	m_Me2CddSelParam.vbuf_candi_y_offset[15] = 2;

	m_Me2CddSelParam.me2_pnt[0] = 40; 
	m_Me2CddSelParam.me2_pnt[1] = 40; 
	m_Me2CddSelParam.me2_pnt[2] = 40; 
	m_Me2CddSelParam.me2_pnt[3] = 64; 
	m_Me2CddSelParam.me2_pnt[4] = 64; 
	m_Me2CddSelParam.me2_pnt[5] = 64; 

	m_TotalCheckedNum = m_Me2CddSelParam.vbuf_ph_candi_nums + m_Me2CddSelParam.vbuf_pfv_candi_nums + m_Me2CddSelParam.vbuf_ppfv_candi_nums;
	
	for(int i=6; i<16; i++)
	{
		m_Me2CddSelParam.me2_pnt[i] = 36; 
	}
	for(int i=0; i<15; i++)
	{
		m_Me2CddSelParam.vbuf_pf_cand_en[i] = TRUE;

	}
}

CMemcSubMe2CddSelDlg::~CMemcSubMe2CddSelDlg()
{

}

void CMemcSubMe2CddSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

}

BEGIN_MESSAGE_MAP(CMemcSubMe2CddSelDlg, CDialog)

END_MESSAGE_MAP()

BOOL CMemcSubMe2CddSelDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
}
BOOL CMemcSubMe2CddSelDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}
void CMemcSubMe2CddSelDlg::SetDlgItem()
{
	m_bCheckState = TRUE;
	INT8 offsetx, offsety;
	for(INT y = -2; y < 3; y++)
	{
		for(INT x = -2; x < 3; x++)
		{
			offsetx = x + (x<0 ? 8 : 0);
			offsety = y + (y<0 ? 8 : 0);
			
			((CButton*)GetDlgItem(m_nPfCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nPfCandEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nPfCandEditID[y + 2][x + 2], "");
			for(INT idx = 0; idx < m_Me2CddSelParam.vbuf_ph_candi_nums;  idx++)
			{
				if((m_Me2CddSelParam.vbuf_pf_cand_en[idx] == TRUE) && (offsetx == m_Me2CddSelParam.vbuf_candi_x_offset[idx]) && (offsety == m_Me2CddSelParam.vbuf_candi_y_offset[idx]))
				{
					((CButton*)GetDlgItem(m_nPfCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nPfCandEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nPfCandEditID[y + 2][x + 2], m_Me2CddSelParam.me2_pnt[idx]);
				}
			}

			((CButton*)GetDlgItem(m_nPfvCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nPfvCandEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nPfvCandEditID[y + 2][x + 2], "");
			for(INT idx = m_Me2CddSelParam.vbuf_ph_candi_nums; idx < m_Me2CddSelParam.vbuf_ph_candi_nums + m_Me2CddSelParam.vbuf_pfv_candi_nums; idx++)
			{
				if((m_Me2CddSelParam.vbuf_pf_cand_en[idx] == TRUE) && (offsetx == m_Me2CddSelParam.vbuf_candi_x_offset[idx]) && (offsety == m_Me2CddSelParam.vbuf_candi_y_offset[idx]))
				{
					((CButton*)GetDlgItem(m_nPfvCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nPfvCandEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nPfvCandEditID[y + 2][x + 2], m_Me2CddSelParam.me2_pnt[idx]);
				}
			}

			((CButton*)GetDlgItem(m_nPpfvCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nPpfvCandEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nPpfvCandEditID[y + 2][x + 2], "");
			for(INT idx = m_Me2CddSelParam.vbuf_ph_candi_nums + m_Me2CddSelParam.vbuf_pfv_candi_nums; idx < m_TotalCheckedNum; idx++)
			{
				if((m_Me2CddSelParam.vbuf_pf_cand_en[idx] == TRUE) && (offsetx == m_Me2CddSelParam.vbuf_candi_x_offset[idx]) && (offsety == m_Me2CddSelParam.vbuf_candi_y_offset[idx]))
				{
					((CButton*)GetDlgItem(m_nPpfvCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nPpfvCandEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nPpfvCandEditID[y + 2][x + 2], m_Me2CddSelParam.me2_pnt[idx]);
				}
			}
		}
	}
	m_bCheckState = FALSE;
	SetDlgItemInt(IDC_EDIT_ME2_CDDSEL_PH_CANDI_NUMS, m_Me2CddSelParam.vbuf_ph_candi_nums);
	SetDlgItemInt(IDC_EDIT_ME2_CDDSEL_PFV_CANDI_NUMS, m_Me2CddSelParam.vbuf_pfv_candi_nums);
	SetDlgItemInt(IDC_EDIT_ME2_CDDSEL_PPFV_CANDI_NUMS, m_Me2CddSelParam.vbuf_ppfv_candi_nums);
	SetDlgItemInt(IDC_EDIT_ME2_CDDSEL_TOTAL_CANDI_NUMS, m_TotalCheckedNum);
}

void CMemcSubMe2CddSelDlg::UpDataUI() 
{
	SetDlgItem();
}
BOOL CMemcSubMe2CddSelDlg::FindId(int id, int ctrlIds[][5])
{
	int len = sizeof(ctrlIds)/sizeof(int);
	int row = sizeof(ctrlIds[0])/sizeof(int);
	for (int i=0;i<row;i++)
	{
		for(int j=0;j<len/row;j++)
		{
			if(id == ctrlIds[i][j])
				return TRUE;
		}
	}
	return FALSE;
}

BOOL CMemcSubMe2CddSelDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);
	INT Checkidx = 0;
	switch (wNotify)
	{	
	case EN_CHANGE:	
		if((m_bCheckState == FALSE) && (nCtrlID == m_nPfCandEditID[0][0] || nCtrlID == m_nPfCandEditID[0][1] || nCtrlID == m_nPfCandEditID[0][2] || nCtrlID == m_nPfCandEditID[0][3] || nCtrlID == m_nPfCandEditID[0][4] ||
				nCtrlID == m_nPfCandEditID[1][0] || nCtrlID == m_nPfCandEditID[1][1] || nCtrlID == m_nPfCandEditID[1][2] || nCtrlID == m_nPfCandEditID[1][3] || nCtrlID == m_nPfCandEditID[1][4] ||
				nCtrlID == m_nPfCandEditID[2][0] || nCtrlID == m_nPfCandEditID[2][1] || nCtrlID == m_nPfCandEditID[2][2] || nCtrlID == m_nPfCandEditID[2][3] || nCtrlID == m_nPfCandEditID[2][4] ||
				nCtrlID == m_nPfCandEditID[3][0] || nCtrlID == m_nPfCandEditID[3][1] || nCtrlID == m_nPfCandEditID[3][2] || nCtrlID == m_nPfCandEditID[3][3] || nCtrlID == m_nPfCandEditID[3][4] ||
				nCtrlID == m_nPfCandEditID[4][0] || nCtrlID == m_nPfCandEditID[4][1] || nCtrlID == m_nPfCandEditID[4][2] || nCtrlID == m_nPfCandEditID[4][3] || nCtrlID == m_nPfCandEditID[4][4] ||
				nCtrlID == m_nPfvCandEditID[0][0] || nCtrlID == m_nPfvCandEditID[0][1] || nCtrlID == m_nPfvCandEditID[0][2] || nCtrlID == m_nPfvCandEditID[0][3] || nCtrlID == m_nPfvCandEditID[0][4] ||
				nCtrlID == m_nPfvCandEditID[1][0] || nCtrlID == m_nPfvCandEditID[1][1] || nCtrlID == m_nPfvCandEditID[1][2] || nCtrlID == m_nPfvCandEditID[1][3] || nCtrlID == m_nPfvCandEditID[1][4] ||
				nCtrlID == m_nPfvCandEditID[2][0] || nCtrlID == m_nPfvCandEditID[2][1] || nCtrlID == m_nPfvCandEditID[2][2] || nCtrlID == m_nPfvCandEditID[2][3] || nCtrlID == m_nPfvCandEditID[2][4] ||
				nCtrlID == m_nPfvCandEditID[3][0] || nCtrlID == m_nPfvCandEditID[3][1] || nCtrlID == m_nPfvCandEditID[3][2] || nCtrlID == m_nPfvCandEditID[3][3] || nCtrlID == m_nPfvCandEditID[3][4] ||
				nCtrlID == m_nPfvCandEditID[4][0] || nCtrlID == m_nPfvCandEditID[4][1] || nCtrlID == m_nPfvCandEditID[4][2] || nCtrlID == m_nPfvCandEditID[4][3] || nCtrlID == m_nPfvCandEditID[4][4] ||
				nCtrlID == m_nPpfvCandEditID[0][0] || nCtrlID == m_nPpfvCandEditID[0][1] || nCtrlID == m_nPpfvCandEditID[0][2] || nCtrlID == m_nPpfvCandEditID[0][3] || nCtrlID == m_nPpfvCandEditID[0][4] ||
				nCtrlID == m_nPpfvCandEditID[1][0] || nCtrlID == m_nPpfvCandEditID[1][1] || nCtrlID == m_nPpfvCandEditID[1][2] || nCtrlID == m_nPpfvCandEditID[1][3] || nCtrlID == m_nPpfvCandEditID[1][4] ||
				nCtrlID == m_nPpfvCandEditID[2][0] || nCtrlID == m_nPpfvCandEditID[2][1] || nCtrlID == m_nPpfvCandEditID[2][2] || nCtrlID == m_nPpfvCandEditID[2][3] || nCtrlID == m_nPpfvCandEditID[2][4] ||
				nCtrlID == m_nPpfvCandEditID[3][0] || nCtrlID == m_nPpfvCandEditID[3][1] || nCtrlID == m_nPpfvCandEditID[3][2] || nCtrlID == m_nPpfvCandEditID[3][3] || nCtrlID == m_nPpfvCandEditID[3][4] ||
				nCtrlID == m_nPpfvCandEditID[4][0] || nCtrlID == m_nPpfvCandEditID[4][1] || nCtrlID == m_nPpfvCandEditID[4][2] || nCtrlID == m_nPpfvCandEditID[4][3] || nCtrlID == m_nPpfvCandEditID[4][4]
				))
		{
		//if(FindId(nCtrlID,m_nPfCandEditID)||FindId(nCtrlID,m_nPfvCandEditID)||FindId(nCtrlID,m_nPpfvCandEditID))
		//{
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nPfCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nPfCandEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nPfCandEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_Pf value is in range of [0, 255]");
							m_Me2CddSelParam.me2_pnt[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me2CddSelParam.me2_pnt[Checkidx]);
						}
						else 
							m_Me2CddSelParam.me2_pnt[Checkidx] = GetDlgItemInt(m_nPfCandEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}

			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nPfvCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nPfvCandEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nPfvCandEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_Pfv value is in range of [0, 255]");
							m_Me2CddSelParam.me2_pnt[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me2CddSelParam.me2_pnt[Checkidx]);
						}
						else 
							m_Me2CddSelParam.me2_pnt[Checkidx] = GetDlgItemInt(m_nPfvCandEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nPpfvCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nPpfvCandEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nPpfvCandEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_Ppfv value is in range of [0, 255]");
							m_Me2CddSelParam.me2_pnt[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me2CddSelParam.me2_pnt[Checkidx]);
						}
						else 
							m_Me2CddSelParam.me2_pnt[Checkidx] = GetDlgItemInt(m_nPpfvCandEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
		}
		break;
	case BN_CLICKED:
		if(nCtrlID == m_nPfCheckID[0][0] || nCtrlID == m_nPfCheckID[0][1] || nCtrlID == m_nPfCheckID[0][2] || nCtrlID == m_nPfCheckID[0][3] || nCtrlID == m_nPfCheckID[0][4] ||
			nCtrlID == m_nPfCheckID[1][0] || nCtrlID == m_nPfCheckID[1][1] || nCtrlID == m_nPfCheckID[1][2] || nCtrlID == m_nPfCheckID[1][3] || nCtrlID == m_nPfCheckID[1][4] ||
			nCtrlID == m_nPfCheckID[2][0] || nCtrlID == m_nPfCheckID[2][1] || nCtrlID == m_nPfCheckID[2][2] || nCtrlID == m_nPfCheckID[2][3] || nCtrlID == m_nPfCheckID[2][4] ||
			nCtrlID == m_nPfCheckID[3][0] || nCtrlID == m_nPfCheckID[3][1] || nCtrlID == m_nPfCheckID[3][2] || nCtrlID == m_nPfCheckID[3][3] || nCtrlID == m_nPfCheckID[3][4] ||
			nCtrlID == m_nPfCheckID[4][0] || nCtrlID == m_nPfCheckID[4][1] || nCtrlID == m_nPfCheckID[4][2] || nCtrlID == m_nPfCheckID[4][3] || nCtrlID == m_nPfCheckID[4][4] ||
			nCtrlID == m_nPfvCheckID[0][0] || nCtrlID == m_nPfvCheckID[0][1] || nCtrlID == m_nPfvCheckID[0][2] || nCtrlID == m_nPfvCheckID[0][3] || nCtrlID == m_nPfvCheckID[0][4] ||
			nCtrlID == m_nPfvCheckID[1][0] || nCtrlID == m_nPfvCheckID[1][1] || nCtrlID == m_nPfvCheckID[1][2] || nCtrlID == m_nPfvCheckID[1][3] || nCtrlID == m_nPfvCheckID[1][4] ||
			nCtrlID == m_nPfvCheckID[2][0] || nCtrlID == m_nPfvCheckID[2][1] || nCtrlID == m_nPfvCheckID[2][2] || nCtrlID == m_nPfvCheckID[2][3] || nCtrlID == m_nPfvCheckID[2][4] ||
			nCtrlID == m_nPfvCheckID[3][0] || nCtrlID == m_nPfvCheckID[3][1] || nCtrlID == m_nPfvCheckID[3][2] || nCtrlID == m_nPfvCheckID[3][3] || nCtrlID == m_nPfvCheckID[3][4] ||
			nCtrlID == m_nPfvCheckID[4][0] || nCtrlID == m_nPfvCheckID[4][1] || nCtrlID == m_nPfvCheckID[4][2] || nCtrlID == m_nPfvCheckID[4][3] || nCtrlID == m_nPfvCheckID[4][4] ||
			nCtrlID == m_nPpfvCheckID[0][0] || nCtrlID == m_nPpfvCheckID[0][1] || nCtrlID == m_nPpfvCheckID[0][2] || nCtrlID == m_nPpfvCheckID[0][3] || nCtrlID == m_nPpfvCheckID[0][4] ||
			nCtrlID == m_nPpfvCheckID[1][0] || nCtrlID == m_nPpfvCheckID[1][1] || nCtrlID == m_nPpfvCheckID[1][2] || nCtrlID == m_nPpfvCheckID[1][3] || nCtrlID == m_nPpfvCheckID[1][4] ||
			nCtrlID == m_nPpfvCheckID[2][0] || nCtrlID == m_nPpfvCheckID[2][1] || nCtrlID == m_nPpfvCheckID[2][2] || nCtrlID == m_nPpfvCheckID[2][3] || nCtrlID == m_nPpfvCheckID[2][4] ||
			nCtrlID == m_nPpfvCheckID[3][0] || nCtrlID == m_nPpfvCheckID[3][1] || nCtrlID == m_nPpfvCheckID[3][2] || nCtrlID == m_nPpfvCheckID[3][3] || nCtrlID == m_nPpfvCheckID[3][4] ||
			nCtrlID == m_nPpfvCheckID[4][0] || nCtrlID == m_nPpfvCheckID[4][1] || nCtrlID == m_nPpfvCheckID[4][2] || nCtrlID == m_nPpfvCheckID[4][3] || nCtrlID == m_nPpfvCheckID[4][4])
		{
		//if(FindId(nCtrlID,m_nPfCheckID)||FindId(nCtrlID,m_nPfvCheckID)||FindId(nCtrlID,m_nPpfvCheckID))
		//{
			if (m_TotalCheckedNum >= 16 && ((CButton*)GetDlgItem(nCtrlID))->GetCheck() == TRUE )
			{
				((CButton*)GetDlgItem(nCtrlID))->SetCheck(FALSE);
				AfxMessageBox("Valid Setting!Max value of pf candidate is limited");
			}
			else
			{
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nPfCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me2CddSelParam.vbuf_pf_cand_en[Checkidx] = TRUE;
							m_Me2CddSelParam.vbuf_candi_x_offset[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me2CddSelParam.vbuf_candi_y_offset[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				m_Me2CddSelParam.vbuf_ph_candi_nums = Checkidx;
				
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nPfvCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me2CddSelParam.vbuf_pf_cand_en[Checkidx] = TRUE;
							m_Me2CddSelParam.vbuf_candi_x_offset[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me2CddSelParam.vbuf_candi_y_offset[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				m_Me2CddSelParam.vbuf_pfv_candi_nums = Checkidx - m_Me2CddSelParam.vbuf_ph_candi_nums;

				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nPpfvCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me2CddSelParam.vbuf_pf_cand_en[Checkidx] = TRUE;
							m_Me2CddSelParam.vbuf_candi_x_offset[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me2CddSelParam.vbuf_candi_y_offset[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				m_Me2CddSelParam.vbuf_ppfv_candi_nums = Checkidx - m_Me2CddSelParam.vbuf_ph_candi_nums - m_Me2CddSelParam.vbuf_pfv_candi_nums;
			}
		}
		m_TotalCheckedNum = m_Me2CddSelParam.vbuf_ph_candi_nums + m_Me2CddSelParam.vbuf_pfv_candi_nums + m_Me2CddSelParam.vbuf_ppfv_candi_nums;
		for(INT unCheckIdx = m_TotalCheckedNum; unCheckIdx < 16; unCheckIdx++)
		{
			m_Me2CddSelParam.vbuf_pf_cand_en[unCheckIdx] = FALSE;
			m_Me2CddSelParam.vbuf_candi_x_offset[unCheckIdx] = 0;
			m_Me2CddSelParam.vbuf_candi_x_offset[unCheckIdx] = 0;
		}
		SetDlgItem();
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}