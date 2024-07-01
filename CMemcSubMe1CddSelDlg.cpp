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
// CMemcSubMe1CddSelDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe1CddSelDlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int m_nIPStCheckID[5][5] =  {{IDC_CHECK_ME1_CDDSEL_IP_ST0, IDC_CHECK_ME1_CDDSEL_IP_ST1, IDC_CHECK_ME1_CDDSEL_IP_ST2, IDC_CHECK_ME1_CDDSEL_IP_ST3, IDC_CHECK_ME1_CDDSEL_IP_ST4},
												{IDC_CHECK_ME1_CDDSEL_IP_ST5, IDC_CHECK_ME1_CDDSEL_IP_ST6, IDC_CHECK_ME1_CDDSEL_IP_ST7, IDC_CHECK_ME1_CDDSEL_IP_ST8, IDC_CHECK_ME1_CDDSEL_IP_ST9},
												{IDC_CHECK_ME1_CDDSEL_IP_ST10, IDC_CHECK_ME1_CDDSEL_IP_ST11, IDC_CHECK_ME1_CDDSEL_IP_ST12, IDC_CHECK_ME1_CDDSEL_IP_ST13, IDC_CHECK_ME1_CDDSEL_IP_ST14},
												{IDC_CHECK_ME1_CDDSEL_IP_ST15, IDC_CHECK_ME1_CDDSEL_IP_ST16, IDC_CHECK_ME1_CDDSEL_IP_ST17, IDC_CHECK_ME1_CDDSEL_IP_ST18, IDC_CHECK_ME1_CDDSEL_IP_ST19},
												{IDC_CHECK_ME1_CDDSEL_IP_ST20, IDC_CHECK_ME1_CDDSEL_IP_ST21, IDC_CHECK_ME1_CDDSEL_IP_ST22, IDC_CHECK_ME1_CDDSEL_IP_ST23, IDC_CHECK_ME1_CDDSEL_IP_ST24}};
 
int m_nPIStCheckID[5][5] =  {{IDC_CHECK_ME1_CDDSEL_PI_ST0, IDC_CHECK_ME1_CDDSEL_PI_ST1, IDC_CHECK_ME1_CDDSEL_PI_ST2, IDC_CHECK_ME1_CDDSEL_PI_ST3, IDC_CHECK_ME1_CDDSEL_PI_ST4},
												{IDC_CHECK_ME1_CDDSEL_PI_ST5, IDC_CHECK_ME1_CDDSEL_PI_ST6, IDC_CHECK_ME1_CDDSEL_PI_ST7, IDC_CHECK_ME1_CDDSEL_PI_ST8, IDC_CHECK_ME1_CDDSEL_PI_ST9},
												{IDC_CHECK_ME1_CDDSEL_PI_ST10, IDC_CHECK_ME1_CDDSEL_PI_ST11, IDC_CHECK_ME1_CDDSEL_PI_ST12, IDC_CHECK_ME1_CDDSEL_PI_ST13, IDC_CHECK_ME1_CDDSEL_PI_ST14},
												{IDC_CHECK_ME1_CDDSEL_PI_ST15, IDC_CHECK_ME1_CDDSEL_PI_ST16, IDC_CHECK_ME1_CDDSEL_PI_ST17, IDC_CHECK_ME1_CDDSEL_PI_ST18, IDC_CHECK_ME1_CDDSEL_PI_ST19},
												{IDC_CHECK_ME1_CDDSEL_PI_ST20, IDC_CHECK_ME1_CDDSEL_PI_ST21, IDC_CHECK_ME1_CDDSEL_PI_ST22, IDC_CHECK_ME1_CDDSEL_PI_ST23, IDC_CHECK_ME1_CDDSEL_PI_ST24}};

int m_nIPUpCheckID[5][5] =  {{IDC_CHECK_ME1_CDDSEL_IP_UP0, IDC_CHECK_ME1_CDDSEL_IP_UP1, IDC_CHECK_ME1_CDDSEL_IP_UP2, IDC_CHECK_ME1_CDDSEL_IP_UP3, IDC_CHECK_ME1_CDDSEL_IP_UP4},
												{IDC_CHECK_ME1_CDDSEL_IP_UP5, IDC_CHECK_ME1_CDDSEL_IP_UP6, IDC_CHECK_ME1_CDDSEL_IP_UP7, IDC_CHECK_ME1_CDDSEL_IP_UP8, IDC_CHECK_ME1_CDDSEL_IP_UP9},
												{IDC_CHECK_ME1_CDDSEL_IP_UP10, IDC_CHECK_ME1_CDDSEL_IP_UP11, IDC_CHECK_ME1_CDDSEL_IP_UP12, IDC_CHECK_ME1_CDDSEL_IP_UP13, IDC_CHECK_ME1_CDDSEL_IP_UP14},
												{IDC_CHECK_ME1_CDDSEL_IP_UP15, IDC_CHECK_ME1_CDDSEL_IP_UP16, IDC_CHECK_ME1_CDDSEL_IP_UP17, IDC_CHECK_ME1_CDDSEL_IP_UP18, IDC_CHECK_ME1_CDDSEL_IP_UP19},
												{IDC_CHECK_ME1_CDDSEL_IP_UP20, IDC_CHECK_ME1_CDDSEL_IP_UP21, IDC_CHECK_ME1_CDDSEL_IP_UP22, IDC_CHECK_ME1_CDDSEL_IP_UP23, IDC_CHECK_ME1_CDDSEL_IP_UP24}};

