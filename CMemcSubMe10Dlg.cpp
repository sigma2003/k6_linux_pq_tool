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
// CMemcSubMe10Dlg.cpp : implementation file
//

#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "CMemcSubMe10Dlg.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CColorAdjustToolApp *g_ColorAdjust;
CMemcSubMe10Dlg *g_pMemcMe10;
/////////////////////////////////////////////////////////////////////////////
// CMemcSubMe10Dlg dialog

CMemcSubMe10Dlg::CMemcSubMe10Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMemcSubMe10Dlg::IDD, pParent)
{
	g_pMemcMe10 = (CMemcSubMe10Dlg *)this;

	//{{AFX_DATA_INIT(CMemcSubMe10Dlg)
	memset(&m_MemcMe10Param, 0, sizeof(m_MemcMe10Param));
	m_MemcMe10Param.ip_mm_invalid_sel = 1;  //Addr:0xC0003438 [0] 0:ZMV  1:GMV
	m_MemcMe10Param.pi_mm_invalid_sel = 1;  //Addr:0xC0003478 [0] 0:ZMV  1:GMV

	//SAD COST
	m_MemcMe10Param.ip_dc_norm_mode = 0;   //Addr:0xC0003400 [1:0] 0:   1:    2:    3:
	m_MemcMe10Param.pi_dc_norm_mode = 0;   //Addr:0xC0003440 [1:0] 0:   1:    2:    3:
	m_MemcMe10Param.ip_dc_pix_cor_thd = 3;   //Addr:0xC0003400 [23:16]  (0,  255)
	m_MemcMe10Param.pi_dc_pix_cor_thd = 3;   //Addr:0xC0003440 [23:16]  (0,  255)
	m_MemcMe10Param.ip_dc_pix_ad_data = 64;   //Addr:0xC0003400 [31:24]  (0,  255)
	m_MemcMe10Param.pi_dc_pix_ad_data = 64;   //Addr:0xC0003440 [31:24]  (0,  255)
	m_MemcMe10Param.ip_dc_pix_sad_limt = 255;   //Addr:0xC0003404 [7:0]   (0,  255)
	m_MemcMe10Param.pi_dc_pix_sad_limt = 255;   //Addr:0xC0003444 [7:0]   (0,  255)
	m_MemcMe10Param.ip_ac_flt_sel = 0;   //Addr:0xC0003400 [8]  0:5*5  1:3*3
	m_MemcMe10Param.pi_ac_flt_sel = 0;   //Addr:0xC0003440 [8]  0:5*5  1:3*3
	m_MemcMe10Param.ip_ac_flt_mode = 1;   //Addr:0xC0003400 [10:9]  0:[-1, -1, -1, -1, 08, -1, -1, -1, -1]   1:[-1, -2, -1, -2, 12, -2, -1, -2, -1]  2:[-1, -4, -1, -4, 20, -4, -1, -4, -1] 
	m_MemcMe10Param.pi_ac_flt_mode = 1;   //Addr:0xC0003440 [10:9]  0:[-1, -1, -1, -1, 08, -1, -1, -1, -1]   1:[-1, -2, -1, -2, 12, -2, -1, -2, -1]  2:[-1, -4, -1, -4, 20, -4, -1, -4, -1] 
	m_MemcMe10Param.ip_ac_flt_shft = 6;   //Addr:0xC0003400 [13:11]   (-4,  3)
	m_MemcMe10Param.pi_ac_flt_shft = 6;   //Addr:0xC0003440 [13:11]   (-4,  3)
	m_MemcMe10Param.ip_ac_norm_mode = 0;   //Addr:0xC0003400 [3:2]   0:   1:    2:    3:
	m_MemcMe10Param.pi_ac_norm_mode = 0;   //Addr:0xC0003440 [3:2]   0:   1:    2:    3:
	m_MemcMe10Param.ip_ac_pix_cor_thd = 3;   //Addr:0xC0003404 [15:8]  (0,  255)
	m_MemcMe10Param.pi_ac_pix_cor_thd = 3;   //Addr:0xC0003444 [15:8]  (0,  255)
	m_MemcMe10Param.ip_ac_pix_ad_data = 64;   //Addr:0xC0003404 [23:16]  (0,  255)
	m_MemcMe10Param.pi_ac_pix_ad_data = 64;   //Addr:0xC0003444 [23:16]  (0,  255)
	m_MemcMe10Param.ip_ac_pix_sad_limt = 144;   //Addr:0xC0003404 [31:24]  (0,  255)
	m_MemcMe10Param.pi_ac_pix_sad_limt = 144;   //Addr:0xC0003444 [31:24]  (0,  255)
	m_MemcMe10Param.ip_psad_alp_mode = 4;   //Addr:0xC0003408 [3: 0]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.pi_psad_alp_mode = 4;   //Addr:0xC0003448 [3: 0]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.ip_mm_psad_norm_en = TRUE;   //Addr:0xC0003438 [1] TRUE/FALSE
	m_MemcMe10Param.pi_mm_psad_norm_en = TRUE;   //Addr:0xC0003478 [1] TRUE/FALSE
	m_MemcMe10Param.ip_mm_psad_norm_thd = 32;   //Addr:0xC0003438 [14: 2]  (0,  8191)
	m_MemcMe10Param.pi_mm_psad_norm_thd = 32;   //Addr:0xC0003478 [14: 2]  (0,  8191)
	m_MemcMe10Param.mm_psad_norm_shft = 0;   //Addr:0xC0003488 [3: 0]  (0,  15)

	//MVD COST
	m_MemcMe10Param.ip_mvd_alp_mode = 2;   //Addr:0xC0003408 [7: 4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.pi_mvd_alp_mode = 3;   //Addr:0xC0003448 [7: 4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.ip_mvd_dgain_mode = 0;   //Addr:0xC0003408 [11: 8]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.pi_mvd_dgain_mode = 1;   //Addr:0xC0003448 [11: 8]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.ip_mvd_pgain_mode = 2;   //Addr:0xC0003408 [15: 12]  0: PSAD-DC  /  1: PSAD-AC  / 2:PSAD-BLD / 3:PSAD-Min / 4:PSAD-Max
	m_MemcMe10Param.pi_mvd_pgain_mode = 2;   //Addr:0xC0003448 [15: 12]  0: PSAD-DC  /  1: PSAD-AC  / 2:PSAD-BLD / 3:PSAD-Min / 4:PSAD-Max
	m_MemcMe10Param.ip_mvd_cost_limt = 20;   //Addr:0xC0003408 [28: 16] (0, 8191) 
	m_MemcMe10Param.pi_mvd_cost_limt = 20;   //Addr:0xC0003448 [28: 16] (0, 8191) 

	//
	m_MemcMe10Param.ip_mm_en = FALSE;   //Addr:0xC0003434 [0]  TRUE/FALSE
	m_MemcMe10Param.pi_mm_en = FALSE;   //Addr:0xC0003474 [0]  TRUE/FALSE 
	m_MemcMe10Param.ip_mm_mvd_thd = 0;   //Addr:0xC0003434 [31: 22] (0, 1023) 
	m_MemcMe10Param.pi_mm_mvd_thd = 0;   //Addr:0xC0003474 [31: 22] (0, 1023)
	m_MemcMe10Param.post_pfv_en = FALSE;   //Addr:0xC0003488 [6] TRUE/FALSE
	m_MemcMe10Param.post_adptpnt_ppi_en = FALSE;   //Addr:0xC000348C [15] TRUE/FALSE
	m_MemcMe10Param.ip_cddpnt_ppi = 0;   //Addr:0xC000342C [28: 16] (0, 8191)
	m_MemcMe10Param.post_adptpnt_ppi_pnt_min = 0;   //Addr:0xC000348C [23: 16] (0, 255)
	m_MemcMe10Param.post_flagpnt_ppi = 0;   //Addr:0xC0003488 [23: 16] (0, 255)
	m_MemcMe10Param.post_adptpnt_ppi_sad_shft = 0;   //Addr:0xC000348C [27: 24] (0, 15)
	m_MemcMe10Param.post_flagpnt_ip = 0;   //Addr:0xC0003488 [31: 24] (0, 255)
	m_MemcMe10Param.post_mvd_thd = 0;   //Addr:0xC000348C [12: 0] (0, 8191)

	//GMVD COST
	m_MemcMe10Param.ip_gmvd_cost_limt = 0;   //Addr:0xC000340C [12: 0] (0, 8191)
	m_MemcMe10Param.pi_gmvd_cost_limt = 0;   //Addr:0xC000344C [12: 0] (0, 8191)

	//ADPT PNT
	m_MemcMe10Param.ip_adptpnt_zmv_en = FALSE;   //Addr:0xC0003418 [0]  TRUE/FALSE
	m_MemcMe10Param.pi_adptpnt_zmv_en = FALSE;   //Addr:0xC0003458 [0]  TRUE/FALSE 
	m_MemcMe10Param.ip_adptpnt_gmv_en = FALSE;   //Addr:0xC0003418 [1]  TRUE/FALSE
	m_MemcMe10Param.pi_adptpnt_gmv_en = FALSE;   //Addr:0xC0003458 [1]  TRUE/FALSE 
	m_MemcMe10Param.ip_adptpnt_rnd_en = FALSE;   //Addr:0xC0003418 [2]  TRUE/FALSE
	m_MemcMe10Param.pi_adptpnt_rnd_en = FALSE;   //Addr:0xC0003458 [2]  TRUE/FALSE 
	m_MemcMe10Param.ip_adptpnt_rnd_mode = 0;   //Addr:0xC0003418 [7:4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	m_MemcMe10Param.pi_adptpnt_rnd_mode = 0;   //Addr:0xC0003458 [7:4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG 
	m_MemcMe10Param.ip_adptpnt_zmv_gain = 0; //Addr:0xC0003418 [17:8] (0, 1023)
	m_MemcMe10Param.pi_adptpnt_zmv_gain = 0; //Addr:0xC0003458 [17:8] (0, 1023)

	//ACDC BLD
	m_MemcMe10Param.psad_alp_x1 = 0;
	m_MemcMe10Param.psad_alp_x2 = 23;
	m_MemcMe10Param.psad_alp_x3 = 69;
	m_MemcMe10Param.psad_alp_y1 = 13;
	m_MemcMe10Param.psad_alp_y2 = 6;
	m_MemcMe10Param.psad_alp_y3 = 0;
	m_MemcMe10Param.psad_alp_slope1 = 508;
	m_MemcMe10Param.psad_alp_slope2 = 510;

	//PSAD NORM
	m_MemcMe10Param.psad_norm_x1 = 0;
	m_MemcMe10Param.psad_norm_x2 = 255;
	m_MemcMe10Param.psad_norm_x3 = 622;
	m_MemcMe10Param.psad_norm_x4 = 1023;
	m_MemcMe10Param.psad_norm_y1 = 307;
	m_MemcMe10Param.psad_norm_y2 = 739;
	m_MemcMe10Param.psad_norm_y3 = 1023;
	m_MemcMe10Param.psad_norm_y4 = 1023;
	m_MemcMe10Param.psad_norm_slope1 = 216;
	m_MemcMe10Param.psad_norm_slope2 = 99;
	m_MemcMe10Param.psad_norm_slope3 = 0;

	//MVD BLD
	m_MemcMe10Param.mvd_alp_x1 = 0;
	m_MemcMe10Param.mvd_alp_x2 = 39;
	m_MemcMe10Param.mvd_alp_x3 = 98;
	m_MemcMe10Param.mvd_alp_x4 = 144;
	m_MemcMe10Param.mvd_alp_x5 = 197;
	m_MemcMe10Param.mvd_alp_y1 = 18;
	m_MemcMe10Param.mvd_alp_y2 = 18;
	m_MemcMe10Param.mvd_alp_y3 = 18;
	m_MemcMe10Param.mvd_alp_y4 = 18;
	m_MemcMe10Param.mvd_alp_y5 = 18;
	m_MemcMe10Param.mvd_alp_slope1 = 0;
	m_MemcMe10Param.mvd_alp_slope2 = 0;
	m_MemcMe10Param.mvd_alp_slope3 = 0;
	m_MemcMe10Param.mvd_alp_slope4 = 0;

	//MVD
	m_MemcMe10Param.mvd_cuv_x1 = 0;
	m_MemcMe10Param.mvd_cuv_x2 = 59;
	m_MemcMe10Param.mvd_cuv_x3 = 99;
	m_MemcMe10Param.mvd_cuv_y1 = 0;
	m_MemcMe10Param.mvd_cuv_y2 = 21;
	m_MemcMe10Param.mvd_cuv_y3 = 32;
	m_MemcMe10Param.mvd_cuv_slope1 = 22;
	m_MemcMe10Param.mvd_cuv_slope2 = 17;

	//MVD_DTL_GAIN
	m_MemcMe10Param.mvd_dgain_x1 = 0;
	m_MemcMe10Param.mvd_dgain_x2 = 13;
	m_MemcMe10Param.mvd_dgain_x3 = 32;
	m_MemcMe10Param.mvd_dgain_x4 = 58;
	m_MemcMe10Param.mvd_dgain_x5 = 99;
	m_MemcMe10Param.mvd_dgain_y1 = 190;
	m_MemcMe10Param.mvd_dgain_y2 = 127;
	m_MemcMe10Param.mvd_dgain_y3 = 76;
	m_MemcMe10Param.mvd_dgain_y4 = 32;
	m_MemcMe10Param.mvd_dgain_y5 = 0;
	m_MemcMe10Param.mvd_dgain_slope1 = 65382;
	m_MemcMe10Param.mvd_dgain_slope2 = 65448;
	m_MemcMe10Param.mvd_dgain_slope3 = 65482;
	m_MemcMe10Param.mvd_dgain_slope4 = 65511;

	//MVD_PSAD_GAIN
	m_MemcMe10Param.mvd_pgain_x1 = 0;
	m_MemcMe10Param.mvd_pgain_x2 = 134;
	m_MemcMe10Param.mvd_pgain_x3 = 485;
	m_MemcMe10Param.mvd_pgain_y1 = 7;
	m_MemcMe10Param.mvd_pgain_y2 = 7;
	m_MemcMe10Param.mvd_pgain_y3 = 31;
	m_MemcMe10Param.mvd_pgain_slope1 = 0;
	m_MemcMe10Param.mvd_pgain_slope2 = 1;

	//GMVD_UNCONF_GAIN
	m_MemcMe10Param.gmvd_ucf_x1 = 0;
	m_MemcMe10Param.gmvd_ucf_x2 = 2;
	m_MemcMe10Param.gmvd_ucf_x3 = 8;
	m_MemcMe10Param.gmvd_ucf_y1 = 22;
	m_MemcMe10Param.gmvd_ucf_y2 = 3;
	m_MemcMe10Param.gmvd_ucf_y3 = 0;
	m_MemcMe10Param.gmvd_ucf_slope1 = 1891;
	m_MemcMe10Param.gmvd_ucf_slope2 = 2040;

	//GMVD_CNT_GAIN
	m_MemcMe10Param.gmvd_cnt_x1 = 923;
	m_MemcMe10Param.gmvd_cnt_x2 = 923;
	m_MemcMe10Param.gmvd_cnt_x3 = 1223;
	m_MemcMe10Param.gmvd_cnt_x1 = 0;
	m_MemcMe10Param.gmvd_cnt_x2 = 64;
	m_MemcMe10Param.gmvd_cnt_x3 = 255;
	m_MemcMe10Param.gmvd_cnt_slope1 = 0;
	m_MemcMe10Param.gmvd_cnt_slope2 = 10;

	//MuitiMinIPMap
	m_MemcMe10Param.ip_mm_sadth_slope = 7;
	m_MemcMe10Param.ip_mm_sadth_base = 189;

	//MuitiMinPIMap
	m_MemcMe10Param.pi_mm_sadth_slope = 7;
	m_MemcMe10Param.pi_mm_sadth_base = 190;

	//Updata Adpt PNT(DTL)
	m_MemcMe10Param.rnd_adptpntgain_x1 = 21;   //Addr:0xC0003558 [7:0] 
	m_MemcMe10Param.rnd_adptpntgain_x2 = 71;   //Addr:0xC0003558 [15:8] 
	m_MemcMe10Param.rnd_adptpntgain_x3 = 152;	//Addr:0xC0003558 [23:16] 
	m_MemcMe10Param.rnd_adptpntgain_x4 = 223;	//Addr:0xC0003558 [31:24] 
	m_MemcMe10Param.rnd_adptpntgain_y1 = 32;   //Addr:0xC000355C [5:0] 
	m_MemcMe10Param.rnd_adptpntgain_y2 = 26;	//Addr:0xC000355C [13:8] 
	m_MemcMe10Param.rnd_adptpntgain_y3 = 16;	//Addr:0xC000355C [19:14] 
	m_MemcMe10Param.rnd_adptpntgain_y4 = 10;	//Addr:0xC000355C [25:20]
	m_MemcMe10Param.rnd_adptpntgain_slope1 = 510;   //Addr:0xC0003560 [8:0]
	m_MemcMe10Param.rnd_adptpntgain_slope2 = 509;   //Addr:0xC0003560 [17:9]
	m_MemcMe10Param.rnd_adptpntgain_slope3 = 510;   //Addr:0xC0003560 [26:18]

	//GMV Adpt PNT(CNT)
	m_MemcMe10Param.gmv_adptpntgain_cnt_x1 = 2406;
	m_MemcMe10Param.gmv_adptpntgain_cnt_x2 = 3777;
	m_MemcMe10Param.gmv_adptpntgain_cnt_y1 = 31;
	m_MemcMe10Param.gmv_adptpntgain_cnt_y2 = 13;
	m_MemcMe10Param.gmv_adptpntgain_cnt_slope1 = 2047;

	//GMV Adpt PNT(Unconf)
	m_MemcMe10Param.gmv_adptpntgain_ucf_x1 = 0;
	m_MemcMe10Param.gmv_adptpntgain_ucf_x2 = 96;
	m_MemcMe10Param.gmv_adptpntgain_ucf_y1 = 24;
	m_MemcMe10Param.gmv_adptpntgain_ucf_y2 = 63;
	m_MemcMe10Param.gmv_adptpntgain_ucf_slope1 = 6;

	//ZMV PSAD PNT
	m_MemcMe10Param.zmv_adptpntgain_sad_x1 = 0;   //Addr:0xC0003594 [12:0] 
	m_MemcMe10Param.zmv_adptpntgain_sad_x2 = 1997;   //Addr:0xC0003594 [28:16] 
	m_MemcMe10Param.zmv_adptpntgain_sad_x3 = 8191;   //Addr:0xC0003598 [12:0]
	m_MemcMe10Param.zmv_adptpntgain_sad_y1 = 2000;   //Addr:0xC0003598 [28:16]
	m_MemcMe10Param.zmv_adptpntgain_sad_y2 = 8191;   //Addr:0xC000359C [12:0]
	m_MemcMe10Param.zmv_adptpntgain_sad_y3 = 8191;   //Addr:0xC000359C [28:16]
	m_MemcMe10Param.zmv_adptpntgain_sad_slope1 = 24;   //Addr:0xC00035A0 [15:0]
	m_MemcMe10Param.zmv_adptpntgain_sad_slope2 = 0;   //Addr:0xC00035A0 [31:16]

	//GMV PSAD PNT
	m_MemcMe10Param.gmv_adptpntgain_sad_x1 = 0;   //Addr:0xC0003594 [12:0] 
	m_MemcMe10Param.gmv_adptpntgain_sad_x2 = 1997;   //Addr:0xC0003594 [28:16] 
	m_MemcMe10Param.gmv_adptpntgain_sad_x3 = 8191;   //Addr:0xC0003598 [12:0]
	m_MemcMe10Param.gmv_adptpntgain_sad_y1 = 2000;   //Addr:0xC0003598 [28:16]
	m_MemcMe10Param.gmv_adptpntgain_sad_y2 = 8191;   //Addr:0xC000359C [12:0]
	m_MemcMe10Param.gmv_adptpntgain_sad_y3 = 8191;   //Addr:0xC000359C [28:16]
	m_MemcMe10Param.gmv_adptpntgain_sad_slope1 = 24;   //Addr:0xC00035A0 [15:0]
	m_MemcMe10Param.gmv_adptpntgain_sad_slope2 = 0;   //Addr:0xC00035A0 [31:16]
	//}}AFX_DATA_INIT
}

