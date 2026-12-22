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
typedef struct _subversion
{
	UINT32 version;
	UINT32 enable;
} subversion, * lpsubversion;
typedef struct _CPR_PARAM
{
	INT32 gen_mode_10bit;
	INT32 pixel_format;
	INT32 is_lossless;
	INT32 align_en;
	INT32 csc_en;
	INT32 icsc_en;
	INT32 csc_format;
	INT32 trans_en;
	INT32 mirror_en;
	INT32 flip_en;
	INT32 core_num;
	INT32 hop_interval;
	INT32 anchor_en;
	INT32 k_ini;
	INT32 bp_penalty;
	INT32 lf_pred_mode;
	INT32 lf_pmap_shift;
	INT32 lf_lastline_en;
	INT32 lf_dict_en;
	INT32 lf_pkt_budget_bits;
	INT32 lf_init_budget_bits;
	INT32 lf_var_thr0;
	INT32 lf_var_thr1;
	INT32 lf_credit[8];
	INT32 lf_curve_qbpp[8];
	INT32 lf_curve_trunc_var[3][8];
	INT32 hf_pred_mode;
	INT32 hf_pmap_shift;
	INT32 hf_lastline_en;
	INT32 hf_dict_en;
	INT32 hf_pkt_budget_bits;
	INT32 hf_init_budget_bits;
	INT32 hf_var_thr0;
	INT32 hf_var_thr1;
	INT32 hf_credit[8];
	INT32 hf_curve_qbpp[8];
	INT32 hf_curve_trunc_var[3][8];
	INT32 csc_coef[3][4];
	INT32 icsc_coef[3][4];
}CPR_PARAM, * LPCPR_PARAM;

typedef struct _CPR_COMMON
{
	UINT32 nMajorVersion;
	UINT32 version;
	CPR_PARAM m_cprParam[3];
}CPR_COMMON, * LPCPR_COMMON;


////////colorlut Function/////////
typedef struct _LUT_OFFSET
{
	INT16 Hoffset;
	INT16 Soffset;
	INT16 Yoffset;
} LUT_OFFSET;
typedef struct _COLOR_LUT
{
	LUT_OFFSET m_LutOffset[16][11][32];
}COLOR_LUT;
typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	BYTE input_mapping[MAP_SRC_NUM];
	COLOR_LUT lut[MAP_SRCINDEX_MAX_NUM];
}colorlut_common;

typedef struct _COLOR_REG
{
	UINT8 mode;
	UINT32 satIndex;
	LUT_OFFSET m_LutOffset[16][32];
}COLOR_REG;
////////colorlut Function/////////

////////UV Function/////////
typedef struct
{
	INT m_UVOffsetEn;                                                //uv_offset_en
	INT m_UVOffsetMethodSel;                                   //uv_offset_method_sel
	INT uv_off_lumi_low; // mehtod 2, x1                      lumi_low
	INT uv_off_lumi_high;// mehtod 2, x2                      lumi_high
	INT uv_off_cb[2];//mehtod 1 y & method 2 y          0:cb_method_1    1:cb_method_2    
	INT uv_slope_maxrgb_cb;
	INT uv_off_cr[2]; //mehtod 1 y & method 2 y		    0:cr_method_1    1:cr_method_2 
	INT uv_slope_maxrgb_cr;
	INT uv_off_sat_low_low2; // mehtod 3, x0				sat_low_low2          
	INT uv_off_sat_low_low; // mehtod 3, x1					sat_low_low
	INT uv_off_sat_low; // mehtod 3, x2							sat_low					
	INT uv_off_sat_high; // mehtod 3, x3						sat_high	
	INT uv_sat_offset_cb;// mehtod 3, y0                      sat_offset_cb 
	INT uv_offset_cb; // mehtod 3, y1                            offset_cb
	INT uv_slope_sat_cb2;
	INT uv_slope_sat_cb; // mehtod 3, x2, x3
	INT uv_sat_offset_cr; // mehtod 3, y3                      sat_offset_cr                      
	INT uv_offset_cr; // mehtod 3, y2                             offset_cr	
	INT uv_slope_sat_cr2;
	INT uv_slope_sat_cr; // mehtod 3, x2, x3	
} uv_offset_param;

