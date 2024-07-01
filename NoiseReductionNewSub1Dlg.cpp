/*
*SPDX-FileContributor:  NoiseReductionNewSub1 implementation, modify the read/write register address and function.
*/
#include "stdafx.h"
#include "ColorAdjustTool.h"
#include "NoiseReductionNewSub1Dlg.h"
#include "NoiseReductionDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Noise Reduction Page
BYTE preset_vdi_tnr_th1_adj_min[] =		{	0,	0,	0,	0,	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	32	}; // 6030[6:0]
BYTE preset_vdi_tnr_th1[] =				{	0,	2,	5,	8,	10,	12,	15,	18,	20,	24,	28,	32,	36,	40,	44,	52	}; // 602d[7:0]
BYTE preset_vdi_tnr_th1_adj_max[] =		{	0,	5,	10,	20,	30,	32,	35,	38,	40,	44,	48,	52,	56,	60,	64,	72	}; // 6031[7:0]
//BYTE preset_vdi_tnr_th1_fact[] =			{	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64,	64	}; // 602e[6:0]

BYTE preset_vdi_tnr_alpha_adj_min[] =		{	63,	54,	46,	38,	30,	29,	27,	25,	24,	22,	20,	18,	16,	12,	8,	4	}; // 602a[6:0]
BYTE preset_vdi_tnr_alpha_init[] =			{	63,	60,	56,	53,	48,	46,	43,	40,	38,	37,	35,	33,	32,	28,	24,	20	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_max[] =		{	63,	60,	58,	54,	52,	50,	47,	44,	42,	41,	39,	37,	36,	32,	28,	24	}; // 602b[6:0]
//BYTE preset_vdi_tnr_alpha_inc_fact[] =	{	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4	}; // 6028[4:0]
//BYTE preset_vdi_tnr_alpha_dec_fact[] =	{	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2,	2	}; // 6029[4:0]

BYTE preset_vdi_tnr_th1_chroma[] =			{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	48	}; // 6038[7:0]

BYTE preset_vdi_tnr_alpha_chroma[] =		{	63,	56,	48,	44,	40,	38,	36,	34,	33,	32,	30,	28,	26,	24,	20,	16	}; // 6039[6:0]

BYTE preset_vdi_snr_hl_coring[] =			{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	40,	48,	64,	80,	100, 120, 140, 160, 180, 200, 223	}; // 6104[7:0]
BYTE preset_vdi_snr_hl_coring_limit[] =	{	0,	8,	16,	24,	32,	36,	40,	44,	48,	52,	56,	60,	64,	72, 80, 96, 112, 132, 152, 172, 192, 212, 232, 255	}; // 610a[7:0]
//BYTE preset_vdi_snr_hl_coring_th1[] =	{	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8	}; // 6108[4:0]
//BYTE preset_vdi_snr_hl_coring_th2[] =	{	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12	}; // 6109[3:0]
BYTE preset_vdi_snr_hl_coring_th3[] =		{	24,	24,	24,	24,	22,	21,	19,	17,	16,	15,	13,	11,	10,	8,	6,	4, 2, 0, 0, 0, 0, 0, 0, 0	}; // 610b[7:0]

BYTE preset_vdi_snr_vl_coring[] =			{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	40,	48,	64,	80,	100, 120, 140, 160, 180, 200, 223	}; // 6118[7:0]
BYTE preset_vdi_snr_vl_coring_limit[] =	{	0,	8,	16,	24,	32,	36,	40,	44,	48,	52,	56,	60,	64,	72, 80, 96, 112, 132, 152, 172, 192, 212, 232, 255	}; // 611e[7:0]
//BYTE preset_vdi_snr_vl_coring_th1[] =	{	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8,	8	}; // 611c[4:0]
//BYTE preset_vdi_snr_vl_coring_th2[] =	{	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12,	12	}; // 611d[3:0]
BYTE preset_vdi_snr_vl_coring_th3[] =		{	24,	24,	24,	24,	22,	21,	19,	17,	16,	15,	13,	11,	10,	8,	6,	4, 2, 0, 0, 0, 0, 0, 0, 0	}; // 611f[7:0]

BYTE preset_vdi_snr_gain_th[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	63	}; // 6128[6:0]
BYTE preset_vdi_snr_hl_smooth[] =			{	63,	56,	48,	44,	40,	38,	36,	34,	32,	30,	28,	26,	24,	16,	8,	0	}; // 6105[6:0]
//BYTE preset_vdi_snr_hl_trans[] =			{	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16	}; // 6106[7:0]

BYTE preset_vdi_snr_vl_smooth[] =			{	63,	56,	48,	44,	40,	38,	36,	34,	32,	30,	28,	26,	24,	16,	8,	0	}; // 6119[6:0]	
//BYTE preset_vdi_snr_vl_trans[] =			{	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16	}; // 611a[7:0]

BYTE preset_vdi_snr_hc_coring[] =			{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	48	}; // 610c[7:0]
BYTE preset_vdi_snr_hc_coring_limit[] =	{	0,	8,	16,	24,	32,	36,	40,	44,	48,	52,	56,	60,	64,	68,	72,	76	}; // 6112[7:0]
//BYTE preset_vdi_snr_hc_coring_th1[] =	{	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4,	4	}; // 6110[5:0]
//BYTE preset_vdi_snr_hc_coring_th2[] =	{	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6,	6	}; // 6111[3:0]
BYTE preset_vdi_snr_hc_coring_th3[] =		{	24,	24,	24,	24,	22,	21,	19,	17,	16,	15,	13,	11,	10,	8,	6,	4	}; // 6113[7:0]

BYTE preset_vdi_snr_hc_smooth[] =			{	63,	56,	48,	44,	40,	38,	36,	34,	32,	30,	28,	26,	24,	16,	8,	0	}; // 610d[6:0]
//BYTE preset_vdi_snr_hc_trans[] =			{	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16,	16	}; // 610e[7:0]

// Mpeg Noise Reduction

BYTE preset_vdi_dbk_hdiff_th2[10] =		{	0,	6,	7,	8,	9,	10,	12,	14,	16,	18	}; // 6065[4:0]

BYTE preset_vdi_dbk_hdiff_th1[10] =		{	0,	8,	8,	8,	10,	10,	10,	12,	12,	12	}; // 6064[4:0]
BYTE preset_vdi_dbk_hdiff_slope1[10] =		{	0,	15,	14,	12,	10,	8,	7,	6,	4,	2	}; // 6066[3:0]

// For 332/365/368=====================================================================================
BYTE preset_gfx_dbk_hdiff_th2[10] =		{	0,	9,	15,	21,	28,	35,	42,	49,	56,	63	}; // 413b[5:0]
BYTE preset_gfx_dbk_hdiff_hmot_th2[10] =		{	0,	9,	15,	21,	28,	35,	42,	49,	56,	63	}; // 4172[5:0]
BYTE preset_gfx_dbk_hdiff_lmot_th2[10] =		{	0,	9,	15,	21,	28,	35,	42,	49,	56,	63	}; // 4173[5:0]
// BYTE preset_gfx_dbk_hdiff_hmot_th2[10] = { 0,	11,	17,	23,	30,	37,	44,	51,	58,	63 }; // 4172[5:0]
// BYTE preset_gfx_dbk_hdiff_lmot_th2[10] = { 0,	7,	13,	19,	26,	33,	40,	47,	54,	63 }; // 4173[5:0]

BYTE preset_gfx_dbk_hdiff_th1[10] =		{	0,	12,	14,	18,	22,	26,	30,	34,	38,	42	}; // 413a[5:0]
BYTE preset_gfx_dbk_hdiff_hmot_th1[10] = { 0,	14,	16,	20,	24,	28,	32,	36,	40,	42 }; // 4170[5:0]
BYTE preset_gfx_dbk_hdiff_lmot_th1[10] = { 0,	10,	12,	16,	20,	24,	28,	32,	36,	40 }; // 4171[5:0]

BYTE preset_gfx_dbk_hdiff_slope1[10] =		{	0,	15,	14,	12,	10,	8,	7,	6,	4,	2	}; // 413c[3:0]

BYTE preset_vdi_tnr_ultra_low_alpha[] =		{	63,	60,	56,	53,	48,	46,	43,	40,	38,	37,	35,	33,	32,	28,	24,	20	};
BYTE preset_vdi_snr_ulow_hl_coring[] =		{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	40,	48,	64,	80,	100, 120, 140, 160, 180, 200, 223	};
BYTE preset_vdi_snr_ulow_vl_coring[] =		{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	40,	48,	64,	80,	100, 120, 140, 160, 180, 200, 223	};

//=====================================================================================================
BYTE preset_vdi_mnr_h_coring_inc[10] =		{	0,	10,	16,	21,	27,	32,	37,	43,	48,	56	}; // 6139[5:0]
BYTE preset_vdi_mnr_v_coring_inc[10] =		{	0,	10,	16,	21,	27,	32,	37,	43,	48,	56	}; // 613a[5:0]

BYTE preset_vdi_mnr_gain_inc[10] =			{	0,	5,	10,	13,	17,	20,	22,	24,	26,	28	}; // 6138[5:0]

// Add after 330 for CVT
//[ Mpeg NR]
BYTE preset_gfx_dbk_hdiff_th2_330[10] =		{	0,	6,	7,	8,	9,	10,	12,	14,	16,	18	}; // 6065[4:0]
BYTE preset_gfx_dbk_hdiff_hmot_th2_330[10] =		{	2,	8,	9,	10,	11,	12,	14,	16,	18,	20	}; // 4172[5:0]
BYTE preset_gfx_dbk_hdiff_lmot_th2_330[10] =		{	0,	4,	5,	6,	7,	8,	10,	12,	14,	16	}; // 4173[5:0]
BYTE preset_vdi_dbk_vdiff_th2_330[10] =		{	0,	6,	7,	8,	9,	10,	12,	14,	16,	18	}; // 6065[4:0]
BYTE preset_vdi_dbk_vdiff_hmot_th2_330[10] =		{	2,	8,	9,	10,	11,	12,	14,	16,	18,	20	}; // 641d[5:0]
BYTE preset_vdi_dbk_vdiff_lmot_th2_330[10] =		{	0,	4,	5,	6,	7,	8,	10,	12,	14,	16	}; // 641e[5:0]

BYTE preset_gfx_dbk_hdiff_th1_330[10] =		{	0,	22,	24,	26,	28,	30,	32,	34,	36,	38	}; // 413a[5:0]
BYTE preset_gfx_dbk_hdiff_hmot_th1_330[10] =		{	2,	24,	26,	28,	30,	32,	34,	36,	38, 40	}; // 413a[5:0]
BYTE preset_gfx_dbk_hdiff_lmot_th1_330[10] =		{	0,	20, 22,	24,	26,	28,	30,	32,	34,	36	}; // 413a[5:0]
BYTE preset_gfx_dbk_hdiff_slope1_330[10] =		{	0,	15,	14,	12,	10,	8,	7,	6,	4,	2	}; // 413c[3:0]
BYTE preset_vdi_dbk_vdiff_th1_330[10] =		{	0,	22,	24,	26,	28,	30,	32,	34,	36,	38	}; // 6064[4:0]
BYTE preset_vdi_dbk_vdiff_hmot_th1_330[10] =		{	2,	24,	26,	28,	30,	32,	34,	36,	38, 40	}; // 6064[4:0]
BYTE preset_vdi_dbk_vdiff_lmot_th1_330[10] =		{	0,	20, 22,	24,	26,	28,	30,	32,	34,	36	}; // 6064[4:0]
BYTE preset_vdi_dbk_vdiff_slope1_330[10] =		{	0,	15,	14,	12,	10,	8,	7,	6,	4,	2	}; // 6066[3:0]

//[ Mosquito NR]

//[ Luma TNR strength ]	
BYTE preset_vdi_tnr_alpha_init_atv[] =		{	63,	56,	48,	40,	32,	27,	25,	21,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_atv[] =		{	63,	56,	48,	40,	32,	27,	25,	21,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_atv[] =		{	63,	56,	48,	40,	32,	27,	25,	21,	16,	13,	10,	7,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_atv[] =		{	63,	56,	48,	40,	32,	27,	25,	21,	16,	13,	10,	7,	4,	3,	2,	1	}; // 603c[6:0]

BYTE preset_vdi_tnr_alpha_init_av[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_av[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_av[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_av[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 603c[6:0]

BYTE preset_vdi_tnr_alpha_init_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 603c[6:0]

BYTE preset_vdi_tnr_alpha_init_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 603c[6:0]

BYTE preset_vdi_tnr_alpha_init_pc_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_pc_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_pc_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_pc_sd[] =		{	63,	52,	40,	28,	16,	14,	12,	10,	8,	7,	6,	5,	4,	3,	2,	1	}; // 603c[6:0]

BYTE preset_vdi_tnr_alpha_init_pc_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6024[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_dith_pc_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 6026[6:0]
BYTE preset_vdi_tnr_alpha_adj_min_pc_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 602a[6:0]
BYTE preset_vdi_tnr_ultra_low_alpha_pc_hd[] =		{	63,	54,	44,	34,	24,	22,	20,	18,	16,	13,	10,	7,	4,	3,	2,	1	}; // 603c[6:0]

//[ Chroma TNR strength ]	
BYTE preset_vdi_tnr_th1_chroma_atv[] =			{	0,	2,	4,	6,	8,	10,	12,	14,	16,	18,	20,	22,	24,	26,	28,	30	}; // 6038[7:0]
BYTE preset_vdi_tnr_th1_chroma_av[] =			{	0,	2,	4,	6,	8,	10,	12,	14,	16,	18,	20,	22,	24,	26,	28,	30	}; // 6038[7:0]
BYTE preset_vdi_tnr_th1_chroma_sd[] =			{	0,	2,	5,	9,	14, 20,	27,	35, 44, 54, 65, 77, 90,104,154,200	}; // 6038[7:0]
BYTE preset_vdi_tnr_th1_chroma_hd[] =			{	0,	2,	5,	9,	14, 20,	27,	35, 44, 54, 65, 77, 90,104,154,200	}; // 6038[7:0]
BYTE preset_vdi_tnr_th1_chroma_pc_sd[] =			{	0,	0,	0,	0,	0,	0,	0,	0,	0,	6,	12,	18,	24,	30,	36,	42	}; // 6038[7:0]
BYTE preset_vdi_tnr_th1_chroma_pc_hd[] =			{	0,	0,	0,	0,	0,	0,	0,	0,	0,	6,	12,	18,	24,	30,	36,	42	}; // 6038[7:0]

//[ SNR strength ]
BYTE preset_vdi_snr_ulow_gain_inc_atv[] =			{	8,	16,	24,	32,	40,	48,	56,	64,	72,	80,	88,	96,	104, 112, 120, 127	}; // 613d[7:0]
BYTE preset_vdi_snr_ulow_gain_inc_av[] =			{	0,	2,	4,	6,	8,	10,	12,	14,	16,	20,	24,	28,	32,	40,	48,	56	}; // 613d[7:0]
BYTE preset_vdi_snr_ulow_gain_inc_sd[] =			{	0,	2,	4,	6,	8,	10,	12,	14,	16,	20,	24,	28,	32,	40,	48,	56	}; // 613d[7:0]
BYTE preset_vdi_snr_ulow_gain_inc_hd[] =			{	0,	0,	0,	0,	0,	4,	8,	12,	16,	20,	24,	28,	32,	40,	48,	56	}; // 613d[7:0]
BYTE preset_vdi_snr_ulow_gain_inc_pc_sd[] =			{	0,	0,	0,	0,	0,	1,	2,	3,	4,	5,	6,	7,	8,	9,	10,	11	}; // 613d[7:0]
BYTE preset_vdi_snr_ulow_gain_inc_pc_hd[] =			{	0,	0,	0,	0,	0,	1,	2,	3,	4,	5,	6,	7,	8,	9,	10,	11	}; // 613d[7:0]

//[ Chroma SNR strength ]
BYTE preset_vdi_snr_hc_smooth_atv[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]
BYTE preset_vdi_snr_hc_smooth_av[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]
BYTE preset_vdi_snr_hc_smooth_sd[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]
BYTE preset_vdi_snr_hc_smooth_hd[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]
BYTE preset_vdi_snr_hc_smooth_pc_sd[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]
BYTE preset_vdi_snr_hc_smooth_pc_hd[] =			{	0,	4,	8,	12,	16,	20,	24,	28,	32,	36,	40,	44,	48,	52,	56,	60	}; // 610d[7:0]


TNR_MODE TnrModeValue[16] = {
							{5, 8, 12, 19, 27, 30,	55, 140,    175,    202,    225,    245,    255},
							{9,	17,	25,	35,	42,	43,	55,	131,	162,	185,	214,	238,	255},
							{6,	11,	16,	32,	48,	53,	0,	64,	114,	144,	186,	216,	255},
							{8,	15,	23,	31,	38,	62,	0,	64,	89,	111,	124,	136,	255},
							{8,	15,	23,	31,	38,	135,	0,	64,	89,	111,	124,	136,	255},
							{4,	13,	24,	36,	62,	111,	1,	35,	64,	92,	114,	143,	255},
							{15,	35,	51,	78,	102,	171,	0,	53,	91,	121,	186,	230,	255},
							{4,	13,	24,	36,	62,	255,	1,	35,	64,	92,	114,	143,	251},
							{21,	36,	48,	70,	89,	177,	0,	54,	80,	100,	129,	151,	255},
							{21,	36,	50,	74,	90,	168,	0,	54,	80,	94,	110,	118,	255},
							{21,	36,	50,	74,	90,	255,	0,	54,	80,	94,	110,	118,	190},
							{16,	32,	48,	64,	80,	142,	8,	19,	34,	49,	60,	68,	255},
							{16,	32,	48,	64,	80,	255,	8,	19,	34,	49,	60,	68,	147},
							{18,	35,	52,	68,	85,	255,	7,	16,	30,	41,	52,	62,	199},
							{21,	36,	50,	74,	90,	255,	1,	14,	23,	32,	40,	47,	155},
							{8,	24,	42,	65,	87,	255,	1,	5,	11,	19,	28,	33,	75}};

TNR_MODE TnrSnrModeValue[16] = {{5,8,12,19,27,30,	55,140,175,202,225,245,255}, 
							{4,	7,	10,	13,	16,	17,	89,	139,	163,	189,	208,	225,	255}, 
							{9,17,25,35,42,43,55,131,162,185,214,238,255},
							{9,17,31,40,46,67,55,88,110,157,203,227,255},
							{7,	16,	43,	63,	103,	255,	0,	44,	80,	143,	168,	194,	253},
							{7,20,34,52,97,137,8,44,81,109,143,184,255},
							{7,20,34,52,97,255,8,44,81,109,143,184,253},
							{4,	15,	27,	45,	83,	127,	0,	44,	78,	104,	125,	160,	255},
							{16,	38,	53,	78,	112,	255,	0,	52,	95,	123,	156,	182,	252},
							{9,23,39,57,91,133,8,41,74,101,119,142,255},
							{9,23,39,57,91,255,8,41,74,101,119,142,252},
							{18,38,56,77,102,142,8,32,58,78,98,118,255},
							{16,32,48,64,80,142,8,19,34,49,60,68,255},
							{16,	32,	48,	64,	80,	255,	8,	19,	34,	49,	60,	68,	199},
							{18,35,52,68,85,255,7,16,30,41,52,62,199},
							{21,36,50,74,90,255,5,14,23,32,40,47,155}};

TNR_MODE TnrCModeValue[16] = {{5,8,12,19,27,30,	55,140,175,202,225,245,255}, 
							{8,20,36,48,64,120,0,48,64,86,99,115,255},
							{22,	36,	48,	58,	65,	168,	0,	22,	43,	63,	87,	108,	255},
							{16,32,48,64,80,142,7,19,34,49,60,68,255},
							{23,49,65,77,87,201,0,17,41,63,82,105,255},
							{16,32,48,64,80,255,7,19,34,49,60,68,199},
							{24,40,61,85,105,255,5,12,23,35,46,63,165},
							{53,	85,	112,	124,	136,	226,	0,	19,	36,	55,	76,	104,	255},
							{39,	78,	124,	168,	209,	255,	0,	17,	34,	56,	78,	97,	204},
							{39,	78,	124,	168,	209,	255,	0,	17,	34,	56,	78,	97,	123},
							{42,81,135,176,219,255,0,6,15,33,54,80,191},
							{42,	81,	135,	179,	226,	255,	0,	6,	15,	33,	51,	77,	152},
							{42,	81,	135,	179,	226,	255,	0,	6,	15,	33,	51,	77,	95},
							{89,	128,	174,	211,	235,	255,	0,	8,	30,	55,	76,	89,	136},
							{89,	128,	174,	211,	235,	255,	0,	8,	30,	55,	76,	89,	100},
							{37,84,126,168,221,255,0,4,8,16,24,36,41}};

TNR_MODE TnrZModeValue[16] = {{5,8,12,19,27,30,	55,140,175,202,225,245,255}, 
							{4,	7,	11,	15,	23,	25,	0,	131,	157,	188,	208,	232,	255},
							{7,11,15,24,31,34,	0,	98,	153,	186,	210,	228,	255},
							{11,18,26,34,41,75,	0,	94,	135,	179,	211,	231,	255},
							{8,20,36,48,64,120,	0,	48,	72,	98,	112,	130,	255},
							{9,	20,	37,	55,	78,	121,	0,	25,	47,	74,	100,	123,	255},
							{9,	20,	37,	55,	78,	250,	0,	25,	47,	74,	100,	123,	255},
							{17,37,54,74,99,178,	0,	23,	49,	78,	110,	142,	255},
							{12,24,32,48,64,125,	0,	27,	40,	55,	68,	77,	255},
							{12,24,32,48,64,125,	0,	27,	40,	55,	68,	77,	214},
							{12,24,32,48,64,255,	0,	27,	40,	55,	68,	77,	214},
							{20,39,61,84,112,182,	0,	18,	37,	59,	81,	100,	255},
							{20,	39,	61,	84,	112,	255,	0,	18,	37,	59,	81,	100,	178},
							{23,49,70,91,115,255,	0,	15,	32,	51,	69,	88,	178},
							{24,	48,	73,	104,	133,	205,	0,	12,	24,	38,	59,	79,	255},
							{24,	48,	73,	104,	133,	255,	0,	12,	24,	38,	59,	79,	153}};

TNR_MODE TnrZCModeValue[16] = {{5,8,12,19,27,30,	55,140,175,202,225,245,255},
							{10,	21,	37,	66,	93,	134,	0,	43,	69,	100,	137,	161,	255},
							{10,	21,	37,	66,	93,	255,	0,	43,	69,	100,	137,	161,	253}, 
							{8,	20,	36,	48,	64,	105,	0,	48,	64,	86,	99,	115,	255},
							{12,	24,	32,	48,	64,	125,	0,	27,	40,	55,	68,	77,	255},
							{12,	24,	32,	48,	64,	125,	0,	27,	40,	55,	68,	77,	214},
							{12,	24,	32,	48,	64,	255,	0,	27,	40,	55,	68,	77,	214},
							{12,	24,	32,	48,	64,	255,	0,	27,	40,	55,	68,	77,	174},
							{18,	36,	56,	76,	96,	255,	0,	22,	35,	45,	55,	65,	150},
							{22,	47,	70,	96,	155,	255,	0,	16,	30,	42,	51,	65,	93},
							{22,	47,	70,	96,	155,	255,	0,	16,	30,	42,	51,	65,	72},
							{49,	80,	120,	162,	209,	255,	0,	12,	21,	34,	51,	66,	109},
							{49,	80,	120,	162,	209,	255,	0,	12,	21,	34,	51,	66,	76},
							{48,	82,	123,	165,	211,	255,	0,	10,	17,	26,	38,	49,	84},
							{49,	80,	120,	162,	209,	255,	0,	10,	15,	25,	39,	48,	59},
							{49,	80,	120,	162,	209,	255,	0,	9,	12,	18,	28,	41,	52}};

SNR_MODE Snr1ModeValue[16] = {{0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0},
							{0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0},
							{0,	0,	8,	60,	67,	1,	0,	0,	19,	81,	52,	1},
							{0,	1,	0,	70,	58,	1,	0,	1,	26,	81,	60,	1},
							{0,	1,	0,	97,	39,	1,	0,	0,	0,	128,	63,	1},
							{0,	1,	0,	167,	34,	0,	0,	1,	31,	163,	60,	0},
							{0,	1,	2,	95,	101,	0,	0,	0,	21,	86,	104,	19},
							{0,	0,	19,	62,	104,	12,	0,	0,	0,	128,	128,	0},
							{0,	0,	0,	224,	70,	0,	0,	1,	27,	128,	104,	9},
							{0,	1,	24,	138,	117,	4,	0,	1,	31,	198,	90,	1},
							{0,	0,	0,	168,	125,	1,	0,	1,	32,	202,	134,	1},
							{0,	1,	24,	225,	133,	1,	0,	0,	20,	100,	150,	50},
							{0,	0,	20,	100,	150,	50,	3,	1,	3,	195,	200,	1}};

SNR_MODE Snr2ModeValue[16] = {{0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0},
							{0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0,	0},
							{0,	0,	0,	76,	56,	1,	0,	0,	0,	76,	56,	1},
							{0,	1,	16,	93,	53,	1,	0,	1,	32,	105,	57,	2},
							{0,	1,	0,	132,	55,	1,	0,	0,	17,	117,	86,	1},
							{0,	1,	0,	160,	56,	0,	0,	1,	32,	167,	76,	0},
							{0,	0,	1,	129,	78,	0,	0,	1,	16,	164,	103,	1},
							{0,	1,	16,	144,	103,	1,	3,	1,	32,	160,	115,	1},
							{0,	1,	0,	167,	129,	1,	0,	1,	13,	162,	127,	1},
							{0,	1,	32,	196,	113,	0,	0,	1,	34,	196,	122,	0},
							{0,	0,	20,	100,	150,	50,	0,	0,	20,	100,	150,	50},
							{0,	1,	59,	225,	133,	0,	0,	1,	59,	225,	148,	0},
							{0,	1,	36,	198,	172,	0,	0,	1,	36,	198,	178,	0}};

extern CNoiseReductionDlg *g_pNoiseReduction;
extern CNoiseReductionNewSub2Dlg *g_pNRSub2;
extern CFrmConnect *g_CFrmConnect;
/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub1Dlg dialog


CNoiseReductionNewSub1Dlg::CNoiseReductionNewSub1Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNoiseReductionNewSub1Dlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNoiseReductionNewSub1Dlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	int i, j;
	for (i= 0; i<NR_TAB_NUM; i++)
	{
		for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
		{
			m_pDlgNR[i].InitialValue(i, j);
			m_pDlgNRMpeg[i].InitialValue(i, j);
		}
	}

	for(i=0; i<MAP_SRCINDEX_MAX_NUM; i++)
	{
		NrMode.TnrMode[i]=0;
		NrMode.TnrSnrMode[i]=0;
		NrMode.TnrZMode[i]=0;
		NrMode.TnrCMode[i]=0;
		NrMode.TnrZCMode[i]=0;
		NrMode.Snr1Mode[i]=0;
		NrMode.Snr2Mode[i]=0;
	}

	m_nNRTabSel = m_nMpegNRTabSel = 1;
	m_bNREnable = m_bMpegNREnable = FALSE;
	InitialMapSrcIndex(m_byNRSrcIndex);
	nNRSub1MapSrcSel = MAP_SRC_DTV_SD;
	nNRSub1MapSrcIdxSel = m_byNRSrcIndex[nNRSub1MapSrcSel];
}


void CNoiseReductionNewSub1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNoiseReductionNewSub1Dlg)
	DDX_Control(pDX, IDC_TAB_NR_MPEG, m_ctrlTabNRMpeg);
	DDX_Control(pDX, IDC_TAB_NR, m_ctrlTabNR);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CNoiseReductionNewSub1Dlg, CDialog)
	//{{AFX_MSG_MAP(CNoiseReductionNewSub1Dlg)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR, OnSelchangeTabNr)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_NR_MPEG, OnSelchangeTabNrMpeg)
	/*ON_CBN_SELCHANGE(IDC_COMBO_TNRMODE, OnSelchangeTnrMode)
	ON_CBN_SELCHANGE(IDC_COMBO_TNRSNRMODE, OnSelchangeTnrSnrMode)
	ON_CBN_SELCHANGE(IDC_COMBO_TNRCMODE, OnSelchangeTnrCMode)
	ON_CBN_SELCHANGE(IDC_COMBO_TNRZMODE, OnSelchangeTnrZMode)
	ON_CBN_SELCHANGE(IDC_COMBO_TNRZCMODE, OnSelchangeTnrZCMode)
	ON_CBN_SELCHANGE(IDC_COMBO_SNR1, OnSelchangeSnr1Mode)
	ON_CBN_SELCHANGE(IDC_COMBO_SNR2, OnSelchangeSnr2Mode)*/
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNoiseReductionNewSub1Dlg message handlers

void CNoiseReductionNewSub1Dlg::SetTnrRegValue(int TnrIndex)
{
	if(g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync)
	{
		g_pNoiseReduction->m_dlgNRSub2[TnrIndex].m_nTNRTabSel = NR_TAB_STRONG;
		g_pNoiseReduction->m_dlgNRSub2[TnrIndex].SetValue(ID_ALL,0);
	}
}

void CNoiseReductionNewSub1Dlg::SetSnrRegValue(int SnrIndex)
{
	if(g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync)
	{
		g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_nSNRTabSel = NR_TAB_STRONG;
		g_pNoiseReduction->m_dlgNRSub3[SnrIndex].SetValue(ID_ALL,0);
	}
}

void CNoiseReductionNewSub1Dlg::UpdateTnrValue(int TnrIndex,int ModeIndex)
{
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].m_bTNRMapEnable[g_pNoiseReduction->m_nNRMapIdxSel]=1;
	if(TnrIndex==TNR_TAB_TNR)
		SetTnrVarValue(TnrIndex,TnrModeValue[ModeIndex]);
	else if(TnrIndex==TNR_TAB_TNRSNR)
		SetTnrVarValue(TnrIndex,TnrSnrModeValue[ModeIndex]);
	else if(TnrIndex==TNR_TAB_TNRC)
		SetTnrVarValue(TnrIndex,TnrCModeValue[ModeIndex]);
	else if(TnrIndex==TNR_TAB_TNRZ)
		SetTnrVarValue(TnrIndex,TnrZModeValue[ModeIndex]);
	else if(TnrIndex==TNR_TAB_TNRZC)
		SetTnrVarValue(TnrIndex,TnrZCModeValue[ModeIndex]);
}

void CNoiseReductionNewSub1Dlg::UpdateSnrValue(int SnrIndex,int ModeIndex)
{
	//g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel]=0;
	if(SnrIndex==SNR_TAB_1)
	{
		if(ModeIndex==0)
			g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel]=1;
		else
			g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_bSNR1ByPass[g_pNoiseReduction->m_nNRMapIdxSel]=0;
		SetSnrVarValue(SnrIndex,Snr1ModeValue[ModeIndex]);
	}
	else if(SnrIndex==SNR_TAB_2)
	{
		if(ModeIndex==0)
			g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel]=1;
		else
			g_pNoiseReduction->m_dlgNRSub3[SnrIndex].m_bSNR2ByPass[g_pNoiseReduction->m_nNRMapIdxSel]=0;
		SetSnrVarValue(SnrIndex,Snr2ModeValue[ModeIndex]);
	}
}

void CNoiseReductionNewSub1Dlg::SetTnrVarValue(int TnrIndex,TNR_MODE TnrValue)
{
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR0,TnrValue.tnr_map_thr[0]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR1,TnrValue.tnr_map_thr[1]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR2,TnrValue.tnr_map_thr[2]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR3,TnrValue.tnr_map_thr[3]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR4,TnrValue.tnr_map_thr[4]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_THR5,TnrValue.tnr_map_thr[5]);

	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC0,TnrValue.tnr_map_fac[0]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC1,TnrValue.tnr_map_fac[1]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC2,TnrValue.tnr_map_fac[2]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC3,TnrValue.tnr_map_fac[3]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC4,TnrValue.tnr_map_fac[4]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC5,TnrValue.tnr_map_fac[5]);
	g_pNoiseReduction->m_dlgNRSub2[TnrIndex].UpdateTNRValue(NR_TAB_STRONG,IDC_SPIN_TNR_MAP_FAC6,TnrValue.tnr_map_fac[6]);
}

void CNoiseReductionNewSub1Dlg::SetSnrVarValue(int SnrIndex,SNR_MODE SnrValue)
{
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_SEL,SnrValue.snr_luma_sel);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_CHK_MID,SnrValue.snr_luma_chk_middle_pxl);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_TH1,SnrValue.snr_luma_th[0]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_TH2,SnrValue.snr_luma_th[1]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_GAIN1,SnrValue.snr_luma_gain[0]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_LUMA_GAIN2,SnrValue.snr_luma_gain[1]);

	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_SEL,SnrValue.snr_chroma_sel);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_CHK_MID,SnrValue.snr_chroma_chk_middle_pxl);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_TH1,SnrValue.snr_chroma_th[0]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_TH2,SnrValue.snr_chroma_th[1]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_GAIN1,SnrValue.snr_chroma_gain[0]);
	g_pNoiseReduction->m_dlgNRSub3[SnrIndex].UpdateSNRValue(NR_TAB_STRONG,IDC_SPIN_SNR_CHROMA_GAIN2,SnrValue.snr_chroma_gain[1]);
}