int m_nPIUpCheckID[5][5] =  {{IDC_CHECK_ME1_CDDSEL_PI_UP0, IDC_CHECK_ME1_CDDSEL_PI_UP1, IDC_CHECK_ME1_CDDSEL_PI_UP2, IDC_CHECK_ME1_CDDSEL_PI_UP3, IDC_CHECK_ME1_CDDSEL_PI_UP4},
												{IDC_CHECK_ME1_CDDSEL_PI_UP5, IDC_CHECK_ME1_CDDSEL_PI_UP6, IDC_CHECK_ME1_CDDSEL_PI_UP7, IDC_CHECK_ME1_CDDSEL_PI_UP8, IDC_CHECK_ME1_CDDSEL_PI_UP9},
												{IDC_CHECK_ME1_CDDSEL_PI_UP10, IDC_CHECK_ME1_CDDSEL_PI_UP11, IDC_CHECK_ME1_CDDSEL_PI_UP12, IDC_CHECK_ME1_CDDSEL_PI_UP13, IDC_CHECK_ME1_CDDSEL_PI_UP14},
												{IDC_CHECK_ME1_CDDSEL_PI_UP15, IDC_CHECK_ME1_CDDSEL_PI_UP16, IDC_CHECK_ME1_CDDSEL_PI_UP17, IDC_CHECK_ME1_CDDSEL_PI_UP18, IDC_CHECK_ME1_CDDSEL_PI_UP19},
												{IDC_CHECK_ME1_CDDSEL_PI_UP20, IDC_CHECK_ME1_CDDSEL_PI_UP21, IDC_CHECK_ME1_CDDSEL_PI_UP22, IDC_CHECK_ME1_CDDSEL_PI_UP23, IDC_CHECK_ME1_CDDSEL_PI_UP24}};

int m_nIPCandEditID[5][5] =	{{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST0, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST1, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST2, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST3, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST4},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST5, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST6, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST7, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST8, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST9},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST10, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST11, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST12, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST13, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST14},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST15, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST16, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST17, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST18, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST19},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST20, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST21, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST22, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST23, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_ST24}};

int m_nPICandEditID[5][5] =	{{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST0, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST1, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST2, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST3, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST4},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST5, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST6, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST7, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST8, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST9},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST10, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST11, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST12, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST13, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST14},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST15, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST16, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST17, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST18, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST19},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST20, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST21, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST22, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST23, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_ST24}};

int m_nIPUpdataEditID[5][5] ={{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND0, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND1, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND2, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND3, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND4},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND5, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND6, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND7, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND8, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND9},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND10, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND11, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND12, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND13, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND14},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND15, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND16, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND17, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND18, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND19},
												{IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND20, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND21, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND22, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND23, IDC_EDIT_ME1_CDDSEL_IP_CDDPNT_RND24}};

int m_nPIUpdataEditID[5][5] ={{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND0, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND1, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND2, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND3, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND4},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND5, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND6, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND7, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND8, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND9},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND10, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND11, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND12, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND13, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND14},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND15, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND16, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND17, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND18, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND19},
												{IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND20, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND21, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND22, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND23, IDC_EDIT_ME1_CDDSEL_PI_CDDPNT_RND24}};

extern CColorAdjustToolApp *g_ColorAdjust;
CMemcSubMe1CddSelDlg *g_pMemcMe1CddSel;
/////////////////////////////////////////////////////////////////////////////
// Me1CddSel dialog