typedef struct
{
	INT uv_coring_en;
	INT uv_coring_opt;
	INT luma_th_lo[2];
	INT luma_th_hi[2];
	INT luma_blend_slope[2];
	INT uv_coring_sat[3][7];
} uv_coring_param;
typedef struct
{
	INT uv_coring_en;
	INT uv_coring_opt;
	INT luma_th_lo[2];
	INT luma_th_hi[2];
	INT luma_blend_slope[2];
	INT uv_coring_sat[3];//reg
} uv_coring_reg;
typedef struct
{
	uv_coring_param uvcoring;
	uv_offset_param uvoffset;
} uv_table;
typedef struct
{
	uv_coring_reg uvcoring_reg;
	uv_offset_param uvoffset_reg;
} uv_reg;
typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	BYTE input_mapping[MAP_SRC_NUM];
	uv_table uvtable[MAP_SRCINDEX_MAX_NUM_NINE];
} uv_common;
////////UV Function/////////


//////////Color Matrix/////////
typedef struct _cm_table
{
	short a11;
	short a12;
	short a13;
	short a21;
	short a22;
	short a23;
	short a31;
	short a32;
	short a33;
	short c1;
	short c2;
	short c3;
} cm_table, * lpcmtable;

typedef struct _cm_common
{
	UINT32 nMajorVersion;
	UINT32 version;
	cm_table rgb_to_ycbcr[2][2];
	cm_table ycbcr_to_rgb[2][5];
	//cm_table cm [2][2][2];
} cm_common, * LPcm_common;

typedef struct _cm_reg
{
	INT cm_type;
	cm_table cmt;
} cm_reg;

typedef struct _Converter_Matrix
{
	INT m_nRGB_YUV[2][3][3];
} Converter_Matrix, * LPConverter_Matrix;
////////////Color Matrix/////////////

///////////Nr//////////
typedef struct
{
	UINT16 tnr_cfg[3][17];
	UINT16 tnr_map_en;
} tnr_mode;

typedef struct
{
	UINT16 snr_bypass;
	UINT16 luma_cfg[3][6];
	UINT16 chroma_cfg[3][6];
} snr_mode;

typedef struct
{
	UINT16 all[3];
	UINT16 weak[3][6];
	UINT16 complexity_level[4];
	UINT16 adaptive_static_th[8];
	UINT16 variance_upper_bound[6];
	UINT16 variance_th[16];
} sigma_nr;

typedef struct  {
	int enable;
	int mean_hist_gain;
	int raw_hist_gain;
	int noise_hist_gain[6];
	int ctrl_mode;
	int cur_hist_thd0;
	int cur_hist_thd1;
	int cur_hist_thd2;
	int cur_hist_thd3;
	int cur_hist_thd4;
	int cur_hist_thd5;
	int ref_hist_thd0;
	int ref_hist_thd1;
	int ref_hist_thd2;
	int ref_hist_thd3;
	int ref_hist_thd4;
	int ref_hist_thd5;
} noise_meter;

typedef struct  {
	int pxl_num_prop;
	int cur_hist_thd0;
	int cur_hist_thd1;
	int cur_hist_thd2;
	int cur_hist_thd3;
	int cur_hist_thd4;
	int cur_hist_thd5;
	int ref_hist_thd0;
	int ref_hist_thd1;
	int ref_hist_thd2;
	int ref_hist_thd3;
	int ref_hist_thd4;
	int ref_hist_thd5;
	int less_const1_core;
	int glb_ml_level;
	int noise_level;
	int less_const1_level;
	int conf;
}noise_meter_virtual;
typedef struct
{
	UINT16 nr_mode[3][8];
	tnr_mode Tnr_mode[5];
	snr_mode Snr_mode[2];
	sigma_nr Sigma_nr;
} nr_table;

typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	UINT8 input_mapping[MAP_SRC_NUM][9];
	nr_table nr_table[6];
} nr_common;
////////////////////////////


///////////SigmaNr//////////
typedef struct _Config_Data
{
	BYTE m_nOperate;
	BYTE m_nSigamaNRMode;
	BYTE m_nSigamaNRMiscCtl;
}Config_Data;

typedef struct _Region_Data
{
	BYTE bTemporal;
	BYTE bVarScale;
	BYTE bGain;
	BYTE bVMotScale;
	BYTE bVRefScale;
	BYTE bPostGain;
}Region_Data;

typedef struct _Complexity_level_Data
{
	BYTE bLowTH;
	BYTE bMiddleTH;
	BYTE bHighTH;
}Complexity_level_Data;

