  /*
   * SPDX-FileCopyrightText: 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd
   * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
   *
   * Copyright 2016-2022 Unisoc (Shanghai) Technologies Co., Ltd.
   * Licensed under the Unisoc General Software License, version 1.0 (the License);
   * you may not use this file except in compliance with the License.
   * You may obtain a copy of the License at
   * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
   * Software distributed under the License is distributed on an "AS IS" BASIS,
   * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
   * See the Unisoc General Software License, version 1.0 for more details.
   */
#ifndef _AUTO_GAMUT_CALIBRATION_DLL_DATA_H_
#define _AUTO_GAMUT_CALIBRATION_DLL_DATA_H_

#define _PI                 3.1415926 
#define _MAX(a,b)           ((a>b)?a:b)
#define _MIN(a,b)           ((a<b)?a:b)
#define _CLIP(x,a,b)        ( _MIN(_MAX(x,a),b) )
#define LERP(a,b,c)         (((b) - (a)) * (c) + (a))
#define ROUND_N(value, n)   (((value) +(1<<((n)-1)))>>(n))


/*-----------------------------------------------------------------------------*/
typedef struct data_Lab_s
{
	float L;
	float a;
	float b;
}DATA_Lab_T;
typedef struct data_UVT_s
{
	float  u;
	float  v;
	float  t;
}DATA_UVT_T;
typedef struct data_Luv_s
{
	float u;
	float v;
	float L;
}DATA_LUV_T;
typedef struct color_data_in_s
{
    float r;
    float g;
    float b;

    float value[3];

    float Euclidean_distance;
}COLOR_DATA_IN_T;

typedef struct data_XYZ_s
{
    float X;
    float Y;
    float Z;
}DATA_XYZ_T;

typedef struct color_data_out_s
{
    float r_src;
    float g_src;
    float b_src;

    float r_dst;
    float g_dst;
    float b_dst;
}COLOR_DATA_OUT_T;

typedef struct vertex_s
{
    float L;
    float a;
    float b;
    float R;
    float G;
    float B;
    float Euclidean_distance;
}VERTEX_T;

typedef struct data_xyY_s
{
    float x;
    float y;
    float CY;
}DATA_xyY_T;

/*-----------------------------------------------------------------------------*/
typedef struct color_calibration_para_s
{
	DATA_xyY_T panel_native_R;
	DATA_xyY_T panel_native_G;
	DATA_xyY_T panel_native_B;
	DATA_xyY_T panel_native_W;

	DATA_xyY_T target_R;
	DATA_xyY_T target_G;
	DATA_xyY_T target_B;
	DATA_xyY_T target_W;
	float target_gamma;

	int sample_lvl;
	int output_LUT_lvl;

    int calib_mode;
    int fast_mode_cp_num;
    float JNCD_thr;
    float CT_thr;
    float target_CT;
	float alpha;
    int check_flag;
    int coef00;
    int coef01;
    int coef02;
    int coef10;
    int coef11;
    int coef12;
    int coef20;
    int coef21;
    int coef22;
}COLOR_CALIBRATION_PARA_T;

typedef struct color_calibration_buff_s
{
    COLOR_DATA_IN_T  *pt_input_data;
    COLOR_DATA_OUT_T *pt_output_data;
    VERTEX_T *pt_sort_data;
    VERTEX_T *pt_vertex_data;
    float *pt_Euclidean_distance_seq_for_sort_data;
	DATA_RGB_INT_T *pt_check_point;
	DATA_XYZ_T *pt_pcc_XYZ;
	DATA_RGB_NORMAL_T *pt_pcc_RGB;
	DATA_Lab_T *pt_pcc_Lab;
}COLOR_CALIBRATION_BUFF_T;











#endif