CMemcSubMe10Dlg::~CMemcSubMe10Dlg()
{
	
}

void CMemcSubMe10Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMemcSubMe10Dlg)

	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CMemcSubMe10Dlg, CDialog)
	//{{AFX_MSG_MAP(CMemcSubMe10Dlg)
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_ACDC_BLD, OnAcdcBld)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_PSAD_NORM, OnPsadNorm)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MVD_BLD, OnMvdBld)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MVD, OnMvd)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MVD_DTL_GAIN, OnMvdDtlGain)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MVD_PSAD_GAIN, OnMvdPsadGain)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MULTIMIN_IP_MAP, OnMultiMinIPMap)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_MULTIMIN_PI_MAP, OnMultiMinPIMap)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_GMVD_UNCONF_GAIN, OnGmvdUnconfGain)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_GMVD_CNT_GAIN, OnGmvdCntGain)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_UPDATA_ADPT_PNT_DTL, OnUpdataAdptPntDtl)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_GMV_ADPT_PNT_CNT, OnGmvAdptPntCnt)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_GMV_ADPT_PNT_UNCONF, OnGmvAdptPntUnconf)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_ZMV_PSAD_PNT, OnZmvPsadPnt)
	ON_BN_CLICKED(IDC_BUTTON_ME1_0_GMV_PSAD_PNT, OnGmvPsadPnt)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMemcSubMe10Dlg message handlers