BOOL CNoiseReductionNewSub1Dlg::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	WORD wNotify = (WORD)HIWORD(wParam);
	int nCtrlID = (int)LOWORD(wParam);

	switch (wNotify)
	{
	case BN_CLICKED:
		if (nCtrlID == IDC_CHECK_NR_EN)
		{
			m_bNREnable = ((CButton*)GetDlgItem(IDC_CHECK_NR_EN))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(ID_ENABLE, IDC_CHECK_NR_EN);
		}
		else if (nCtrlID == IDC_CHECK_MPEG_NR_EN)
		{
			m_bMpegNREnable = ((CButton*)GetDlgItem(IDC_CHECK_MPEG_NR_EN))->GetCheck() ? TRUE : FALSE;
			if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(ID_ENABLE, IDC_CHECK_MPEG_NR_EN);
		}
		else if (nCtrlID == IDC_BTN_RESET_NR)
		{
			m_pDlgNR[m_ctrlTabNR.GetCurSel()].InitialValue(m_ctrlTabNR.GetCurSel(), g_pNoiseReduction->m_nNRMapIdxSel);
			m_pDlgNR[m_ctrlTabNR.GetCurSel()].SetDlgItem();
			if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(ID_ALL, 0);
		}
		else if (nCtrlID == IDC_BTN_RESET_NR_MPEG)
		{
			m_pDlgNRMpeg[m_ctrlTabNRMpeg.GetCurSel()].InitialValue(m_ctrlTabNRMpeg.GetCurSel(), g_pNoiseReduction->m_nNRMapIdxSel);
			m_pDlgNRMpeg[m_ctrlTabNRMpeg.GetCurSel()].SetDlgItem();
			if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync) SetValue(ID_ALL, 0);
		}
		break;
	case EN_CHANGE:
		break;
	default:
		break;
	}

	return CDialog::OnCommand(wParam, lParam);
}

