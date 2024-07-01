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
#ifndef Lut_h
#define Lut_h

//#define  SPLINE_EXPORTS


typedef struct white_point_tag
{
     float  cie_x_adjust[2][3];//R G B 2次调整后cie_x值
     float  cie_y_adjust[2][3];//R G B 2次调整后cie_y值
     float  lv_adjust[2][3];//R G B 2次调整后lv值
     float  cie_x_initial;//原始cie_x值
     float  cie_y_initial;//原始cie_y值
     float  lv_initial;//原始lv值
     float  cie_x_tar;//目标cie值
     float cie_y_tar;//目标cie_y值
     float lv_tar;//目标lv值
     int sita;//offset调整值
}WHITE_POINT;

typedef struct cie_delat_tag
{
    float delta_cie_x[3];
    float delta_cie_y[3];
    float delta_cie_x_tar;
    float delta_cie_y_tar;
    float delta_lv_tar;
}CIE_DELTA;

typedef struct offset_tag
{
    int offset[3];
} OFFSET_INFO;


typedef struct matrix_tag
{
     float A[3][3];
     float A_INV[3][3];
     float B[3];
     float C[3];
     int   D[3];

}MATRIX;


#ifdef  SPLINE_EXPORTS
#define SPLINE_API __declspec(dllexport)
#else
#define SPLINE_API __declspec(dllimport)
#endif

SPLINE_API void __stdcall  caculate_offset(WHITE_POINT *white_point_info , OFFSET_INFO *offset_info);

#endif