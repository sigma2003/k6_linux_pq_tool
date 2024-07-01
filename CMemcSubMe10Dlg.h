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
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CMemcSubMe10Dlg.h : header file
//
#include "CMe10SubAcdcBldDlg.h"
#include "CMe10SubPsadNormDlg.h"
#include "CMe10SubMvdBldDlg.h"
#include "CMe10SubMvdDlg.h"
#include "CMe10SubMvdDtlGainDlg.h"
#include "CMe10SubMvdPsadGainDlg.h"
#include "CMe10SubGmvdUnconfGainDlg.h"
#include "CMe10SubGmvdCntGainDlg.h"
#include "CMe10SubUpdataAdptPntDtlDlg.h"
#include "CMe10SubGmvAdptPntCntDlg.h"
#include "CMe10SubGmvAdptPntUnconfDlg.h"
#include "CMe10SubZmvPsadPntDlg.h"
#include "CMe10SubGmvPsadPntDlg.h"
#include "CMe10SubMultiMinIPMapDlg.h"
#include "CMe10SubMultiMinPIMapDlg.h"

#include "pugixml.hpp"
#include "pugiconfig.hpp"
using namespace pugi;

#define ME1_PSAD_ALPHA_SHIFT_BIT                 4                  //ACDC BLD
#define ME1_PSAD_NORM_GAIN_SHIFT_BIT        7                  //PSAD NORM
#define ME1_MVDIFF_ALPHA_SHIFT_BIT              4                  //MVD BLD
#define ME1_MVDIFF_CURVE_SHIFT_BIT              6					//MVD
#define ME1_MVDIFF_DTL_GAIN_SHIFT_BIT       5					//MVD DTL GAIN
#define ME1_MVDIFF_SAD_GAIN_SHIFT_BIT       4					//MVD PSAD GAIN
#define ME1_GMVD_GAIN_CNT_SHIFT_BIT          4					//GMVD CNT GAIN
#define ME1_GMVD_GAIN_UCF_SHIFT_BIT          4                  //GMVD UNCONF GAIN
#define ME1_ADPTPNT_GAIN_RND_SHIFT_BIT    4					//ADPT PNT(DTL)
#define ME1_ADPTPNT_GAIN_GMV_CNT_SHIFT_BIT     4      //ADPT PNT(CNT)
#define ME1_ADPTPNT_GAIN_GMV_UCF_SHIFT_BIT     4		//ADPT PNT(UNCONF)
#define ME1_ADPTPNT_GMV_SAD_BIT                   3					//GMV PSAD PNT
#define ME1_ADPTPNT_ZMV_SAD_BIT                   3                 //ZMV PSAD PNT

#define SELECT_TYPE_XY1            1
#define SELECT_TYPE_XY2            2
#define SELECT_TYPE_XY3            3
#define SELECT_TYPE_XY4            4
#define SELECT_TYPE_XY5            5

#define POINT_SIZE		                   3