BOOL CNoiseReductionNewSub1Dlg::PreTranslateMessage(MSG* pMsg) 
{
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE) return TRUE;
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CNoiseReductionNewSub1Dlg::CreateSubDlg()
{
	CRect rect;
	int i;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_ctrlTabNR.InsertItem(i, g_szStrength[i]);
		m_ctrlTabNRMpeg.InsertItem(i, g_szStrength[i]);
	}

	m_ctrlTabNR.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabNR.AdjustRect(FALSE, &rect);
	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNR[i].Create(IDD_DIALOG_NR_ITEM, this);
		m_pDlgNR[i].MoveWindow(&rect, FALSE);
	}

	m_ctrlTabNRMpeg.GetWindowRect(&rect);
	this->ScreenToClient(&rect);
	m_ctrlTabNRMpeg.AdjustRect(FALSE, &rect);
	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNRMpeg[i].Create(IDD_DIALOG_NR_ITEM_MPEG, this);
		m_pDlgNRMpeg[i].MoveWindow(&rect, FALSE);
	}
}


void CNoiseReductionNewSub1Dlg::SetNRModeComboxValue()
{
	((CComboBox*)GetDlgItem(IDC_COMBO_TNRMODE))->SetCurSel(NrMode.TnrMode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_TNRSNRMODE))->SetCurSel(NrMode.TnrSnrMode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_TNRCMODE))->SetCurSel(NrMode.TnrCMode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_TNRZMODE))->SetCurSel(NrMode.TnrZMode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_TNRZCMODE))->SetCurSel(NrMode.TnrZCMode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_SNR1))->SetCurSel(NrMode.Snr1Mode[g_pNoiseReduction->m_nNRMapIdxSel]);
	((CComboBox*)GetDlgItem(IDC_COMBO_SNR2))->SetCurSel(NrMode.Snr2Mode[g_pNoiseReduction->m_nNRMapIdxSel]);
}

