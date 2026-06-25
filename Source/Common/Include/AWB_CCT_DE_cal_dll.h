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
#ifndef AWB_CCT_DE_CAL_DLL_API  
#define AWB_CCT_DE_CAL_DLL_API _declspec(dllexport)  
#else  
#define AWB_CCT_DE_CAL_DLL_API _declspec(dllimport)  
#endif

#include "AWB_CCT_DE_cal_dll_data.h"

AWB_CCT_DE_CAL_DLL_API void White_Point_Cal_Delta_E(AWB_DATA_xyY_T *xyY_in, AWB_DATA_xyY_T *xyY_ref, float *delta_e);
AWB_CCT_DE_CAL_DLL_API int  xyY_to_CorColorTemp(AWB_DATA_xyY_T* xy , float *temp); 
