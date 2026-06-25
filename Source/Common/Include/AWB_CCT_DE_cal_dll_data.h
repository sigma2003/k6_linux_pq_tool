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
#ifndef _AWB_CCT_DE_CAL_DLL_DATA_
#define _AWB_CCT_DE_CAL_DLL_DATA_



#define _PI                 3.1415926 
#define _MAX(a,b)           ((a>b)?a:b)
#define _MIN(a,b)           ((a<b)?a:b)
#define _CLIP(x,a,b)        _MIN(_MAX(x,a),b)
#define LERP(a,b,c)         (((b) - (a)) * (c) + (a))

typedef struct AWB_data_Lab_s
{
    float L;
    float a;
    float b;
}AWB_DATA_Lab_T;

typedef struct AWB_data_XYZ_s
{
    float X;
    float Y;
    float Z;
}AWB_DATA_XYZ_T;

typedef struct AWB_data_xyY_s
{
    float x;
    float y;
    float CY;
}AWB_DATA_xyY_T;

typedef struct AWB_data_UVT_s 
{
        float  u;
        float  v;
        float  t;
}AWB_DATA_UVT_T;
#endif