void CNoiseReductionNewSub1Dlg::OnInitNRModeCombox()
{
	//SetNRModeComboxValue();
	/*if(g_tooltype==TYPE_NORMAL)
	{
		GetDlgItem(IDC_STATIC_SNR1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_SNR2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_SNR1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_SNR2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_SNR1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_SNR2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_SNR1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_SNR2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT1)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_TNRMODE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT2)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_TNRSNRMODE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT3)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_TNRCMODE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT4)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_TNRZMODE)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_STATIC_TEXT5)->ShowWindow(SW_HIDE);
		GetDlgItem(IDC_COMBO_TNRZCMODE)->ShowWindow(SW_HIDE);
	}*/
}

BOOL CNoiseReductionNewSub1Dlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	CreateSubDlg();
	TabNrCtrl(m_nNRTabSel, FALSE);
	TabNrMpegCtrl(m_nMpegNRTabSel, FALSE);
	((CButton*)GetDlgItem(IDC_CHECK_NR_EN))->SetCheck(m_bNREnable);
	((CButton*)GetDlgItem(IDC_CHECK_MPEG_NR_EN))->SetCheck(m_bMpegNREnable);

	OnInitNRModeCombox();
	SetUltraLowEnable();
	ShowOldUI();

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTabNr(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TabNrCtrl(m_ctrlTabNR.GetCurSel());
	*pResult = 0;
}