typedef struct _Post_TNR_Gain_Data
{
	BYTE bWeak;
	BYTE bNormal;
	BYTE bStrong;
	BYTE bComplexScale;
}Post_TNR_Gain_Data;

typedef struct _Variance_Upper_Bound_Data
{
	UINT bWeak[2];
	UINT bNormal[2];
	UINT bStrong[2];
}Variance_Upper_Bound_Data;

typedef struct _Adaptive_Static_TH_Data
{
	BYTE bWeak;
	BYTE bNormal;
	BYTE bStrong;
	BYTE bLowNoiseTH;
	BYTE bStaticTH;
	BYTE bDetailTH;
	BYTE bVarScale;
	BYTE bDetailScale;
}Adaptive_Static_TH_Data;

typedef struct _Variance_TH_Data
{
	BYTE m_nSigamaNRBase;
	BYTE m_nSigamaNRBound;
	BYTE m_nVariance_TH[7];
	BYTE m_nMotion_TH[7];
}Variance_TH_Data;

typedef struct
{
	Config_Data m_nConfigData;
	Region_Data m_nRegionData[STRENGTH_MAX];
	Complexity_level_Data m_nComplexityLevel;
	Adaptive_Static_TH_Data m_nAdaptiveStaticTH;
	Variance_Upper_Bound_Data m_nVarianceUpperBound;
	Variance_TH_Data m_nVarianceTH;
} SigamaNr_Data;

typedef struct
{
	SigamaNr_Data SigamaNrData[6];
} SigamaNr_Common;
///////////SigmaNr//////////


///////////LocalDimming//////////
typedef struct _LOCALDIMMING_PARAM
{
	INT32 bl_zone_hor_num;
	INT32 bl_zone_ver_num;
	INT32 large_psf_hor_num;
	INT32 large_psf_ver_num;
	INT32 local_hist_hor_num;
	INT32 local_hist_ver_num;

	INT32 hist_zone_width;
	INT32 hist_zone_height;
	INT32 offset_x;//
	INT32 offset_y;//
	INT32 img_width;
	INT32 img_height;

	INT32 hist_bin;
	INT32 cdf_threshold0;
	INT32 cdf_threshold1;
	INT32 cdf_threshold2;
	INT32 cdf_threshold3;
	INT32 integration_factor;
	INT32 hist_filter_en;
	INT32 hist_filter_number;
	INT32 threshold_clip_rate;

	INT32 light_level_bit;
	INT32 bl_dwnsc_mode;
	INT32 slope_limit_en;
	INT32 lvl_adj_en;
	INT32 day_night_threshold;
	INT32 slope_speed;
	INT32 slope_strength;
	INT32 conv_stage2_number;
	INT32 level_adj_stage1_number;
	INT32 lvl_adj_min_light;
	INT32 lvl_adj_max_light_en;
	INT32 lvl_adj_max_light;
	INT32 gain_correct_en;
	INT32 gain_correct;
	INT32 gain_adj;
	INT32 dithering_en;
	INT32 CPR_en;
	INT32 lpsf_compression_en;
	INT32 spsf_compression_en;
	INT32 DDR_bypass_mode;
	INT32 g2l_en;
	INT32 pxl_ver_step;
	INT32 pxl_hor_step;
	INT32 pixel_comp_en;
	INT32 large_convolution_option;
	INT32 cdf_threshold_max;
	INT32 scene_change_flag;
	INT32 convert_en;
	INT32 cpr_frame_buffer_format;
	INT32 Csc_coef[3][3];
	INT32 Csc_coef_const[3];
	INT32 lvl_adj_lpf_mode;
	INT32 lvl_adj_stg2_sel;
	INT32 stage3_en;
	INT32 ddr_delay_frame_select;
	INT32 bl_default_val;//
} LOCALDIMMING_PARAM, * LPLOCALDIMMING_PARAM;
typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	LOCALDIMMING_PARAM lDParam;
}LOCALDIMMING_Common;
///////////LocalDimming//////////
///////////Dynamic Contrast//////////
typedef struct
{
	short dcc_en;
	short var_cond_en;
	short ratio_0;
	short ratio_1;
	short ratio_2;
	short ratio_3;
	short ratio_4;
	short ratio_5;
	short factor_0;
	short factor_1;
	short factor_2;
	short factor_3;
	short factor_4;
	short alpha;
	short contrast_lv;
	short chroma_lv;
	short static_alpha_0;
	short static_alpha_1;
	short static_alpha_2;
	short static_alpha_3;
	UINT32 flesh_tone;
} general_cfg;

