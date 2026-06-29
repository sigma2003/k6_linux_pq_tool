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
#include "baseopr.h"
typedef CArray<COLORREF,COLORREF>	CGrayArray;
typedef CArray<float,float>	CLvArray;
typedef CArray<GAMMA_TEST_DATA,GAMMA_TEST_DATA>	CGammaDataT;

class CGammaCalibration : public CBaseOpr
{
public:
	CGammaCalibration(void);
	virtual ~CGammaCalibration(void);
	void Cali(int eCaliType, DWORD dwGray, float* pdx, float* pdy, float* pdY, long*lT);

	virtual void SetPonit(DWORD* pPionts, DWORD dwPointCount);

protected:

    CGrayArray m_grayArray;


private:
	CGammaDataT		m_agGammaData;
    LUT_CALI_PARAM  m_stCaliParam;

    BOOL measureGray(CA_MSR_RET_T &stMsrResult,DWORD dwGray);

};