void CNoiseReductionNewSub1Dlg::TabNrCtrl(int nIndex, BOOL bSetValue/*=TRUE*/)
{
	int i;

	m_ctrlTabNR.SetCurSel(nIndex);
	m_nNRTabSel = nIndex;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNR[i].EnableWindow((i == nIndex) ? TRUE : FALSE);
		m_pDlgNR[i].ShowWindow((i == nIndex) ? SW_SHOW : SW_HIDE);
	}
	m_pDlgNR[nIndex].SetDlgItem();
	
	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync && bSetValue) SetValue(ID_ALL, 0);
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTabNrMpeg(NMHDR* pNMHDR, LRESULT* pResult) 
{
	TabNrMpegCtrl(m_ctrlTabNRMpeg.GetCurSel());
	*pResult = 0;
}

void CNoiseReductionNewSub1Dlg::TabNrMpegCtrl(int nIndex, BOOL bSetValue/*=TRUE*/)
{
	int i;

	m_ctrlTabNRMpeg.SetCurSel(nIndex);
	m_nMpegNRTabSel = nIndex;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNRMpeg[i].EnableWindow((i == nIndex) ? TRUE : FALSE);
		m_pDlgNRMpeg[i].ShowWindow((i == nIndex) ? SW_SHOW : SW_HIDE);
	}
	m_pDlgNRMpeg[nIndex].SetDlgItem();
	
	if (g_CFrmConnect->m_bTvConnect && g_pNoiseReduction->m_bNRSync && bSetValue) SetValue(ID_ALL, 0);
}
void CNoiseReductionNewSub1Dlg::SetValue(int nID, int nItem)
{
	//decide resolution
	int nResSel = m_ctrlTabNR.GetCurSel()+1;
	int nMpegSel = m_ctrlTabNRMpeg.GetCurSel()+1;

	m_nrReg.nrMode = m_bNREnable?nResSel:0;
	m_nrReg.nrMpegMode = m_bMpegNREnable?nMpegSel:0;

	{
		NRSET *nrSet = &m_pDlgNR[m_ctrlTabNR.GetCurSel()].m_NRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		m_nrReg.nrParam.luma_tnr_coring = nrSet->nTNR_L_C = 0;
		m_nrReg.nrParam.luma_tnr_strength = nrSet->nTNR_L_S;
		m_nrReg.nrParam.chroma_tnr_coring = nrSet->nTNR_C_C = 0;
		m_nrReg.nrParam.chroma_tnr_strength = nrSet->nTNR_C_S;
		m_nrReg.nrParam.luma_snr_coring = nrSet->nSNR_L_C_H = 0;
		m_nrReg.nrParam.luma_snr_strength = nrSet->nSNR_L_S_H;
		m_nrReg.nrParam.chroma_snr_coring = nrSet->nSNR_C_C = 0;
		m_nrReg.nrParam.chroma_snr_strength = nrSet->nSNR_C_S;
	}

	{
		MPEGNRSET *nrSet = &m_pDlgNRMpeg[m_ctrlTabNRMpeg.GetCurSel()].m_MpegNRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		m_nrReg.nrParam.block_nr_coring = nrSet->nB_NR_C;
		m_nrReg.nrParam.block_nr_strength = nrSet->nB_NR_S;
		m_nrReg.nrParam.mosquito_nr_coring = nrSet->nM_NR_C;
		m_nrReg.nrParam.mosquito_nr_strength = nrSet->nM_NR_S;
	}

	BOOL bRet = g_CFrmConnect->m_pfWriteTuningModule(E_NR, BSL_CMD_WRITE_TUNING_MODULE, &m_nrReg, sizeof(NRREG));
	if (!bRet)
	{
		AfxMessageBox("Write NR Parameter Failed!");
		return;
	}
	else 
	{
		//AfxMessageBox("Write NR Parameter Successed");
	}
}
void CNoiseReductionNewSub1Dlg::GetValue()
{
	int nRet = g_CFrmConnect->m_pfReadTuningModule(E_NR, BSL_CMD_READ_TUNING_MODULE, &m_nrReg, sizeof(NRREG));
	if (nRet != sizeof(NRREG))
	{
		AfxMessageBox("Read NR parameter Failed!");
		return;
	}
	else
	{
		//AfxMessageBox("Read NR parameter Successed!");
	}

	m_bNREnable = m_nrReg.nrMode;
	m_bMpegNREnable = m_nrReg.nrMpegMode;
	((CButton*)GetDlgItem(IDC_CHECK_NR_EN))->SetCheck(m_bNREnable);
	((CButton*)GetDlgItem(IDC_CHECK_MPEG_NR_EN))->SetCheck(m_bMpegNREnable);
	{
		m_ctrlTabNR.SetCurSel(NR_TAB_CURGET); // Set to current page
		TabNrCtrl(NR_TAB_CURGET, FALSE);
		NRSET *nrSet = &m_pDlgNR[m_ctrlTabNR.GetCurSel()].m_NRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		nrSet->nTNR_L_C = m_nrReg.nrParam.luma_tnr_coring;
		nrSet->nTNR_L_S = m_nrReg.nrParam.luma_tnr_strength;
		nrSet->nTNR_C_C = m_nrReg.nrParam.chroma_tnr_coring;
		nrSet->nTNR_C_S = m_nrReg.nrParam.chroma_tnr_strength;
		nrSet->nSNR_L_C_H = m_nrReg.nrParam.luma_snr_coring;
		nrSet->nSNR_L_S_H = m_nrReg.nrParam.luma_snr_strength;
		nrSet->nSNR_C_C = m_nrReg.nrParam.chroma_snr_coring;
		nrSet->nSNR_C_S = m_nrReg.nrParam.chroma_snr_strength;
	}

	m_ctrlTabNRMpeg.SetCurSel(NR_TAB_CURGET); // Set to current page
	TabNrMpegCtrl(NR_TAB_CURGET, FALSE);
	{
		MPEGNRSET *nrSet = &m_pDlgNRMpeg[m_ctrlTabNRMpeg.GetCurSel()].m_MpegNRSet[g_pNoiseReduction->m_nNRMapIdxSel];
		nrSet->nB_NR_C = m_nrReg.nrParam.block_nr_coring;
		nrSet->nB_NR_S = m_nrReg.nrParam.block_nr_strength;
		nrSet->nM_NR_C = m_nrReg.nrParam.mosquito_nr_coring;
		nrSet->nM_NR_S = m_nrReg.nrParam.mosquito_nr_strength;
	}
}
void CNoiseReductionNewSub1Dlg::GetNRStatus()
{
	/*
	unsigned long ulTemp;
	double dTemp;
	char szText[32];

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x58406394)&0xff;
	sprintf_s(szText, "%d", ulTemp);
	SetDlgItemText(IDC_EDIT_TNR_L_C, szText);

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x58406390)&0xff;
	dTemp = (double)(63-ulTemp)/64;
	sprintf_s(szText, "%.3lf", dTemp);
	SetDlgItemText(IDC_EDIT_TNR_L_S, szText);

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x58406038);
	sprintf_s(szText, "%d", ulTemp&0xff);
	SetDlgItemText(IDC_EDIT_TNR_C_C, szText);

	ulTemp = (ulTemp >> 8)&0xff;
	dTemp = (double)(63-ulTemp)/64;
	sprintf_s(szText, "%.3lf", dTemp);
	SetDlgItemText(IDC_EDIT_TNR_C_S, szText);

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x584063a0);
	dTemp = ulTemp&0xff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x58406105)&0xff;
	sprintf_s(szText, "%.1lf ~ %d", (dTemp - (double)(63-ulTemp))/4, (int)dTemp);
	SetDlgItemText(IDC_EDIT_SNR_L_C_H, szText);

	dTemp = (double)(63-ulTemp)/64;
	sprintf_s(szText, "%.3lf", dTemp);
	SetDlgItemText(IDC_EDIT_SNR_L_S_H, szText);

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x584063a8);
	dTemp = ulTemp&0xff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x58406119)&0xff;
	sprintf_s(szText, "%.1lf ~ %d", (dTemp - (double)(63-ulTemp))/4, (int)dTemp);
	SetDlgItemText(IDC_EDIT_SNR_L_C_V, szText);

	dTemp = (double)(63-ulTemp)/64;
	sprintf_s(szText, "%.3lf", dTemp);
	SetDlgItemText(IDC_EDIT_SNR_L_S_V, szText);

	ulTemp = g_CFrmConnect->ReadRegByAddr(0x584063a1);
	dTemp = ulTemp&0xff;
	ulTemp = g_CFrmConnect->ReadRegByAddr(0x5840610d)&0xff;
	sprintf_s(szText, "%.1lf ~ %d", (dTemp - (double)(63-ulTemp))/4, (int)dTemp);
	SetDlgItemText(IDC_EDIT_SNR_C_C, szText);

	dTemp = (double)(63-ulTemp)/64;
	sprintf_s(szText, "%.3lf", dTemp);
	SetDlgItemText(IDC_EDIT_SNR_C_S, szText);
	*/
}