typedef struct
{
	short contrast_lv;
	short chroma_lv;
	short static_alpha_0;
	short static_alpha_1;
	short static_alpha_2;
	short static_alpha_3;
	UINT32 flesh_tone;
} drop_cfg;

typedef struct
{
	general_cfg dcc_general_cfg;
	UINT8 dcc_slope[36][2][16];
} dcc_cfg;

typedef struct _dcc_common
{
	UINT32 nMajorVersion;
	UINT32 version;
	BYTE SrcIndex[MAP_SRC_NUM];
	dcc_cfg dcc_config[6];
} dcc_common;

///////////Dynamic Contrast//////////

///////////Deinterlace//////////
typedef struct _DI_FILTER
{
	BOOL bMadHLPEn;
	INT nSlr_mix_ach;
	INT nSlr_mix_bch;
} DI_FILTER, * LPDI_FILTER;

typedef struct _deinterlace_common
{
	UINT32 nMajorVersion;
	UINT32 version;
	BYTE SrcIndex[MAP_SRC_NUM];
	DI_FILTER deinterlace_cfg[6][3];
} deinterlace_common;

///////////Deinterlace//////////


///////////Sat Gain//////////
typedef struct _SatgainData
{
	UINT32 bDpySatEn;
	UINT32 bDpySatOpt;
	UINT32 nDpySatAll;
	UINT32 nDpyHue;
	UINT32 sat_gain_0;
	UINT32 sat_gain_1;
	UINT32 sat_gain_2;
	UINT32 sat_gain_3;
	UINT32 sat_gain_4;
	UINT32 sat_gain_5;
	UINT32 sat_gain_6;
	UINT32 sat_gain_7;
	UINT32 sat_gain_8;
	UINT32 sat_gain_9;
	UINT32 sat_gain_10;
	UINT32 sat_gain_11;
	UINT32 sat_gain_12;
	UINT32 sat_gain_13;
	UINT32 sat_gain_14;
	UINT32 sat_gain_15;
	UINT32 sat_gain_16;
}SatgainData;

typedef struct Satgain_Common
{
	CString nMajorVersion;
	UINT32 version;
	BYTE input_mapping[MAP_SRC_NUM];
	SatgainData satGainData[MAP_SRCINDEX_MAX_NUM_EIGHT];
}Satgain_Common;
///////////Sat Gain//////////



///////////HDR////////////

 //Regamma
typedef struct _HDR_REGAMMA_PARAM
{
	UINT16 Step1;
	UINT16 Step2;
	UINT16 Step3;
	UINT16 Step4;
	UINT16 Hdr_Reg_Type;
	UINT16 Lut_Step1;
	UINT16 Lut_Step2;
	UINT16 Lut_Step3;
	UINT16 Lut_Step4;
	UINT16 reserved;
}HDR_REGAMMA_PARAM;

typedef struct _HDR_REGAMMA_REG
{
	HDR_REGAMMA_PARAM RgParam;
	UINT16 RegammaLut[HDR_REGAMMA_LEVEL];
	UINT16 reserved;
}HDR_REGAMMA_REG;

typedef struct _HDR_REGAMMA_DATA
{
	HDR_REGAMMA_PARAM HdrRgParam[HDR_SCENE];
	UINT16 HdrRegammaLut[HDR_SCENE][HDR_REGAMMA_LEVEL];
}HDR_REGAMMA_DATA;

//Degamma
typedef struct _HDR_DEGAMMA_DATA
{
	BOOL m_bDegamma_Bypass;
	INT HdrDegammaLut[HDR_SCENE][HDR_DEGAMMA_LEVEL];
}HDR_DEGAMMA_DATA;

//ToneMapping
typedef struct _HDR_TM_PARAM
{
	UINT16 NormGain;
	UINT16 BetaGain1;
	UINT16 UseSel;
	UINT16 Step1;
	UINT16 Step2;
	UINT16 Step3;
	UINT16 Step4;
	BOOL TMBypass;
	BOOL TMForceInRange;
	BOOL TMForceRwCur;
	INT TMG1;
	INT TMG2;
	INT TMG3;
	INT TMG4;
}HDR_TM_PARAM;

typedef struct
{
	HDR_TM_PARAM HdrTMParam;
}HDR_TM_REG;

