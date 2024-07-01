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
#ifndef _TDATATYPE_H_
#define _TDATATYPE_H_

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
    float r;
    float g;
    float b;
}DATA_RGB_NORMAL_T;

#endif