CMemcSubMe1CddSelDlg::CMemcSubMe1CddSelDlg(CWnd* pParent /*=NULL*/)
: CDialog(CMemcSubMe1CddSelDlg::IDD, pParent)
{
	g_pMemcMe1CddSel = (CMemcSubMe1CddSelDlg *)this;
	//{{AFX_DATA_INIT(CMemcSubMe1CddSelDlg)
	m_IPCandEn = 6;
	m_PICandEn = 6;
	m_IPUpdataEn = 2;
	m_PIUpdataEn = 2;
	m_bCheckState = FALSE;
	memset(&m_Me1CddSelParam, 0, sizeof(m_Me1CddSelParam));
	m_Me1CddSelParam.vbuf_ip_cand_en[0] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[1] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[2] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[3] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[4] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[5] = TRUE;
	m_Me1CddSelParam.vbuf_ip_cand_en[6] = FALSE;
	m_Me1CddSelParam.vbuf_ip_cand_en[7] = FALSE;
	m_Me1CddSelParam.vbuf_ip_cand_en[8] = FALSE;
	m_Me1CddSelParam.vbuf_ip_cand_en[9] = FALSE;
	m_Me1CddSelParam.vbuf_ip_updata_en[0] = TRUE;
	m_Me1CddSelParam.vbuf_ip_updata_en[1] = TRUE;
	m_Me1CddSelParam.vbuf_ip_updata_en[2] = FALSE;
	m_Me1CddSelParam.vbuf_ip_updata_en[3] = FALSE;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[1] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[1] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[2] = 1;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[2] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[3] = 6;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[3] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[4] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[4] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[5] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[5] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[6] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[6] = 2;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[7] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[7] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[8] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[8] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[9] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[9] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[1] = 1;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[1] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[2] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[2] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[3] = 0;
	m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[3] = 0;
	m_Me1CddSelParam.me1_ip_cddpnt_st[0] = 28;
	m_Me1CddSelParam.me1_ip_cddpnt_st[1] = 36;
	m_Me1CddSelParam.me1_ip_cddpnt_st[2] = 29;
	m_Me1CddSelParam.me1_ip_cddpnt_st[3] = 40;
	m_Me1CddSelParam.me1_ip_cddpnt_st[4] = 40;
	m_Me1CddSelParam.me1_ip_cddpnt_st[5] = 48;
	m_Me1CddSelParam.me1_ip_cddpnt_st[6] = 48;
	m_Me1CddSelParam.me1_ip_cddpnt_st[7] = 48;
	m_Me1CddSelParam.me1_ip_cddpnt_st[8] = 40;
	m_Me1CddSelParam.me1_ip_cddpnt_st[9] = 41;
	m_Me1CddSelParam.me1_ip_cddpnt_rand[0] = 120;
	m_Me1CddSelParam.me1_ip_cddpnt_rand[1] = 128;
	m_Me1CddSelParam.me1_ip_cddpnt_rand[2] = 128;
	m_Me1CddSelParam.me1_ip_cddpnt_rand[3] = 96;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3] = 7;
	m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3] = 7;

	m_Me1CddSelParam.vbuf_pi_cand_en[0] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[1] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[2] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[3] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[4] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[5] = TRUE;
	m_Me1CddSelParam.vbuf_pi_cand_en[6] = FALSE;
	m_Me1CddSelParam.vbuf_pi_cand_en[7] = FALSE;
	m_Me1CddSelParam.vbuf_pi_cand_en[8] = FALSE;
	m_Me1CddSelParam.vbuf_pi_cand_en[9] = FALSE;
	m_Me1CddSelParam.vbuf_pi_updata_en[0] = TRUE;
	m_Me1CddSelParam.vbuf_pi_updata_en[1] = TRUE;
	m_Me1CddSelParam.vbuf_pi_updata_en[2] = FALSE;
	m_Me1CddSelParam.vbuf_pi_updata_en[3] = FALSE;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[1] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[1] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[2] = 1;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[2] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[3] = 6;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[3] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[4] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[4] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[5] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[5] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[6] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[6] = 2;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[7] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[7] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[8] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[8] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[9] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[9] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[1] = 1;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[1] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[2] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[2] = 1;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[3] = 0;
	m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[3] = 0;
	m_Me1CddSelParam.me1_pi_cddpnt_st[0] = 28;
	m_Me1CddSelParam.me1_pi_cddpnt_st[1] = 36;
	m_Me1CddSelParam.me1_pi_cddpnt_st[2] = 29;
	m_Me1CddSelParam.me1_pi_cddpnt_st[3] = 40;
	m_Me1CddSelParam.me1_pi_cddpnt_st[4] = 40;
	m_Me1CddSelParam.me1_pi_cddpnt_st[5] = 48;
	m_Me1CddSelParam.me1_pi_cddpnt_st[6] = 48;
	m_Me1CddSelParam.me1_pi_cddpnt_st[7] = 48;
	m_Me1CddSelParam.me1_pi_cddpnt_st[8] = 40;
	m_Me1CddSelParam.me1_pi_cddpnt_st[9] = 41;
	m_Me1CddSelParam.me1_pi_cddpnt_rand[0] = 120;
	m_Me1CddSelParam.me1_pi_cddpnt_rand[1] = 128;
	m_Me1CddSelParam.me1_pi_cddpnt_rand[2] = 128;
	m_Me1CddSelParam.me1_pi_cddpnt_rand[3] = 128;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3] = 7;
	m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3] = 7;
	//}}AFX_DATA_INIT
}

CMemcSubMe1CddSelDlg::~CMemcSubMe1CddSelDlg()
{

}

void CMemcSubMe1CddSelDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(HDR)
	
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcSubMe1CddSelDlg, CDialog)
	//{{AFX_MSG_MAP(HDR)

	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// HDR message handlers