typedef struct _HDR_TM_DATA
{
	HDR_TM_PARAM HdrTMParam[HDR_SCENE];
	INT HdrTMLut[HDR_SCENE][HDR_TMLUT_LEVEL];
}HDR_TM_DATA;

typedef struct _HDR_TM_LUT_DATA_T
{
	INT16 HdrTMLut[HDR_TMLUT_LEVEL];
	INT16 HdrTMReserved;
}HDR_TM_LUT_DATA_T;
//Config
typedef struct _HDR_CONFIG_PARAM
{
	UINT16 Csc1[3][3];
	UINT16 Csc1_ucb2;
	UINT16 Csc1_vcr2;
	UINT16 Csc1_yls[2];
	UINT16 Csc1_uls[2];
	UINT16 Csc1_vls[2];
	UINT16 Csc2[3][3];
	UINT16 Csc2_2[3][3];
	UINT16 Csc2_Offset[3];
	UINT16 Csc2_gain[3];
	UINT16 Csc3[3][3];
	BOOL Csc1_bypass;
	BOOL Csc2_bypass;
	BOOL Maxc11_gain_bypass;
	BOOL Csc3_bypass;
	BOOL Hdr_force_in_range_csc1;
	BOOL Hdr_force_in_range_csc3;
	BOOL Gamut_map_en;
	BOOL Csc1_c1_en;
	BOOL Hdr_avg_en;

	//Blending
	UINT8 Hdr_alpha_gain;
	UINT16 Hdr_sat_thr;
	UINT16 Hdr_surface_luminance;
}HDR_CONFIG_PARAM;

typedef struct
{
	UINT16 Csc1[3][3];
	UINT16 Csc1_ucb2;
	UINT16 Csc1_vcr2;
	UINT16 Csc1_yls;
	UINT16 Csc1_uls;
	UINT16 Csc1_vls;
	UINT16 Csc2[3][3];
	UINT16 Csc2_2[3][3];
	UINT16 Csc2_Offset[3];
	UINT16 Csc2_gain;
	INT16 Csc3[3][3];
	BOOL Csc1_bypass;
	BOOL Csc2_bypass;
	BOOL Maxc11_gain_bypass;
	BOOL Csc3_bypass;
	BOOL Hdr_force_in_range_csc1;
	BOOL Hdr_force_in_range_csc3;
	BOOL Gamut_map_en;
	BOOL Csc1_c1_en;
	BOOL Hdr_avg_en;

	//Blending
	UINT8 Hdr_alpha_gain;
	UINT16 Hdr_sat_thr;
}HDR_CONFIG_REG;

//HDR
typedef struct _HDR_PARAM
{
	HDR_TM_DATA m_hdr_tm_data;
	HDR_CONFIG_PARAM m_hdr_cfg_param;
}HDR_PARAM;
typedef struct _HDR_CONFIG_FILE_ITEM
{
	CString m_hdr_map_name;
	UINT16 m_hdr_table_index;
	HDR_CONFIG_PARAM m_hdr_cfg_param;
	HDR_TM_DATA m_hdr_tm_data;
	HDR_CONFIG_REG m_hdr_rg;
	HDR_REGAMMA_DATA m_hdr_rg_data;
}HDR_CONFIG_FILE_ITEM;
///////////HDR////////////

///////////keyStone////////////
typedef struct _REG_KEYSTONE_T
{
	unsigned long homography_coeff1_low;
	unsigned long homography_coeff2_low;
	unsigned long homography_coeff3_low;
	unsigned long homography_coeff4_low;
	unsigned long homography_coeff5_low;
	unsigned long homography_coeff6_low;
	unsigned long homography_coeff7_low;
	unsigned long homography_coeff8_low;
	unsigned long homography_coeff1_high;
	unsigned long homography_coeff2_high;
	unsigned long homography_coeff3_high;
	unsigned long homography_coeff4_high;
	unsigned long homography_coeff5_high;
	unsigned long homography_coeff6_high;
	unsigned long homography_coeff7_high;
	unsigned long homography_coeff8_high;
	int R_para_shift_bit;
	UINT32 R_homo_para_h33;
	unsigned int width;
	unsigned int height;
	int block3_422_even_avg;
	int block3_422;
	int boundary_black;
	int line_delay;
	int hpf_gain;
	int y_max;
	int x_max;
	int keystone_rgb_full_e;
	int keystone_ycc_709;
	int keystone_ycc_clip;
	int no_dram_mode;
	int lpf_gain_sel;
} REG_KEYSTONE_T, * LPREG_KEYSTONE_T;
typedef struct
{
	int block3_422_even_avg;
	int block3_422;
	int boundary_black;
	int line_delay;
	int hpf_gain;
	int y_max;
	int x_max;
	int keystone_rgb_full_e;
	int keystone_ycc_709;
	int keystone_ycc_clip;
	int no_dram_mode;
	int lpf_gain_sel;
} XML_KEYSTONE_T;