void CNoiseReductionNewSub1Dlg::SetApplyTo(int srcIdx, int typeIdx)
{
	NRSET *NRSet, *NRSetSrc;
	MPEGNRSET *MpegSet, *MpegSetSrc;
	int i, j, index = typeIdx, NRMapIdxSel = g_pNoiseReduction->m_nNRMapIdxSel;

	for (i=0; i<NR_TAB_NUM-1; i++)
	{
		if (typeIdx == ID_ALL)
		{
			index = i;
			NRSetSrc = &m_pDlgNR[index].m_NRSet[NRMapIdxSel];
			MpegSetSrc = &m_pDlgNRMpeg[index].m_MpegNRSet[NRMapIdxSel];
		}
		else
		{
			NRSetSrc = &m_pDlgNR[m_nNRTabSel].m_NRSet[NRMapIdxSel];
			MpegSetSrc = &m_pDlgNRMpeg[m_nMpegNRTabSel].m_MpegNRSet[NRMapIdxSel];
		}
		if (srcIdx == ID_ALL)
		{
			for (j=0; j<MAP_SRCINDEX_MAX_NUM; j++)
			{
				NRSet = &m_pDlgNR[index].m_NRSet[j];
				memcpy(NRSet, NRSetSrc, sizeof(NRSET));
				MpegSet = &m_pDlgNRMpeg[index].m_MpegNRSet[j];
				memcpy(MpegSet, MpegSetSrc, sizeof(MPEGNRSET));
			}
		}
		else
		{
			NRSet = &m_pDlgNR[index].m_NRSet[srcIdx];
			memcpy(NRSet, NRSetSrc, sizeof(NRSET));
			MpegSet = &m_pDlgNRMpeg[index].m_MpegNRSet[srcIdx];
			memcpy(MpegSet, MpegSetSrc, sizeof(MPEGNRSET));
		}
		if (typeIdx != ID_ALL) break;
	}
}