BOOL CMemcSubMe10Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	m_dlgAcdcBld.Create(IDD_DIALOG_MEMC_ME1_0_ACDC_BLD, this);
	m_dlgPsadNorm.Create(IDD_DIALOG_MEMC_ME1_0_PSAD_NORM, this);
	m_dlgMvdBld.Create(IDD_DIALOG_MEMC_ME1_0_MVD_BLD, this);
	m_dlgMvd.Create(IDD_DIALOG_MEMC_ME1_0_MVD, this);
	m_dlgMvdDtlGain.Create(IDD_DIALOG_MEMC_ME1_0_MVD_DTL_GAIN, this);
	m_dlgMvdPsadGain.Create(IDD_DIALOG_MEMC_ME1_0_MVD_PSAD_GAIN, this);
  	m_dlgMultiMinIPMap.Create(IDD_DIALOG_MEMC_ME1_0_MULTIMIN_IP_MAP, this);
  	m_dlgMultiMinPIMap.Create(IDD_DIALOG_MEMC_ME1_0_MULTIMIN_PI_MAP, this);
	m_dlgGmvdUnconfGain.Create(IDD_DIALOG_MEMC_ME1_0_GMVD_UNCONF_GAIN, this);
	m_dlgGmvdCntGain.Create(IDD_DIALOG_MEMC_ME1_0_GMVD_CNT_GAIN, this);
	m_dlgUpdataAdptPntDtl.Create(IDD_DIALOG_MEMC_ME1_0_UPDATA_ADPT_PNT_DTL, this);
	m_dlgGmvAdptPntCnt.Create(IDD_DIALOG_MEMC_ME1_0_GMV_ADPT_PNT_CNT, this);
	m_dlgGmvAdptPntUnconf.Create(IDD_DIALOG_MEMC_ME1_0_GMV_ADPT_PNT_UNCONF, this);
	m_dlgZmvPsadPnt.Create(IDD_DIALOG_MEMC_ME1_0_ZMV_PSAD_PNT, this);
	m_dlgGmvPsadPnt.Create(IDD_DIALOG_MEMC_ME1_0_GMV_PSAD_PNT, this);
	//Global
	//0: ZMV  1: GMV
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ALL_INVALID_SEL))->AddString(_T("ZMV"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ALL_INVALID_SEL))->AddString(_T("GMV"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ALL_INVALID_SEL))->AddString(_T("ZMV"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ALL_INVALID_SEL))->AddString(_T("GMV"));

	//SAD COST
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_DC_NORM_MODE))->AddString(_T("0: fix to 0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_DC_NORM_MODE))->AddString(_T("1: fix to dc_pix_ad_data"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_DC_NORM_MODE))->AddString(_T("2: adaptive"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_DC_NORM_MODE))->AddString(_T("3: do nothing"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_DC_NORM_MODE))->AddString(_T("0: fix to 0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_DC_NORM_MODE))->AddString(_T("1: fix to dc_pix_ad_data"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_DC_NORM_MODE))->AddString(_T("2: adaptive"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_DC_NORM_MODE))->AddString(_T("3: do nothing"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PX_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PX_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_OOR_AD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_OOR_AD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PIX_LIMIT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PIX_LIMIT))->SetScrollRange(0, 255, TRUE);
	//0:5*5  1:3*3
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_SIZE))->AddString(_T("5 * 5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_SIZE))->AddString(_T("3 * 3"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_SIZE))->AddString(_T("5 * 5"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_SIZE))->AddString(_T("3 * 3"));
	 //0:[-1, -1, -1, -1, 08, -1, -1, -1, -1]   1:[-1, -2, -1, -2, 12, -2, -1, -2, -1]  2:[-1, -4, -1, -4, 20, -4, -1, -4, -1] 
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_COEF))->AddString(_T("[-1, -1, -1, -1, 08, -1, -1, -1, -1]"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_COEF))->AddString(_T("[-1, -2, -1, -2, 12, -2, -1, -2, -1]"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_COEF))->AddString(_T("[-1, -4, -1, -4, 20, -4, -1, -4, -1]"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_COEF))->AddString(_T("[-1, -1, -1, -1, 08, -1, -1, -1, -1]"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_COEF))->AddString(_T("[-1, -2, -1, -2, 12, -2, -1, -2, -1]"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_COEF))->AddString(_T("[-1, -4, -1, -4, 20, -4, -1, -4, -1]"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_FLT_RSHT_OFST))->SetScrollRange(-4, 3, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_FLT_RSHT_OFST))->SetScrollRange(-4, 3, TRUE);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_NORM_MODE))->AddString(_T("0: fix to 0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_NORM_MODE))->AddString(_T("1: fix to dc_pix_ad_data"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_NORM_MODE))->AddString(_T("2: adaptive"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_NORM_MODE))->AddString(_T("3: do nothing"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_NORM_MODE))->AddString(_T("0: fix to 0"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_NORM_MODE))->AddString(_T("1: fix to dc_pix_ad_data"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_NORM_MODE))->AddString(_T("2: adaptive"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_NORM_MODE))->AddString(_T("3: do nothing"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_CORING))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_OOR_AD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_OOR_AD))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_LIMIT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_LIMIT))->SetScrollRange(0, 255, TRUE);
	// 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->AddString(_T("DR-AVG"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PSAD_NORM_THD))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_PSAD_NORM_THD))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PSAD_SHIFT))->SetScrollRange(0, 15, TRUE);

	//MVD COST
		// 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->AddString(_T("DR-AVG"));	
			// 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->AddString(_T("DR-AVG"));
		//0: PSAD-DC  /  1: PSAD-AC  / 2:PSAD-BLD / 3:PSAD-Min / 4:PSAD-Max
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->AddString(_T("DC"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->AddString(_T("AC"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->AddString(_T("BLD"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->AddString(_T("Min"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->AddString(_T("Max"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->AddString(_T("DC"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->AddString(_T("AC"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->AddString(_T("BLD"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->AddString(_T("Min"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->AddString(_T("Max"));

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MVD_COST_LIMIT))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MVD_COST_LIMIT))->SetScrollRange(0, 8191, TRUE);

	//
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_MVD_THR))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MM_MVD_THR))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PPI_PNT))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_PNT_MIN))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_PPI_PNT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_SAD_SHIFT))->SetScrollRange(0, 15, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_IP_PNT))->SetScrollRange(0, 255, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_MVD_THR))->SetScrollRange(0, 8191, TRUE);

	//GMVD COST
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_GMVD_COST_LIMIT))->SetScrollRange(0, 8191, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_GMVD_COST_LIMIT))->SetScrollRange(0, 8191, TRUE);
	
	//ADPT PNT
		// 0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-I "));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-I"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-P"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("HF-AVG"));
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->AddString(_T("DR-AVG"));
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_ZMV_PNT_GAIN))->SetScrollRange(0, 1023, TRUE);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_ZMV_PNT_GAIN))->SetScrollRange(0, 1023, TRUE);

	SetDlgItem();
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CMemcSubMe10Dlg::SetDlgItem()
{
	//Global
		//0:ZMV  1:GMV
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ALL_INVALID_SEL))->SetCurSel(m_MemcMe10Param.ip_mm_invalid_sel);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ALL_INVALID_SEL))->SetCurSel(m_MemcMe10Param.pi_mm_invalid_sel);

	//SAD COST
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_DC_NORM_MODE))->SetCurSel(m_MemcMe10Param.ip_dc_norm_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_DC_NORM_MODE))->SetCurSel(m_MemcMe10Param.pi_dc_norm_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PX_CORING))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_DC_PX_CORING, m_MemcMe10Param.ip_dc_pix_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PX_CORING))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_DC_PX_CORING, m_MemcMe10Param.pi_dc_pix_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_OOR_AD))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_ad_data);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_DC_OOR_AD, m_MemcMe10Param.ip_dc_pix_ad_data);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_OOR_AD))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_ad_data);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_DC_OOR_AD, m_MemcMe10Param.pi_dc_pix_ad_data);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_sad_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_DC_PIX_LIMIT, m_MemcMe10Param.ip_dc_pix_sad_limt);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_sad_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_DC_PIX_LIMIT, m_MemcMe10Param.pi_dc_pix_sad_limt);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_SIZE))->SetCurSel(m_MemcMe10Param.ip_ac_flt_sel);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_SIZE))->SetCurSel(m_MemcMe10Param.pi_ac_flt_sel);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_FLT_COEF))->SetCurSel(m_MemcMe10Param.ip_ac_flt_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_FLT_COEF))->SetCurSel(m_MemcMe10Param.pi_ac_flt_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_FLT_RSHT_OFST))->SetScrollPos(m_MemcMe10Param.ip_ac_flt_shft);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_AC_FLT_RSHT_OFST, m_MemcMe10Param.ip_ac_flt_shft);
	
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_FLT_RSHT_OFST))->SetScrollPos(m_MemcMe10Param.pi_ac_flt_shft);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_AC_FLT_RSHT_OFST, m_MemcMe10Param.pi_ac_flt_shft);
	
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_AC_NORM_MODE))->SetCurSel(m_MemcMe10Param.ip_ac_norm_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_AC_NORM_MODE))->SetCurSel(m_MemcMe10Param.pi_ac_norm_mode);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_CORING))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_AC_PIX_CORING, m_MemcMe10Param.ip_ac_pix_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_CORING))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_cor_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_AC_PIX_CORING, m_MemcMe10Param.pi_ac_pix_cor_thd);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_OOR_AD))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_ad_data);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_AC_OOR_AD, m_MemcMe10Param.ip_ac_pix_ad_data);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_OOR_AD))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_ad_data);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_AC_OOR_AD, m_MemcMe10Param.pi_ac_pix_ad_data);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_sad_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_AC_PIX_LIMIT, m_MemcMe10Param.ip_ac_pix_sad_limt);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_sad_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_AC_PIX_LIMIT, m_MemcMe10Param.pi_ac_pix_sad_limt);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE))->SetCurSel(m_MemcMe10Param.ip_psad_alp_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE))->SetCurSel(m_MemcMe10Param.pi_psad_alp_mode);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_IP_PSAD_NORM_EN))->SetCheck(m_MemcMe10Param.ip_mm_psad_norm_en);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PI_PSAD_NORM_EN))->SetCheck(m_MemcMe10Param.pi_mm_psad_norm_en);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PSAD_NORM_THD))->SetScrollPos(m_MemcMe10Param.ip_mm_psad_norm_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_PSAD_NORM_THD, m_MemcMe10Param.ip_mm_psad_norm_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_PSAD_NORM_THD))->SetScrollPos(m_MemcMe10Param.pi_mm_psad_norm_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_PSAD_NORM_THD, m_MemcMe10Param.pi_mm_psad_norm_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PSAD_SHIFT))->SetScrollPos(m_MemcMe10Param.mm_psad_norm_shft);
	SetDlgItemInt(IDC_EDIT_ME1_0_PSAD_SHIFT, m_MemcMe10Param.mm_psad_norm_shft);
	//MVD COST
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE))->SetCurSel(m_MemcMe10Param.ip_mvd_alp_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE))->SetCurSel(m_MemcMe10Param.pi_mvd_alp_mode);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE))->SetCurSel(m_MemcMe10Param.ip_mvd_dgain_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE))->SetCurSel(m_MemcMe10Param.pi_mvd_dgain_mode);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE))->SetCurSel(m_MemcMe10Param.ip_mvd_pgain_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE))->SetCurSel(m_MemcMe10Param.pi_mvd_pgain_mode);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_mvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_MVD_COST_LIMIT, m_MemcMe10Param.ip_mvd_cost_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_mvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_MVD_COST_LIMIT, m_MemcMe10Param.pi_mvd_cost_limt);
	//
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_IP_MM_EN))->SetCheck(m_MemcMe10Param.ip_mm_en);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PI_MM_EN))->SetCheck(m_MemcMe10Param.pi_mm_en);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_MVD_THR))->SetScrollPos(m_MemcMe10Param.ip_mm_mvd_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_MM_MVD_THR, m_MemcMe10Param.ip_mm_mvd_thd);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MM_MVD_THR))->SetScrollPos(m_MemcMe10Param.pi_mm_mvd_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_MM_MVD_THR, m_MemcMe10Param.pi_mm_mvd_thd);

	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PFV_EN))->SetCheck(m_MemcMe10Param.post_pfv_en);

	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_ADPT_IP_PPI_PNT))->SetCheck(m_MemcMe10Param.post_adptpnt_ppi_en);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PPI_PNT))->SetScrollPos(m_MemcMe10Param.ip_cddpnt_ppi);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_PPI_PNT, m_MemcMe10Param.ip_cddpnt_ppi);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_PNT_MIN))->SetScrollPos(m_MemcMe10Param.post_adptpnt_ppi_pnt_min);
	SetDlgItemInt(IDC_EDIT_ME1_0_ADPT_IP_PPI_PNT_MIN, m_MemcMe10Param.post_adptpnt_ppi_pnt_min);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_PPI_PNT))->SetScrollPos(m_MemcMe10Param.post_flagpnt_ppi);
	SetDlgItemInt(IDC_EDIT_ME1_0_DIR_FLAG_PPI_PNT, m_MemcMe10Param.post_flagpnt_ppi);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_SAD_SHIFT))->SetScrollPos(m_MemcMe10Param.post_adptpnt_ppi_sad_shft);
	SetDlgItemInt(IDC_EDIT_ME1_0_ADPT_IP_PPI_SAD_SHIFT, m_MemcMe10Param.post_adptpnt_ppi_sad_shft);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_IP_PNT))->SetScrollPos(m_MemcMe10Param.post_flagpnt_ip);
	SetDlgItemInt(IDC_EDIT_ME1_0_DIR_FLAG_IP_PNT, m_MemcMe10Param.post_flagpnt_ip);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_MVD_THR))->SetScrollPos(m_MemcMe10Param.post_mvd_thd);
	SetDlgItemInt(IDC_EDIT_ME1_0_DIR_FLAG_MVD_THR, m_MemcMe10Param.post_mvd_thd);

	//GMVD COST
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_GMVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_gmvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_GMVD_COST_LIMIT, m_MemcMe10Param.ip_gmvd_cost_limt);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_GMVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_gmvd_cost_limt);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_GMVD_COST_LIMIT, m_MemcMe10Param.pi_gmvd_cost_limt);

	//ADPT PNT
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_IP_ADPT_ZMV_EN))->SetCheck(m_MemcMe10Param.ip_adptpnt_zmv_en);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PI_ADPT_ZMV_EN))->SetCheck(m_MemcMe10Param.pi_adptpnt_zmv_en);

	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_IP_ADPT_GMV_EN))->SetCheck(m_MemcMe10Param.ip_adptpnt_gmv_en);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PI_ADPT_GMV_EN))->SetCheck(m_MemcMe10Param.pi_adptpnt_gmv_en);

	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_IP_ADPT_UPDATA_EN))->SetCheck(m_MemcMe10Param.ip_adptpnt_rnd_en);
	((CButton *)GetDlgItem(IDC_CHECK_ME1_0_PI_ADPT_UPDATA_EN))->SetCheck(m_MemcMe10Param.pi_adptpnt_rnd_en);

	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE))->SetCurSel(m_MemcMe10Param.ip_adptpnt_rnd_mode);
	((CComboBox *)GetDlgItem(IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE))->SetCurSel(m_MemcMe10Param.pi_adptpnt_rnd_mode);

	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_ZMV_PNT_GAIN))->SetScrollPos(m_MemcMe10Param.ip_adptpnt_zmv_gain);
	SetDlgItemInt(IDC_EDIT_ME1_0_IP_ZMV_PNT_GAIN, m_MemcMe10Param.ip_adptpnt_zmv_gain);
	((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_ZMV_PNT_GAIN))->SetScrollPos(m_MemcMe10Param.pi_adptpnt_zmv_gain);
	SetDlgItemInt(IDC_EDIT_ME1_0_PI_ZMV_PNT_GAIN, m_MemcMe10Param.pi_adptpnt_zmv_gain);
}