typedef struct
{
	UINT32 nMajorVersion;
	UINT32 version;
	XML_KEYSTONE_T m_keystoneXml;
} KeyStoneCommon;
///////////keyStone/////////////////////
///////////DebugInfo/////////////////////
enum
{
	EN_HANCE_HDR_OFF = 0,
	EN_HANCE_HDR_DOLBY,
	EN_HANCE_HDR_10,
	EN_HANCE_HDR_10PLUS,
	EN_HANCE_HDR_TECENICOLOR,
	EN_HANCE_HDR_PQ10,
	EN_HANCE_HDR_HLG
};
typedef struct debug_info_t
{
	UINT8 source_type;
	UINT8 intput_format;
	UINT8 interlace_mode;
	UINT8 dpy_ypp_en;
	UINT16 input_h_size;
	UINT16 input_v_size;
	UINT16 capture_h_size;
	UINT16 capture_v_size;
	UINT16 overscan_v_top;
	UINT16 overscan_v_bot;
	UINT16 overscan_h_left;
	UINT16 overscan_h_right;
	UINT8 gfx_422_en;
	UINT8 gfx_dither;
	UINT8 gfx_dither_temp;
	UINT8 gfx_rgb2yuv;
	UINT8 hdr_type;
	UINT8 hdr_tm_en;
	UINT8 mmc_encode;
	UINT8 mmc_format;
	UINT16 mmc_pre_h;
	UINT16 mmc_pre_v;
	UINT16 frame_rate;
	UINT16 slr_pre_h_factor;
	UINT16 slr_post_h_factor;
	UINT16 slr_post_v_factor;
	UINT8 slr_422_en;
	UINT8 slr_422_444_int;
	UINT8 slr_444_422_int;
	UINT8 dpy_frame_lock;
	UINT8 dpy_frame_lock_status;
	UINT8 dpy_frame_lock_rate;
	UINT8 uv_coring_en;
	UINT8 tnr_luma_en;
	UINT8 tnr_chroma_en;
	UINT8 snr_h_en;
	UINT8 snr_v_en;
	UINT8 sigmanr_en;
	UINT8 dbk_en;
	UINT8 mnr_en;
	UINT8 hist_win_h_size;
	UINT8 hist_win_v_size;
	UINT8 hist_en;
	UINT8 hist_chroma_en;
	UINT8 dynamic_contrast;
	UINT8 matrix_bypass;
	UINT8 yuv2rgb_matrix;
	UINT8 gamma_en;
	UINT8 diter_bits;
	UINT8 gain_bit;
	UINT16 dpy_slr_fetch_h_size;
	UINT16 dpy_slr_fetch_v_size;
	UINT16 dpy_h_size;
	UINT16 dpy_v_size;
	UINT16 dpy_panel_h_size;
	UINT16 dpy_panel_v_size;
	UINT16 dpy_output_freq;
	UINT16 ai_ratio;
	UINT16 post_bicu_h_ratio;
	UINT16 post_bicu_v_ratio;
	UINT32 aipq_mode;
	UINT32 aipq_scene;
	INT16 csc_value[12];
	int brightness;
	int contrast;
	int color;
	int tint;
	int r_gain;
	int g_gain;
	int b_gain;
	int r_bias;
	int g_bias;
	int b_bias;
	int memc_level;
} Debug_Info;

////////// Local Contrast //////////
typedef struct local_contrast_curve_slope {
	UINT16 curve_slope[4][15];
} LocalContrastCurveSlope;

typedef struct local_contrast_hw_mode {
	UINT16 reg_luma_level;
}LocalContrastHwMode;

typedef struct local_contrast_sw_mode {
	UINT8 Default_Contrast_Alpha[4];
	UINT16 BLK_EQ_Strength[4];
	UINT16 Global_EQ_Strength[4];
} LocalContrastSwMode;

