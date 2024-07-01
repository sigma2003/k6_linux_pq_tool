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

extern "C"
{
    #include "regression_dll.h"
}

class CGammaFitting
{
public:
	CGammaFitting(void);
	virtual ~CGammaFitting(void);
	void Test(DATA_OUT &data_out,BOOL bGammaLine = TRUE);
	double ConvertGammaLine(LPBYTE lpBuf,DWORD dwLen,DATA_OUT &data_out);
	BOOL ConvertLutLine(LPBYTE lpBuf,DWORD dwLen,DATA_OUT &data_out);
	BOOL ConvertLutLine(LUT_TEST_DATA* ppLutData,DWORD dwCount,DATA_OUT &data_out);
	BOOL ConvertHSVLine(LPBYTE lpBuf,DWORD dwLen,DATA_OUT &data_out,int nMax = 1024);
    int GetRightHue(int nHue, int nIndex);

};