BOOL CMemcSubMe10Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if(pMsg->wParam==VK_RETURN)
	{
		return TRUE;
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void CMemcSubMe10Dlg::UpDataUI()
{
	SetDlgItem();
 	m_dlgAcdcBld.UpDataUI();
	m_dlgPsadNorm.UpDataUI();
	m_dlgMvdBld.UpDataUI();
	m_dlgMvd.UpDataUI();
	m_dlgMvdDtlGain.UpDataUI();
	m_dlgMvdPsadGain.UpDataUI();
	m_dlgMultiMinPIMap.UpDataUI();
	m_dlgMultiMinIPMap.UpDataUI();
	m_dlgGmvdUnconfGain.UpDataUI();
	m_dlgGmvdCntGain.UpDataUI();
	m_dlgUpdataAdptPntDtl.UpDataUI();
	m_dlgGmvAdptPntCnt.UpDataUI();
	m_dlgGmvAdptPntUnconf.UpDataUI();
	m_dlgZmvPsadPnt.UpDataUI();
	m_dlgGmvPsadPnt.UpDataUI();
	
}

void CMemcSubMe10Dlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar) 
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
		case IDC_SCROLLBAR_ME1_0_IP_DC_PX_CORING:
			m_MemcMe10Param.ip_dc_pix_cor_thd = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_dc_pix_cor_thd, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_DC_PX_CORING:
			m_MemcMe10Param.pi_dc_pix_cor_thd = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_dc_pix_cor_thd, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_DC_OOR_AD:
			m_MemcMe10Param.ip_dc_pix_ad_data = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_dc_pix_ad_data, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_DC_OOR_AD:
			m_MemcMe10Param.pi_dc_pix_ad_data = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_dc_pix_ad_data, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_DC_PIX_LIMIT:
			m_MemcMe10Param.ip_dc_pix_sad_limt = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_dc_pix_sad_limt, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_DC_PIX_LIMIT:
			m_MemcMe10Param.pi_dc_pix_sad_limt = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_dc_pix_sad_limt, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_AC_FLT_RSHT_OFST:
			m_MemcMe10Param.ip_ac_flt_shft = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_ac_flt_shft, -4, 3);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_AC_FLT_RSHT_OFST:
			m_MemcMe10Param.pi_ac_flt_shft = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_ac_flt_shft, -4, 3);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_AC_PIX_CORING:
			m_MemcMe10Param.ip_ac_pix_cor_thd = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_ac_pix_cor_thd, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_AC_PIX_CORING:
			m_MemcMe10Param.pi_ac_pix_cor_thd = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_ac_pix_cor_thd, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_AC_OOR_AD:
			m_MemcMe10Param.ip_ac_pix_ad_data = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_ac_pix_ad_data, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_AC_OOR_AD:
			m_MemcMe10Param.pi_ac_pix_ad_data = iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_ac_pix_ad_data, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_AC_PIX_LIMIT:
			m_MemcMe10Param.ip_ac_pix_sad_limt = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_ac_pix_sad_limt, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_AC_PIX_LIMIT:
			m_MemcMe10Param.pi_ac_pix_sad_limt= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_ac_pix_sad_limt, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_PSAD_NORM_THD:
			m_MemcMe10Param.ip_mm_psad_norm_thd = iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_mm_psad_norm_thd, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_PSAD_NORM_THD:
			m_MemcMe10Param.pi_mm_psad_norm_thd= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_mm_psad_norm_thd, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_PSAD_SHIFT:
			m_MemcMe10Param.mm_psad_norm_shft= iPos;
			LIMIT_RANGE(m_MemcMe10Param.mm_psad_norm_shft, 0, 15);
			break;

		//MVD COST
		case IDC_SCROLLBAR_ME1_0_IP_MVD_COST_LIMIT:
			m_MemcMe10Param.ip_mvd_cost_limt= iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_mvd_cost_limt, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_MVD_COST_LIMIT:
			m_MemcMe10Param.pi_mvd_cost_limt= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_mvd_cost_limt, 0, 8191);
			break;

		//
		case IDC_SCROLLBAR_ME1_0_IP_MM_MVD_THR:
			m_MemcMe10Param.ip_mm_mvd_thd= iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_mm_mvd_thd, 0, 1023);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_MM_MVD_THR:
			m_MemcMe10Param.pi_mm_mvd_thd= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_mm_mvd_thd, 0, 1023);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_PPI_PNT:
			m_MemcMe10Param.ip_cddpnt_ppi= iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_mm_mvd_thd, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_PNT_MIN:
			m_MemcMe10Param.post_adptpnt_ppi_pnt_min= iPos;
			LIMIT_RANGE(m_MemcMe10Param.post_adptpnt_ppi_pnt_min, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_DIR_FLAG_PPI_PNT:
			m_MemcMe10Param.post_flagpnt_ppi= iPos;
			LIMIT_RANGE(m_MemcMe10Param.post_flagpnt_ppi, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_SAD_SHIFT:
			m_MemcMe10Param.post_adptpnt_ppi_sad_shft= iPos;
			LIMIT_RANGE(m_MemcMe10Param.post_adptpnt_ppi_sad_shft, 0, 15);
			break;

		case IDC_SCROLLBAR_ME1_0_DIR_FLAG_IP_PNT:
			m_MemcMe10Param.post_flagpnt_ip= iPos;
			LIMIT_RANGE(m_MemcMe10Param.post_flagpnt_ip, 0, 255);
			break;

		case IDC_SCROLLBAR_ME1_0_DIR_FLAG_MVD_THR:
			m_MemcMe10Param.post_mvd_thd= iPos;
			LIMIT_RANGE(m_MemcMe10Param.post_mvd_thd, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_GMVD_COST_LIMIT:
			m_MemcMe10Param.ip_gmvd_cost_limt= iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_gmvd_cost_limt, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_GMVD_COST_LIMIT:
			m_MemcMe10Param.pi_gmvd_cost_limt= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_gmvd_cost_limt, 0, 8191);
			break;

		case IDC_SCROLLBAR_ME1_0_IP_ZMV_PNT_GAIN:
			m_MemcMe10Param.ip_adptpnt_zmv_gain= iPos;
			LIMIT_RANGE(m_MemcMe10Param.ip_adptpnt_zmv_gain, 0, 1023);
			break;

		case IDC_SCROLLBAR_ME1_0_PI_ZMV_PNT_GAIN:
			m_MemcMe10Param.pi_adptpnt_zmv_gain= iPos;
			LIMIT_RANGE(m_MemcMe10Param.pi_adptpnt_zmv_gain, 0, 1023);
			break;
	}
	SetDlgItem();
	CDialog::OnHScroll(nSBCode, nPos, pScrollBar);
}