typedef struct local_contrast_hw_para_common {
	UINT8 lc_enable;
	UINT8 lc_bypass;
	UINT8 lc_bl_zone_hor_num;
	UINT8 lc_bl_zone_ver_num;
	UINT16 reg_chroma_prove_en;
	UINT16 lc_chroma_gain_min;
	UINT16 lc_chroma_gain_max;
	UINT16 reg_chroma_prove_x0;
	UINT16 reg_chroma_prove_x1;
	UINT16 reg_chroma_prove_s0;
	UINT16 reg_chroma_prove_s1;
	UINT8 lc_before_eq;
	UINT8 decrease_luma_c_enhance_en;
	UINT8 hist_filter_en;
	UINT8 hist_filter_num;
	UINT8 hist_denominator_bit0;
	UINT8 hist_denominator_bit1;
	UINT8 hist_denominator_bit2;
	UINT8 hist_denominator_bit3;
	LocalContrastCurveSlope curve_lope;
} LocalContrastHwParaCommon;

typedef struct local_contrast_sw_para_common {
	UINT16 LC_Ratio[6];
	UINT8 VarCondEn[8];
	UINT16 LC_Factor[5];
	UINT16 LC_Filter_Alpha_Temporal;
	UINT16 LC_Filter_Temporal_Diff_Max;
	UINT16 LC_Filter_Temporal_Diff_Min;
	UINT16 LC_Filter_Alpha_Spatial;
	UINT8 LC_BLK_Spatial_Filter_En;
	UINT8 LC_BLK_Spatial_Filter_N;
	UINT8 LC_BLK_Pure_Color_Filter_En;
	UINT8 LC_BLK_Pure_Color_Filter_N;
	UINT16 LC_BLK_Pure_Gain[3];
	UINT16 LC_BLK_Pure_Luma_Th[4];
	UINT8 LC_BLK_Pure_Color_Degrade_Global_En;
	UINT16 LC_BLK_Pure_Color_Th[2];
	UINT16 LC_BLK_Pure_Color_Global_Alpha[2];

	UINT8 Default_Contrast_En;
	UINT16 Dark_Th;
	UINT16 Bright_Th;
	UINT16 Dark_Alpha;
	UINT16 Bright_Alpha;
	UINT8 Blk_SC_Detect_En;
	UINT8 BLK_Use_Global_Scene_Alpha_En;
	UINT8 Global_Use_Global_Scene_Alpha_En;
	UINT8 BLK_Brightness_Adj_En;
	UINT8 Global_Brightness_Adj_en;
}LocalContrastSwParaCommon;

typedef struct local_contrast_para {
	LocalContrastHwParaCommon hw_para_common;
	LocalContrastHwMode hw_para_mode[3];

	// not in xml, used for set/get value only. 0:close, 1:weak, 2:medium, 3:strong. example: hw_para_mode[reg_luma_level_selected - 1]
	UINT8 reg_luma_level_selected;

	LocalContrastSwParaCommon sw_para_common;
	LocalContrastSwMode sw_para_mode[3];
} LocalContrastPara;

typedef struct local_contrast_kernel_cfg {
	UINT8 lc_enable;
	UINT8 lc_bypass;
	UINT8 lc_before_eq;
	UINT8 lc_bl_zone_hor_num;
	UINT8 lc_bl_zone_ver_num;
	UINT16 lc_bl_zone_size_hor;
	UINT16 lc_bl_zone_size_ver;
	UINT16 lc_lum_level;
	UINT16 lc_chroma_gain_max;
	UINT16 lc_chroma_gain_min;
	UINT8 reg_chroma_prove_en;
	UINT16 reg_chroma_prove_x1;
	UINT16 reg_chroma_prove_x2;
	UINT16 reg_chroma_prove_s0;
	UINT16 reg_chroma_prove_s1;
	UINT8 decrease_luma_c_enhance_en;
	UINT8 hist_filter_en;
	UINT8 hist_filter_num;
	UINT8 hist_denominator_bit0;
	UINT8 hist_denominator_bit1;
	UINT8 hist_denominator_bit2;
	UINT8 hist_denominator_bit3;
	LocalContrastCurveSlope lc_curve_slope;
	UINT8 lc_level;
} LocalContrastKernelCfg;
static_assert(sizeof(LocalContrastKernelCfg) == 156, "LocalContrastKernelCfg size mismatch with kernel local_contrast_pqtool_cfg");

////////// Local Contrast //////////