BOOL CMemcSubMe1CddSelDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("6"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("7"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("9"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->AddString(_T("10"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->AddString(_T("3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->AddString(_T("4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("4"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("6"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("7"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("8"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("9"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->AddString(_T("10"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->AddString(_T("0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->AddString(_T("1"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->AddString(_T("2"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->AddString(_T("3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->AddString(_T("4"));

	((CComboBox*)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_CAND_EN))->SetCurSel(m_IPCandEn);
	((CComboBox*)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_CAND_EN))->SetCurSel(m_PICandEn);
	((CComboBox*)GetDlgItem(IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN))->SetCurSel(m_IPUpdataEn);
	((CComboBox*)GetDlgItem(IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN))->SetCurSel(m_PIUpdataEn);
	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}
BOOL CMemcSubMe1CddSelDlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}
void CMemcSubMe1CddSelDlg::SetDlgItem()
{
	m_IPCandEnCheckedNum = 0;
	m_PICandEnCheckedNum = 0;
	m_IPUpdataEnCheckedNum = 0;
	m_PIUpdataEnCheckedNum = 0;
	m_bCheckState = TRUE;
	INT8 offsetx, offsety;
	for(INT y = -2; y < 3; y++)
	{
		for(INT x = -2; x < 3; x++)
		{
			offsetx = x + (x<0 ? 8 : 0);
			offsety = y + (y<0 ? 8 : 0);
			
			((CButton*)GetDlgItem(m_nIPStCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nIPCandEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nIPCandEditID[y + 2][x + 2], "");
			for(INT idx = 0; idx < 10;  idx++)
			{
				if((m_Me1CddSelParam.vbuf_ip_cand_en[idx] == TRUE) && (offsetx == m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[idx]) && (offsety == m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[idx]))
				{
					((CButton*)GetDlgItem(m_nIPStCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nIPCandEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nIPCandEditID[y + 2][x + 2], m_Me1CddSelParam.me1_ip_cddpnt_st[idx]);
					m_IPCandEnCheckedNum++;
				}
			}

			((CButton*)GetDlgItem(m_nPIStCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nPICandEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nPICandEditID[y + 2][x + 2], "");
			for(INT idx = 0; idx < 10;  idx++)
			{
				if((m_Me1CddSelParam.vbuf_pi_cand_en[idx] == TRUE) && (offsetx == m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[idx]) && (offsety == m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[idx]))
				{
					((CButton*)GetDlgItem(m_nPIStCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nPICandEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nPICandEditID[y + 2][x + 2], m_Me1CddSelParam.me1_pi_cddpnt_st[idx]);
					m_PICandEnCheckedNum++;
				}
			}

			((CButton*)GetDlgItem(m_nIPUpCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nIPUpdataEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nIPUpdataEditID[y + 2][x + 2], "");
			for(INT idx = 0; idx < 4;  idx++)
			{
				if((m_Me1CddSelParam.vbuf_ip_updata_en[idx] == TRUE) && (offsetx == m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[idx]) && (offsety == m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[idx]))
				{
					((CButton*)GetDlgItem(m_nIPUpCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nIPUpdataEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nIPUpdataEditID[y + 2][x + 2], m_Me1CddSelParam.me1_ip_cddpnt_rand[idx]);
					m_IPUpdataEnCheckedNum++;
				}
			}

			((CButton*)GetDlgItem(m_nPIUpCheckID[y + 2][x + 2]))->SetCheck(FALSE);
			((CEdit*)GetDlgItem(m_nPIUpdataEditID[y + 2][x + 2]))->SetReadOnly(TRUE);
			SetDlgItemText(m_nPIUpdataEditID[y + 2][x + 2], "");
			for(INT idx = 0; idx < 4;  idx++)
			{
				if((m_Me1CddSelParam.vbuf_pi_updata_en[idx] == TRUE) && (offsetx == m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[idx]) && (offsety == m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[idx]))
				{
					((CButton*)GetDlgItem(m_nPIUpCheckID[y + 2][x + 2]))->SetCheck(TRUE);
					((CEdit*)GetDlgItem(m_nPIUpdataEditID[y + 2][x + 2]))->SetReadOnly(FALSE);
					SetDlgItemInt(m_nPIUpdataEditID[y + 2][x + 2], m_Me1CddSelParam.me1_pi_cddpnt_rand[idx]);
					m_PIUpdataEnCheckedNum++;
				}
			}

		}
	}
	m_bCheckState = FALSE;
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_X, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_X, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_X, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_X, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_Y, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_Y, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_Y, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_Y, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_X, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_X, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_X, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_X, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_Y, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_Y, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_Y, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2]);
	SetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_Y, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3]);
}

void CMemcSubMe1CddSelDlg::UpDataUI() 
{
	SetDlgItem();
}

BOOL CMemcSubMe1CddSelDlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case EN_CHANGE:	
		INT Mask_value;
		if (nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[0] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[1] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[2] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_x[3] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK0_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[0] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK1_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[1] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK2_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[2] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_IP_LFSR_MSAK3_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3]);
			}
			else m_Me1CddSelParam.vbuf_ip_1st_lfsr_mask_y[3] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[0] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[1] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[2] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_X)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_X);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_x[3] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK0_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0]);
			}	
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[0] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK1_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[1] = Mask_value;
		}
		else if (nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK2_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("Mask value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[2] = Mask_value;
		}
		else if(nCtrlID == IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_Y)
		{
			Mask_value = GetDlgItemInt(IDC_EDIT_ME1_CDDSEL_PI_LFSR_MSAK3_Y);
			if(Mask_value < 0 || Mask_value > 15)
			{
				AfxMessageBox("CddPnt_St value is in range of [0, 15]");
				m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3] = 15;
				SetDlgItemInt(nCtrlID, m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3]);
			}
			else m_Me1CddSelParam.vbuf_pi_1st_lfsr_mask_y[3] = Mask_value;
		}

		else if((m_bCheckState == FALSE) && (nCtrlID == m_nIPCandEditID[0][0] || nCtrlID == m_nIPCandEditID[0][1] || nCtrlID == m_nIPCandEditID[0][2] || nCtrlID == m_nIPCandEditID[0][3] || nCtrlID == m_nIPCandEditID[0][4] ||
				nCtrlID == m_nIPCandEditID[1][0] || nCtrlID == m_nIPCandEditID[1][1] || nCtrlID == m_nIPCandEditID[1][2] || nCtrlID == m_nIPCandEditID[1][3] || nCtrlID == m_nIPCandEditID[1][4] ||
				nCtrlID == m_nIPCandEditID[2][0] || nCtrlID == m_nIPCandEditID[2][1] || nCtrlID == m_nIPCandEditID[2][2] || nCtrlID == m_nIPCandEditID[2][3] || nCtrlID == m_nIPCandEditID[2][4] ||
				nCtrlID == m_nIPCandEditID[3][0] || nCtrlID == m_nIPCandEditID[3][1] || nCtrlID == m_nIPCandEditID[3][2] || nCtrlID == m_nIPCandEditID[3][3] || nCtrlID == m_nIPCandEditID[3][4] ||
				nCtrlID == m_nIPCandEditID[4][0] || nCtrlID == m_nIPCandEditID[4][1] || nCtrlID == m_nIPCandEditID[4][2] || nCtrlID == m_nIPCandEditID[4][3] || nCtrlID == m_nIPCandEditID[4][4]))
		{
			INT Checkidx = 0;
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nIPStCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nIPCandEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nIPCandEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_St value is in range of [0, 255]");
							m_Me1CddSelParam.me1_ip_cddpnt_st[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me1CddSelParam.me1_ip_cddpnt_st[Checkidx]);
						}
						else m_Me1CddSelParam.me1_ip_cddpnt_st[Checkidx] = GetDlgItemInt(m_nIPCandEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
		}

		else if((m_bCheckState == FALSE) && (nCtrlID == m_nPICandEditID[0][0] || nCtrlID == m_nPICandEditID[0][1] || nCtrlID == m_nPICandEditID[0][2] || nCtrlID == m_nPICandEditID[0][3] || nCtrlID == m_nPICandEditID[0][4] ||
			nCtrlID == m_nPICandEditID[1][0] || nCtrlID == m_nPICandEditID[1][1] || nCtrlID == m_nPICandEditID[1][2] || nCtrlID == m_nPICandEditID[1][3] || nCtrlID == m_nPICandEditID[1][4] ||
			nCtrlID == m_nPICandEditID[2][0] || nCtrlID == m_nPICandEditID[2][1] || nCtrlID == m_nPICandEditID[2][2] || nCtrlID == m_nPICandEditID[2][3] || nCtrlID == m_nPICandEditID[2][4] ||
			nCtrlID == m_nPICandEditID[3][0] || nCtrlID == m_nPICandEditID[3][1] || nCtrlID == m_nPICandEditID[3][2] || nCtrlID == m_nPICandEditID[3][3] || nCtrlID == m_nPICandEditID[3][4] ||
			nCtrlID == m_nPICandEditID[4][0] || nCtrlID == m_nPICandEditID[4][1] || nCtrlID == m_nPICandEditID[4][2] || nCtrlID == m_nPICandEditID[4][3] || nCtrlID == m_nPICandEditID[4][4]))
		{
			INT Checkidx = 0;
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nPIStCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nPICandEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nPICandEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("Mask value is in range of [0, 255]");
							m_Me1CddSelParam.me1_pi_cddpnt_st[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me1CddSelParam.me1_pi_cddpnt_st[Checkidx]);
						}
						else m_Me1CddSelParam.me1_pi_cddpnt_st[Checkidx] = GetDlgItemInt(m_nPICandEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
		}

		else if((m_bCheckState == FALSE) && (nCtrlID == m_nIPUpdataEditID[0][0] || nCtrlID == m_nIPUpdataEditID[0][1] || nCtrlID == m_nIPUpdataEditID[0][2] || nCtrlID == m_nIPUpdataEditID[0][3] || nCtrlID == m_nIPUpdataEditID[0][4] ||
			nCtrlID == m_nIPUpdataEditID[1][0] || nCtrlID == m_nIPUpdataEditID[1][1] || nCtrlID == m_nIPUpdataEditID[1][2] || nCtrlID == m_nIPUpdataEditID[1][3] || nCtrlID == m_nIPUpdataEditID[1][4] ||
			nCtrlID == m_nIPUpdataEditID[2][0] || nCtrlID == m_nIPUpdataEditID[2][1] || nCtrlID == m_nIPUpdataEditID[2][2] || nCtrlID == m_nIPUpdataEditID[2][3] || nCtrlID == m_nIPUpdataEditID[2][4] ||
			nCtrlID == m_nIPUpdataEditID[3][0] || nCtrlID == m_nIPUpdataEditID[3][1] || nCtrlID == m_nIPUpdataEditID[3][2] || nCtrlID == m_nIPUpdataEditID[3][3] || nCtrlID == m_nIPUpdataEditID[3][4] ||
			nCtrlID == m_nIPUpdataEditID[4][0] || nCtrlID == m_nIPUpdataEditID[4][1] || nCtrlID == m_nIPUpdataEditID[4][2] || nCtrlID == m_nIPUpdataEditID[4][3] || nCtrlID == m_nIPUpdataEditID[4][4]))
		{
			INT Checkidx = 0;
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nIPUpCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nIPUpdataEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nIPUpdataEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_rand value is in range of [0, 255]");
							m_Me1CddSelParam.me1_ip_cddpnt_rand[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me1CddSelParam.me1_ip_cddpnt_rand[Checkidx]);
						}
						else m_Me1CddSelParam.me1_ip_cddpnt_rand[Checkidx] = GetDlgItemInt(m_nIPUpdataEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
		}

		else if((m_bCheckState == FALSE) && (nCtrlID == m_nPIUpdataEditID[0][0] || nCtrlID == m_nPIUpdataEditID[0][1] || nCtrlID == m_nPIUpdataEditID[0][2] || nCtrlID == m_nPIUpdataEditID[0][3] || nCtrlID == m_nPIUpdataEditID[0][4] ||
			nCtrlID == m_nPIUpdataEditID[1][0] || nCtrlID == m_nPIUpdataEditID[1][1] || nCtrlID == m_nPIUpdataEditID[1][2] || nCtrlID == m_nPIUpdataEditID[1][3] || nCtrlID == m_nPIUpdataEditID[1][4] ||
			nCtrlID == m_nPIUpdataEditID[2][0] || nCtrlID == m_nPIUpdataEditID[2][1] || nCtrlID == m_nPIUpdataEditID[2][2] || nCtrlID == m_nPIUpdataEditID[2][3] || nCtrlID == m_nPIUpdataEditID[2][4] ||
			nCtrlID == m_nPIUpdataEditID[3][0] || nCtrlID == m_nPIUpdataEditID[3][1] || nCtrlID == m_nPIUpdataEditID[3][2] || nCtrlID == m_nPIUpdataEditID[3][3] || nCtrlID == m_nPIUpdataEditID[3][4] ||
			nCtrlID == m_nPIUpdataEditID[4][0] || nCtrlID == m_nPIUpdataEditID[4][1] || nCtrlID == m_nPIUpdataEditID[4][2] || nCtrlID == m_nPIUpdataEditID[4][3] || nCtrlID == m_nPIUpdataEditID[4][4]))
		{
			INT Checkidx = 0;
			for(INT y = -2; y < 3; y++)
			{
				for(INT x = -2; x < 3; x++)
				{
					if((((CButton*)GetDlgItem(m_nPIUpCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
					{
						if(GetDlgItemInt(m_nPIUpdataEditID[y + 2][x + 2]) < 0 || GetDlgItemInt(m_nPIUpdataEditID[y + 2][x + 2]) > 255)
						{
							AfxMessageBox("CddPnt_rand value is in range of [0, 255]");
							m_Me1CddSelParam.me1_pi_cddpnt_rand[Checkidx] = 255;
							SetDlgItemInt(nCtrlID, m_Me1CddSelParam.me1_pi_cddpnt_rand[Checkidx]);
						}
						else m_Me1CddSelParam.me1_pi_cddpnt_rand[Checkidx] = GetDlgItemInt(m_nPIUpdataEditID[y + 2][x + 2]);
						Checkidx++;
					}
				}
			}
		}

		break;
	case CBN_SELCHANGE:
		if (nCtrlID == IDC_COMBO_ME1_CDDSEL_IP_CAND_EN)
		{
			int CurEn;
			CurEn = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			for (int i = 0; i < 10; i++)
			{
				if(CurEn < m_IPCandEn) m_Me1CddSelParam.vbuf_ip_cand_en[i] = i < CurEn ? TRUE:FALSE;   //下拉框Cand_En值减小时，刷新cand_en值
				if(i >= CurEn)
				{
					m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[i] = 0;
					m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[i] = 0;
				}
			}
			if(CurEn < m_IPCandEn) SetDlgItem();   //下拉框Cand_En减小，刷新界面，增大不刷新。
			m_IPCandEn = CurEn;
		}
		else if (nCtrlID == IDC_COMBO_ME1_CDDSEL_IP_UPDATA_EN)
		{
			int CurEn;
			CurEn = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
			for (int i = 0; i < 4; i++)
			{
				if(CurEn < m_IPUpdataEn) m_Me1CddSelParam.vbuf_ip_updata_en[i] = i < CurEn ? TRUE:FALSE;
				if(i >= CurEn)
				{
					m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[i] = 0;
					m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[i] = 0;
				}
			}
			if(CurEn < m_IPUpdataEn) SetDlgItem();
			m_IPUpdataEn = CurEn;
		}
		else if (nCtrlID == IDC_COMBO_ME1_CDDSEL_PI_CAND_EN)
		{
			int CurEn;
			CurEn = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
			for (int i = 0; i < 10; i++)
			{
				if(CurEn < m_PICandEn) m_Me1CddSelParam.vbuf_pi_cand_en[i] = i < CurEn ? TRUE:FALSE;
				if(i >= CurEn)
				{
					m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[i] = 0;
					m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[i] = 0;
				}
			}
			if(CurEn < m_PICandEn) SetDlgItem();
			m_PICandEn = CurEn;
		}
		else if (nCtrlID == IDC_COMBO_ME1_CDDSEL_PI_UPDATA_EN)
		{
			int CurEn;
			CurEn = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
			for (int i = 0; i < 4; i++)
			{
				if(CurEn < m_PIUpdataEn) m_Me1CddSelParam.vbuf_pi_updata_en[i] = i < CurEn ? TRUE:FALSE;
				if(i >= CurEn)
				{
					m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[i] = 0;
					m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[i] = 0;
				}
			}
			if(CurEn < m_PIUpdataEn) SetDlgItem();
			m_PIUpdataEn = CurEn;
		}
		break;
	case BN_CLICKED:
		if(nCtrlID == m_nIPStCheckID[0][0] || nCtrlID == m_nIPStCheckID[0][1] || nCtrlID == m_nIPStCheckID[0][2] || nCtrlID == m_nIPStCheckID[0][3] || nCtrlID == m_nIPStCheckID[0][4] ||
			nCtrlID == m_nIPStCheckID[1][0] || nCtrlID == m_nIPStCheckID[1][1] || nCtrlID == m_nIPStCheckID[1][2] || nCtrlID == m_nIPStCheckID[1][3] || nCtrlID == m_nIPStCheckID[1][4] ||
			nCtrlID == m_nIPStCheckID[2][0] || nCtrlID == m_nIPStCheckID[2][1] || nCtrlID == m_nIPStCheckID[2][2] || nCtrlID == m_nIPStCheckID[2][3] || nCtrlID == m_nIPStCheckID[2][4] ||
			nCtrlID == m_nIPStCheckID[3][0] || nCtrlID == m_nIPStCheckID[3][1] || nCtrlID == m_nIPStCheckID[3][2] || nCtrlID == m_nIPStCheckID[3][3] || nCtrlID == m_nIPStCheckID[3][4] ||
			nCtrlID == m_nIPStCheckID[4][0] || nCtrlID == m_nIPStCheckID[4][1] || nCtrlID == m_nIPStCheckID[4][2] || nCtrlID == m_nIPStCheckID[4][3] || nCtrlID == m_nIPStCheckID[4][4])
		{
			if (m_IPCandEnCheckedNum >= m_IPCandEn && ((CButton*)GetDlgItem(nCtrlID))->GetCheck() == TRUE )
			{
				((CButton*)GetDlgItem(nCtrlID))->SetCheck(FALSE);
				AfxMessageBox("Valid Setting!Max Value of IP Cand_En is Limited");
			}
			else
			{
				INT Checkidx = 0;
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nIPStCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me1CddSelParam.vbuf_ip_cand_en[Checkidx] = TRUE;
							m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				for(INT unCheckIdx = Checkidx; unCheckIdx < 10; unCheckIdx++)
				{
					m_Me1CddSelParam.vbuf_ip_cand_en[unCheckIdx] = FALSE;
					m_Me1CddSelParam.vbuf_ip_1st_cand_offsetx[unCheckIdx] = 0;
					m_Me1CddSelParam.vbuf_ip_1st_cand_offsety[unCheckIdx] = 0;
				}
				SetDlgItem();
			}
		}
		else if(nCtrlID == m_nPIStCheckID[0][0] || nCtrlID == m_nPIStCheckID[0][1] || nCtrlID == m_nPIStCheckID[0][2] || nCtrlID == m_nPIStCheckID[0][3] || nCtrlID == m_nPIStCheckID[0][4] ||
			nCtrlID == m_nPIStCheckID[1][0] || nCtrlID == m_nPIStCheckID[1][1] || nCtrlID == m_nPIStCheckID[1][2] || nCtrlID == m_nPIStCheckID[1][3] || nCtrlID == m_nPIStCheckID[1][4] ||
			nCtrlID == m_nPIStCheckID[2][0] || nCtrlID == m_nPIStCheckID[2][1] || nCtrlID == m_nPIStCheckID[2][2] || nCtrlID == m_nPIStCheckID[2][3] || nCtrlID == m_nPIStCheckID[2][4] ||
			nCtrlID == m_nPIStCheckID[3][0] || nCtrlID == m_nPIStCheckID[3][1] || nCtrlID == m_nPIStCheckID[3][2] || nCtrlID == m_nPIStCheckID[3][3] || nCtrlID == m_nPIStCheckID[3][4] ||
			nCtrlID == m_nPIStCheckID[4][0] || nCtrlID == m_nPIStCheckID[4][1] || nCtrlID == m_nPIStCheckID[4][2] || nCtrlID == m_nPIStCheckID[4][3] || nCtrlID == m_nPIStCheckID[4][4])
		{
			if (m_PICandEnCheckedNum >= m_PICandEn && ((CButton*)GetDlgItem(nCtrlID))->GetCheck() == TRUE )
			{
				((CButton*)GetDlgItem(nCtrlID))->SetCheck(FALSE);
				AfxMessageBox("Valid Setting!Max Value of PI Cand_En is Limited");
			}
			else
			{
				INT Checkidx = 0;
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nPIStCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me1CddSelParam.vbuf_pi_cand_en[Checkidx] = TRUE;
							m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				for(INT unCheckIdx = Checkidx; unCheckIdx < 10; unCheckIdx++)
				{
					m_Me1CddSelParam.vbuf_pi_cand_en[unCheckIdx] = FALSE;
					m_Me1CddSelParam.vbuf_pi_1st_cand_offsetx[unCheckIdx] = 0;
					m_Me1CddSelParam.vbuf_pi_1st_cand_offsety[unCheckIdx] = 0;
				}
				SetDlgItem();
			}
		}
		else if(nCtrlID == m_nIPUpCheckID[0][0] || nCtrlID == m_nIPUpCheckID[0][1] || nCtrlID == m_nIPUpCheckID[0][2] || nCtrlID == m_nIPUpCheckID[0][3] || nCtrlID == m_nIPUpCheckID[0][4] ||
			nCtrlID == m_nIPUpCheckID[1][0] || nCtrlID == m_nIPUpCheckID[1][1] || nCtrlID == m_nIPUpCheckID[1][2] || nCtrlID == m_nIPUpCheckID[1][3] || nCtrlID == m_nIPUpCheckID[1][4] ||
			nCtrlID == m_nIPUpCheckID[2][0] || nCtrlID == m_nIPUpCheckID[2][1] || nCtrlID == m_nIPUpCheckID[2][2] || nCtrlID == m_nIPUpCheckID[2][3] || nCtrlID == m_nIPUpCheckID[2][4] ||
			nCtrlID == m_nIPUpCheckID[3][0] || nCtrlID == m_nIPUpCheckID[3][1] || nCtrlID == m_nIPUpCheckID[3][2] || nCtrlID == m_nIPUpCheckID[3][3] || nCtrlID == m_nIPUpCheckID[3][4] ||
			nCtrlID == m_nIPUpCheckID[4][0] || nCtrlID == m_nIPUpCheckID[4][1] || nCtrlID == m_nIPUpCheckID[4][2] || nCtrlID == m_nIPUpCheckID[4][3] || nCtrlID == m_nIPUpCheckID[4][4])
		{
			if (m_IPUpdataEnCheckedNum >= m_IPUpdataEn && ((CButton*)GetDlgItem(nCtrlID))->GetCheck() == TRUE )
			{
				((CButton*)GetDlgItem(nCtrlID))->SetCheck(FALSE);
				AfxMessageBox("Valid Setting!Max Value of IP Updata_En is Limited");
			}
			else
			{
				INT Checkidx = 0;
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nIPUpCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me1CddSelParam.vbuf_ip_updata_en[Checkidx] = TRUE;
							m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				for(INT unCheckIdx = Checkidx; unCheckIdx < 4; unCheckIdx++)
				{
					m_Me1CddSelParam.vbuf_ip_updata_en[unCheckIdx] = FALSE;
					m_Me1CddSelParam.vbuf_ip_1st_updata_offsetx[unCheckIdx] = 0;
					m_Me1CddSelParam.vbuf_ip_1st_updata_offsety[unCheckIdx] = 0;
				}
				SetDlgItem();
			}
		}

		else if(nCtrlID == m_nPIUpCheckID[0][0] || nCtrlID == m_nPIUpCheckID[0][1] || nCtrlID == m_nPIUpCheckID[0][2] || nCtrlID == m_nPIUpCheckID[0][3] || nCtrlID == m_nPIUpCheckID[0][4] ||
			nCtrlID == m_nPIUpCheckID[1][0] || nCtrlID == m_nPIUpCheckID[1][1] || nCtrlID == m_nPIUpCheckID[1][2] || nCtrlID == m_nPIUpCheckID[1][3] || nCtrlID == m_nPIUpCheckID[1][4] ||
			nCtrlID == m_nPIUpCheckID[2][0] || nCtrlID == m_nPIUpCheckID[2][1] || nCtrlID == m_nPIUpCheckID[2][2] || nCtrlID == m_nPIUpCheckID[2][3] || nCtrlID == m_nPIUpCheckID[2][4] ||
			nCtrlID == m_nPIUpCheckID[3][0] || nCtrlID == m_nPIUpCheckID[3][1] || nCtrlID == m_nPIUpCheckID[3][2] || nCtrlID == m_nPIUpCheckID[3][3] || nCtrlID == m_nPIUpCheckID[3][4] ||
			nCtrlID == m_nPIUpCheckID[4][0] || nCtrlID == m_nPIUpCheckID[4][1] || nCtrlID == m_nPIUpCheckID[4][2] || nCtrlID == m_nPIUpCheckID[4][3] || nCtrlID == m_nPIUpCheckID[4][4])
		{
			if (m_PIUpdataEnCheckedNum >= m_PIUpdataEn && ((CButton*)GetDlgItem(nCtrlID))->GetCheck() == TRUE )
			{
				((CButton*)GetDlgItem(nCtrlID))->SetCheck(FALSE);
				AfxMessageBox("Valid Setting!Max Value of PI Updata_En is Limited");
			}
			else
			{
				INT Checkidx = 0;
				for(INT y = -2; y < 3; y++)
				{
					for(INT x = -2; x < 3; x++)
					{
						if((((CButton*)GetDlgItem(m_nPIUpCheckID[y + 2][x + 2]))->GetCheck() == TRUE))
						{
							m_Me1CddSelParam.vbuf_pi_updata_en[Checkidx] = TRUE;
							m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[Checkidx] = x + (x<0 ? 8 : 0);
							m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[Checkidx] = y + (y<0 ? 8 : 0);
							Checkidx++;
						}
					}
				}
				for(INT unCheckIdx = Checkidx; unCheckIdx < 4; unCheckIdx++)
				{
					m_Me1CddSelParam.vbuf_pi_updata_en[unCheckIdx] = FALSE;
					m_Me1CddSelParam.vbuf_pi_1st_updata_offsetx[unCheckIdx] = 0;
					m_Me1CddSelParam.vbuf_pi_1st_updata_offsety[unCheckIdx] = 0;
				}
				SetDlgItem();
			}
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}