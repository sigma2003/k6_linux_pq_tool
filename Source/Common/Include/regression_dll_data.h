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
#ifndef REGRESSION_H
#define REGRESSION_H

#define COMPONENT   3

typedef struct data_in_tag
{
    int (*rgb_in)[COMPONENT] ;
    int (*rgb_sample_in)[COMPONENT] ;
    float (*rgb_sample_off_in)[COMPONENT];
}DATA_IN;

typedef struct data_out_tag
{
   // int (*rgb_out)[COMPONENT] ;
    float (*rgb_off_out)[COMPONENT];
}DATA_OUT;


typedef struct data_cfg_tag
{
  int rgb_m;
  int gama_rgb_m;
}DATA_CFG;

#endif