void CNoiseReductionNewSub1Dlg::SetUltraLowEnable()
{
	BOOL bEnable = FALSE;
	int i;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNR[i].SetUltraLowItemEnable(bEnable);
	}
}

void CNoiseReductionNewSub1Dlg::ShowOldUI()
{
	BOOL bEnable = FALSE;
	int i;

	for (i=0; i<NR_TAB_NUM; i++)
	{
		m_pDlgNR[i].ShowOldUI(bEnable);
		m_pDlgNR[i].SetDlgItemText(IDC_STATIC_SNR_L_S_H, bEnable?"Luma SNR1 strength":"Luma SNR strength");
	}
}


void CNoiseReductionNewSub1Dlg::OnSelchangeTnrMode() 
{
	// TODO: Add your control notification handler code here
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_TNRMODE))->GetCurSel();
	
	g_pNoiseReduction->m_nNRTabSel = 1;
	NrMode.TnrMode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateTnrValue(TNR_TAB_TNR,ModeIndex);
	SetTnrRegValue(TNR_TAB_TNR);	
	g_pNoiseReduction->m_nNRTabSel = 0;
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTnrSnrMode() 
{
	// TODO: Add your control notification handler code here
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_TNRSNRMODE))->GetCurSel();
	
	g_pNoiseReduction->m_nNRTabSel = 2;
	NrMode.TnrSnrMode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateTnrValue(TNR_TAB_TNRSNR,ModeIndex);
	SetTnrRegValue(TNR_TAB_TNRSNR);	
	g_pNoiseReduction->m_nNRTabSel = 0;	
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTnrCMode() 
{
	// TODO: Add your control notification handler code here
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_TNRCMODE))->GetCurSel();

	g_pNoiseReduction->m_nNRTabSel = 3;
	NrMode.TnrCMode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateTnrValue(TNR_TAB_TNRC,ModeIndex);
	SetTnrRegValue(TNR_TAB_TNRC);	
	g_pNoiseReduction->m_nNRTabSel = 0;	
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTnrZMode() 
{
	// TODO: Add your control notification handler code here
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_TNRZMODE))->GetCurSel();
	
	g_pNoiseReduction->m_nNRTabSel = 4;
	NrMode.TnrZMode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateTnrValue(TNR_TAB_TNRZ,ModeIndex);
	SetTnrRegValue(TNR_TAB_TNRZ);	
	g_pNoiseReduction->m_nNRTabSel = 0;	
	
}