BOOL CMemcSubMe10Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{	
	case CBN_SELCHANGE:
		//Global
		if (nCtrlID == IDC_COMBO_ME1_0_IP_ALL_INVALID_SEL)
		{
			m_MemcMe10Param.ip_mm_invalid_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_ALL_INVALID_SEL)
		{
			m_MemcMe10Param.pi_mm_invalid_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}

		//SAD COST
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_DC_NORM_MODE)
		{
			m_MemcMe10Param.ip_dc_norm_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_DC_NORM_MODE)
		{
			m_MemcMe10Param.pi_dc_norm_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_AC_FLT_SIZE)
		{
			m_MemcMe10Param.ip_ac_flt_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_AC_FLT_SIZE)
		{
			m_MemcMe10Param.pi_ac_flt_sel = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_AC_FLT_COEF)
		{
			m_MemcMe10Param.ip_ac_flt_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_AC_FLT_COEF)
		{
			m_MemcMe10Param.pi_ac_flt_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_AC_NORM_MODE)
		{
			m_MemcMe10Param.ip_ac_norm_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_AC_NORM_MODE)
		{
			m_MemcMe10Param.pi_ac_norm_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_ACDC_BLD_DTL_MODE)
		{
			m_MemcMe10Param.ip_psad_alp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_ACDC_BLD_DTL_MODE)
		{
			m_MemcMe10Param.pi_psad_alp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		
		//MVD COST
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_MVD_BLD_DTL_MODE)
		{
			m_MemcMe10Param.ip_mvd_alp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_MVD_BLD_DTL_MODE)
		{
			m_MemcMe10Param.pi_mvd_alp_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_MVD_DTL_GAIN_MODE)
		{
			m_MemcMe10Param.ip_mvd_dgain_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_MVD_DTL_GAIN_MODE)
		{
			m_MemcMe10Param.pi_mvd_dgain_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_MVD_PSAD_GAIN_MODE)
		{
			m_MemcMe10Param.ip_mvd_pgain_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_MVD_PSAD_GAIN_MODE)
		{
			m_MemcMe10Param.pi_mvd_pgain_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}

		//ADPT PNT
		else if (nCtrlID == IDC_COMBO_ME1_0_IP_UPDATA_PNT_DTL_MODE)
		{
			m_MemcMe10Param.ip_adptpnt_rnd_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();	
		}
		else if (nCtrlID == IDC_COMBO_ME1_0_PI_UPDATA_PNT_DTL_MODE)
		{
			m_MemcMe10Param.pi_adptpnt_rnd_mode = ((CComboBox*)GetDlgItem(nCtrlID))->GetCurSel();
		}
		break;	

	case BN_CLICKED:
		//SAD COST
		if (nCtrlID == IDC_CHECK_ME1_0_IP_PSAD_NORM_EN)
		{
			m_MemcMe10Param.ip_mm_psad_norm_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PI_PSAD_NORM_EN)
		{
			m_MemcMe10Param.pi_mm_psad_norm_en = ((CButton*)GetDlgItem(IDC_CHECK_HDR_CSC2_BYPASS))->GetCheck();
		}

		//
		else if (nCtrlID == IDC_CHECK_ME1_0_IP_MM_EN)
		{
			m_MemcMe10Param.ip_mm_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PI_MM_EN)
		{
			m_MemcMe10Param.pi_mm_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PFV_EN)
		{
			m_MemcMe10Param.post_pfv_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_ADPT_IP_PPI_PNT)
		{
			m_MemcMe10Param.post_adptpnt_ppi_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}

		//ADPT PNT
		else if (nCtrlID == IDC_CHECK_ME1_0_IP_ADPT_ZMV_EN)
		{
			m_MemcMe10Param.ip_adptpnt_zmv_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PI_ADPT_ZMV_EN)
		{
			m_MemcMe10Param.pi_adptpnt_zmv_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_IP_ADPT_GMV_EN)
		{
			m_MemcMe10Param.ip_adptpnt_gmv_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PI_ADPT_GMV_EN)
		{
			m_MemcMe10Param.pi_adptpnt_gmv_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_IP_ADPT_UPDATA_EN)
		{
			m_MemcMe10Param.ip_adptpnt_rnd_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		else if (nCtrlID == IDC_CHECK_ME1_0_PI_ADPT_UPDATA_EN)
		{
			m_MemcMe10Param.pi_adptpnt_rnd_en = ((CButton*)GetDlgItem(nCtrlID))->GetCheck();
		}
		break;
	case EN_CHANGE:
		if(nCtrlID == IDC_EDIT_ME1_0_IP_DC_PX_CORING)
		{
			m_MemcMe10Param.ip_dc_pix_cor_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PX_CORING))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_cor_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_DC_PX_CORING)
		{
			m_MemcMe10Param.pi_dc_pix_cor_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PX_CORING))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_cor_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_DC_PX_CORING)
		{
			m_MemcMe10Param.pi_dc_pix_cor_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PX_CORING))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_cor_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_DC_OOR_AD)
		{
			m_MemcMe10Param.ip_dc_pix_ad_data = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_OOR_AD))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_ad_data);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_DC_OOR_AD)
		{
			m_MemcMe10Param.pi_dc_pix_ad_data = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_OOR_AD))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_ad_data);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_DC_PIX_LIMIT)
		{
			m_MemcMe10Param.ip_dc_pix_sad_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_DC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_dc_pix_sad_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_DC_PIX_LIMIT)
		{
			m_MemcMe10Param.pi_dc_pix_sad_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_DC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_dc_pix_sad_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_AC_FLT_RSHT_OFST)
		{
			m_MemcMe10Param.ip_ac_flt_shft = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_FLT_RSHT_OFST))->SetScrollPos(m_MemcMe10Param.ip_ac_flt_shft);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_AC_FLT_RSHT_OFST)
		{
			m_MemcMe10Param.pi_ac_flt_shft = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_FLT_RSHT_OFST))->SetScrollPos(m_MemcMe10Param.pi_ac_flt_shft);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_AC_PIX_CORING)
		{
			m_MemcMe10Param.ip_ac_pix_cor_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_CORING))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_cor_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_AC_PIX_CORING)
		{
			m_MemcMe10Param.pi_ac_pix_cor_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_CORING))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_cor_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_AC_OOR_AD)
		{
			m_MemcMe10Param.ip_ac_pix_ad_data = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_OOR_AD))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_ad_data);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_AC_OOR_AD)
		{
			m_MemcMe10Param.pi_ac_pix_ad_data = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_OOR_AD))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_ad_data);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_AC_PIX_LIMIT)
		{
			m_MemcMe10Param.ip_ac_pix_sad_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_AC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_ac_pix_sad_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_AC_PIX_LIMIT)
		{
			m_MemcMe10Param.pi_ac_pix_sad_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_AC_PIX_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_ac_pix_sad_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_PSAD_NORM_THD)
		{
			m_MemcMe10Param.ip_mm_psad_norm_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PSAD_NORM_THD))->SetScrollPos(m_MemcMe10Param.ip_mm_psad_norm_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_PSAD_NORM_THD)
		{
			m_MemcMe10Param.pi_mm_psad_norm_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_PSAD_NORM_THD))->SetScrollPos(m_MemcMe10Param.pi_mm_psad_norm_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PSAD_SHIFT)
		{
			m_MemcMe10Param.mm_psad_norm_shft = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PSAD_SHIFT))->SetScrollPos(m_MemcMe10Param.mm_psad_norm_shft);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_MVD_COST_LIMIT)
		{
			m_MemcMe10Param.ip_mvd_cost_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_mvd_cost_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_MVD_COST_LIMIT)
		{
			m_MemcMe10Param.pi_mvd_cost_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_mvd_cost_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_MM_MVD_THR)
		{
			m_MemcMe10Param.ip_mm_mvd_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_MM_MVD_THR))->SetScrollPos(m_MemcMe10Param.ip_mm_mvd_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_MM_MVD_THR)
		{
			m_MemcMe10Param.pi_mm_mvd_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_MM_MVD_THR))->SetScrollPos(m_MemcMe10Param.pi_mm_mvd_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_PPI_PNT)
		{
			m_MemcMe10Param.ip_cddpnt_ppi = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_PPI_PNT))->SetScrollPos(m_MemcMe10Param.ip_cddpnt_ppi);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_ADPT_IP_PPI_PNT_MIN)
		{
			m_MemcMe10Param.post_adptpnt_ppi_pnt_min = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_PNT_MIN))->SetScrollPos(m_MemcMe10Param.post_adptpnt_ppi_pnt_min);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_DIR_FLAG_PPI_PNT)
		{
			m_MemcMe10Param.post_flagpnt_ppi = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_PPI_PNT))->SetScrollPos(m_MemcMe10Param.post_flagpnt_ppi);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_ADPT_IP_PPI_SAD_SHIFT)
		{
			m_MemcMe10Param.post_adptpnt_ppi_sad_shft = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_ADPT_IP_PPI_SAD_SHIFT))->SetScrollPos(m_MemcMe10Param.post_adptpnt_ppi_sad_shft);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_DIR_FLAG_IP_PNT)
		{
			m_MemcMe10Param.post_flagpnt_ip = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_IP_PNT))->SetScrollPos(m_MemcMe10Param.post_flagpnt_ip);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_DIR_FLAG_MVD_THR)
		{
			m_MemcMe10Param.post_mvd_thd = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_DIR_FLAG_MVD_THR))->SetScrollPos(m_MemcMe10Param.post_mvd_thd);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_GMVD_COST_LIMIT)
		{
			m_MemcMe10Param.ip_gmvd_cost_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_GMVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.ip_gmvd_cost_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_GMVD_COST_LIMIT)
		{
			m_MemcMe10Param.pi_gmvd_cost_limt = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_GMVD_COST_LIMIT))->SetScrollPos(m_MemcMe10Param.pi_gmvd_cost_limt);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_IP_ZMV_PNT_GAIN)
		{
			m_MemcMe10Param.ip_adptpnt_zmv_gain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_IP_ZMV_PNT_GAIN))->SetScrollPos(m_MemcMe10Param.ip_adptpnt_zmv_gain);
		}
		else if(nCtrlID == IDC_EDIT_ME1_0_PI_ZMV_PNT_GAIN)
		{
			m_MemcMe10Param.pi_adptpnt_zmv_gain = GetDlgItemInt(nCtrlID);
			((CScrollBar*)GetDlgItem(IDC_SCROLLBAR_ME1_0_PI_ZMV_PNT_GAIN))->SetScrollPos(m_MemcMe10Param.pi_adptpnt_zmv_gain);
		}
		break;
	}
	return CDialog::OnCommand(wParam, lParam);
}

