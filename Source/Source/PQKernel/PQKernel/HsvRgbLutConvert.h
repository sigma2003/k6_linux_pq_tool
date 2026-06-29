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
typedef unsigned short   uint16_t;

typedef struct  
{
    uint16_t r[729];
    uint16_t g[729];
    uint16_t b[729];
} RGB_LUT;

typedef struct
{
	uint16_t r[4913];
	uint16_t g[4913];
	uint16_t b[4913];
} RGB_LUT_N6PRO;


typedef struct{
    double target_red_x;
    double target_red_y;
    double target_green_x;
    double target_green_y;
    double target_blue_x;
    double target_blue_y;
    double target_white_x;
    double target_white_y;
    float target_gamma;
    int sample_level;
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
} RGB_CALI_DATA_IN;

typedef struct
{
    float caliR;
    float caliG;
    float caliB;
} RGB_CALI_DATA_OUT;

typedef struct
{
    int flag_merge_calibration;
    int flag_merge_hsv_tuning;
    int flag_merge_skin_protection;
}FLAG_MERGE;

typedef struct
{
    int R; 
    int G;
    int B;
}RGB_INT_T;

typedef struct 
{
    RGB_INT_T pt_skin_color[128];
    int skin_color_pattern_num;
}SKIN_COLOR;

class CHsvRgbLutConvert
{

public:
    void ConvertHsvRgbLut(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);
	void ConvertHsvRgbLutN6PRO(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);
    void ConvertHsvRgbLutN5(LPVOID pFlag, LPVOID pHSV, LPVOID pCali, LPVOID pSCP, LPVOID pLut);
	void CalibrateHsvRgb(LPVOID pMeasureBuf, int nMeasureCount, LPVOID pTargetBuf, LPVOID pCheckBuf, LPVOID pDataOut);

    CHsvRgbLutConvert(void);
    ~CHsvRgbLutConvert(void);
};
