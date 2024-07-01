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
#ifndef NUMERICAL_GAMMA_CORRECTION_DLL_API  
#define NUMERICAL_GAMMA_CORRECTION_DLL_API _declspec(dllexport)  
#else  
#define NUMERICAL_GAMMA_CORRECTION_DLL_API _declspec(dllimport)  
#endif

#include "numerical_gamma_correction_dll_data.h"

NUMERICAL_GAMMA_CORRECTION_DLL_API void Gamma_Coreection_process (GAMMA_CORRECTION_DATA_T *pt_gamma_data);
NUMERICAL_GAMMA_CORRECTION_DLL_API void Gamma_Coreection_mem_init(GAMMA_CORRECTION_DATA_T *pt_gamma_data);
NUMERICAL_GAMMA_CORRECTION_DLL_API void Gamma_Coreection_mem_free(GAMMA_CORRECTION_DATA_T *pt_gamma_data);