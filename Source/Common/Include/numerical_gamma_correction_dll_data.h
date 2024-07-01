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
#ifndef _NUMERICAL_GAMMA_CORRECTION_DLL_DATA_H_
#define _NUMERICAL_GAMMA_CORRECTION_DLL_DATA_H_

#define IN
#define OUT

#define _PI                 3.1415926 
#define _MAX(a,b)           ((a>b)?a:b)
#define _MIN(a,b)           ((a<b)?a:b)
#define _CLIP(x,a,b)        ( _MIN(_MAX(x,a),b) )
#define LERP(a,b,c)         (((b) - (a)) * (c) + (a))
#define ROUND_N(value, n)   (((value) +(1<<((n)-1)))>>(n))

#define FALSE   0
#define TRUE    1

#define GAMMA_LEVEL_TOTAL 255

typedef struct data_XYZ_s
{
    double X;
    double Y;
    double Z;
}DATA_XYZ_T;

typedef struct data_xyY_s
{
    double x;
    double y;
    double CY;
}DATA_xyY_T;


typedef struct data_rgb_normal_s
{
    double r;
    double g;
    double b;
}DATA_RGB_NORMAL_T;

typedef struct gamma_correction_data_s 
{
    DATA_xyY_T          *pt_xyY_sample;

    DATA_xyY_T          *pt_xyY_measure;
    DATA_RGB_NORMAL_T   *pt_rgb_measure;

    DATA_xyY_T          *pt_xyY_correct;
    DATA_RGB_NORMAL_T   *pt_rgb_correct;

    DATA_xyY_T          *pt_xyY_target;
    DATA_RGB_NORMAL_T   *pt_rgb_target;

    DATA_xyY_T         *pt_xyY_estimate;
    DATA_RGB_NORMAL_T  *pt_rgb_estimate;
    
    DATA_RGB_NORMAL_T   *pt_rgb_gamma_out;

    DATA_xyY_T R;
    DATA_xyY_T G;
    DATA_xyY_T B;
    DATA_xyY_T W;

    DATA_xyY_T target_white_point;

    double M_XYZ2RGB[3][3];
    double M_RGB2XYZ[3][3];

    int sample_num;
    int lut_num;
    int sample_interval;

    double target_gamma;

    int flag_auto_target_Lv;

}GAMMA_CORRECTION_DATA_T;



#endif