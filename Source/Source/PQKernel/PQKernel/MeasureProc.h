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
#include "GammaCalibration.h"

extern "C"
{
#include "Lut.h"
}

#define MAX_MSRARRAY_SIZE (7)

typedef CArray<CA_MSR_RET_T,CA_MSR_RET_T>	CMSRArray;
typedef CArray<LUT_TEST_DATA,LUT_TEST_DATA>	CLutDataT;
typedef CArray<DWORD,DWORD>	CBackLightArray;

class CMeasureProc : public CGammaCalibration
{
public:
	CMeasureProc(void);
	virtual ~CMeasureProc(void);
	virtual BOOL StartImp(LPVOID lpPara = NULL);

public:
    void SetBackLightArray(DWORD* pExData, DWORD dwSize);

protected:
    virtual void run(void);

private:
	BOOL MsrCAData(CA_MSR_RET_T& tMsrT, COLORREF cr, LPDWORD lpblData = NULL);
    void doTextOut(CString strOut);

    int m_nDelayTimeMeasure;
    int m_nDelayTimeSetPattern;
	
    CBackLightArray m_blArray;
};