typedef struct _MEMC_ME10_PARAM
{
	//Global
	BOOL  ip_mm_invalid_sel;   //Addr:0xC0003438 [0] 0:ZMV  1:GMV
	BOOL  pi_mm_invalid_sel;   //Addr:0xC0003478 [0] 0:ZMV  1:GMV
	//SAD COST
	UINT8 ip_dc_norm_mode;   //Addr:0xC0003400 [1:0] 0:   1:    2:    3:
	UINT8 pi_dc_norm_mode;   //Addr:0xC0003440 [1:0] 0:   1:    2:    3:
	UINT8 ip_dc_pix_cor_thd;   //Addr:0xC0003400 [23:16]  (0,  255)
	UINT8 pi_dc_pix_cor_thd;   //Addr:0xC0003440 [23:16]  (0,  255)
	UINT8 ip_dc_pix_ad_data;   //Addr:0xC0003400 [31:24]  (0,  255)
	UINT8 pi_dc_pix_ad_data;   //Addr:0xC0003440 [31:24]  (0,  255)
	UINT8 ip_dc_pix_sad_limt;   //Addr:0xC0003404 [7:0]   (0,  255)
	UINT8 pi_dc_pix_sad_limt;   //Addr:0xC0003444 [7:0]   (0,  255)
	UINT8 ip_ac_flt_sel;   //Addr:0xC0003400 [8]  0:5*5  1:3*3
	UINT8 pi_ac_flt_sel;   //Addr:0xC0003440 [8]  0:5*5  1:3*3
	UINT8 ip_ac_flt_mode;   //Addr:0xC0003400 [10:9]  0:[-1, -1, -1, -1, 08, -1, -1, -1, -1]   1:[-1, -2, -1, -2, 12, -2, -1, -2, -1]  2:[-1, -4, -1, -4, 20, -4, -1, -4, -1] 
	UINT8 pi_ac_flt_mode;   //Addr:0xC0003440 [10:9]  0:[-1, -1, -1, -1, 08, -1, -1, -1, -1]   1:[-1, -2, -1, -2, 12, -2, -1, -2, -1]  2:[-1, -4, -1, -4, 20, -4, -1, -4, -1] 
	INT8 ip_ac_flt_shft;   //Addr:0xC0003400 [13:11]   (-4,  3)
	INT8 pi_ac_flt_shft;   //Addr:0xC0003440 [13:11]   (-4,  3)
	UINT8 ip_ac_norm_mode;   //Addr:0xC0003400 [3:2]   0:   1:    2:    3:
	UINT8 pi_ac_norm_mode;   //Addr:0xC0003440 [3:2]   0:   1:    2:    3:
	UINT8 ip_ac_pix_cor_thd;   //Addr:0xC0003404 [15:8]  (0,  255)
	UINT8 pi_ac_pix_cor_thd;   //Addr:0xC0003444 [15:8]  (0,  255)
	UINT8 ip_ac_pix_ad_data;   //Addr:0xC0003404 [23:16]  (0,  255)
	UINT8 pi_ac_pix_ad_data;   //Addr:0xC0003444 [23:16]  (0,  255)
	UINT8 ip_ac_pix_sad_limt;   //Addr:0xC0003404 [31:24]  (0,  255)
	UINT8 pi_ac_pix_sad_limt;   //Addr:0xC0003444 [31:24]  (0,  255)
	UINT8 ip_psad_alp_mode;   //Addr:0xC0003408 [3: 0]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	UINT8 pi_psad_alp_mode;   //Addr:0xC0003448 [3: 0]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	BOOL ip_mm_psad_norm_en;   //Addr:0xC0003438 [1] TRUE/FALSE
	BOOL pi_mm_psad_norm_en;   //Addr:0xC0003478 [1] TRUE/FALSE
	UINT16 ip_mm_psad_norm_thd;   //Addr:0xC0003438 [14: 2]  (0,  8191)
	UINT16 pi_mm_psad_norm_thd;   //Addr:0xC0003478 [14: 2]  (0,  8191)
	UINT16 mm_psad_norm_shft;   //Addr:0xC0003488 [3: 0]  (0,  15)
	//MVD COST
	UINT8 ip_mvd_alp_mode;   //Addr:0xC0003408 [7: 4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	UINT8 pi_mvd_alp_mode;   //Addr:0xC0003448 [7: 4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	UINT8 ip_mvd_dgain_mode;   //Addr:0xC0003408 [11: 8]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	UINT8 pi_mvd_dgain_mode;   //Addr:0xC0003448 [11: 8]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-DR-P / 5:Detail-HF-AVG / 6: Detail-DR-AVG
	UINT8 ip_mvd_pgain_mode;   //Addr:0xC0003408 [15: 12]  0: PSAD-DC  /  1: PSAD-AC  / 2:PSAD-BLD / 3:PSAD-Min / 4:PSAD-Max
	UINT8 pi_mvd_pgain_mode;   //Addr:0xC0003448 [15: 12]  0: PSAD-DC  /  1: PSAD-AC  / 2:PSAD-BLD / 3:PSAD-Min / 4:PSAD-Max
	UINT16 ip_mvd_cost_limt;   //Addr:0xC0003408 [28: 16] (0, 8191) 
	UINT16 pi_mvd_cost_limt;   //Addr:0xC0003448 [28: 16] (0, 8191) 
	//
	BOOL ip_mm_en;   //Addr:0xC0003434 [0]  TRUE/FALSE
	BOOL pi_mm_en;   //Addr:0xC0003474 [0]  TRUE/FALSE 
	UINT16 ip_mm_mvd_thd;   //Addr:0xC0003434 [31: 22] (0, 1023) 
	UINT16 pi_mm_mvd_thd;   //Addr:0xC0003474 [31: 22] (0, 1023)
	BOOL post_pfv_en;   //Addr:0xC0003488 [6] TRUE/FALSE
	BOOL post_adptpnt_ppi_en;   //Addr:0xC000348C [15] TRUE/FALSE
	UINT16 ip_cddpnt_ppi;   //Addr:0xC000342C [28: 16] (0, 8191)
	UINT8 post_adptpnt_ppi_pnt_min;   //Addr:0xC000348C [23: 16] (0, 255)
	UINT8 post_flagpnt_ppi;   //Addr:0xC0003488 [23: 16] (0, 255)
	UINT8 post_adptpnt_ppi_sad_shft;   //Addr:0xC000348C [27: 24] (0, 15)
	UINT8 post_flagpnt_ip;   //Addr:0xC0003488 [31: 24] (0, 255)
	UINT16 post_mvd_thd;   //Addr:0xC000348C [12: 0] (0, 8191)

	//GMVD COST
	UINT16 ip_gmvd_cost_limt;   //Addr:0xC000340C [12: 0] (0, 8191)
	UINT16 pi_gmvd_cost_limt;   //Addr:0xC000344C [12: 0] (0, 8191)

	//ADPT PNT
	BOOL ip_adptpnt_zmv_en;   //Addr:0xC0003418 [0]  TRUE/FALSE
	BOOL pi_adptpnt_zmv_en;   //Addr:0xC0003458 [0]  TRUE/FALSE 
	BOOL ip_adptpnt_gmv_en;   //Addr:0xC0003418 [1]  TRUE/FALSE
	BOOL pi_adptpnt_gmv_en;   //Addr:0xC0003458 [1]  TRUE/FALSE 
	BOOL ip_adptpnt_rnd_en;   //Addr:0xC0003418 [2]  TRUE/FALSE
	BOOL pi_adptpnt_rnd_en;   //Addr:0xC0003458 [2]  TRUE/FALSE 
	UINT8 ip_adptpnt_rnd_mode;   //Addr:0xC0003418 [7:4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	UINT8 pi_adptpnt_rnd_mode;   //Addr:0xC0003458 [7:4]  0: Detail-HF-I  /  1: Detail-HF-P  / 2:Detail-DR-I  / 3:Detail-DR-P / 4:Detail-HF-AVG / 5: Detail-DR-AVG
	UINT16 ip_adptpnt_zmv_gain; //Addr:0xC0003418 [17:8] (0, 1023)
	UINT16 pi_adptpnt_zmv_gain; //Addr:0xC0003458 [17:8] (0, 1023)

	//ACDC_BLD
	INT32 psad_alp_x1;   //Addr:0xC0003500 [7:0] 
	INT32 psad_alp_x2;   //Addr:0xC0003500 [15:8] 
	INT32 psad_alp_x3;   //Addr:0xC0003500 [23:16] 
	INT32 psad_alp_y1;   //Addr:0xC0003500 [29:24] 
	INT32 psad_alp_y2;   //Addr:0xC0003504 [5:0] 
	INT32 psad_alp_y3;   //Addr:0xC0003504 [11:6] 
	INT32 psad_alp_slope1;   //Addr:0xC0003500 [20:12] 
	INT32 psad_alp_slope2;   //Addr:0xC0003500 [29:21] 

	//PSAD_NORM
	INT32 psad_norm_x1;   //Addr:0xC0003570 [21:12] 
	INT32 psad_norm_x2;   //Addr:0xC0003570 [31:22] 
	INT32 psad_norm_x3;   //Addr:0xC0003574 [9:0] 
	INT32 psad_norm_x4;   //Addr:0xC0003574 [19:10]
	INT32 psad_norm_y1;   //Addr:0xC0003574 [29:20] 
	INT32 psad_norm_y2;   //Addr:0xC0003578 [9:0] 
	INT32 psad_norm_y3;   //Addr:0xC0003578 [19:10] 
	INT32 psad_norm_y4;   //Addr:0xC0003578 [29:20] 
	INT32 psad_norm_slope1;   //Addr:0xC000357C [14:0] 
	INT32 psad_norm_slope2;   //Addr:0xC000357C [30:16] 
	INT32 psad_norm_slope3;   //Addr:0xC0003580 [14:0] 

	//MVD_BLD
	INT32 mvd_alp_x1;   //Addr:0xC0003508 [7:0] 
	INT32 mvd_alp_x2;   //Addr:0xC0003508 [15:8] 
	INT32 mvd_alp_x3;   //Addr:0xC0003508 [23:16] 
	INT32 mvd_alp_x4;   //Addr:0xC0003508 [31:24] 
	INT32 mvd_alp_x5;   //Addr:0xC000350C [7:0] 
	INT32 mvd_alp_y1;   //Addr:0xC000350C [13:8] 
	INT32 mvd_alp_y2;   //Addr:0xC000350C [19:14] 
	INT32 mvd_alp_y3;   //Addr:0xC000350C [25:20] 
	INT32 mvd_alp_y4;   //Addr:0xC000350C [31:26] 
	INT32 mvd_alp_y5;   //Addr:0xC0003510 [5:0] 
	INT32 mvd_alp_slope1;   //Addr:0xC0003510 [14:6] 
	INT32 mvd_alp_slope2;   //Addr:0xC0003510 [23:15] 
	INT32 mvd_alp_slope3;   //Addr:0xC0003514 [8:0] 
	INT32 mvd_alp_slope4;   //Addr:0xC0003514 [17:9] 

	//MVD
	INT32 mvd_cuv_x1;   //Addr:0xC0003518 [9:0] 
	INT32 mvd_cuv_x2;   //Addr:0xC0003518 [19:10] 
	INT32 mvd_cuv_x3;   //Addr:0xC0003518 [29:20] 
	INT32 mvd_cuv_y1;   //Addr:0xC000351C [9:0] 
	INT32 mvd_cuv_y2;   //Addr:0xC000351C [19:10] 
	INT32 mvd_cuv_y3;   //Addr:0xC000351C [29:20] 
	INT32 mvd_cuv_slope1;   //Addr:0xC0003520 [12:0] 
	INT32 mvd_cuv_slope2;   //Addr:0xC0003520 [25:13] 

	//MVD_DTL_GAIN
	INT32 mvd_dgain_x1;   //Addr:0xC0003524 [7:0] 
	INT32 mvd_dgain_x2;   //Addr:0xC0003524 [15:8] 
	INT32 mvd_dgain_x3;   //Addr:0xC0003524 [23:16] 
	INT32 mvd_dgain_x4;   //Addr:0xC0003524 [31:24] 
	INT32 mvd_dgain_x5;   //Addr:0xC0003528 [7:0] 
	INT32 mvd_dgain_y1;   //Addr:0xC0003528 [17:8] 
	INT32 mvd_dgain_y2;   //Addr:0xC0003528 [27:18] 
	INT32 mvd_dgain_y3;   //Addr:0xC000352C [9:0] 
	INT32 mvd_dgain_y4;   //Addr:0xC000352C [19:10] 
	INT32 mvd_dgain_y5;   //Addr:0xC000352C [29:20] 
	INT32 mvd_dgain_slope1;   //Addr:0xC0003530 [15:0] 
	INT32 mvd_dgain_slope2;   //Addr:0xC0003530 [31:16] 
	INT32 mvd_dgain_slope3;   //Addr:0xC0003534 [15:0] 
	INT32 mvd_dgain_slope4;   //Addr:0xC0003534 [31:16] 

	//MVD_PSAD_GAIN
	INT32 mvd_pgain_x1;   //Addr:0xC0003538 [9:0] 
	INT32 mvd_pgain_x2;   //Addr:0xC0003538 [19:10] 
	INT32 mvd_pgain_x3;   //Addr:0xC0003538 [29:20] 
	INT32 mvd_pgain_y1;   //Addr:0xC000353C [5:0] 
	INT32 mvd_pgain_y2;   //Addr:0xC000353C [11:6] 
	INT32 mvd_pgain_y3;   //Addr:0xC000353C [17:12] 
	INT32 mvd_pgain_slope1;   //Addr:0xC000353C [26:18] 
	INT32 mvd_pgain_slope2;   //Addr:0xC0003540 [8:0] 

	//MULTIMIN_IP_MAP
	INT32 ip_mm_sadth_slope;   //Addr:0xC0003434 [21:16]  (0, 64)
	INT32 ip_mm_sadth_base;   //Addr:0xC0003434 [13:1]  (0, 8191)

	//MULTIMIN_PI_MAP
	INT32 pi_mm_sadth_slope;   //Addr:0xC0003474 [21:16] 
	INT32 pi_mm_sadth_base;   //Addr:0xC0003474 [13:1] 

	//GMVD_UNCONF_GAIN
	INT32 gmvd_ucf_x1;   //Addr:0xC0003540 [21:12] 
	INT32 gmvd_ucf_x2;   //Addr:0xC0003540 [31:22] 
	INT32 gmvd_ucf_x3;   //Addr:0xC0003544 [9:0]
	INT32 gmvd_ucf_y1;   //Addr:0xC0003544 [23:16]
	INT32 gmvd_ucf_y2;   //Addr:0xC0003544 [31:24]
	INT32 gmvd_ucf_y3;   //Addr:0xC0003548 [7:0]
	INT32 gmvd_ucf_slope1;   //Addr:0xC0003548 [18:8]
	INT32 gmvd_ucf_slope2;   //Addr:0xC0003548 [30:20]

	//GMVD_CNT_GAIN
	INT32 gmvd_cnt_x1;   //Addr:0xC000354C [11:0] 
	INT32 gmvd_cnt_x2;   //Addr:0xC000354C [23:12] 
	INT32 gmvd_cnt_x3;   //Addr:0xC0003550 [11:0]
	INT32 gmvd_cnt_y1;   //Addr:0xC0003550 [23:16]
	INT32 gmvd_cnt_y2;   //Addr:0xC0003550 [31:24]
	INT32 gmvd_cnt_y3;   //Addr:0xC0003554 [7:0]
	INT32 gmvd_cnt_slope1;   //Addr:0xC0003554 [18:8]
	INT32 gmvd_cnt_slope2;   //Addr:0xC0003554 [30:20]

	//UPDATE_ADPT_PNT_DTL
	INT32 rnd_adptpntgain_x1;   //Addr:0xC0003558 [7:0] 
	INT32 rnd_adptpntgain_x2;   //Addr:0xC0003558 [15:8] 
	INT32 rnd_adptpntgain_x3;	//Addr:0xC0003558 [23:16] 
	INT32 rnd_adptpntgain_x4;	//Addr:0xC0003558 [31:24] 
	INT32 rnd_adptpntgain_y1;   //Addr:0xC000355C [5:0] 
	INT32 rnd_adptpntgain_y2;	//Addr:0xC000355C [13:8] 
	INT32 rnd_adptpntgain_y3;	//Addr:0xC000355C [19:14] 
	INT32 rnd_adptpntgain_y4;	//Addr:0xC000355C [25:20]
	INT32 rnd_adptpntgain_slope1;   //Addr:0xC0003560 [8:0]
	INT32 rnd_adptpntgain_slope2;   //Addr:0xC0003560 [17:9]
	INT32 rnd_adptpntgain_slope3;   //Addr:0xC0003560 [26:18]

	//GMV_ADPT_PNT_CNT
	INT32 gmv_adptpntgain_cnt_x1;   //Addr:0xC0003564 [11:0] 
	INT32 gmv_adptpntgain_cnt_x2;   //Addr:0xC0003564 [23:12]
	INT32 gmv_adptpntgain_cnt_y1;   //Addr:0xC0003564 [29:24]
	INT32 gmv_adptpntgain_cnt_y2;   //Addr:0xC0003568 [5:0]
	INT32 gmv_adptpntgain_cnt_slope1;    //Addr:0xC0003568 [16:6]

	//GMV_ADPT_PNT_UNCONF
	INT32 gmv_adptpntgain_ucf_x1;   //Addr:0xC0003568 [31:22] 
	INT32 gmv_adptpntgain_ucf_x2;   //Addr:0xC000356C [9:0] 
	INT32 gmv_adptpntgain_ucf_y1;   //Addr:0xC000356C [15:10]
	INT32 gmv_adptpntgain_ucf_y2;   //Addr:0xC000356C [21:16]
	INT32 gmv_adptpntgain_ucf_slope1;    //Addr:0xC0003570 [10:0]

	//ZMV_PSAD_PNT
	INT32 zmv_adptpntgain_sad_x1;   //Addr:0xC0003594 [12:0] 
	INT32 zmv_adptpntgain_sad_x2;   //Addr:0xC0003594 [28:16] 
	INT32 zmv_adptpntgain_sad_x3;   //Addr:0xC0003598 [12:0]
	INT32 zmv_adptpntgain_sad_y1;   //Addr:0xC0003598 [28:16]
	INT32 zmv_adptpntgain_sad_y2;   //Addr:0xC000359C [12:0]
	INT32 zmv_adptpntgain_sad_y3;   //Addr:0xC000359C [28:16]
	INT32 zmv_adptpntgain_sad_slope1;   //Addr:0xC00035A0 [15:0]
	INT32 zmv_adptpntgain_sad_slope2;   //Addr:0xC00035A0 [31:16]

	//GMV_PSAD_PNT
	INT32 gmv_adptpntgain_sad_x1;   //Addr:0xC0003584 [12:0] 
	INT32 gmv_adptpntgain_sad_x2;   //Addr:0xC0003584 [28:16]  
	INT32 gmv_adptpntgain_sad_x3;   //Addr:0xC0003588 [12:0]
	INT32 gmv_adptpntgain_sad_y1;   //Addr:0xC0003588 [28:16] 
	INT32 gmv_adptpntgain_sad_y2;   //Addr:0xC000358C [12:0] 
	INT32 gmv_adptpntgain_sad_y3;   //Addr:0xC000358C [28:16]
	INT32 gmv_adptpntgain_sad_slope1;   //Addr:0xC0003590 [15:0] 
	INT32 gmv_adptpntgain_sad_slope2;   //Addr:0xC0003590 [31:16] 
}MEMC_ME10_PARAM;