void CNoiseReductionNewSub1Dlg::OnSelchangeTnrZCMode() 
{
	// TODO: Add your control notification handler code here
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_TNRZCMODE))->GetCurSel();
	
	g_pNoiseReduction->m_nNRTabSel = 5;
	NrMode.TnrZCMode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateTnrValue(TNR_TAB_TNRZC,ModeIndex);
	SetTnrRegValue(TNR_TAB_TNRZC);	
	g_pNoiseReduction->m_nNRTabSel = 0;
}

void CNoiseReductionNewSub1Dlg::OnSelchangeSnr1Mode() 
{
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_SNR1))->GetCurSel();

	g_pNoiseReduction->m_nNRTabSel = 6;
	NrMode.Snr1Mode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateSnrValue(SNR_TAB_1,ModeIndex);
	SetSnrRegValue(SNR_TAB_1);
	g_pNoiseReduction->m_nNRTabSel = 0;
}

void CNoiseReductionNewSub1Dlg::OnSelchangeSnr2Mode() 
{
	int ModeIndex = ((CComboBox*)GetDlgItem(IDC_COMBO_SNR2))->GetCurSel();
	g_pNoiseReduction->m_nNRTabSel = 7;
	NrMode.Snr2Mode[g_pNoiseReduction->m_nNRMapIdxSel]=ModeIndex;
	UpdateSnrValue(SNR_TAB_2,ModeIndex);
	SetSnrRegValue(SNR_TAB_2);
	g_pNoiseReduction->m_nNRTabSel = 0;	
}
