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
#include "regression_dll_data.h"

 _declspec(dllexport) void cubic_spline_interplation_monotone_data(int data_num_in, int data_num_out,DATA_IN *data_in, DATA_OUT *data_out);
 _declspec(dllexport) void cubic_spline_interplation_circular_data(int data_num_in, int data_num_out,DATA_IN *data_in, DATA_OUT *data_out);