/////////////////////////////////////////////////////////////////////////////
// MEMC ME1_0 dialog

class CMemcSubMe10Dlg : public CDialog
{
	//Construction
private:
	void SetDlgItem();
public:
	CMemcSubMe10Dlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CMemcSubMe10Dlg();
	friend class CMe10SubAcdcBldDlg;
	friend class CMe10SubPsadNormDlg;
	friend class CMe10SubMvdBldDlg;
	friend class CMe10SubMvdDlg;
	friend class CMe10SubMvdPsadGainDlg;
	friend class CMe10SubGmvdUnconfGainDlg;
	friend class CMe10SubGmvdCntGainDlg;
	friend class CMe10SubUpdataAdptPntDtlDlg;
	friend class CMe10SubGmvAdptPntCntDlg;
	friend class CMe10SubGmvAdptPntUnconfDlg;
	friend class CMe10SubZmvPsadPntDlg;
	friend class CMe10SubGmvPsadPntDlg;
	friend class CMe10SubMultiMinIPMapDlg;
	friend class CMe10SubMultiMinPIMapDlg;


	MEMC_ME10_PARAM m_MemcMe10Param;
	void UpDataUI();

	// Dialog Data
	//{{AFX_DATA(CMemcSubMe10Dlg)
	enum { IDD = IDD_DIALOG_MEMC_ME1_0};
	//}}AFX_DATA

	
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMemcSubMe10Dlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//}}AFX_VIRTUAL

protected:
	CMe10SubAcdcBldDlg m_dlgAcdcBld;
	CMe10SubPsadNormDlg m_dlgPsadNorm;
	CMe10SubMvdBldDlg m_dlgMvdBld;
	CMe10SubMvdDlg m_dlgMvd;
	CMe10SubMvdDtlGainDlg m_dlgMvdDtlGain;
	CMe10SubMvdPsadGainDlg  m_dlgMvdPsadGain;
	CMe10SubMultiMinPIMapDlg m_dlgMultiMinPIMap;
	CMe10SubMultiMinIPMapDlg m_dlgMultiMinIPMap;
	CMe10SubGmvdUnconfGainDlg  m_dlgGmvdUnconfGain;
	CMe10SubGmvdCntGainDlg m_dlgGmvdCntGain;
	CMe10SubUpdataAdptPntDtlDlg m_dlgUpdataAdptPntDtl;
	CMe10SubGmvAdptPntCntDlg m_dlgGmvAdptPntCnt;
	CMe10SubGmvAdptPntUnconfDlg m_dlgGmvAdptPntUnconf;
	CMe10SubZmvPsadPntDlg m_dlgZmvPsadPnt;
	CMe10SubGmvPsadPntDlg m_dlgGmvPsadPnt;

	// Generated message map functions
	//{{AFX_MSG(CMemcSubMe10Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	afx_msg void OnAcdcBld();
	afx_msg void OnPsadNorm();
	afx_msg void OnMvdBld();
	afx_msg void OnMvd();
	afx_msg void OnMvdDtlGain();
	afx_msg void OnMvdPsadGain();
	afx_msg void OnMultiMinIPMap();
	afx_msg void OnMultiMinPIMap();
	afx_msg void OnGmvdUnconfGain();
	afx_msg void OnGmvdCntGain();
	afx_msg void OnUpdataAdptPntDtl();
	afx_msg void OnGmvAdptPntCnt();
	afx_msg void OnGmvAdptPntUnconf();
	afx_msg void OnZmvPsadPnt();
	afx_msg void OnGmvPsadPnt();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