void CMemcSubMe10Dlg::OnAcdcBld() 
{
	m_dlgAcdcBld.ShowWindow(!m_dlgAcdcBld.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnPsadNorm() 
{
	m_dlgPsadNorm.ShowWindow(!m_dlgPsadNorm.IsWindowVisible());
}


void CMemcSubMe10Dlg::OnMvdBld() 
{
	m_dlgMvdBld.ShowWindow(!m_dlgMvdBld.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnMvd()
{
	m_dlgMvd.ShowWindow(!m_dlgMvd.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnMvdDtlGain()
{
	m_dlgMvdDtlGain.ShowWindow(!m_dlgMvdDtlGain.IsWindowVisible());
};

void CMemcSubMe10Dlg::OnMvdPsadGain()
{
	m_dlgMvdPsadGain.ShowWindow(!m_dlgMvdPsadGain.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnMultiMinIPMap() 
{
	m_dlgMultiMinIPMap.ShowWindow(!m_dlgMultiMinIPMap.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnMultiMinPIMap() 
{
	m_dlgMultiMinPIMap.ShowWindow(!m_dlgMultiMinPIMap.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnGmvdUnconfGain()
{
	m_dlgGmvdUnconfGain.ShowWindow(!m_dlgGmvdUnconfGain.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnGmvdCntGain()
{
	m_dlgGmvdCntGain.ShowWindow(!m_dlgGmvdCntGain.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnUpdataAdptPntDtl()
{
	m_dlgUpdataAdptPntDtl.ShowWindow(!m_dlgUpdataAdptPntDtl.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnGmvAdptPntCnt()
{
	m_dlgGmvAdptPntCnt.ShowWindow(!m_dlgGmvAdptPntCnt.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnGmvAdptPntUnconf()
{
	m_dlgGmvAdptPntUnconf.ShowWindow(!m_dlgGmvAdptPntUnconf.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnZmvPsadPnt()
{
	m_dlgZmvPsadPnt.ShowWindow(!m_dlgZmvPsadPnt.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnGmvPsadPnt()
{
	m_dlgGmvPsadPnt.ShowWindow(!m_dlgGmvPsadPnt.IsWindowVisible());
}

void CMemcSubMe10Dlg::OnDestroy() 
{
	CDialog::OnDestroy();
	m_dlgAcdcBld.DestroyWindow();
	m_dlgPsadNorm.DestroyWindow();
	m_dlgMvdBld.DestroyWindow();
	m_dlgMvd.DestroyWindow();
	m_dlgMvdDtlGain.DestroyWindow();
	m_dlgMvdPsadGain.DestroyWindow();
	m_dlgMultiMinPIMap.DestroyWindow();
	m_dlgMultiMinIPMap.DestroyWindow();
	m_dlgGmvdUnconfGain.DestroyWindow();
	m_dlgGmvdCntGain.DestroyWindow();
	m_dlgUpdataAdptPntDtl.DestroyWindow();
	m_dlgGmvAdptPntCnt.DestroyWindow();
	m_dlgGmvAdptPntUnconf.DestroyWindow();
	m_dlgZmvPsadPnt.DestroyWindow();
	m_dlgGmvPsadPnt.DestroyWindow();
}